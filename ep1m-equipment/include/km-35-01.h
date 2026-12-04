#ifndef     KM_35_01_H
#define     KM_35_01_H

#include    "device.h"

//------------------------------------------------------------------------------
//  Контроллер машиниста электровоза ЭП1м(п)
//------------------------------------------------------------------------------
class TracController : public Device
{
public:

    TracController(QObject *parent = Q_NULLPTR);

    ~TracController();

    /// Разрешить установить реверсивку (для реализации одной рукоятки на несколько кабин)
    void allowReversHandle(bool allow);

    /// Разрешение установить реверсивку (для реализации одной рукоятки на несколько кабин)
    bool isReversHandleAllowed() const;

    /// Вставить/извлечь реверсивную рукоятку
    void insertReversHandle(bool insert);

    /// Признак вставленной реверсивной рукоятки
    bool isReversHandle() const;

    bool isZero() const
    {
        return mode_pos == 0;
    }

    bool isTraction() const
    {
        return mode_pos == 1;
    }

    bool isBrake()
    {
        return mode_pos == -1;
    }

    bool isContacts15_16 () const
    {
        return (trac_level == 0) && (brake_level == 0);
    }

    bool isContacts5_6() const
    {
        return (revers_pos == 1) || (revers_pos == -1);
    }

    bool isContacts7_8() const
    {
        return (revers_pos == 1) || (revers_pos == -1);
    }

    bool isContacts9_10() const
    {
        return mode_pos == 1;
    }

    bool isContacts11_12() const
    {
        return mode_pos == -1;
    }

    bool isContacts3_4() const
    {
        return revers_pos == -1;
    }

    bool isContacts1_2() const
    {
        return revers_pos == 1;
    }

    bool isContacts13_14() const
    {
        return (mode_pos == 1) || (mode_pos == -1);
    }

    float getReversHandlePos() const { return static_cast<float>(revers_pos); }

    float getHandlePosition() const;

    double getTracLevel() const { return static_cast<double>(trac_level) / 100.0; }

    double getBrakeLevel() const { return static_cast<double>(brake_level) / 100.0; }

    double getRefSpeedLevel() const { return refV_level; }

    enum {
        NUM_SOUNDS = 2,
        REVERS_CHANGE_POS_SOUND = 0,    ///< Звук переключения реверсора
        MAIN_CHANGE_POS_SOUND = 1,      ///< Звук переключения контроллера
        HANDLE_CHANGE_SOUND = NUM_SOUNDS + Trigger::CHANGE_SOUND,
        HANDLE_INSERTED_SOUND = NUM_SOUNDS + Trigger::ON_SOUND,
        HANDLE_REMOVED_SOUND = NUM_SOUNDS + Trigger::OFF_SOUND,
    };
    float getSoundSignal(size_t state_idx) const override;

    void setReversFwd()
    {
        revers_pos = 1;

        sound_states[REVERS_CHANGE_POS_SOUND].play();
    }

    void setReversZero()
    {
        revers_pos = 0;

        sound_states[REVERS_CHANGE_POS_SOUND].play();
    }

    void setReversBwd()
    {
        revers_pos = -1;

        sound_states[REVERS_CHANGE_POS_SOUND].play();
    }

    void setMode(int8_t mode_pos)
    {
        this->mode_pos = mode_pos;
    }

    void setLevel(double level)
    {
        if (mode_pos == 1 && level >= 0)
        {
            trac_level = cut(level, 0.0, 1.0) * 100.0;
        }
        else
        {
            trac_level = 0.0;
        }

        if (mode_pos == -1 && level <= 0)
        {
            brake_level = cut(-level, 0.0, 1.0) * 100.0;
        }
        else
        {
            brake_level = 0.0;
        }
    }

    void setVrefLevel(double v_level)
    {
        refV_level = cut(v_level, 0.0, 1.0);
    }

/// Разрешить внешнее управление реверсором (из IOController)
    void setReversExternalControl(bool state)
    {
        is_revers_external = state;
    }

    /// Разрешить внешнее управление задатчиком скорости (из IOController)
    void setVrefExternalControl(bool state)
    {
        is_vref_external = state;
    }

    /// Разрешить внешнее управление главной рукояткой (из IOController)
    void setMainHandleExternalControl(bool state)
    {
        is_main_handle_external = state;
    }

private:

    /// Разрешение установить реверсивку (для реализации одной рукоятки на несколько кабин)
    bool is_reverse_handle_allowed = true;

    /// Позиция, определяющая состояние схемы
    /// (0 - схема разобрана, 1 - подготовка тяги, 2 - подготовка рекуперации)
    std::int8_t mode_pos = 0;
    std::int8_t mode_pos_old = 0;

    std::int8_t revers_pos = 0;

    /// Управление реверсором из внешнего источника (IOController)
    bool is_revers_external = false;

    /// Внешнее управление задатчиком скорости (из IOController)
    bool is_vref_external = false;

    /// Внешнее управление главной рукояткой (из IOController)
    bool is_main_handle_external = false;

    int trac_level = 0;

    int brake_level = 0;

    /// Положение регулятора скорости
    double refV_level = 0.0;

    /// Признак реверсивной рукоятки
    Trigger is_revers_handle;

    std::array<sound_state_t, NUM_SOUNDS> sound_states;

    void preStep(state_vector_t &Y, double t) override;

    void ode_system(const state_vector_t &Y,
                    state_vector_t &dYdt,
                    double t) override;

    void load_config(CfgReader &cfg) override;

    void stepKeysControl(double t, double dt) override;
};

#endif // KM_35_01_H
