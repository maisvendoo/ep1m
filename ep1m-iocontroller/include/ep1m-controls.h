#ifndef     EP1M_CONTROLS_H
#define     EP1M_CONTROLS_H

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
// Идентификаторы сигналов управления от IOController.
// Используются в конфиге ep1m-iocontroller.xml, модуле ep1m-iocontroller
// и на сервере в EP1m::stepControls (чтение из vc_inputs).
//------------------------------------------------------------------------------
enum
{
    // Панель на столешнице справа и панель на средней тумбе
    EP1M_CTRL_MPK = 100,                 // Тумблер "МПК-1/2"
    EP1M_CTRL_AUTO_MODE = 101,           // Тумблер "Выбор режима управления"
    EP1M_CTRL_BUFFERCOLOR_L = 102,       // Цвет левого буферного огня
    EP1M_CTRL_BUFFERLIGHT_L = 103,       // Левый буферный огонь
    EP1M_CTRL_BUFFERLIGHT_R = 104,       // Правый буферный огонь
    EP1M_CTRL_BUFFERCOLOR_R = 105,       // Цвет правого буферного огня

    // Панель слева
    EP1M_CTRL_SPOTLIGHT_LOW = 106,       // Прожектор тускло
    EP1M_CTRL_SPOTLIGHT_HIGH = 107,      // Прожектор ярко
    EP1M_CTRL_CAB_LIGHT_LOW = 108,       // Освещение кабины тускло
    EP1M_CTRL_CAB_LIGHT_HIGH = 109,      // Освещение кабины ярко
    EP1M_CTRL_CAB_LIGHT_GREEN = 110,     // Освещение кабины зелёное
    EP1M_CTRL_DEVICES_LIGHT = 111,       // Подсветка приборов
    EP1M_CTRL_BATTERY_OR_EPB_VOLTAGE = 112, // Напряжение батареи или ЭПТ

    // Панель на столешнице слева
    EP1M_CTRL_RELEASE_BRAKES = 113,      // Кнопка "Отпуск тормозов"
    EP1M_CTRL_COMPRESSOR = 114,          // Кнопка "Компрессор"
    EP1M_CTRL_SIGNAL_PANEL_BS_002 = 115, // Тумблер "Сигнализация БС-002"
    EP1M_CTRL_PCHF = 116,                // Тумблер "ПЧФ"

    // Рукоятки бдительности
    EP1M_CTRL_RB = 117,                  // Рукоятка бдительности
    EP1M_CTRL_RBS = 118,                 // Рукоятка бдительности специальная

    // Служебные кнопки (латч-сброс на сервере)
    EP1M_CTRL_AUTOSTART_PROGRAM = 119,   // Автозапуск
    EP1M_CTRL_AUTOSHUTDOWN_PROGRAM = 120 // Автовыключение

    // Центральная панель тумблеров (ключ + тумблеры)
    , EP1M_CTRL_PANEL_KEY_INSERT = 121
    , EP1M_CTRL_PANEL_KEY_ON = 122
    , EP1M_CTRL_PANEL_MSUD = 123
    , EP1M_CTRL_PANEL_LOCK_VVK = 124
    , EP1M_CTRL_PANEL_PANT1 = 125
    , EP1M_CTRL_PANEL_PANT2 = 126
    , EP1M_CTRL_PANEL_RETURN_PROTECTION = 127
    , EP1M_CTRL_PANEL_MAIN_SWITCH = 128
    , EP1M_CTRL_PANEL_AUX_MACHINES = 129
    , EP1M_CTRL_PANEL_COMPRESSOR = 130
    , EP1M_CTRL_PANEL_MOTOR_FAN1 = 131
    , EP1M_CTRL_PANEL_MOTOR_FAN2 = 132
    , EP1M_CTRL_PANEL_MOTOR_FAN3 = 133
    , EP1M_CTRL_PANEL_EPT = 134

    // Краны машиниста
    , EP1M_CTRL_BRAKE_CRANE = 135          // Поездной кран 395 (позиции 0..6)
    , EP1M_CTRL_LOCO_CRANE = 136           // Кран вспомогательного тормоза 215 (ось 0..1)

    // Кнопки свистка, тифона и песка
    , EP1M_CTRL_WHISTLE = 137              // Свисток
    , EP1M_CTRL_TYPHON = 138               // Тифон
    , EP1M_CTRL_SAND = 139                 // Кнопка песочницы

    // Переключатели
    , EP1M_CTRL_BRAKE_LOCK_DOOR = 140      // Дверца тумбы устройства блокировки тормозов
    , EP1M_CTRL_AUTOPILOT = 141            // Автоведение
    , EP1M_CTRL_SHUNTING_MODE = 142        // Маневровый/поездной режим

    // ЭПК автостопа
    , EP1M_CTRL_EPK_INSERTION = 143        // Вставка/извлечение ключа ЭПК
    , EP1M_CTRL_EPK_KEY_ON = 144           // Поворот ключа ЭПК

    // Устройство блокировки тормозов 367
    , EP1M_CTRL_LOCK367_INSERTION = 145    // Вставка/извлечение рукоятки блокировки 367
    , EP1M_CTRL_COMBINE_CRANE = 146        // Комбинированный кран (Switcher -1..1)

    // Регуляторы яркости (3 позиции, пружинный возврат к центру)
    , EP1M_CTRL_PANEL_BRIGHTNESS = 147     // Яркость пульта (только мышь)
    , EP1M_CTRL_DEVICES_BRIGHTNESS = 148   // Яркость приборов

    // Концевые краны (общие, не привязаны к кабине)
    , EP1M_CTRL_ANGLECOCK_FL_FWD = 149     // Концевой кран питательной магистрали вперёд
    , EP1M_CTRL_ANGLECOCK_FL_BWD = 150     // Концевой кран питательной магистрали назад
    , EP1M_CTRL_ANGLECOCK_BP_FWD = 151     // Концевой кран тормозной магистрали вперёд
    , EP1M_CTRL_ANGLECOCK_BP_BWD = 152     // Концевой кран тормозной магистрали назад

    // Рукава магистралей (общие; Switcher 0 - разъединить/зафиксировать, 1 - нейтраль, 2 - соединить)
    , EP1M_CTRL_HOSE_FL_FWD = 153          // Рукав питательной магистрали вперёд
    , EP1M_CTRL_HOSE_FL_BWD = 154          // Рукав питательной магистрали назад
    , EP1M_CTRL_HOSE_BP_FWD = 155          // Рукав тормозной магистрали вперёд
    , EP1M_CTRL_HOSE_BP_BWD = 156          // Рукав тормозной магистрали назад

    // Расцепные рычаги автосцепки (общие)
    , EP1M_CTRL_OPER_ROD_FWD = 157         // Расцепной рычаг передней сцепки (Switcher -1..1)
    , EP1M_CTRL_OPER_ROD_BWD = 158         // Расцепной рычаг задней сцепки
    , EP1M_CTRL_OPER_ROD_FIX_FWD = 159     // Фиксация расцепного рычага передней сцепки (Toggle)
    , EP1M_CTRL_OPER_ROD_FIX_BWD = 160     // Фиксация расцепного рычага задней сцепки

    // Выключатель питания шкафа ШП-21 (только клавиши, без 3D-объекта)
    , EP1M_CTRL_POWER_SUPPLY = 161

    // Реверсор (кабинный)
    , EP1M_CTRL_REVERS_HANDLE = 162        // Вставка/извлечение реверсивной рукоятки (Toggle)
    , EP1M_CTRL_REVERS_POS = 163           // Положение реверсора (Switcher -1..1)

    // Задатчик скорости (Axis 0..1, кабинный; сброс Ctrl+E)
    , EP1M_CTRL_VREF = 164

    // Главная рукоятка контроллера (кастомный обработчик KM35)
    // value = сектор (-1/0/+1), params[0] = уровень 0..1
    , EP1M_CTRL_KM_HANDLE = 165

    // Органы, управляемые только мышью (кабинные, клавиш нет)
    , EP1M_CTRL_SHASSIS_LIGHT = 166       // Тумблер подсветки шасси (Toggle)
    , EP1M_CTRL_RBP = 167                 // Рукоятка бдительности РБП (Button)
    , EP1M_CTRL_EMERGENCY_BRAKE = 168     // Кнопка экстренного торможения (Toggle)
    , EP1M_CTRL_MAIN_SWITCH_OFF = 169     // Кнопка аварийного отключения ГВ (Toggle)
    , EP1M_CTRL_P_TYPHON = 170            // Кнопка тифона на пульте помощника (Button)
    , EP1M_CTRL_P_WHISTLE = 171           // Кнопка свистка на пульте помощника (Button)

    // Ступени ослабления поля МСУД (общие, не привязаны к кабине; клавиши)
    , EP1M_CTRL_FW_STEP_UP = 172          // Кнопка ОП вверх (+)
    , EP1M_CTRL_FW_STEP_DOWN = 173        // Кнопка ОП вниз (-)
};

#endif // EP1M_CONTROLS_H
