#pragma once

#include <cstdint>

#include "modern_stm32/core/platform.hpp"

namespace modern_stm32 {

class GpioHostBackend
{
public:
    using PortType = std::uint8_t;

    static constexpr std::uint8_t kPortCount = 8U;
    static constexpr std::uint8_t kBitsPerPort = 16U;
    static constexpr std::uint16_t kMaxMask = 0xFFFFU;

    static Result<Pin<GpioHostBackend>> configurePin(PortType port, std::uint16_t mask,
                                                     const PinConfig& config) noexcept
    {
        if (port >= kPortCount || mask == 0U)
        {
            return err<Pin<GpioHostBackend>>(Error::InvalidArgument);
        }
        if (config.mode == PinMode::AlternatePushPull || config.mode == PinMode::AlternateOpenDrain)
        {
            if (config.alternate > 15U)
            {
                return err<Pin<GpioHostBackend>>(Error::InvalidArgument);
            }
        }
        for (std::uint8_t bit = 0U; bit < kBitsPerPort; ++bit)
        {
            if ((mask & (1U << bit)) != 0U)
            {
                m_modes[port][bit] = config.mode;
                m_speeds[port][bit] = config.speed;
                m_alternate[port][bit] = config.alternate;
            }
        }
        return ok(Pin<GpioHostBackend>(port, mask));
    }

    static void writePin(PortType port, std::uint16_t mask, PinState state) noexcept
    {
        if (port >= kPortCount)
        {
            return;
        }
        if (state == PinState::High)
        {
            m_output[port] |= mask;
        }
        else
        {
            m_output[port] &= static_cast<std::uint16_t>(~mask);
        }
    }

    static PinState readPin(PortType port, std::uint16_t mask) noexcept
    {
        if (port >= kPortCount)
        {
            return PinState::Low;
        }
        return (m_output[port] & mask) != 0U ? PinState::High : PinState::Low;
    }

    static void togglePin(PortType port, std::uint16_t mask) noexcept
    {
        if (port >= kPortCount)
        {
            return;
        }
        m_output[port] ^= mask;
    }

    static std::uint32_t tick() noexcept { return m_tick; }
    static std::uint32_t micros() noexcept { return m_tick * 1000U; }
    static void delay(std::uint32_t ms) noexcept { m_tick += ms; }
    static void advance(std::uint32_t ms) noexcept { m_tick += ms; }

    static PinMode configuredMode(PortType port, std::uint8_t bit) noexcept
    {
        return m_modes[port][bit];
    }

    static PinSpeed configuredSpeed(PortType port, std::uint8_t bit) noexcept
    {
        return m_speeds[port][bit];
    }

    static std::uint8_t configuredAlternate(PortType port, std::uint8_t bit) noexcept
    {
        return m_alternate[port][bit];
    }

    static void reset() noexcept
    {
        for (std::uint8_t port = 0U; port < kPortCount; ++port)
        {
            m_output[port] = 0U;
            for (std::uint8_t bit = 0U; bit < kBitsPerPort; ++bit)
            {
                m_modes[port][bit] = PinMode::Input;
                m_speeds[port][bit] = PinSpeed::Low;
                m_alternate[port][bit] = 0U;
            }
        }
        m_tick = 0U;
    }

private:
    inline static std::uint16_t m_output[kPortCount]{};
    inline static PinMode m_modes[kPortCount][kBitsPerPort]{};
    inline static PinSpeed m_speeds[kPortCount][kBitsPerPort]{};
    inline static std::uint8_t m_alternate[kPortCount][kBitsPerPort]{};
    inline static std::uint32_t m_tick{0U};
};

}
