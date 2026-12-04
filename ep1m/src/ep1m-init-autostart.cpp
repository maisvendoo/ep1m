#include    <ep1m.h>
#include    <km-35-01.h>
#include    <tumblers-panel.h>
#include    <ep1m-controls.h>

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
// Синхронизация состояния задействованных автозапуском/автовыключением
// органов на клиент. Без этого клиент продолжает слать старые значения
// vc_inputs, и stepControls перезаписывает (сбрасывает) органы, изменённые
// серверной программой автозапуска.
//------------------------------------------------------------------------------
void EP1m::syncClientInputs(int cab_idx)
{
    // Панель тумблеров: ключ и тумблеры
    initClientInputSignal(cab_idx, EP1M_CTRL_PANEL_KEY_INSERT,
                          tumblers_panel[cab_idx]->isKey() ? 1.0f : 0.0f);
    initClientInputSignal(cab_idx, EP1M_CTRL_PANEL_KEY_ON,
                          tumblers_panel[cab_idx]->isKeyOn() ? 1.0f : 0.0f);

    initClientInputSignal(cab_idx, EP1M_CTRL_PANEL_MSUD,
                          tumblers_panel[cab_idx]->getTumblerState(EP1MTumblersPanel::TUMBLER_MSUD) ? 1.0f : 0.0f);
    initClientInputSignal(cab_idx, EP1M_CTRL_PANEL_LOCK_VVK,
                          tumblers_panel[cab_idx]->getTumblerState(EP1MTumblersPanel::TUMBLER_LOCK_VVK) ? 1.0f : 0.0f);
    initClientInputSignal(cab_idx, EP1M_CTRL_PANEL_PANT1,
                          tumblers_panel[cab_idx]->getTumblerState(EP1MTumblersPanel::TUMBLER_PANT1) ? 1.0f : 0.0f);
    initClientInputSignal(cab_idx, EP1M_CTRL_PANEL_PANT2,
                          tumblers_panel[cab_idx]->getTumblerState(EP1MTumblersPanel::TUMBLER_PANT2) ? 1.0f : 0.0f);
    initClientInputSignal(cab_idx, EP1M_CTRL_PANEL_RETURN_PROTECTION,
                          tumblers_panel[cab_idx]->getTumblerState(EP1MTumblersPanel::TUMBLER_RETURN_PROTECTION) ? 1.0f : 0.0f);
    initClientInputSignal(cab_idx, EP1M_CTRL_PANEL_MAIN_SWITCH,
                          tumblers_panel[cab_idx]->getTumblerState(EP1MTumblersPanel::TUMBLER_MAIN_SWITCH) ? 1.0f : 0.0f);
    initClientInputSignal(cab_idx, EP1M_CTRL_PANEL_AUX_MACHINES,
                          tumblers_panel[cab_idx]->getTumblerState(EP1MTumblersPanel::TUMBLER_AUX_MACHINES) ? 1.0f : 0.0f);
    initClientInputSignal(cab_idx, EP1M_CTRL_PANEL_COMPRESSOR,
                          tumblers_panel[cab_idx]->getTumblerState(EP1MTumblersPanel::TUMBLER_COMPRESSOR) ? 1.0f : 0.0f);
    initClientInputSignal(cab_idx, EP1M_CTRL_PANEL_MOTOR_FAN1,
                          tumblers_panel[cab_idx]->getTumblerState(EP1MTumblersPanel::TUMBLER_MOTOR_FAN1) ? 1.0f : 0.0f);
    initClientInputSignal(cab_idx, EP1M_CTRL_PANEL_MOTOR_FAN2,
                          tumblers_panel[cab_idx]->getTumblerState(EP1MTumblersPanel::TUMBLER_MOTOR_FAN2) ? 1.0f : 0.0f);
    initClientInputSignal(cab_idx, EP1M_CTRL_PANEL_MOTOR_FAN3,
                          tumblers_panel[cab_idx]->getTumblerState(EP1MTumblersPanel::TUMBLER_MOTOR_FAN3) ? 1.0f : 0.0f);
    initClientInputSignal(cab_idx, EP1M_CTRL_PANEL_EPT,
                          tumblers_panel[cab_idx]->getTumblerState(EP1MTumblersPanel::TUMBLER_EPT) ? 1.0f : 0.0f);

    // Реверсор
    initClientInputSignal(cab_idx, EP1M_CTRL_REVERS_HANDLE,
                          km[cab_idx]->isReversHandle() ? 1.0f : 0.0f);
    initClientInputSignal(cab_idx, EP1M_CTRL_REVERS_POS,
                          km[cab_idx]->getReversHandlePos());

    // Устройство блокировки тормозов 367
    initClientInputSignal(cab_idx, EP1M_CTRL_LOCK367_INSERTION,
                          brake_lock[cab_idx]->isStateOn() ? 1.0f : 0.0f);

    // ЭПК автостопа
    initClientInputSignal(cab_idx, EP1M_CTRL_EPK_INSERTION,
                          epk[cab_idx]->isKey() ? 1.0f : 0.0f);
    initClientInputSignal(cab_idx, EP1M_CTRL_EPK_KEY_ON,
                          epk[cab_idx]->isKeyOn() ? 1.0f : 0.0f);
}

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
bool EP1m::initAutostartProgram(int cab_autostart_request)
{
    if (autoStartTimer->isStarted())
    {
        return false;
    }

    autostart_shutdown = false;

    // проверяем индекс кабины
    if ((cab_autostart_request != CAB1) && (cab_autostart_request != CAB2))
    {
        return false;
    }

    // проверяем наличие ключа именно в рабочей кабине
    if (tumblers_panel[(cab_autostart_request == CAB1) ? CAB2 : CAB1]->isKey())
    {
        return false;
    }

    // проверяем наличие реверсивки именно в рабочей кабине
    if (km[(cab_autostart_request == CAB1) ? CAB2 : CAB1]->isReversHandle())
    {
        return false;
    }

    // проверяем блокировку 367 в рабочей кабине
    if (!brake_lock[cab_autostart_request]->isLockHandleAllowed())
    {
        return false;
    }

    // ключ ЭПК в рабочей кабине?
    if (!epk[cab_autostart_request]->isKeyAllowed())
    {
        return false;
    }

    autostart_cab = cab_autostart_request;
    tumblers_panel[autostart_cab]->insertKey(true);
    km[autostart_cab]->insertReversHandle(true);
    brake_lock[autostart_cab]->setStateOn(true);
    epk[autostart_cab]->insertKey(true);

    start_count = 0;
    autostart_triggers.clear();
    autostart_triggers.push_back(tumblers_panel[autostart_cab]->getTumblerPtr(EP1MTumblersPanel::TUMBLER_LOCK_VVK));
    autostart_triggers.push_back(tumblers_panel[autostart_cab]->getTumblerPtr(EP1MTumblersPanel::TUMBLER_MSUD));
    autostart_triggers.push_back(tumblers_panel[autostart_cab]->getTumblerPtr(EP1MTumblersPanel::TUMBLER_PANT2));
    autostart_triggers.push_back(tumblers_panel[autostart_cab]->getTumblerPtr(EP1MTumblersPanel::TUMBLER_MAIN_SWITCH));
    autostart_triggers.push_back(tumblers_panel[autostart_cab]->getTumblerPtr(EP1MTumblersPanel::TUMBLER_RETURN_PROTECTION));
    autostart_triggers.push_back(tumblers_panel[autostart_cab]->getTumblerPtr(EP1MTumblersPanel::TUMBLER_AUX_MACHINES));
    autostart_triggers.push_back(tumblers_panel[autostart_cab]->getTumblerPtr(EP1MTumblersPanel::TUMBLER_COMPRESSOR));
    autostart_triggers.push_back(tumblers_panel[autostart_cab]->getTumblerPtr(EP1MTumblersPanel::TUMBLER_MOTOR_FAN1));
    autostart_triggers.push_back(tumblers_panel[autostart_cab]->getTumblerPtr(EP1MTumblersPanel::TUMBLER_MOTOR_FAN2));
    autostart_triggers.push_back(tumblers_panel[autostart_cab]->getTumblerPtr(EP1MTumblersPanel::TUMBLER_MOTOR_FAN3));

    if (!epk[autostart_cab]->isKeyOn())
    {
        autostart_triggers.push_back(&tumblers[BUTTON_RBS][autostart_cab]);
    }

    return true;
}

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
bool EP1m::initShutdownProgram(int cab_shutdown_request)
{
    if (autoStartTimer->isStarted())
    {
        return false;
    }

    // проверяем индекс кабины
    if ((cab_shutdown_request != CAB1) && (cab_shutdown_request != CAB2))
    {
        return false;
    }

    // проверяем наличие ключа именно в рабочей кабине
    if (tumblers_panel[(cab_shutdown_request == CAB1) ? CAB2 : CAB1]->isKey())
    {
        return false;
    }

    // проверяем наличие реверсивки именно в рабочей кабине
    if (km[(cab_shutdown_request == CAB1) ? CAB2 : CAB1]->isReversHandle())
    {
        return false;
    }

    // проверяем блокировку 367 в рабочей кабине
    if (!brake_lock[cab_shutdown_request]->isLockHandleAllowed())
    {
        return false;
    }

    // ключ ЭПК в рабочей кабине?
    if (!epk[cab_shutdown_request]->isKeyAllowed())
    {
        return false;
    }

    // выключать нечего
    if (!tumblers_panel[cab_shutdown_request]->isKey() &&
        !km[cab_shutdown_request]->isReversHandle())
    {
        return false;
    }

    autostart_shutdown = true;
    autostart_cab = cab_shutdown_request;

    start_count = 0;
    autostart_triggers.clear();
    autostart_triggers.push_back(tumblers_panel[autostart_cab]->getTumblerPtr(EP1MTumblersPanel::TUMBLER_MOTOR_FAN3));
    autostart_triggers.push_back(tumblers_panel[autostart_cab]->getTumblerPtr(EP1MTumblersPanel::TUMBLER_MOTOR_FAN2));
    autostart_triggers.push_back(tumblers_panel[autostart_cab]->getTumblerPtr(EP1MTumblersPanel::TUMBLER_MOTOR_FAN1));
    autostart_triggers.push_back(tumblers_panel[autostart_cab]->getTumblerPtr(EP1MTumblersPanel::TUMBLER_COMPRESSOR));
    autostart_triggers.push_back(tumblers_panel[autostart_cab]->getTumblerPtr(EP1MTumblersPanel::TUMBLER_AUX_MACHINES));
    autostart_triggers.push_back(tumblers_panel[autostart_cab]->getTumblerPtr(EP1MTumblersPanel::TUMBLER_MAIN_SWITCH));
    autostart_triggers.push_back(tumblers_panel[autostart_cab]->getTumblerPtr(EP1MTumblersPanel::TUMBLER_PANT2));
    autostart_triggers.push_back(tumblers_panel[autostart_cab]->getTumblerPtr(EP1MTumblersPanel::TUMBLER_MSUD));
    autostart_triggers.push_back(tumblers_panel[autostart_cab]->getTumblerPtr(EP1MTumblersPanel::TUMBLER_LOCK_VVK));

    return true;
}

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
void EP1m::slotAutostart()
{
    if (autostart_shutdown)
    {
        stepShutdownSequence();
        return;
    }

    if (start_count < autostart_triggers.size())
    {
        // Разблокируем панель тумблеров, если она не разблокирована
        if (!tumblers_panel[autostart_cab]->isKeyOn())
        {
            tumblers_panel[autostart_cab]->setKeyOn(true);
            return;
        }

        // Проверяем факт поднятия рогов, прежде чем включать ГВ
        if (autostart_triggers[start_count] == tumblers_panel[autostart_cab]->getTumblerPtr(EP1MTumblersPanel::TUMBLER_MAIN_SWITCH) &&
            !pant[PANT1]->isUp() && !pant[PANT2]->isUp())
        {
            return;
        }

        // Проверяем, включен ли ГВ, чтобы отпустить возврат защиты
        if (main_switch->getState())
        {
            tumblers_panel[autostart_cab]->getTumblerPtr(EP1MTumblersPanel::TUMBLER_RETURN_PROTECTION)->reset();
        }
        else
        {
            if (autostart_triggers[start_count] == tumblers_panel[autostart_cab]->getTumblerPtr(EP1MTumblersPanel::TUMBLER_RETURN_PROTECTION))
            {
                tumblers_panel[autostart_cab]->getTumblerPtr(EP1MTumblersPanel::TUMBLER_RETURN_PROTECTION)->set();
                return;
            }
        }

        if ( (autostart_triggers[start_count] == &tumblers[BUTTON_RBS][autostart_cab]) &&
            !epk[autostart_cab]->isKeyOn())
        {
            epk[autostart_cab]->setKeyOn(true);
            return;
        }

        autostart_triggers[start_count++]->set();
    }
    else
    {
        autoStartTimer->stop();
        start_count = 0;

        km[autostart_cab]->setReversFwd();

        // Синхронизируем состояние органов автозапуска на клиент
        syncClientInputs(autostart_cab);

        if (auto_start_autopilot)
        {
            // Включаем модули автоведения, если мы - бот
            autopilot_switcher[CAB1].set();
            autopilot_switcher[CAB2].set();
            initClientInputSignal(CAB1, EP1M_CTRL_AUTOPILOT, 1.0f);
            initClientInputSignal(CAB2, EP1M_CTRL_AUTOPILOT, 1.0f);
        }
    }
}

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
void EP1m::stepShutdownSequence()
{
    if (start_count < autostart_triggers.size())
    {
        // Последовательно отключаем тумблеры без контроля выполнения
        autostart_triggers[start_count++]->reset();
        return;
    }

    // Гасим оставшиеся тумблеры панели
    tumblers_panel[autostart_cab]->getTumblerPtr(EP1MTumblersPanel::TUMBLER_PANT1)->reset();
    tumblers_panel[autostart_cab]->getTumblerPtr(EP1MTumblersPanel::TUMBLER_EPT)->reset();

    // Блокируем панель тумблеров (ключ оставляем на месте)
    tumblers_panel[autostart_cab]->setKeyOn(false);

    // Возвращаем реверсор в ноль (рукоятку не извлекаем)
    km[autostart_cab]->setReversZero();

    // Выключаем автостоп (ключ оставляем на месте)
    epk[autostart_cab]->setKeyOn(false);

    // Выключаем автоведение, если оно включено
    if (autopilot_switcher[CAB1].getState())
    {
        autopilot_switcher[CAB1].reset();
        initClientInputSignal(CAB1, EP1M_CTRL_AUTOPILOT, 0.0f);
    }

    if (autopilot_switcher[CAB2].getState())
    {
        autopilot_switcher[CAB2].reset();
        initClientInputSignal(CAB2, EP1M_CTRL_AUTOPILOT, 0.0f);
    }

    // Выключаем питание шкафа ШП-21
    tumbler_power_supply.reset();
    initClientInputSignal(CABS_NUM, EP1M_CTRL_POWER_SUPPLY, 0.0f);

    // Синхронизируем состояние органов автовыключения на клиент
    syncClientInputs(autostart_cab);

    // Останавливаем таймер и сбрасываем состояние последовательности
    autoStartTimer->stop();
    start_count = 0;
    autostart_shutdown = false;
}
