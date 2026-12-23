#include "modern_stm32/i2c/i2c.hpp"
#include "modern_stm32/i2c/i2c_stm32_hal.hpp"

#include "stm32f4xx_hal.h"

using namespace modern_stm32;

int main()
{
    HAL_Init();

    I2C_HandleTypeDef i2cHandle{};
    i2cHandle.Instance = I2C1;
    i2cHandle.Init.ClockSpeed = 100000U;
    i2cHandle.Init.DutyCycle = I2C_DUTYCYCLE_2;
    i2cHandle.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
    HAL_I2C_Init(&i2cHandle);

    I2c bus = makeI2c(&i2cHandle);

    const I2c::Byte reg = 0x75U;
    I2c::Byte id[1]{};
    const auto result = bus.writeRead(0x68U, &reg, 1U, id, 1U, 50U);
    if (result.isError())
    {
        return 1;
    }

    return static_cast<int>(id[0]);
}
