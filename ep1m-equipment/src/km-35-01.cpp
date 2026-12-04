#include    "km-35-01.h"

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
TracController::TracController(QObject *parent) : Device(parent)
{

}

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
TracController::~TracController()
{

}

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
void TracController::allowReversHandle(bool allow)
{
    is_reverse_handle_allowed = allow;
}

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
bool TracController::isReversHandleAllowed() const
{
    return is_reverse_handle_allowed;
}

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
void TracController::insertReversHandle(bool insert)
{
    insert = insert && is_reverse_handle_allowed;

    if (insert)
    {
        // Вставляем реверсивную рукоятку
        is_revers_handle.set();
        return;
    }

    // Извлечение реверсивной рукоятки только в нулевом положении
    if (revers_pos == 0)
    {
        is_revers_handle.reset();
    }
}

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
bool TracController::isReversHandle() const
{
    return is_revers_handle.getState();
}

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
float TracController::getHandlePosition() const
{
    float handle_pos = mode_pos * 0.2f + trac_level / 125.0f - brake_level / 125.0f;

    return handle_pos;
}

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
float TracController::getSoundSignal(size_t state_idx) const
{
    if (state_idx < NUM_SOUNDS)
    {
        return sound_states[state_idx].createSoundSignal();
    }

    return is_revers_handle.getSoundSignal(state_idx - NUM_SOUNDS);
}

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
void TracController::preStep(state_vector_t &Y, double t)
{
    Q_UNUSED(Y)
    Q_UNUSED(t)

    if (mode_pos != mode_pos_old)
    {
        sound_states[MAIN_CHANGE_POS_SOUND].play(true);
        mode_pos_old = mode_pos;
    }
}

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
void TracController::ode_system(const state_vector_t &Y,
                                state_vector_t &dYdt,
                                double t)
{
    Q_UNUSED(Y)
    Q_UNUSED(dYdt)
    Q_UNUSED(t)
}

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
void TracController::load_config(CfgReader &cfg)
{
    // Реверсор, задатчик скорости и главная рукоятка управляются извне
    // (IOController / автопилот). Клавишное движение отсутствует, поэтому
    // параметров движения рукоятки в конфиге не требуется.
    (void) cfg;
}
