#pragma once

#include <cstdint>

#include "modern_stm32/core/result.hpp"

namespace modern_stm32 {

enum class PinMode : std::uint8_t
{
    Input,
    InputPullUp,
    InputPullDown,
    OutputPushPull,
    OutputOpenDrain,
    AlternatePushPull,
    AlternateOpenDrain
};

enum class PinState : std::uint8_t
{
    Low,
    High
};

enum class PinSpeed : std::uint8_t
{
    Low,
    Medium,
    High,
    VeryHigh
};

struct PinConfig
{
    PinMode mode;
    PinSpeed speed;
    std::uint8_t alternate;
};

template<typename Backend>
class Pin
{
public:
    using PortType = typename Backend::PortType;

    constexpr Pin() noexcept
        : m_port()
        , m_mask(0U)
    {
    }

    constexpr Pin(PortType port, std::uint16_t mask) noexcept
        : m_port(port)
        , m_mask(mask)
    {
    }

    static Result<Pin> configure(PortType port, std::uint16_t mask, const PinConfig& config) noexcept
    {
        return Backend::configurePin(port, mask, config);
    }

    static constexpr Pin fromConfigured(PortType port, std::uint16_t mask) noexcept
    {
        return Pin(port, mask);
    }

    void write(PinState state) const noexcept
    {
        Backend::writePin(m_port, m_mask, state);
    }

    PinState read() const noexcept
    {
        return Backend::readPin(m_port, m_mask);
    }

    void toggle() const noexcept
    {
        Backend::togglePin(m_port, m_mask);
    }

    constexpr bool valid() const noexcept { return m_mask != 0U; }
    constexpr PortType port() const noexcept { return m_port; }
    constexpr std::uint16_t mask() const noexcept { return m_mask; }

private:
    PortType m_port;
    std::uint16_t m_mask;
};

}
