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
//  Шаг рукоятки вперёд (тяга). Общая логика для клавиатуры и мыши.
//------------------------------------------------------------------------------
void HandlerKm35::increase(float coeff)
{
    const float step = m_val_step * coeff;

    if (m_mode == 0)
    {
        // Вход в сектор тяги с нуля
        m_mode = +1;
        m_level = 0.0f;
    }
    else if (m_mode == +1)
    {
        m_level = std::min(m_level + step, 1.0f);
    }
    else // m_mode == -1, идём через ноль в сторону нейтрали
    {
        m_level = std::clamp(m_level - step, 0.0f, 1.0f);
        if (m_level == 0.0f)
        {
            m_mode = 0;
        }
    }

    sendState();
}

//------------------------------------------------------------------------------
//  Шаг рукоятки назад (торможение). Общая логика для клавиатуры и мыши.
//------------------------------------------------------------------------------
void HandlerKm35::decrease(float coeff)
{
    const float step = m_val_step * coeff;

    if (m_mode == 0)
    {
        // Вход в сектор торможения с нуля
        m_mode = -1;
        m_level = 0.0f;
    }
    else if (m_mode == -1)
    {
        m_level = std::min(m_level + step, 1.0f);
    }
    else // m_mode == +1, идём через ноль в сторону нейтрали
    {
        m_level = std::clamp(m_level - step, 0.0f, 1.0f);
        if (m_level == 0.0f)
        {
            m_mode = 0;
        }
    }

    sendState();
}

//------------------------------------------------------------------------------
//  Отправка текущего состояния на сервер
//------------------------------------------------------------------------------
void HandlerKm35::sendState()
{
    value = static_cast<float>(m_mode);
    params[PARAM_LEVEL] = m_level;
    sendControlSignal();
}

//------------------------------------------------------------------------------
//  Обработка клавиатурного ввода
//------------------------------------------------------------------------------
void HandlerKm35::processKeyInput(const std::set<uint16_t> &pressed_keys)
{
    m_shift_held = isKeyModifier(pressed_keys, "Shift");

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

    const int idx = (m_mode >= -1 && m_mode <= 1) ? (m_mode + 1) : 1;

    return QString("%1 %2")
        .arg(mode_names[idx])
        .arg(QString::number(m_level, 'f', 2));
}
