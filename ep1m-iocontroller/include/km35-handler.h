#ifndef     KM35_HANDLER_H
#define     KM35_HANDLER_H

#include    <switcher-handler.h>

//------------------------------------------------------------------------------
//  Кастомный обработчик главной рукоятки контроллера машиниста КМ ЭП1м.
//
//  Модель рукоятки на сервере (TracController): дискретный сектор mode_pos
//  ( -1 тормоз, 0 нейтраль, +1 тяга ) и уровень внутри сектора. Уровень для
//  тормоза передаётся ОТРИЦАТЕЛЬНЫМ значением (см. TracController::setLevel).
//
//  Обработчик передаёт на сервер знаковую позицию рукоятки:
//    value                -> mode_pos = sign(m_pos) ( -1 / 0 / +1 )
//    params[PARAM_LEVEL] -> m_pos ( -1..0..+1 ):
//                              >0  -> уровень тяги
//                              <0  -> уровень торможения
//                              =0  -> нейтраль
//
//  Единая знаковая позиция m_pos. Переход из сектора в сектор ВСЕГДА
//  проходит через 0 (нейтраль): при пересечении нуля позиция фиксируется
//  точно в 0 на один шаг, сектор принудительно становится нулевым.
//
//  Управление клавишами и мышью использует общую логику (increase/decrease).
//  Клавиша увеличения (KeyNameInc, по умолчанию A) и ЛКМ -> тяга;
//  клавиша уменьшения (KeyNameDec, по умолчанию D) и ПКМ -> торможение.
//  Сброс в нейтраль (0) - клавишей ResetKey+ResetModkey (базовый механизм
//  RangeHandler). Удержание вызывает автоповтор через step().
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

    virtual void reset() override;

    QString getState() const override;

private:

    enum
    {
        PARAM_LEVEL = 0,
        NUM_PARAMS
    };

    /// Сектор рукоятки: -1 тормоз, 0 нейтраль, +1 тяга (== value)
    int m_mode = 0;

    /// Уровень внутри непрерывного сектора 0..1 (независим от сектора)
    float m_level = 0.0f;

    /// Приращение уровня за один шаг автоповтора
    float m_val_step = 0.05f;

    /// Интервал автоповтора, с
    float m_repeat_interval = 0.05f;

    /// Коэффициент ускорения движения с нажатым Shift
    float m_high_speed_coeff = 8.0f;

    /// Направление удержания для автоповтора (+1 / -1 / 0)
    int m_hold_dir = 0;

    /// Нажат ли Shift (ускорение)
    bool m_shift_held = false;

    /// Накопленное время удержания
    float m_repeat_acc = 0.0f;

    /// Задержка перед началом автоповтора (защита от мгновенного двойного шага)
    float m_repeat_delay = 0.15f;

    /// Состояние клавиш на прошлом кадре (детекция фронта нажатия)
    bool m_prev_inc = false;
    bool m_prev_dec = false;

    /// Рукоятка зафиксирована в нейтрали (0). Для выхода в противоположный
    /// сектор требуется отпустить и заново нажать орган управления.
    bool m_at_neutral = false;

    /// Шаг рукоятки вперёд (тяга). Общая логика для клавиатуры и мыши.
    void increase(float coeff);

    /// Шаг рукоятки назад (торможение). Общая логика для клавиатуры и мыши.
    void decrease(float coeff);

    /// Установить позицию в нейтраль (0) и отправить
    void setNeutral();

    /// Отправить текущее состояние (сектор + знаковая позиция) на сервер
    void sendState();
};

#endif // KM35_HANDLER_H
