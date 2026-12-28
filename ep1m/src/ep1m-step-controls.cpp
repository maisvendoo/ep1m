#include    "ep1m.h"

#include    <ep1m-controls.h>

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
void EP1m::stepControls(const double& t, const double& dt)
{
    // Не допускаем двух рукояток в устройствах блокировки тормозов
    brake_lock[CAB2]->allowLockHandle(!(brake_lock[CAB1]->isLockHandle()));
    brake_lock[CAB1]->allowLockHandle(!(brake_lock[CAB2]->isLockHandle()));

    // Не допускаем двух ключей в электропневматических клапанах автостопа
    epk[CAB2]->allowKey(!(epk[CAB1]->isKey()));
    epk[CAB1]->allowKey(!(epk[CAB2]->isKey()));

    // Не допускаем двух ключей в панелях тумблеров
    tumblers_panel[CAB2]->allowKey(!(tumblers_panel[CAB1]->isKey()));
    tumblers_panel[CAB1]->allowKey(!(tumblers_panel[CAB2]->isKey()));

    // Не допускаем двух реверсивных рукояток в контроллерах машиниста
    km[CAB2]->allowReversHandle(!(km[CAB1]->isReversHandle()));
    km[CAB1]->allowReversHandle(!(km[CAB2]->isReversHandle()));

    // Автозапуск / автовыключение
    // Отсекаем управление, если идёт соответствующая программа
    if (autoStartTimer->isStarted())
    {
        return;
    }

    for (auto cab_idx : {CAB1, CAB2})
    {
        // Автозапуск по нажатию кнопки в текущей кабине
        if (vc_inputs.getBool(cab_idx, EP1M_CTRL_AUTOSTART_PROGRAM))
        {
            if (initAutostartProgram(cab_idx))
            {
                autoStartTimer->start();
            }

            initClientInputSignal(cab_idx, EP1M_CTRL_AUTOSTART_PROGRAM, 0.0f);

            return;
        }

        // Автовыключение по нажатию кнопки в текущей кабине
        if (vc_inputs.getBool(cab_idx, EP1M_CTRL_AUTOSHUTDOWN_PROGRAM))
        {
            if (initShutdownProgram(cab_idx))
            {
                autoStartTimer->start();
            }

            initClientInputSignal(cab_idx, EP1M_CTRL_AUTOSHUTDOWN_PROGRAM, 0.0f);

            return;
        }
    }

    // Зеркалирование состояния тумблеров и кнопок из vc_inputs
    for (auto cab_idx : {CAB1, CAB2})
    {
        vc_inputs.getBool(cab_idx, EP1M_CTRL_MPK) ?
            tumblers[TUMBLER_MPK][cab_idx].set() : tumblers[TUMBLER_MPK][cab_idx].reset();

        vc_inputs.getBool(cab_idx, EP1M_CTRL_AUTO_MODE) ?
            tumblers[TUMBLER_AUTO_MODE][cab_idx].set() : tumblers[TUMBLER_AUTO_MODE][cab_idx].reset();

        vc_inputs.getBool(cab_idx, EP1M_CTRL_BUFFERCOLOR_L) ?
            tumblers[TUMBLER_BUFFERCOLOR_L][cab_idx].set() : tumblers[TUMBLER_BUFFERCOLOR_L][cab_idx].reset();

        vc_inputs.getBool(cab_idx, EP1M_CTRL_BUFFERLIGHT_L) ?
            tumblers[TUMBLER_BUFFERLIGHT_L][cab_idx].set() : tumblers[TUMBLER_BUFFERLIGHT_L][cab_idx].reset();

        vc_inputs.getBool(cab_idx, EP1M_CTRL_BUFFERLIGHT_R) ?
            tumblers[TUMBLER_BUFFERLIGHT_R][cab_idx].set() : tumblers[TUMBLER_BUFFERLIGHT_R][cab_idx].reset();

        vc_inputs.getBool(cab_idx, EP1M_CTRL_BUFFERCOLOR_R) ?
            tumblers[TUMBLER_BUFFERCOLOR_R][cab_idx].set() : tumblers[TUMBLER_BUFFERCOLOR_R][cab_idx].reset();

        vc_inputs.getBool(cab_idx, EP1M_CTRL_SPOTLIGHT_LOW) ?
            tumblers[TUMBLER_SPOTLIGHT_LOW][cab_idx].set() : tumblers[TUMBLER_SPOTLIGHT_LOW][cab_idx].reset();

        vc_inputs.getBool(cab_idx, EP1M_CTRL_SPOTLIGHT_HIGH) ?
            tumblers[TUMBLER_SPOTLIGHT_HIGH][cab_idx].set() : tumblers[TUMBLER_SPOTLIGHT_HIGH][cab_idx].reset();

        vc_inputs.getBool(cab_idx, EP1M_CTRL_CAB_LIGHT_LOW) ?
            tumblers[TUMBLER_CAB_LIGHT_LOW][cab_idx].set() : tumblers[TUMBLER_CAB_LIGHT_LOW][cab_idx].reset();

        vc_inputs.getBool(cab_idx, EP1M_CTRL_CAB_LIGHT_HIGH) ?
            tumblers[TUMBLER_CAB_LIGHT_HIGH][cab_idx].set() : tumblers[TUMBLER_CAB_LIGHT_HIGH][cab_idx].reset();

        vc_inputs.getBool(cab_idx, EP1M_CTRL_CAB_LIGHT_GREEN) ?
            tumblers[TUMBLER_CAB_LIGHT_GREEN][cab_idx].set() : tumblers[TUMBLER_CAB_LIGHT_GREEN][cab_idx].reset();

        vc_inputs.getBool(cab_idx, EP1M_CTRL_DEVICES_LIGHT) ?
            tumblers[TUMBLER_DEVICES_LIGHT][cab_idx].set() : tumblers[TUMBLER_DEVICES_LIGHT][cab_idx].reset();

        vc_inputs.getBool(cab_idx, EP1M_CTRL_BATTERY_OR_EPB_VOLTAGE) ?
            tumblers[TUMBLER_BATTERY_OR_EPB_VOLTAGE][cab_idx].set() : tumblers[TUMBLER_BATTERY_OR_EPB_VOLTAGE][cab_idx].reset();

        vc_inputs.getBool(cab_idx, EP1M_CTRL_RELEASE_BRAKES) ?
            tumblers[BUTTON_RELEASE_BRAKES][cab_idx].set() : tumblers[BUTTON_RELEASE_BRAKES][cab_idx].reset();

        vc_inputs.getBool(cab_idx, EP1M_CTRL_COMPRESSOR) ?
            tumblers[BUTTON_COMPRESSOR][cab_idx].set() : tumblers[BUTTON_COMPRESSOR][cab_idx].reset();

        vc_inputs.getBool(cab_idx, EP1M_CTRL_SIGNAL_PANEL_BS_002) ?
            tumblers[TUMBLER_SIGNAL_PANEL_BS_002][cab_idx].set() : tumblers[TUMBLER_SIGNAL_PANEL_BS_002][cab_idx].reset();

        vc_inputs.getBool(cab_idx, EP1M_CTRL_PCHF) ?
            tumblers[TUMBLER_PCHF][cab_idx].set() : tumblers[TUMBLER_PCHF][cab_idx].reset();

        vc_inputs.getBool(cab_idx, EP1M_CTRL_RB) ?
            tumblers[BUTTON_RB][cab_idx].set() : tumblers[BUTTON_RB][cab_idx].reset();

        // РБС
        vc_inputs.getBool(cab_idx, EP1M_CTRL_RBS) ?
            tumblers[BUTTON_RBS][cab_idx].set() : tumblers[BUTTON_RBS][cab_idx].reset();

        // Органы, управляемые только мышью
        vc_inputs.getBool(cab_idx, EP1M_CTRL_SHASSIS_LIGHT) ?
            tumblers[TUMBLER_SHASSIS_LIGHT][cab_idx].set() : tumblers[TUMBLER_SHASSIS_LIGHT][cab_idx].reset();

        vc_inputs.getBool(cab_idx, EP1M_CTRL_RBP) ?
            tumblers[BUTTON_RBP][cab_idx].set() : tumblers[BUTTON_RBP][cab_idx].reset();

        vc_inputs.getBool(cab_idx, EP1M_CTRL_EMERGENCY_BRAKE) ?
            tumblers[BUTTON_EMERGENCY_BRAKE][cab_idx].set() : tumblers[BUTTON_EMERGENCY_BRAKE][cab_idx].reset();

        vc_inputs.getBool(cab_idx, EP1M_CTRL_MAIN_SWITCH_OFF) ?
            tumblers[BUTTON_MAIN_SWITCH_OFF][cab_idx].set() : tumblers[BUTTON_MAIN_SWITCH_OFF][cab_idx].reset();

        vc_inputs.getBool(cab_idx, EP1M_CTRL_P_TYPHON) ?
            tumblers[BUTTON_P_TYPHON][cab_idx].set() : tumblers[BUTTON_P_TYPHON][cab_idx].reset();

        vc_inputs.getBool(cab_idx, EP1M_CTRL_P_WHISTLE) ?
            tumblers[BUTTON_P_WHISTLE][cab_idx].set() : tumblers[BUTTON_P_WHISTLE][cab_idx].reset();

        // Кнопки машиниста (свисток, тифон, песок)
        vc_inputs.getBool(cab_idx, EP1M_CTRL_WHISTLE) ?
            tumblers[BUTTON_WHISTLE][cab_idx].set() : tumblers[BUTTON_WHISTLE][cab_idx].reset();

        vc_inputs.getBool(cab_idx, EP1M_CTRL_TYPHON) ?
            tumblers[BUTTON_TYPHON][cab_idx].set() : tumblers[BUTTON_TYPHON][cab_idx].reset();

        vc_inputs.getBool(cab_idx, EP1M_CTRL_SAND) ?
            tumblers[BUTTON_SAND][cab_idx].set() : tumblers[BUTTON_SAND][cab_idx].reset();

        // Центральная панель тумблеров (ключ + тумблеры)
        {
            bool panel_key_insert = vc_inputs.getBool(cab_idx, EP1M_CTRL_PANEL_KEY_INSERT);
            bool panel_key_on = vc_inputs.getBool(cab_idx, EP1M_CTRL_PANEL_KEY_ON);

            if (panel_key_on)
                panel_key_insert = true;

            tumblers_panel[cab_idx]->insertKey(panel_key_insert);
            tumblers_panel[cab_idx]->setKeyOn(panel_key_on);

            initClientInputSignal(cab_idx, EP1M_CTRL_PANEL_KEY_INSERT,
                                  tumblers_panel[cab_idx]->isKey() ? 1.0f : 0.0f);
        }

        tumblers_panel[cab_idx]->setTumblerState(EP1MTumblersPanel::TUMBLER_MSUD,
                                                 vc_inputs.getBool(cab_idx, EP1M_CTRL_PANEL_MSUD));
        tumblers_panel[cab_idx]->setTumblerState(EP1MTumblersPanel::TUMBLER_LOCK_VVK,
                                                 vc_inputs.getBool(cab_idx, EP1M_CTRL_PANEL_LOCK_VVK));
        tumblers_panel[cab_idx]->setTumblerState(EP1MTumblersPanel::TUMBLER_PANT1,
                                                 vc_inputs.getBool(cab_idx, EP1M_CTRL_PANEL_PANT1));
        tumblers_panel[cab_idx]->setTumblerState(EP1MTumblersPanel::TUMBLER_PANT2,
                                                 vc_inputs.getBool(cab_idx, EP1M_CTRL_PANEL_PANT2));
        tumblers_panel[cab_idx]->setTumblerState(EP1MTumblersPanel::TUMBLER_RETURN_PROTECTION,
                                                 vc_inputs.getBool(cab_idx, EP1M_CTRL_PANEL_RETURN_PROTECTION));
        tumblers_panel[cab_idx]->setTumblerState(EP1MTumblersPanel::TUMBLER_MAIN_SWITCH,
                                                 vc_inputs.getBool(cab_idx, EP1M_CTRL_PANEL_MAIN_SWITCH));
        tumblers_panel[cab_idx]->setTumblerState(EP1MTumblersPanel::TUMBLER_AUX_MACHINES,
                                                 vc_inputs.getBool(cab_idx, EP1M_CTRL_PANEL_AUX_MACHINES));
        tumblers_panel[cab_idx]->setTumblerState(EP1MTumblersPanel::TUMBLER_COMPRESSOR,
                                                 vc_inputs.getBool(cab_idx, EP1M_CTRL_PANEL_COMPRESSOR));
        tumblers_panel[cab_idx]->setTumblerState(EP1MTumblersPanel::TUMBLER_MOTOR_FAN1,
                                                 vc_inputs.getBool(cab_idx, EP1M_CTRL_PANEL_MOTOR_FAN1));
        tumblers_panel[cab_idx]->setTumblerState(EP1MTumblersPanel::TUMBLER_MOTOR_FAN2,
                                                 vc_inputs.getBool(cab_idx, EP1M_CTRL_PANEL_MOTOR_FAN2));
        tumblers_panel[cab_idx]->setTumblerState(EP1MTumblersPanel::TUMBLER_MOTOR_FAN3,
                                                 vc_inputs.getBool(cab_idx, EP1M_CTRL_PANEL_MOTOR_FAN3));
        tumblers_panel[cab_idx]->setTumblerState(EP1MTumblersPanel::TUMBLER_EPT,
                                                 vc_inputs.getBool(cab_idx, EP1M_CTRL_PANEL_EPT));

        // Поездной кран машиниста
        brake_crane[cab_idx]->setHandlePosition(
            static_cast<int>(std::round(vc_inputs.getValue(cab_idx, EP1M_CTRL_BRAKE_CRANE))));

        // Кран вспомогательного тормоза
        loco_crane[cab_idx]->setHandlePosition(vc_inputs.getValue(cab_idx, EP1M_CTRL_LOCO_CRANE));

        // Свисток и тифон (от состояния триггеров кнопок машиниста и пульта помощника)
        horn[cab_idx]->setSvistokOn(
            tumblers[BUTTON_WHISTLE][cab_idx].getState() ||
            tumblers[BUTTON_P_WHISTLE][cab_idx].getState());
        horn[cab_idx]->setTifonOn(
            tumblers[BUTTON_TYPHON][cab_idx].getState() ||
            tumblers[BUTTON_P_TYPHON][cab_idx].getState());

        // Дверца тумбы устройства блокировки тормозов
        vc_inputs.getBool(cab_idx, EP1M_CTRL_BRAKE_LOCK_DOOR) ?
            brake_lock_door[cab_idx].set() : brake_lock_door[cab_idx].reset();

        // Автоведение
        {
            bool ap_cmd = vc_inputs.getBool(cab_idx, EP1M_CTRL_AUTOPILOT);

            if (ap_cmd && !autopilot_switcher[cab_idx].getState())
            {
                km[cab_idx]->setReversFwd();
                initClientInputSignal(cab_idx, EP1M_CTRL_REVERS_POS, 1.0f);
            }

            ap_cmd ? autopilot_switcher[cab_idx].set() : autopilot_switcher[cab_idx].reset();
        }

        // Маневровый/поездной режим
        vc_inputs.getBool(cab_idx, EP1M_CTRL_SHUNTING_MODE) ?
            shunting_mode_switcher[cab_idx].set() : shunting_mode_switcher[cab_idx].reset();

        // ЭПК автостопа
        {
            bool is_epk_insert = vc_inputs.getBool(cab_idx, EP1M_CTRL_EPK_INSERTION);
            bool is_key_epk_ON = vc_inputs.getBool(cab_idx, EP1M_CTRL_EPK_KEY_ON);

            if (is_key_epk_ON)
                is_epk_insert = true;

            epk[cab_idx]->insertKey(is_epk_insert);
            epk[cab_idx]->setKeyOn(is_key_epk_ON);

            initClientInputSignal(cab_idx, EP1M_CTRL_EPK_INSERTION,
                                  epk[cab_idx]->isKey() ? 1.0f : 0.0f);
        }

        // Устройство блокировки тормозов 367
        {
            bool lock367_state = vc_inputs.getBool(cab_idx, EP1M_CTRL_LOCK_367_STATE);
            bool lock367_insert = vc_inputs.getBool(cab_idx, EP1M_CTRL_LOCK367_INSERTION);

            if (lock367_insert)
            {
                brake_lock[cab_idx]->insertLockHandle(true);
                brake_lock[cab_idx]->setStateOn(lock367_state);
            }
            else
            {
                brake_lock[cab_idx]->setStateOn(false);
                brake_lock[cab_idx]->insertLockHandle(false);
            }

            initClientInputSignal(cab_idx, EP1M_CTRL_LOCK367_INSERTION,
                                  brake_lock[cab_idx]->isLockHandle() ? 1.0f : 0.0f);
            initClientInputSignal(cab_idx, EP1M_CTRL_LOCK_367_STATE,
                                  brake_lock[cab_idx]->isRefStateOn() ? 1.0f : 0.0f);
        }
        brake_lock[cab_idx]->setCombineCranePosition(vc_inputs.getValue(cab_idx, EP1M_CTRL_COMBINE_CRANE));

        // Регуляторы яркости (позиция из vc_inputs, пружина — на клиенте)
        switchers[SWITCHER_PANEL_BRIGHTNESS][cab_idx].setPosition(
            static_cast<uint16_t>(std::round(vc_inputs.getValue(cab_idx, EP1M_CTRL_PANEL_BRIGHTNESS))));
        switchers[SWITCHER_DEVICES_BRIGHTNESS][cab_idx].setPosition(
            static_cast<uint16_t>(std::round(vc_inputs.getValue(cab_idx, EP1M_CTRL_DEVICES_BRIGHTNESS))));

        // Реверсор (внешнее управление из IOController)
        {
            bool revers_insert = vc_inputs.getBool(cab_idx, EP1M_CTRL_REVERS_HANDLE);
            km[cab_idx]->insertReversHandle(revers_insert);
            initClientInputSignal(cab_idx, EP1M_CTRL_REVERS_HANDLE,
                                  km[cab_idx]->isReversHandle() ? 1.0f : 0.0f);
        }
        auto rev_pos = static_cast<int>(std::round(vc_inputs.getValue(cab_idx, EP1M_CTRL_REVERS_POS)));
        int cur_pos = static_cast<int>(std::round(km[cab_idx]->getReversHandlePos()));
        // Сеттер меняет позицию и играет звук — вызываем только при изменении
        if (rev_pos != cur_pos)
        {
            if (rev_pos == -1)
                km[cab_idx]->setReversBwd();
            else if (rev_pos == 1)
                km[cab_idx]->setReversFwd();
            else
                km[cab_idx]->setReversZero();
        }

        // Задатчик скорости (внешнее управление из IOController)
        km[cab_idx]->setVrefLevel(vc_inputs.getValue(cab_idx, EP1M_CTRL_VREF));

        // Главная рукоятка КМ (кастомный обработчик KM35).
        // При активном автопилоте ручное управление блокируется —
        // автопилот сам пишет mode_pos и уровень (см. stepAutopilot).
        const bool autopilot_active = (static_cast<size_t>(cab_idx) < autopilot.size())
                                      && (autopilot[cab_idx] != nullptr)
                                      && autopilot[cab_idx]->isActive();

        if (!autopilot_active)
        {
            int km_mode = static_cast<int>(std::round(vc_inputs.getValue(cab_idx, EP1M_CTRL_KM_HANDLE)));
            float km_level = vc_inputs.getParam(cab_idx, EP1M_CTRL_KM_HANDLE, 0);
            km[cab_idx]->setMode(static_cast<std::int8_t>(km_mode));
            km[cab_idx]->setLevel(km_level);
        }
    }

    // При автоведении фиксируем состояние буферных фонарей и подсветки приборов
    for (auto cab_idx : {CAB1, CAB2})
    {
        if (autopilot_switcher[cab_idx].getState())
        {
            initClientInputSignal(cab_idx, EP1M_CTRL_DEVICES_LIGHT, 1.0f);
            initClientInputSignal(cab_idx, EP1M_CTRL_BUFFERLIGHT_L, 1.0f);
            initClientInputSignal(cab_idx, EP1M_CTRL_BUFFERLIGHT_R, 1.0f);
            initClientInputSignal(cab_idx, EP1M_CTRL_BUFFERCOLOR_L, 1.0f);
            initClientInputSignal(cab_idx, EP1M_CTRL_BUFFERCOLOR_R, 1.0f);
        }
        else if (autopilot_switcher[1 - cab_idx].getState())
        {
            initClientInputSignal(cab_idx, EP1M_CTRL_BUFFERLIGHT_L, 1.0f);
            initClientInputSignal(cab_idx, EP1M_CTRL_BUFFERLIGHT_R, 0.0f);
            initClientInputSignal(cab_idx, EP1M_CTRL_BUFFERCOLOR_L, 1.0f);
        }
    }

    // Песочница (общая, активируется от состояния кнопок песка обеих кабин)
    sand_system->setSandDeliveryOn(
        tumblers[BUTTON_SAND][CAB1].getState() ||
        tumblers[BUTTON_SAND][CAB2].getState());

    // Концевые краны (общие, не привязаны к кабинам)
    const size_t shared_cab = vc_inputs.size() - 1;
    vc_inputs.getBool(shared_cab, EP1M_CTRL_ANGLECOCK_FL_FWD) ? anglecock_fl_fwd->open() : anglecock_fl_fwd->close();
    vc_inputs.getBool(shared_cab, EP1M_CTRL_ANGLECOCK_FL_BWD) ? anglecock_fl_bwd->open() : anglecock_fl_bwd->close();
    vc_inputs.getBool(shared_cab, EP1M_CTRL_ANGLECOCK_BP_FWD) ? anglecock_bp_fwd->open() : anglecock_bp_fwd->close();
    vc_inputs.getBool(shared_cab, EP1M_CTRL_ANGLECOCK_BP_BWD) ? anglecock_bp_bwd->open() : anglecock_bp_bwd->close();

    // Рукава магистралей (общие, не привязаны к кабинам)
    hose_fl_fwd->setExternalState(static_cast<int>(std::round(vc_inputs.getValue(shared_cab, EP1M_CTRL_HOSE_FL_FWD))));
    hose_fl_bwd->setExternalState(static_cast<int>(std::round(vc_inputs.getValue(shared_cab, EP1M_CTRL_HOSE_FL_BWD))));
    hose_bp_fwd->setExternalState(static_cast<int>(std::round(vc_inputs.getValue(shared_cab, EP1M_CTRL_HOSE_BP_FWD))));
    hose_bp_bwd->setExternalState(static_cast<int>(std::round(vc_inputs.getValue(shared_cab, EP1M_CTRL_HOSE_BP_BWD))));

    // Расцепные рычаги сцепных устройств (общие, не привязаны к кабинам)
    oper_rod_fwd->setExternalState(vc_inputs.getValue(shared_cab, EP1M_CTRL_OPER_ROD_FWD));
    oper_rod_bwd->setExternalState(vc_inputs.getValue(shared_cab, EP1M_CTRL_OPER_ROD_BWD));

    // Выключатель питания шкафа ШП-21 (общий, только клавиши)
    vc_inputs.getBool(shared_cab, EP1M_CTRL_POWER_SUPPLY) ?
        tumbler_power_supply.set() : tumbler_power_supply.reset();

    // Ступени ослабления поля МСУД (общие, только клавиши)
    msud->setFieldWeakStepButtons(
        vc_inputs.getBool(shared_cab, EP1M_CTRL_FW_STEP_UP),
        vc_inputs.getBool(shared_cab, EP1M_CTRL_FW_STEP_DOWN));
}
