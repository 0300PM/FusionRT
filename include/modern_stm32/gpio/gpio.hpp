#pragma once

#include <cstdint>

#include "modern_stm32/core/platform.hpp"

#ifdef MODERN_STM32_HOST
#include "modern_stm32/gpio/gpio_host.hpp"
namespace modern_stm32 { using PlatformBackend = GpioHostBackend; }
#else
#include "modern_stm32/gpio/gpio_stm32_hal.hpp"
namespace modern_stm32 { using PlatformBackend = GpioStm32Hal; }
#endif

namespace modern_stm32 {

using Gpio = Pin<PlatformBackend>;

class GpioOutput
{
public:
    GpioOutput(Gpio::PortType port, std::uint16_t mask, PinSpeed speed = PinSpeed::Low) noexcept
        : m_pin(Gpio::configure(port, mask, PinConfig{PinMode::OutputPushPull, speed, 0U}).value())
    {
    }

    void set() noexcept { m_pin.write(PinState::High); }
    void clear() noexcept { m_pin.write(PinState::Low); }
    void toggle() noexcept { m_pin.toggle(); }
    PinState read() const noexcept { return m_pin.read(); }

    Gpio& pin() noexcept { return m_pin; }
    const Gpio& pin() const noexcept { return m_pin; }

private:
    Gpio m_pin;
};

class GpioInput
{
public:
    GpioInput(Gpio::PortType port, std::uint16_t mask, PinMode mode = PinMode::Input) noexcept
        : m_pin(Gpio::configure(port, mask, PinConfig{mode, PinSpeed::Low, 0U}).value())
    {
    }

    PinState read() const noexcept { return m_pin.read(); }
    bool isHigh() const noexcept { return m_pin.read() == PinState::High; }

    Gpio& pin() noexcept { return m_pin; }
    const Gpio& pin() const noexcept { return m_pin; }

private:
    Gpio m_pin;
};

}
