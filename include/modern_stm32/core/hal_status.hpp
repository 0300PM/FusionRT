#pragma once

#include <cstdint>

#include "modern_stm32/core/error.hpp"

namespace modern_stm32 {

enum class HalStatus : std::int32_t
{
    Ok = 0,
    Error = 1,
    Busy = 2,
    Timeout = 3
};

inline ErrorInfo mapHalStatus(std::int32_t status) noexcept
{
    switch (status)
    {
        case static_cast<std::int32_t>(HalStatus::Ok):
            return ErrorInfo{Error::None, status};
        case static_cast<std::int32_t>(HalStatus::Error):
            return ErrorInfo{Error::HardwareFault, status};
        case static_cast<std::int32_t>(HalStatus::Busy):
            return ErrorInfo{Error::Busy, status};
        case static_cast<std::int32_t>(HalStatus::Timeout):
            return ErrorInfo{Error::Timeout, status};
    }
    return ErrorInfo{Error::HardwareFault, status};
}

}
