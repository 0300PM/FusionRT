# Integracja z projektem STM32CubeMX

1. Wygeneruj projekt CubeMX z konfiguracją pinów, zegarów i peryferiów.
2. Dodaj katalog `include` frameworka do ścieżek nagłówków.
3. Dodaj `src/time.cpp` i `src/log.cpp` do listy źródeł.
4. Nie przejmuj inicjalizacji zegarów ani pinów – framework używa
   istniejących uchwytów HAL (`UART_HandleTypeDef`, `SPI_HandleTypeDef`,
   `I2C_HandleTypeDef`) i pinów skonfigurowanych przez CubeMX.

## GPIO

```cpp
#include "modern_stm32/gpio/gpio.hpp"

modern_stm32::GpioOutput led{GPIOA, GPIO_PIN_5};
led.set();
```

Dla pinów już skonfigurowanych przez CubeMX:

```cpp
const auto pin = modern_stm32::Gpio::fromConfigured(GPIOA, GPIO_PIN_5);
```

## UART

```cpp
#include "modern_stm32/uart/uart_stm32_hal.hpp"

modern_stm32::Uart console = modern_stm32::makeUart(&huart2);
console.sendText("Hello\r\n");
```

## SPI

```cpp
#include "modern_stm32/spi/spi_stm32_hal.hpp"

modern_stm32::GpioOutput cs{GPIOA, GPIO_PIN_4};
modern_stm32::Spi bus = modern_stm32::makeSpi(&hspi1, &cs.pin());
```

## I2C

```cpp
#include "modern_stm32/i2c/i2c_stm32_hal.hpp"

modern_stm32::I2c bus = modern_stm32::makeI2c(&hi2c1);
```

## Błędy

Wszystkie operacje zwracają `Result<T>`. Kod błędu HAL jest dostępny przez
`result.nativeError()`, a mapowanie odbywa się w `mapHalStatus()`.

## Konfiguracja logowania

Poziom logowania ustawia się makrem `MODERN_STM32_LOG_LEVEL`
(0 = Error, 1 = Warn, 2 = Info, 3 = Debug).
