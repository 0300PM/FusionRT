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

namespace gpio {

inline Result<Gpio> configure(Gpio::PortType port, std::uint16_t mask, const PinConfig& config) noexcept
{
    return Gpio::configure(port, mask, config);
}

inline Result<Gpio> output(Gpio::PortType port, std::uint16_t mask, PinSpeed speed = PinSpeed::Low) noexcept
{
    return Gpio::configure(port, mask, PinConfig{PinMode::OutputPushPull, speed, 0U});
}

inline Result<Gpio> input(Gpio::PortType port, std::uint16_t mask, PinMode mode = PinMode::Input) noexcept
{
    return Gpio::configure(port, mask, PinConfig{mode, PinSpeed::Low, 0U});
}

inline Result<Gpio> alternate(Gpio::PortType port, std::uint16_t mask, std::uint8_t alternate,
                              PinSpeed speed = PinSpeed::Medium,
                              PinMode mode = PinMode::AlternatePushPull) noexcept
{
    return Gpio::configure(port, mask, PinConfig{mode, speed, alternate});
}

}

class GpioOutput
{
public:
    GpioOutput(Gpio::PortType port, std::uint16_t mask, PinSpeed speed = PinSpeed::Low) noexcept
        : GpioOutput(gpio::output(port, mask, speed).valueOr(Gpio()))
    {
    }

    static Result<GpioOutput> create(Gpio::PortType port, std::uint16_t mask,
                                     PinSpeed speed = PinSpeed::Low) noexcept
    {
        const Result<Gpio> pin = gpio::output(port, mask, speed);
        if (pin.isError())
        {
            return err<GpioOutput>(pin.errorInfo());
        }
        return ok(GpioOutput(pin.value()));
    }

    static GpioOutput fromPin(const Gpio& pin) noexcept { return GpioOutput(pin); }

    void set() noexcept { m_pin.write(PinState::High); }
    void clear() noexcept { m_pin.write(PinState::Low); }
    void toggle() noexcept { m_pin.toggle(); }
    void write(PinState state) noexcept { m_pin.write(state); }
    PinState read() const noexcept { return m_pin.read(); }
    bool valid() const noexcept { return m_pin.valid(); }

    Gpio& pin() noexcept { return m_pin; }
    const Gpio& pin() const noexcept { return m_pin; }

private:
    explicit GpioOutput(const Gpio& pin) noexcept
        : m_pin(pin)
    {
    }

    Gpio m_pin;
};

class GpioInput
{
public:
    GpioInput(Gpio::PortType port, std::uint16_t mask, PinMode mode = PinMode::Input) noexcept
        : GpioInput(gpio::input(port, mask, mode).valueOr(Gpio()))
    {
    }

    static Result<GpioInput> create(Gpio::PortType port, std::uint16_t mask,
                                    PinMode mode = PinMode::Input) noexcept
    {
        const Result<Gpio> pin = gpio::input(port, mask, mode);
        if (pin.isError())
        {
            return err<GpioInput>(pin.errorInfo());
        }
        return ok(GpioInput(pin.value()));
    }

    static GpioInput fromPin(const Gpio& pin) noexcept { return GpioInput(pin); }

    PinState read() const noexcept { return m_pin.read(); }
    bool isHigh() const noexcept { return m_pin.read() == PinState::High; }
    bool valid() const noexcept { return m_pin.valid(); }

    Gpio& pin() noexcept { return m_pin; }
    const Gpio& pin() const noexcept { return m_pin; }

private:
    explicit GpioInput(const Gpio& pin) noexcept
        : m_pin(pin)
    {
    }

    Gpio m_pin;
};

}
