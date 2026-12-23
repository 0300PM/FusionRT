#include "modern_stm32/debug/log.hpp"
#include "modern_stm32/uart/uart_stm32_hal.hpp"

#include "stm32f4xx_hal.h"

using namespace modern_stm32;

int main()
{
    HAL_Init();

    UART_HandleTypeDef uartHandle{};
    uartHandle.Instance = USART2;
    uartHandle.Init.BaudRate = 115200U;
    uartHandle.Init.WordLength = UART_WORDLENGTH_8B;
    uartHandle.Init.StopBits = UART_STOPBITS_1;
    uartHandle.Init.Parity = UART_PARITY_NONE;
    uartHandle.Init.Mode = UART_MODE_TX_RX;
    uartHandle.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    uartHandle.Init.OverSampling = UART_OVERSAMPLING_16;
    HAL_UART_Init(&uartHandle);

    Uart console = makeUart(&uartHandle);
    Logger logger(console);

    const char message[] = "Hello STM32\r\n";
    const auto result = console.write(
        Uart::Buffer{reinterpret_cast<const Uart::Byte*>(message), sizeof(message) - 1U}, 100U);
    if (result.isError())
    {
        logger.error("UART write failed");
    }

    char line[64]{};
    while (true)
    {
        const auto read = console.readLine(line, sizeof(line), 500U);
        if (read.isOk() && read.value() > 0U)
        {
            console.sendText(line, read.value());
            console.sendText("\r\n", 2U);
        }
    }
}
