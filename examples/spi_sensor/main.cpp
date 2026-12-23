#include "modern_stm32/gpio/gpio.hpp"
#include "modern_stm32/spi/spi.hpp"
#include "modern_stm32/spi/spi_stm32_hal.hpp"

#include "stm32f4xx_hal.h"

using namespace modern_stm32;

int main()
{
    HAL_Init();

    SPI_HandleTypeDef spiHandle{};
    spiHandle.Instance = SPI1;
    spiHandle.Init.Mode = SPI_MODE_MASTER;
    spiHandle.Init.Direction = SPI_DIRECTION_2LINES;
    spiHandle.Init.DataSize = SPI_DATASIZE_8BIT;
    spiHandle.Init.CLKPolarity = SPI_POLARITY_LOW;
    spiHandle.Init.CLKPhase = SPI_PHASE_1EDGE;
    spiHandle.Init.NSS = SPI_NSS_SOFT;
    spiHandle.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_64;
    spiHandle.Init.FirstBit = SPI_FIRSTBIT_MSB;
    HAL_SPI_Init(&spiHandle);

    GpioOutput chipSelect{GPIOA, GPIO_PIN_4};
    Spi bus = makeSpi(&spiHandle, &chipSelect.pin(), true);

    const Spi::Byte request[2]{0x01U, 0x80U};
    Spi::Byte response[2]{};
    const auto result = bus.transferFullDuplex(request, response, sizeof(request), 50U);
    if (result.isError())
    {
        return 1;
    }

    return static_cast<int>(response[0]);
}
