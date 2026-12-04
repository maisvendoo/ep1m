#ifndef     EP1M_IO_CONTROLLER_H
#define     EP1M_IO_CONTROLLER_H

#include    <io-controller.h>
#include    <ep1m-controls.h>

#include    <set>
#include    <vector>

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
class EP1mIOController : public IOController
{
public:

    EP1mIOController();

    ~EP1mIOController() = default;

    /// Инициализация — захват обработчиков блокируемых органов
    void init() override;

    /// Шаг контролов с учётом обратной связи с сервера
    void step(float t, float dt, const std::vector<float> *server_signals) override;

    /// Обработка клавиатурного ввода в кастомном модуле
    void processKeyboardInput(std::set<uint16_t> &pressed_keys) override;

protected:

    /// Создать обработчик контрола (поддержка кастомного типа KM35)
    ControlHandler *create_handler(QString type, QDomNode secNode, CfgReader &cfg) override;

private:

    enum
    {
        CAB1 = 0,
        CAB2 = 1,
        CABS_NUM
    };

    /// ID тумблеров центральной панели, блокируемых ключом
    static constexpr uint16_t panel_switcher_ids[] =
    {
        EP1M_CTRL_PANEL_MSUD,
        EP1M_CTRL_PANEL_LOCK_VVK,
        EP1M_CTRL_PANEL_PANT1,
        EP1M_CTRL_PANEL_PANT2,
        EP1M_CTRL_PANEL_RETURN_PROTECTION,
        EP1M_CTRL_PANEL_MAIN_SWITCH,
        EP1M_CTRL_PANEL_AUX_MACHINES,
        EP1M_CTRL_PANEL_COMPRESSOR,
        EP1M_CTRL_PANEL_MOTOR_FAN1,
        EP1M_CTRL_PANEL_MOTOR_FAN2,
        EP1M_CTRL_PANEL_MOTOR_FAN3,
        EP1M_CTRL_PANEL_EPT
    };

    static constexpr size_t PANEL_SWITCHERS_NUM =
        sizeof(panel_switcher_ids) / sizeof(panel_switcher_ids[0]);

    /// SignalID состояния поворота ключа панели (isKeyOn) по кабинам.
    /// CAB1_TUMBLERS_KEY_STATE = 35, CAB2 = 235 (см. ep1m-signals.h)
    static constexpr uint16_t panel_key_pos_signal[CABS_NUM] = {35, 235};

    /// SignalID состояния поворота ключа ЭПК (isKeyOn) по кабинам.
    /// CAB1_AUTOSTOP_KEY_POS = 29, CAB2 = 229 (см. ep1m-signals.h)
    static constexpr uint16_t epk_key_pos_signal[CABS_NUM] = {29, 229};

    /// Обработчики блокируемых тумблеров панели [кабина][тумблер]
    ControlHandler *panel_switcher[CABS_NUM][PANEL_SWITCHERS_NUM] = {};

    /// Стартовые значения обработчиков (дефолты из XML), к ним возвращаем
    float panel_switcher_init[CABS_NUM][PANEL_SWITCHERS_NUM] = {};

    /// Обработчик ключа панели: вставлен (121)
    ControlHandler *panel_key_insert[CABS_NUM] = {nullptr, nullptr};

    /// Обработчик ключа ЭПК: вставлен (143)
    ControlHandler *epk_insert[CABS_NUM] = {nullptr, nullptr};

    /// Блокировка тумблеров панели: пока ключ не повёрнут,
    /// возвращаем значения обработчиков к стартовым, отменяя ввод
    void lockPanelSwitchers(int cab_idx, const std::vector<float> *server_signals);

    /// Блокировка извлечения ключа панели, пока он повёрнут (включён)
    void lockPanelKey(int cab_idx, const std::vector<float> *server_signals);

    /// Блокировка извлечения ключа ЭПК, пока он повёрнут (включён)
    void lockEpkKey(int cab_idx, const std::vector<float> *server_signals);

    /// Состояние поворота ключа панели из обратной связи сервера
    bool isPanelKeyOn(int cab_idx, const std::vector<float> *server_signals) const;

    /// Состояние поворота ключа ЭПК из обратной связи сервера
    bool isEpkKeyOn(int cab_idx, const std::vector<float> *server_signals) const;
};

#endif // EP1M_IO_CONTROLLER_H
