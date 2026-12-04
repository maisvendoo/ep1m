#include    <ep1m-iocontroller.h>

#include    <core/get_module.h>

#include    <km35-handler.h>

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
EP1mIOController::EP1mIOController() : IOController(nullptr)
{

}

//------------------------------------------------------------------------------
//  Создание обработчика контрола. Поддерживаем кастомный тип KM35
//  (главная рукоятка контроллера машиниста).
//------------------------------------------------------------------------------
ControlHandler *EP1mIOController::create_handler(QString type, QDomNode secNode, CfgReader &cfg)
{
    ControlHandler *ctrl_handler = nullptr;

    if (type == "KM35")
    {
        ctrl_handler = new HandlerKm35;
    }
    else
    {
        ctrl_handler = IOController::create_handler(type, secNode, cfg);
    }

    if (ctrl_handler != nullptr)
    {
        ctrl_handler->load_config(cfg, secNode);
    }

    return ctrl_handler;
}

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
void EP1mIOController::init()
{
    IOController::init();

    for (auto cab_idx : {CAB1, CAB2})
    {
        // Ключ центральной панели: вставлен
        panel_key_insert[cab_idx] = control_handlers[cab_idx].getByKey1(EP1M_CTRL_PANEL_KEY_INSERT).value_or(nullptr);

        // Ключ ЭПК: вставлен
        epk_insert[cab_idx] = control_handlers[cab_idx].getByKey1(EP1M_CTRL_EPK_INSERTION).value_or(nullptr);

        // Тумблеры панели, блокируемые ключом
        for (size_t i = 0; i < PANEL_SWITCHERS_NUM; ++i)
        {
            auto handler = control_handlers[cab_idx].getByKey1(panel_switcher_ids[i]);
            panel_switcher[cab_idx][i] = handler.value_or(nullptr);

            if (panel_switcher[cab_idx][i] != nullptr)
            {
                panel_switcher_init[cab_idx][i] = panel_switcher[cab_idx][i]->value;
            }
        }
    }
}

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
void EP1mIOController::step(float t, float dt, const std::vector<float> *server_signals)
{
    IOController::step(t, dt, server_signals);

    for (auto cab_idx : {CAB1, CAB2})
    {
        lockPanelSwitchers(cab_idx, server_signals);
        lockPanelKey(cab_idx, server_signals);
        lockEpkKey(cab_idx, server_signals);
    }
}

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
void EP1mIOController::processKeyboardInput(std::set<uint16_t> &pressed_keys)
{
    (void) pressed_keys;
}

//------------------------------------------------------------------------------
//  Состояние поворота ключа панели из обратной связи сервера
//------------------------------------------------------------------------------
bool EP1mIOController::isPanelKeyOn(int cab_idx, const std::vector<float> *server_signals) const
{
    if (server_signals == nullptr)
    {
        return false;
    }

    const uint16_t sig = panel_key_pos_signal[cab_idx];

    if (sig >= server_signals->size())
    {
        return false;
    }

    return (*server_signals)[sig] != 0.0f;
}

//------------------------------------------------------------------------------
//  Блокировка тумблеров панели: пока ключ не повёрнут, возвращаем значения
//  обработчиков к стартовым (дефолтам XML), отменяя ввод.
//  Используем value хендлера (в единицах конфига), а не getSignalValue().
//------------------------------------------------------------------------------
void EP1mIOController::lockPanelSwitchers(int cab_idx, const std::vector<float> *server_signals)
{
    // Тумблеры панели управляются только при повёрнутом ключе
    if (isPanelKeyOn(cab_idx, server_signals))
    {
        return;
    }

    for (size_t i = 0; i < PANEL_SWITCHERS_NUM; ++i)
    {
        ControlHandler *handler = panel_switcher[cab_idx][i];

        if (handler == nullptr)
        {
            continue;
        }

        // Возвращаем обработчик к стартовому значению из XML
        handler->setValueIfChanged(panel_switcher_init[cab_idx][i]);
    }
}

//------------------------------------------------------------------------------
//  Блокировка извлечения ключа: нельзя извлечь ключ, пока он повёрнут
//------------------------------------------------------------------------------
void EP1mIOController::lockPanelKey(int cab_idx, const std::vector<float> *server_signals)
{
    if (panel_key_insert[cab_idx] == nullptr)
    {
        return;
    }

    // Извлечение ключа (значение вставки -> 0) при повёрнутом ключе отменяем
    if (panel_key_insert[cab_idx]->toInt() == 0 && isPanelKeyOn(cab_idx, server_signals))
    {
        panel_key_insert[cab_idx]->setValueIfChanged(1.0f);
    }
}

//------------------------------------------------------------------------------
//  Состояние поворота ключа ЭПК из обратной связи сервера
//------------------------------------------------------------------------------
bool EP1mIOController::isEpkKeyOn(int cab_idx, const std::vector<float> *server_signals) const
{
    if (server_signals == nullptr)
    {
        return false;
    }

    const uint16_t sig = epk_key_pos_signal[cab_idx];

    if (sig >= server_signals->size())
    {
        return false;
    }

    return (*server_signals)[sig] != 0.0f;
}

//------------------------------------------------------------------------------
//  Блокировка извлечения ключа ЭПК: нельзя извлечь ключ, пока он повёрнут
//------------------------------------------------------------------------------
void EP1mIOController::lockEpkKey(int cab_idx, const std::vector<float> *server_signals)
{
    if (epk_insert[cab_idx] == nullptr)
    {
        return;
    }

    if (epk_insert[cab_idx]->toInt() == 0 && isEpkKeyOn(cab_idx, server_signals))
    {
        epk_insert[cab_idx]->setValueIfChanged(1.0f);
    }
}

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
GET_MODULE(EP1mIOController)
