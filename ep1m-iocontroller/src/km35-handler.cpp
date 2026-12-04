#include    <km35-handler.h>

#include    <algorithm>
#include    <cmath>

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
HandlerKm35::HandlerKm35(QObject *parent) : SwitcherHandler(parent)
{
    params.resize(NUM_PARAMS);
    params[PARAM_LEVEL] = 0.0f;
}

//------------------------------------------------------------------------------
//  Загрузка конфигурации кастомного обработчика
//------------------------------------------------------------------------------
bool HandlerKm35::load_config(CfgReader &cfg, QDomNode secNode)
{
    SwitcherHandler::load_config(cfg, secNode);

    params.resize(NUM_PARAMS);
    params[PARAM_LEVEL] = 0.0f;

    double tmp = 0.0;

    if (cfg.getDouble(secNode, "StepValue", tmp))
        m_val_step = static_cast<float>(tmp);

    if (cfg.getDouble(secNode, "RepeatInterval", tmp))
        m_repeat_interval = static_cast<float>(tmp);

    if (cfg.getDouble(secNode, "HighSpeedCoeff", tmp))
        m_high_speed_coeff = static_cast<float>(tmp);

    return true;
}

//------------------------------------------------------------------------------
//  Установка нейтрали (0) и отправка на сервер
//------------------------------------------------------------------------------
void HandlerKm35::setNeutral()
{
    m_mode = 0;
    m_level = 0.0f;
    sendState();
}

//------------------------------------------------------------------------------
//  Отправка текущего состояния на сервер: value = сектор (-1/0/+1),
//  params[0] = уровень (отрицательный для торможения).
//------------------------------------------------------------------------------
void HandlerKm35::sendState()
{
    value = static_cast<float>(m_mode);
    params[PARAM_LEVEL] = (m_mode == -1) ? -m_level : m_level;
    sendControlSignal();
}

//------------------------------------------------------------------------------
//  Шаг рукоятки вперёд (тяга). Общая логика для клавиатуры и мыши.
//  Вход в непрерывный сектор задаёт нулевой уровень; ток растёт только при
//  дальнейшем движении внутрь сектора. Пересечение 0 фиксируется в нейтрали.
//------------------------------------------------------------------------------
void HandlerKm35::increase(float coeff)
{
    if (m_at_neutral)
    {
        // Зафиксированы в нейтрали: движение в ней заблокировано
        return;
    }

    const float step = m_val_step * coeff;

    if (m_mode == +1)
    {
        // Уже в тяге - увеличиваем уровень
        m_level = std::min(m_level + step, 1.0f);
    }
    else if (m_mode == 0)
    {
        // Вход в сектор тяги с нулевым уровнем
        m_mode = +1;
        m_level = 0.0f;
    }
    else // m_mode == -1, идём из тормоза к нейтрали
    {
        m_level -= step;
        if (m_level <= 0.0f)
        {
            m_level = 0.0f;
            m_mode = 0;
            m_at_neutral = true;
        }
    }

    sendState();
}

//------------------------------------------------------------------------------
//  Шаг рукоятки назад (торможение). Общая логика для клавиатуры и мыши.
//  Вход в непрерывный сектор задаёт нулевой уровень; торможение растёт только
//  при дальнейшем движении внутрь сектора. Пересечение 0 фиксируется в нейтрали.
//------------------------------------------------------------------------------
void HandlerKm35::decrease(float coeff)
{
    if (m_at_neutral)
    {
        // Зафиксированы в нейтрали: движение в ней заблокировано
        return;
    }

    const float step = m_val_step * coeff;

    if (m_mode == -1)
    {
        // Уже в тормозе - увеличиваем уровень
        m_level = std::min(m_level + step, 1.0f);
    }
    else if (m_mode == 0)
    {
        // Вход в сектор торможения с нулевым уровнем
        m_mode = -1;
        m_level = 0.0f;
    }
    else // m_mode == +1, идём из тяги к нейтрали
    {
        m_level -= step;
        if (m_level <= 0.0f)
        {
            m_level = 0.0f;
            m_mode = 0;
            m_at_neutral = true;
        }
    }

    sendState();
}

//------------------------------------------------------------------------------
//  Сброс в нейтраль (0) - переиспользуем базовый механизм RangeHandler
//  (resetKey + resetModkey), но с полным обнулением знаковой позиции.
//------------------------------------------------------------------------------
void HandlerKm35::reset()
{
    setNeutral();
}

//------------------------------------------------------------------------------
//  Обработка клавиатурного ввода
//------------------------------------------------------------------------------
void HandlerKm35::processKeyInput(const std::set<uint16_t> &pressed_keys)
{
    m_shift_held = isKeyModifier(pressed_keys, "Shift");

    const bool inc = getKeyState(pressed_keys, keyCodeInc);
    const bool dec = getKeyState(pressed_keys, keyCodeDec);

    // Сброс в нейтраль по ResetKey+ResetModkey (конфигурируется, как в Vref)
    if (resetKey != KEY_Undefined)
    {
        if (getKeyState(pressed_keys, resetKey) && isKeyModifier(pressed_keys, resetModkey))
        {
            setNeutral();
            m_hold_dir = 0;
            m_repeat_acc = 0.0f;
            m_prev_inc = inc;
            m_prev_dec = dec;
            return;
        }
    }

    // Направление для автоповтора
    if (inc)
    {
        m_hold_dir = +1;
    }
    else if (dec)
    {
        m_hold_dir = -1;
    }
    else
    {
        m_hold_dir = 0;
    }

    // Движение только на фронте нажатия (один шаг при входе в сектор)
    if (inc && !m_prev_inc && !dec)
    {
        increase(m_shift_held ? m_high_speed_coeff : 1.0f);
        m_repeat_acc = -m_repeat_delay;   // дать серверу время применить шаг
    }
    else if (dec && !m_prev_dec && !inc)
    {
        decrease(m_shift_held ? m_high_speed_coeff : 1.0f);
        m_repeat_acc = -m_repeat_delay;
    }

    // Сбросили удержание клавиш, но не нейтраль (она живёт до отпускания)
    if (!inc && !dec && (m_prev_inc || m_prev_dec))
    {
        m_at_neutral = false;
    }

    m_prev_inc = inc;
    m_prev_dec = dec;
}

//------------------------------------------------------------------------------
//  Обработка мышиного ввода
//------------------------------------------------------------------------------
void HandlerKm35::processMouseInput(uint32_t button, bool is_pressed)
{
    if (!is_pressed)
    {
        m_hold_dir = 0;
        m_repeat_acc = 0.0f;
        m_at_neutral = false;
        return;
    }

    if (button == getButtonCode(incButtonName))
    {
        m_hold_dir = +1;
        increase(1.0f);
        m_repeat_acc = -m_repeat_delay;
        return;
    }

    if (button == getButtonCode(decButtonName))
    {
        m_hold_dir = -1;
        decrease(1.0f);
        m_repeat_acc = -m_repeat_delay;
        return;
    }
}

//------------------------------------------------------------------------------
//  Кадровый шаг: автоповтор при удержании клавиши/кнопки
//------------------------------------------------------------------------------
void HandlerKm35::step(float t, float dt)
{
    Q_UNUSED(t)

    if (m_hold_dir == 0)
    {
        m_repeat_acc = 0.0f;
        return;
    }

    m_repeat_acc += dt;

    const float coeff = m_shift_held ? m_high_speed_coeff : 1.0f;

    while (m_repeat_acc >= m_repeat_interval)
    {
        m_repeat_acc -= m_repeat_interval;

        if (m_hold_dir > 0)
            increase(coeff);
        else
            decrease(coeff);
    }
}

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
QString HandlerKm35::getState() const
{
    static const char *mode_names[] = {"тормоз", "0", "тяга"};
    const int idx = (m_mode >= -1 && m_mode <= 1) ? (m_mode + 1) : 1;

    return QString("%1 %2")
        .arg(mode_names[idx])
        .arg(QString::number(m_level, 'f', 2));
}
