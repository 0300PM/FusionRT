#include "modern_stm32/core/time.hpp"
#include "modern_stm32/gpio/gpio.hpp"

#include "stm32f4xx_hal.h"

using namespace modern_stm32;

int main()
{
    HAL_Init();

    GpioOutput led{GPIOA, GPIO_PIN_5};
    const Time time = systemTime();

    while (true)
    {
        led.toggle();
        time.delay(500U);
    }
}
