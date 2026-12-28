#pragma once

#include <cstdint>

#include "modern_stm32/core/platform.hpp"

#include "stm32f4xx_hal.h"

namespace modern_stm32 {

class GpioStm32Hal
{
public:
    using PortType = GPIO_TypeDef*;

    static Result<Pin<GpioStm32Hal>> configurePin(PortType port, std::uint16_t mask,
                                                  const PinConfig& config) noexcept
    {
        if (port == nullptr || mask == 0U)
        {
            return err<Pin<GpioStm32Hal>>(Error::InvalidArgument);
        }

        GPIO_InitTypeDef init{};
        init.Pin = mask;
        init.Mode = mapMode(config.mode);
        init.Pull = mapPull(config.mode);
        init.Speed = mapSpeed(config.speed);
        init.Alternate = config.alternate;

        HAL_GPIO_Init(port, &init);
        return ok(Pin<GpioStm32Hal>(port, mask));
    }

    static void writePin(PortType port, std::uint16_t mask, PinState state) noexcept
    {
        if (port == nullptr)
        {
            return;
        }
        if (state == PinState::High)
        {
            port->BSRR = static_cast<std::uint32_t>(mask);
        }
        else
        {
            port->BSRR = static_cast<std::uint32_t>(mask) << 16U;
        }
    }

    static PinState readPin(PortType port, std::uint16_t mask) noexcept
    {
        if (port == nullptr)
        {
            return PinState::Low;
        }
        return (port->IDR & mask) != 0U ? PinState::High : PinState::Low;
    }

    static void togglePin(PortType port, std::uint16_t mask) noexcept
    {
        if (port == nullptr)
        {
            return;
        }
        const std::uint32_t odr = port->ODR;
        port->BSRR = ((odr & mask) << 16U) | (~odr & mask);
    }

    static std::uint32_t tick() noexcept
    {
        return HAL_GetTick();
    }

    static std::uint32_t micros() noexcept
    {
        return HAL_GetTick() * 1000U;
    }

    static void delay(std::uint32_t ms) noexcept
    {
        HAL_Delay(ms);
    }

private:
    static constexpr std::uint32_t mapMode(PinMode mode) noexcept
    {
        switch (mode)
        {
            case PinMode::Input:
            case PinMode::InputPullUp:
            case PinMode::InputPullDown:
                return GPIO_MODE_INPUT;
            case PinMode::OutputPushPull:
                return GPIO_MODE_OUTPUT_PP;
            case PinMode::OutputOpenDrain:
                return GPIO_MODE_OUTPUT_OD;
            case PinMode::AlternatePushPull:
                return GPIO_MODE_AF_PP;
            case PinMode::AlternateOpenDrain:
                return GPIO_MODE_AF_OD;
        }
        return GPIO_MODE_INPUT;
    }

    static constexpr std::uint32_t mapPull(PinMode mode) noexcept
    {
        switch (mode)
        {
            case PinMode::InputPullUp:
                return GPIO_PULLUP;
            case PinMode::InputPullDown:
                return GPIO_PULLDOWN;
            default:
                return GPIO_NOPULL;
        }
    }

    static constexpr std::uint32_t mapSpeed(PinSpeed speed) noexcept
    {
        switch (speed)
        {
            case PinSpeed::Low:
                return GPIO_SPEED_FREQ_LOW;
            case PinSpeed::Medium:
                return GPIO_SPEED_FREQ_MEDIUM;
            case PinSpeed::High:
                return GPIO_SPEED_FREQ_HIGH;
            case PinSpeed::VeryHigh:
                return GPIO_SPEED_FREQ_VERY_HIGH;
        }
        return GPIO_SPEED_FREQ_LOW;
    }
};

}
