# Modern STM32 C++ Framework

Lightweight modern C++17 framework for STM32 Cortex-M microcontrollers.

## Cel projektu

Framework upraszcza tworzenie firmware'u na STM32, zapewnia spójne API dla
podstawowych peryferiów i zachowuje pełną kontrolę nad zasobami sprzętowymi.
Priorytety: przewidywalne zużycie pamięci i czasu wykonania, brak ukrytej
alokacji dynamicznej, czytelne API bez wyjątków i RTTI oraz możliwość
testowania logiki aplikacji na komputerze.

## Struktura

```text
include/modern_stm32/
    core/       result.hpp, error.hpp, types.hpp, time.hpp,
                event_queue.hpp, scheduler.hpp, platform.hpp, span.hpp
    gpio/       gpio.hpp, gpio_stm32_hal.hpp, gpio_host.hpp
    uart/       uart.hpp, uart_stm32_hal.hpp, uart_async.hpp
    spi/        spi.hpp, spi_stm32_hal.hpp
    i2c/        i2c.hpp, i2c_stm32_hal.hpp
    debug/      log.hpp
src/            time.cpp, log.cpp
examples/       blinky, uart_echo, spi_sensor, i2c_sensor
tests/host/     testy hostowe (GoogleTest)
cmake/          toolchain arm-none-eabi-gcc.cmake
docs/           integration.md
```

## Architektura

* Publiczne API w nagłówkach niezależnych od HAL.
* Adaptery STM32 HAL oddzielone od interfejsów użytkownika
  (`*_stm32_hal.hpp`).
* Brak wirtualnych wywołań w podstawowych sterownikach.
* Możliwość bezpośredniego dostępu do uchwytów HAL (`handle()`).
* Model błędów: `Result<T>` z `ErrorInfo` zachowującym kod natywny HAL.

## Przykład

```cpp
using namespace modern_stm32;

GpioOutput led{GPIOA, GPIO_PIN_5};
Uart console = makeUart(&huart2);

const char message[] = "Hello STM32\r\n";
console.write(Span<const Uart::Byte>{
    reinterpret_cast<const Uart::Byte*>(message), sizeof(message) - 1}, 100U);

while (true)
{
    led.toggle();
    systemTime().delay(500U);
}
```

## Budowa

```bash
cmake -S . -B build -DMODERN_STM32_BUILD_TESTS=ON
cmake --build build -j
ctest --test-dir build --output-on-failure
```

Dla firmware:

```bash
cmake -S . -B build-arm \
    -DCMAKE_TOOLCHAIN_FILE=cmake/arm-none-eabi-gcc.cmake \
    -DMODERN_STM32_BUILD_TESTS=OFF \
    -DMODERN_STM32_BUILD_EXAMPLES=ON
cmake --build build-arm -j
```

## Zakres MVP 0.1.0

* [x] Core: typy, Result/Error, Time, Span
* [x] GPIO (wejście, wyjście, funkcja alternatywna)
* [x] UART blokujący i nieblokujący (IT/DMA)
* [x] SPI i I2C blokujące
* [x] Logger z poziomami i wyłączeniem w kompilacji
* [x] Adaptery HAL z mapowaniem błędów
* [x] Testy hostowe, przykłady, CI, clang-format/clang-tidy

## Ograniczenia

* Brak RTOS, heap'a i wyjątków w ścieżkach czasu rzeczywistego.
* Brak automatycznego skanowania magistrali i zarządzania urządzeniami.
* Współbieżność: instancje peryferiów nie są zabezpieczone przed
  równoległym użyciem z kodu głównego i ISR – synchronizacja należy do
  aplikacji.
* DMA dla SPI/I2C poza zakresem 0.1.0.
