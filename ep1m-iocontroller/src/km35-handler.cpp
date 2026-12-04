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
//  Установка позиции в нейтраль (0) и отправка на сервер
//------------------------------------------------------------------------------
void HandlerKm35::setNeutral()
{
    m_pos = 0.0f;
    sendState();
}

//------------------------------------------------------------------------------
//  Отправка текущего состояния на сервер: value = сектор (sign),
//  params[0] = знаковая позиция (отрицательная для торможения).
//------------------------------------------------------------------------------
void HandlerKm35::sendState()
{
    value = static_cast<float>((m_pos > 0.0f) - (m_pos < 0.0f));
    params[PARAM_LEVEL] = m_pos;
    sendControlSignal();
}

//------------------------------------------------------------------------------
//  Шаг рукоятки вперёд (тяга). Общая логика для клавиатуры и мыши.
//  При пересечении нуля позиция фиксируется точно в 0 - нулевой сектор
//  не проскакивается.
//------------------------------------------------------------------------------
void HandlerKm35::increase(float coeff)
{
    if (m_at_neutral)
    {
        // Зафиксированы в нейтрали: движение в ней заблокировано
        return;
    }

    const float step = m_val_step * coeff;

    if (m_pos < 0.0f)
    {
        // Идём из тормоза к нейтрали: при достижении/пересечении 0
        // останавливаемся в ней (обязательная остановка, проскок запрещён)
        float new_pos = m_pos + step;
        if (new_pos >= 0.0f)
        {
            new_pos = 0.0f;
            m_at_neutral = true;
        }

        m_pos = std::clamp(new_pos, -1.0f, 1.0f);
    }
    else
    {
        // Нейтраль/тяга: просто наращиваем
        m_pos = std::min(m_pos + step, 1.0f);
    }

    sendState();
}

//------------------------------------------------------------------------------
//  Шаг рукоятки назад (торможение). Общая логика для клавиатуры и мыши.
//  При пересечении нуля позиция фиксируется точно в 0 - нулевой сектор
//  не проскакивается.
//------------------------------------------------------------------------------
void HandlerKm35::decrease(float coeff)
{
    if (m_at_neutral)
    {
        // Зафиксированы в нейтрали: движение в ней заблокировано
        return;
    }

    const float step = m_val_step * coeff;

    if (m_pos > 0.0f)
    {
        // Идём из тяги к нейтрали: при достижении/пересечении 0
        // останавливаемся в ней (обязательная остановка, проскок запрещён)
        float new_pos = m_pos - step;
        if (new_pos <= 0.0f)
        {
            new_pos = 0.0f;
            m_at_neutral = true;
        }

        m_pos = std::clamp(new_pos, -1.0f, 1.0f);
    }
    else
    {
        // Нейтраль/тормоз: просто уходим в торможение
        m_pos = std::max(m_pos - step, -1.0f);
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

    // Сброс в нейтраль по ResetKey+ResetModkey (конфигурируется, как в Vref)
    if (resetKey != KEY_Undefined)
    {
        if (getKeyState(pressed_keys, resetKey) && isKeyModifier(pressed_keys, resetModkey))
        {
            setNeutral();
            m_hold_dir = 0;
            m_repeat_acc = 0.0f;
            return;
        }
    }

    if (getKeyState(pressed_keys, keyCodeInc))
    {
        m_hold_dir = +1;
        increase(m_shift_held ? m_high_speed_coeff : 1.0f);
        m_repeat_acc = 0.0f;
        return;
    }

    if (getKeyState(pressed_keys, keyCodeDec))
    {
        m_hold_dir = -1;
        decrease(m_shift_held ? m_high_speed_coeff : 1.0f);
        m_repeat_acc = 0.0f;
        return;
    }

    // Ни одна клавиша не нажата
    m_hold_dir = 0;
    m_repeat_acc = 0.0f;
    m_at_neutral = false;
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
        m_repeat_acc = 0.0f;
        return;
    }

    if (button == getButtonCode(decButtonName))
    {
        m_hold_dir = -1;
        decrease(1.0f);
        m_repeat_acc = 0.0f;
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
    const int idx = (m_pos >= -1.0f && m_pos <= 1.0f) ? (std::signbit(m_pos) ? 0 : (m_pos > 0.0f ? 2 : 1)) : 1;

    return QString("%1 %2")
        .arg(mode_names[idx])
        .arg(QString::number(m_pos, 'f', 2));
}
