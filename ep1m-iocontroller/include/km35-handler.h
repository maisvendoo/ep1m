#ifndef     KM35_HANDLER_H
#define     KM35_HANDLER_H

#include    <switcher-handler.h>

//------------------------------------------------------------------------------
//  Кастомный обработчик главной рукоятки контроллера машиниста КМ ЭП1м.
//
//  Модель рукоятки на сервере (TracController): дискретный сектор mode_pos
//  ( -1 тормоз, 0 нейтраль, +1 тяга ) и непрерывный уровень внутри сектора
//  ( 0..1 ). Обработчик передаёт на сервер:
//    value                -> mode_pos ( -1 / 0 / +1 )
//    params[PARAM_LEVEL] -> level ( 0..1 )
//
//  Управление клавишами и мышью использует ОБЩУЮ логику (increase/decrease).
//  Клавиша увеличения (KeyNameInc, по умолчанию A) и ЛКМ -> тяга;
//  клавиша уменьшения (KeyNameDec, по умолчанию D) и ПКМ -> торможение.
//  Удержание вызывает автоповтор через step() с заданным интервалом.
//  Пружинного возврата нет (рукоятка стоит сама).
//------------------------------------------------------------------------------
class HandlerKm35 : public SwitcherHandler
{
public:

    HandlerKm35(QObject *parent = nullptr);

    virtual bool load_config(CfgReader &cfg, QDomNode secNode) override;

    virtual void processKeyInput(const std::set<uint16_t> &pressed_keys) override;

    virtual void processMouseInput(uint32_t button, bool is_pressed) override;

    virtual void step(float t, float dt) override;

    QString getState() const override;

private:

    enum
    {
        PARAM_LEVEL = 0,
        NUM_PARAMS
    };

    /// Сектор рукоятки: -1 тормоз, 0 нейтраль, +1 тяга (== value)
    int m_mode = 0;

    /// Уровень внутри сектора 0..1
    float m_level = 0.0f;

    /// Приращение уровня за один шаг автоповтора (level 0..1)
    float m_val_step = 0.01f;

    /// Интервал автоповтора, с
    float m_repeat_interval = 0.1f;

    /// Коэффициент ускорения движения с нажатым Shift
    float m_high_speed_coeff = 8.0f;

    /// Направление удержания для автоповтора (+1 / -1 / 0)
    int m_hold_dir = 0;

    /// Нажат ли Shift (ускорение)
    bool m_shift_held = false;

    /// Накопленное время удержания
    float m_repeat_acc = 0.0f;

    /// Шаг рукоятки вперёд (тяга). Общая логика для клавиатуры и мыши.
    void increase(float coeff);

    /// Шаг рукоятки назад (торможение). Общая логика для клавиатуры и мыши.
    void decrease(float coeff);

    /// Отправить текущее состояние (mode + level) на сервер
    void sendState();
};

#endif // KM35_HANDLER_H
