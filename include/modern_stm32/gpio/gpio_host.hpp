#pragma once

#include <cstdint>

#include "modern_stm32/core/platform.hpp"

namespace modern_stm32 {

class GpioHostBackend
{
public:
    using PortType = std::uint8_t;

    static Result<Pin<GpioHostBackend>> configurePin(PortType port, std::uint16_t mask,
                                                 const PinConfig& config) noexcept
    {
        if (port >= kPortCount || mask == 0U || mask > kMaxMask)
        {
            return err<Pin<GpioHostBackend>>(Error::InvalidArgument);
        }
        for (std::uint8_t bit = 0; bit < kBitsPerPort; ++bit)
        {
            if ((mask & (1U << bit)) != 0U)
            {
                m_modes[port][bit] = config.mode;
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

    static void reset() noexcept
    {
        for (std::uint8_t port = 0; port < kPortCount; ++port)
        {
            m_output[port] = 0U;
            for (std::uint8_t bit = 0; bit < kBitsPerPort; ++bit)
            {
                m_modes[port][bit] = PinMode::Input;
            }
        }
        m_tick = 0U;
    }

private:
    static constexpr std::uint8_t kPortCount = 8;
    static constexpr std::uint8_t kBitsPerPort = 16;
    static constexpr std::uint16_t kMaxMask = 0xFFFFU;

    inline static std::uint16_t m_output[kPortCount]{};
    inline static PinMode m_modes[kPortCount][kBitsPerPort]{};
    inline static std::uint32_t m_tick{0};
};

}
