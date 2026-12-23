#include "modern_stm32/core/time.hpp"

#if !defined(MODERN_STM32_HOST)
#include "stm32f4xx_hal.h"
#endif

namespace modern_stm32 {

namespace {

#if defined(MODERN_STM32_HOST)
std::uint32_t hostMillis() noexcept
{
    return 0U;
}

void hostDelay(std::uint32_t) noexcept
{
}
#endif

}

Time systemTime() noexcept
{
#if defined(MODERN_STM32_HOST)
    return Time(&hostMillis, nullptr, &hostDelay);
#else
    return Time(&HAL_GetTick, nullptr, &HAL_Delay);
#endif
}

}
