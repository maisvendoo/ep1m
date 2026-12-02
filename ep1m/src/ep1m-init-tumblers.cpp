#include    "ep1m.h"

//------------------------------------------------------------------------
//
//------------------------------------------------------------------------
void EP1m::initControl(const QString &modules_dir, const QString &custom_cfg_dir)
{
    (void) modules_dir;
    (void) custom_cfg_dir;

    // Песочница
    sand_system->setControl(&pressed_keys);

    // Тифон и свисток
    //horn->setControl(&pressed_keys);

    // Расцепные рычаги
    oper_rod_fwd->setKeySymbol(KEY_X);
    oper_rod_fwd->setControl(&pressed_keys);

    oper_rod_bwd->setKeySymbol(KEY_C);
    oper_rod_bwd->setControl(&pressed_keys);

    // Концевые краны питательной магистрали
    anglecock_fl_fwd->setKeySymbolOpen(KEY_F6);
    anglecock_fl_fwd->setKeyModifierOpen(MODIFIER_OnlyShift);
    anglecock_fl_fwd->setKeySymbolClose(KEY_F6);
    anglecock_fl_fwd->setKeyModifierClose(MODIFIER_OnlyControl);
    anglecock_fl_fwd->setControl(&pressed_keys);

    anglecock_fl_bwd->setKeySymbolOpen(KEY_F7);
    anglecock_fl_bwd->setKeyModifierOpen(MODIFIER_OnlyShift);
    anglecock_fl_bwd->setKeySymbolClose(KEY_F7);
    anglecock_fl_bwd->setKeyModifierClose(MODIFIER_OnlyControl);
    anglecock_fl_bwd->setControl(&pressed_keys);

    // Рукава питательной магистрали
    hose_fl_fwd->setKeySymbolConnect(KEY_F5);
    hose_fl_fwd->setKeyModifierConnect(MODIFIER_OnlyShift);
    hose_fl_fwd->setKeySymbolDisconnect(KEY_F5);
    hose_fl_fwd->setKeyModifierDisconnect(MODIFIER_OnlyControl);
    hose_fl_fwd->setControl(&pressed_keys);

    hose_fl_bwd->setKeySymbolConnect(KEY_F8);
    hose_fl_bwd->setKeyModifierConnect(MODIFIER_OnlyShift);
    hose_fl_bwd->setKeySymbolDisconnect(KEY_F8);
    hose_fl_bwd->setKeyModifierDisconnect(MODIFIER_OnlyControl);
    hose_fl_bwd->setControl(&pressed_keys);

    // Концевые краны тормозной магистрали
    anglecock_bp_fwd->setKeySymbolOpen(KEY_F2);
    anglecock_bp_fwd->setKeyModifierOpen(MODIFIER_OnlyShift);
    anglecock_bp_fwd->setKeySymbolClose(KEY_F2);
    anglecock_bp_fwd->setKeyModifierClose(MODIFIER_OnlyControl);
    anglecock_bp_fwd->setControl(&pressed_keys);

    anglecock_bp_bwd->setKeySymbolOpen(KEY_F3);
    anglecock_bp_bwd->setKeyModifierOpen(MODIFIER_OnlyShift);
    anglecock_bp_bwd->setKeySymbolClose(KEY_F3);
    anglecock_bp_bwd->setKeyModifierClose(MODIFIER_OnlyControl);
    anglecock_bp_bwd->setControl(&pressed_keys);

    // Рукава тормозной магистрали
    hose_bp_fwd->setKeySymbolConnect(KEY_F1);
    hose_bp_fwd->setKeyModifierConnect(MODIFIER_OnlyShift);
    hose_bp_fwd->setKeySymbolDisconnect(KEY_F1);
    hose_bp_fwd->setKeyModifierDisconnect(MODIFIER_OnlyControl);
    hose_bp_fwd->setControl(&pressed_keys);

    hose_bp_bwd->setKeySymbolConnect(KEY_F4);
    hose_bp_bwd->setKeyModifierConnect(MODIFIER_OnlyShift);
    hose_bp_bwd->setKeySymbolDisconnect(KEY_F4);
    hose_bp_bwd->setKeyModifierDisconnect(MODIFIER_OnlyControl);
    hose_bp_bwd->setControl(&pressed_keys);


    // Выключатель шкафа питания ШП-21
    tumbler_power_supply.setKeySymbolOn(KEY_U);
    tumbler_power_supply.setKeyModifierOn(MODIFIER_OnlyShift);
    tumbler_power_supply.setKeySymbolOff(KEY_U);
    tumbler_power_supply.setKeyModifierOff(MODIFIER_OnlyControl);
    tumbler_power_supply.setControl(&pressed_keys);

    // Управление ослаблением поля через МСУД
    msud->setControl(&pressed_keys);


    for (auto cab_idx : {CAB1, CAB2})
    {
        // Дверца тумбы с устройством блокировки тормозов
        brake_lock_door[cab_idx].setKeySymbolOn(KEY_Backslash);
        brake_lock_door[cab_idx].setKeyModifierOn(MODIFIER_OnlyShift);
        brake_lock_door[cab_idx].setKeySymbolOff(KEY_Backslash);
        brake_lock_door[cab_idx].setKeyModifierOff(MODIFIER_OnlyControl);
        brake_lock_door[cab_idx].setControl(&pressed_keys_by_cabine[cab_idx]);

        // Устройство блокировки тормозов усл.№ 367
        brake_lock[cab_idx]->setControl(&pressed_keys_by_cabine[cab_idx]);

        // Электропневматический клапан автостопа
        epk[cab_idx]->setControl(&pressed_keys_by_cabine[cab_idx]);

        // Панель тумблеров (управление через IOController)
        //tumblers_panel[cab_idx]->setControl(&pressed_keys_by_cabine[cab_idx]);

        // Контроллер
        km[cab_idx]->setControl(&pressed_keys_by_cabine[cab_idx]);

        // Панель на столешнице справа
        // Тумблер "Автоматическая подсыпка песка"
        // Не реализовано в схеме
        tumblers[TUMBLER_AUTOSAND][cab_idx].setInitState(false);

        // Тумблер "Подсыпка песка при экстренном торможении"
        // Не реализовано в схеме
        tumblers[TUMBLER_SAND_ON_EMERGENCY][cab_idx].setInitState(false);

        // Тумблер "Выбор комплекта: МПК-1 или МПК-2"
        // Управление через IOController
        tumblers[TUMBLER_MPK][cab_idx].setInitState(false);

        // Кнопка "Возврат реле (защиты вспом. машин)"
        // Не реализовано в схеме
        tumblers[BUTTON_RETURN_AUX_PROTECTION][cab_idx].setInitState(false);

        // Тумблер "Выбор режима управления"
        // Управление через IOController
        // Автоматическое регулирование по умолчанию
        tumblers[TUMBLER_AUTO_MODE][cab_idx].setInitState(true);

        // Панель на средней тумбе
        // Цвет левого буферного огня
        // Управление через IOController
        // Белый по умолчанию
        tumblers[TUMBLER_BUFFERCOLOR_L][cab_idx].setInitState(true);

        // Включение левого буферного огня
        // Управление через IOController

        // Включение правого буферного огня
        // Управление через IOController

        // Цвет правого буферного огня
        // Управление через IOController
        // Белый по умолчанию
        tumblers[TUMBLER_BUFFERCOLOR_R][cab_idx].setInitState(true);

        // Панель слева
        // Тумблер "Освещение тележек"
        // Не реализовано
        tumblers[TUMBLER_SHASSIS_LIGHT][cab_idx].setInitState(false);

        // Тумблер "Прожектор тусклый"
        // Управление через IOController

        // Тумблер "Прожектор яркий"
        // Управление через IOController

        // Тумблер "Освещение кабины тускло"
        // Управление через IOController

        // Тумблер "Освещение кабины ярко"
        // Управление через IOController

        // Тумблер "Освещение кабины зелёный свет"
        // Управление через IOController

        // Тумблер "Освещение приборов и пульта"
        // Управление через IOController

        // Регулятор "Яркость освещения пульта"
        // Не реализовано
        switchers[SWITCHER_PANEL_BRIGHTNESS][cab_idx].setNumPositions(3);
        // Автовозврат в среднее положение
        switchers[SWITCHER_PANEL_BRIGHTNESS][cab_idx].setSpringFirst();
        switchers[SWITCHER_PANEL_BRIGHTNESS][cab_idx].setSpringLast();
        switchers[SWITCHER_PANEL_BRIGHTNESS][cab_idx].setInitPosition(1);

        // Регулятор "Яркость освещения приборов"
        switchers[SWITCHER_DEVICES_BRIGHTNESS][cab_idx].setNumPositions(3);
        switchers[SWITCHER_DEVICES_BRIGHTNESS][cab_idx].setKeySymbolIncrease(KEY_L);
        switchers[SWITCHER_DEVICES_BRIGHTNESS][cab_idx].setKeyModifierIncrease(MODIFIER_OnlyShift);
        switchers[SWITCHER_DEVICES_BRIGHTNESS][cab_idx].setKeySymbolDecrease(KEY_L);
        switchers[SWITCHER_DEVICES_BRIGHTNESS][cab_idx].setKeyModifierDecrease(MODIFIER_OnlyControl);
        switchers[SWITCHER_DEVICES_BRIGHTNESS][cab_idx].setControl(&pressed_keys_by_cabine[cab_idx]);
        // Автовозврат в среднее положение
        switchers[SWITCHER_DEVICES_BRIGHTNESS][cab_idx].setSpringFirst();
        switchers[SWITCHER_DEVICES_BRIGHTNESS][cab_idx].setSpringLast();
        switchers[SWITCHER_DEVICES_BRIGHTNESS][cab_idx].setInitPosition(1);

        // Тумблер "Напряжение батареи или напряжение СПН ЭПТ"
        // Управление через IOController
        tumblers[TUMBLER_BATTERY_OR_EPB_VOLTAGE][cab_idx].setInitState(true);

        // Панель на столешнице слева
        // Кнопка "Отпуск тормозов"
        // Управление через IOController

        // Кнопка "Компрессор"
        // Управление через IOController

        // Тумблер "Сигнализация"
        // Управление через IOController
        // Включен по умолчанию
        tumblers[TUMBLER_SIGNAL_PANEL_BS_002][cab_idx].setInitState(true);

        // Тумблер "ПЧФ (преобразователь частоты фаз)"
        // Управление через IOController
        // Включен по умолчанию
        tumblers[TUMBLER_PCHF][cab_idx].setInitState(true);

        // Тумблер "УСАВП"
        // Не реализовано
        tumblers[TUMBLER_USAVP][cab_idx].setInitState(false);

        // Рукоятки бдительности
        // Управление через IOController


        //tumblers[BUTTON_RBP][cab_idx].setKeySymbolOn(KEY_Tilde);
        //tumblers[BUTTON_RBP][cab_idx].setKeyModifierOn(ANY_MODIFIERS);
        //tumblers[BUTTON_RBP][cab_idx].setKeySymbolOff(KEY_Undefined);
        //tumblers[BUTTON_RBP][cab_idx].setKeyModifierOff(KEY_Undefined);
        //tumblers[BUTTON_RBP][cab_idx].setControl(&pressed_keys_by_cabine[cab_idx]);

        // Пульт помощника
        // Кнопка "Экстренное торможение"
        // Реализована только проверка в схеме
        tumblers[BUTTON_EMERGENCY_BRAKE][cab_idx].setInitState(false);

        // Кнопка "Аварийное отключение главного выключателя"
        // Реализована только проверка в схеме
        tumblers[BUTTON_MAIN_SWITCH_OFF][cab_idx].setInitState(false);

        // Кнопка "Тифон"
        // У помощника не реализовано
        tumblers[BUTTON_P_TYPHON][cab_idx].setInitState(false);

        // Кнопка "Свисток"
        // У помощника не реализовано
        tumblers[BUTTON_P_WHISTLE][cab_idx].setInitState(false);

        shunting_mode_switcher[cab_idx].setKeySymbolOn(KEY_Tilde);
        shunting_mode_switcher[cab_idx].setKeyModifierOn(MODIFIER_OnlyShift);
        shunting_mode_switcher[cab_idx].setKeySymbolOff(KEY_Tilde);
        shunting_mode_switcher[cab_idx].setKeyModifierOff(MODIFIER_OnlyControl);
        shunting_mode_switcher[cab_idx].setControl(&pressed_keys_by_cabine[cab_idx]);

        // Тифон и свисток
        horn[cab_idx]->setControl(&pressed_keys_by_cabine[cab_idx]);
    }
}
