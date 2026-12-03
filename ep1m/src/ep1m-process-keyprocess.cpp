#include    "ep1m.h"

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
void EP1m::keyProcess(const simulator_time_t& t, const double& dt)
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

    tumbler_power_supply.step(t.simulation_seconds, dt);

    // Обработка управляющих сигналов от IOController (автозапуск,
    // автовыключение, тумблеры, кнопки, краны, ключи и т.д.)
    stepControls(t.simulation_seconds, dt);
}
