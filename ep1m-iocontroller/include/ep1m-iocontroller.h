#ifndef     EP1M_IO_CONTROLLER_H
#define     EP1M_IO_CONTROLLER_H

#include    <io-controller.h>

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

    /// Инициализация (по аналогии с VL60 — захват обработчиков для блокировок)
    void init() override;

    /// Шаг контролов с учётом обратной связи с сервера
    void step(float t, float dt, const std::vector<float> *server_signals) override;

    /// Обработка клавиатурного ввода в кастомном модуле
    void processKeyboardInput(std::set<uint16_t> &pressed_keys) override;
};

#endif // EP1M_IO_CONTROLLER_H
