#include "modern_stm32/core/time.hpp"

#if defined(MODERN_STM32_HOST)
#include "modern_stm32/gpio/gpio_host.hpp"
#else
#include "stm32f4xx_hal.h"
#endif

namespace modern_stm32 {

namespace {

#if defined(MODERN_STM32_HOST)
std::uint32_t hostMillis() noexcept
{
    return GpioHostBackend::tick();
}

std::uint32_t hostMicros() noexcept
{
    return GpioHostBackend::micros();
}

void hostDelay(std::uint32_t ms) noexcept
{
    GpioHostBackend::delay(ms);
}
#endif

}

Time systemTime() noexcept
{
#if defined(MODERN_STM32_HOST)
    return Time(&hostMillis, &hostMicros, &hostDelay);
#else
    return Time(&HAL_GetTick, nullptr, &HAL_Delay);
#endif
}

}
