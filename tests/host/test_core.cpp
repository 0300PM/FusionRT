#include <gtest/gtest.h>

#include <string>
#include <vector>

#include "modern_stm32/core/event_queue.hpp"
#include "modern_stm32/debug/log.hpp"
#include "modern_stm32/core/result.hpp"
#include "modern_stm32/core/scheduler.hpp"
#include "modern_stm32/core/time.hpp"
#include "modern_stm32/core/types.hpp"
#include "modern_stm32/gpio/gpio.hpp"
#include "modern_stm32/i2c/i2c.hpp"
#include "modern_stm32/gpio/gpio.hpp"
#include "modern_stm32/spi/spi.hpp"
#include "modern_stm32/uart/uart.hpp"
#include "modern_stm32/uart/uart_async.hpp"

namespace {

struct Message
{
    std::string text;
};

using TestQueue = modern_stm32::EventQueue<Message, 4>;

TEST(EventQueue, InitiallyEmpty)
{
    TestQueue q;
    EXPECT_TRUE(q.empty());
    EXPECT_EQ(q.size(), 0U);
}

TEST(EventQueue, PushIncreasesSize)
{
    TestQueue q;
    EXPECT_TRUE(q.emplace(Message{"OK"}).isOk());
    EXPECT_EQ(q.size(), 1U);
}

TEST(EventQueue, ReportsFull)
{
    TestQueue q;
    for (int i = 0; i < 4; ++i)
    {
        EXPECT_TRUE(q.emplace(Message{"x"}).isOk());
    }
    const auto result = q.emplace(Message{"overflow"});
    EXPECT_TRUE(result.isError());
    EXPECT_EQ(result.error(), modern_stm32::Error::Full);
    EXPECT_EQ(q.size(), 4U);
}

TEST(EventQueue, PopReturnsFifoOrder)
{
    TestQueue q;
    q.emplace(Message{"first"});
    q.emplace(Message{"second"});

    const auto first = q.pop();
    ASSERT_TRUE(first.isOk());
    EXPECT_EQ(first.value().text, "first");

    const auto empty = q.pop();
    EXPECT_TRUE(empty.isError());
    EXPECT_EQ(empty.error(), modern_stm32::Error::Empty);
}

TEST(EventQueue, ProcessDrainsQueue)
{
    TestQueue q;
    q.emplace(Message{"a"});
    q.emplace(Message{"b"});

    std::vector<std::string> seen;
    const std::size_t processed = q.process([&](const Message& msg)
    {
        seen.push_back(msg.text);
    });

    EXPECT_EQ(processed, 2U);
    EXPECT_TRUE(q.empty());
    ASSERT_EQ(seen.size(), 2U);
    EXPECT_EQ(seen[0], "a");
    EXPECT_EQ(seen[1], "b");
}

TEST(Result, OkAndError)
{
    const auto value = modern_stm32::ok(42);
    EXPECT_TRUE(value.isOk());
    EXPECT_EQ(value.value(), 42);

    const auto failure = modern_stm32::err<int>(modern_stm32::Error::Timeout, 3);
    EXPECT_TRUE(failure.isError());
    EXPECT_EQ(failure.error(), modern_stm32::Error::Timeout);
    EXPECT_EQ(failure.nativeError(), 3);
    EXPECT_EQ(failure.errorInfo().code, modern_stm32::Error::Timeout);
}

TEST(Types, TickWrapAround)
{
    EXPECT_TRUE(modern_stm32::tickReached(0x00000005U, 0xFFFFFFF0U));
    EXPECT_FALSE(modern_stm32::tickReached(0x00000005U, 0x00000010U));
    EXPECT_EQ(modern_stm32::tickDifference(0x00000005U, 0xFFFFFFF0U), 21U);
}

void incrementCounter(void* context)
{
    ++(*static_cast<int*>(context));
}

modern_stm32::Tick fakeClockValue = 0U;
modern_stm32::Tick fakeClock() noexcept { return fakeClockValue; }

TEST(Scheduler, RunsTaskWhenDue)
{
    fakeClockValue = 0U;
    int counter = 0;
    modern_stm32::Scheduler scheduler(&fakeClock);

    const auto handle = scheduler.addTask(&incrementCounter, &counter, modern_stm32::fromMilliseconds(100));
    ASSERT_TRUE(handle.isOk());

    EXPECT_EQ(scheduler.run(0U), 0U);
    EXPECT_EQ(counter, 0);

    EXPECT_EQ(scheduler.run(100U), 1U);
    EXPECT_EQ(counter, 1);

    EXPECT_EQ(scheduler.run(150U), 0U);
    EXPECT_EQ(scheduler.run(200U), 1U);
    EXPECT_EQ(counter, 2);
}

TEST(Scheduler, RejectsInvalidAndRemovesTask)
{
    modern_stm32::Scheduler scheduler(&fakeClock);
    EXPECT_EQ(scheduler.addTask(nullptr, nullptr, 10U).error(), modern_stm32::Error::InvalidArgument);
    EXPECT_EQ(scheduler.addTask(&incrementCounter, nullptr, 0U).error(), modern_stm32::Error::InvalidArgument);

    int counter = 0;
    const auto handle = scheduler.addTask(&incrementCounter, &counter, 10U);
    ASSERT_TRUE(handle.isOk());
    EXPECT_TRUE(scheduler.removeTask(handle.value()).isOk());
    EXPECT_EQ(scheduler.taskCount(), 0U);
    EXPECT_TRUE(scheduler.removeTask(handle.value()).isError());
}

TEST(Time, MillisDelayAndElapsed)
{
    modern_stm32::GpioHostBackend::reset();
    const modern_stm32::Time time(&modern_stm32::GpioHostBackend::tick, &modern_stm32::GpioHostBackend::micros,
                            &modern_stm32::GpioHostBackend::delay);

    const modern_stm32::Tick start = time.millis();
    time.delay(25U);
    EXPECT_EQ(time.elapsed(start), 25U);
    EXPECT_TRUE(time.expired(start, 25U));
    EXPECT_FALSE(time.expired(start, 50U));

    modern_stm32::Stopwatch watch(time);
    time.delay(10U);
    EXPECT_EQ(watch.elapsed(), 10U);
}

TEST(Gpio, ConfigureWriteToggleRead)
{
    modern_stm32::GpioHostBackend::reset();
    const auto pin = modern_stm32::gpio::output(0U, 0x0020U);
    ASSERT_TRUE(pin.isOk());

    pin.value().write(modern_stm32::PinState::High);
    EXPECT_EQ(pin.value().read(), modern_stm32::PinState::High);
    EXPECT_EQ(modern_stm32::GpioHostBackend::configuredMode(0U, 5U), modern_stm32::PinMode::OutputPushPull);

    pin.value().toggle();
    EXPECT_EQ(pin.value().read(), modern_stm32::PinState::Low);
}

TEST(Gpio, RejectsInvalidPort)
{
    modern_stm32::GpioHostBackend::reset();
    EXPECT_TRUE(modern_stm32::gpio::output(200U, 0x0001U).isError());
    EXPECT_TRUE(modern_stm32::gpio::output(0U, 0x0000U).isError());
}

TEST(Gpio, FromConfiguredKeepsPin)
{
    modern_stm32::GpioHostBackend::reset();
    const auto pin = modern_stm32::Gpio::fromConfigured(1U, 0x0100U);
    pin.write(modern_stm32::PinState::High);
    EXPECT_EQ(pin.read(), modern_stm32::PinState::High);
    EXPECT_EQ(pin.port(), 1U);
    EXPECT_EQ(pin.mask(), 0x0100U);
}

TEST(GpioOutput, SetClearToggle)
{
    modern_stm32::GpioHostBackend::reset();
    modern_stm32::GpioOutput output(0U, 0x0008U);
    output.set();
    EXPECT_EQ(output.read(), modern_stm32::PinState::High);
    output.clear();
    EXPECT_EQ(output.read(), modern_stm32::PinState::Low);
    output.toggle();
    EXPECT_EQ(output.read(), modern_stm32::PinState::High);
}

namespace {

struct UartSink
{
    std::string data;
    std::vector<std::string> received;
    std::string input;
    std::size_t inputIndex{0};
    modern_stm32::Duration lastTimeout{0};
    bool failNext{false};
};

modern_stm32::ErrorInfo sinkTransmit(void* context, const modern_stm32::Uart::Byte* data,
                               std::size_t length, modern_stm32::Duration timeoutMs) noexcept
{
    auto* sink = static_cast<UartSink*>(context);
    sink->lastTimeout = timeoutMs;
    if (sink->failNext)
    {
        sink->failNext = false;
        return modern_stm32::ErrorInfo{modern_stm32::Error::Timeout, 3};
    }
    sink->data.append(reinterpret_cast<const char*>(data), length);
    return modern_stm32::ErrorInfo{};
}

modern_stm32::ErrorInfo sinkReceive(void* context, modern_stm32::Uart::Byte* data,
                              std::size_t length, modern_stm32::Duration timeoutMs) noexcept
{
    auto* sink = static_cast<UartSink*>(context);
    sink->lastTimeout = timeoutMs;
    if (sink->inputIndex >= sink->input.size())
    {
        return modern_stm32::ErrorInfo{modern_stm32::Error::Timeout, 3};
    }
    for (std::size_t i = 0; i < length && sink->inputIndex < sink->input.size(); ++i)
    {
        data[i] = static_cast<modern_stm32::Uart::Byte>(sink->input[sink->inputIndex++]);
    }
    return modern_stm32::ErrorInfo{};
}

}

TEST(Uart, SendsTextWithTimeout)
{
    UartSink sink;
    modern_stm32::Uart uart(&sink, &sinkTransmit, &sinkReceive);

    EXPECT_TRUE(uart.sendText("hello", 250U).isOk());
    EXPECT_EQ(sink.data, "hello");
    EXPECT_EQ(sink.lastTimeout, 250U);
    EXPECT_TRUE(uart.send(nullptr, 0U).isOk());
}

TEST(Uart, PreservesNativeHalError)
{
    UartSink sink;
    sink.failNext = true;
    modern_stm32::Uart uart(&sink, &sinkTransmit, &sinkReceive);

    const auto result = uart.sendText("x");
    ASSERT_TRUE(result.isError());
    EXPECT_EQ(result.error(), modern_stm32::Error::Timeout);
    EXPECT_EQ(result.nativeError(), 3);
}

TEST(Uart, RejectsNullTransmitter)
{
    modern_stm32::Uart uart(nullptr, nullptr, nullptr);
    EXPECT_EQ(uart.sendText("x").error(), modern_stm32::Error::NotInitialized);
    modern_stm32::Uart::Byte buffer[2]{};
    EXPECT_EQ(uart.receive(buffer, 2U).error(), modern_stm32::Error::NotInitialized);
}

TEST(Uart, ReceivesBlockingBuffer)
{
    UartSink sink;
    sink.input = "abc";
    modern_stm32::Uart uart(&sink, &sinkTransmit, &sinkReceive);

    modern_stm32::Uart::Byte buffer[3]{};
    EXPECT_TRUE(uart.receive(buffer, 3U).isOk());
    EXPECT_EQ(buffer[0], 'a');
    EXPECT_EQ(buffer[2], 'c');
}

TEST(Uart, ReadsLineWithStaticBuffer)
{
    UartSink sink;
    sink.input = "line\r\n";
    modern_stm32::Uart uart(&sink, &sinkTransmit, &sinkReceive);

    char buffer[16]{};
    const auto result = uart.readLine(buffer, sizeof(buffer));
    ASSERT_TRUE(result.isOk());
    EXPECT_EQ(result.value(), 4U);
    EXPECT_STREQ(buffer, "line");
}

TEST(Spi, TransfersWithChipSelect)
{
    modern_stm32::GpioHostBackend::reset();
    const auto csPin = modern_stm32::gpio::output(0U, 0x0004U);
    ASSERT_TRUE(csPin.isOk());

    struct Context
    {
        modern_stm32::PinState csDuringTransfer;
        const modern_stm32::Gpio* pin;
        std::size_t length;
    } context{modern_stm32::PinState::High, &csPin.value(), 0U};

    auto transfer = [](void* handle, const modern_stm32::Spi::Byte* tx, modern_stm32::Spi::Byte* rx,
                       std::size_t length, modern_stm32::Duration) noexcept -> modern_stm32::ErrorInfo
    {
        auto* ctx = static_cast<Context*>(handle);
        ctx->csDuringTransfer = ctx->pin->read();
        ctx->length = length;
        for (std::size_t i = 0; i < length; ++i)
        {
            if (rx != nullptr && tx != nullptr)
            {
                rx[i] = tx[i];
            }
        }
        return modern_stm32::ErrorInfo{};
    };

    modern_stm32::Spi spi(&context, transfer, &csPin.value(), true);
    const modern_stm32::Spi::Byte tx[2]{0x12, 0x34};
    modern_stm32::Spi::Byte rx[2]{};
    EXPECT_TRUE(spi.transferFullDuplex(tx, rx, 2U).isOk());
    EXPECT_EQ(rx[0], 0x12);
    EXPECT_EQ(rx[1], 0x34);
    EXPECT_EQ(context.csDuringTransfer, modern_stm32::PinState::Low);
    EXPECT_EQ(csPin.value().read(), modern_stm32::PinState::High);
}

TEST(Spi, RejectsMissingTransfer)
{
    modern_stm32::Spi spi(nullptr, nullptr);
    const modern_stm32::Spi::Byte tx[1]{0x01};
    EXPECT_EQ(spi.transmit(tx, 1U).error(), modern_stm32::Error::NotInitialized);
}

TEST(I2c, WriteReadAndErrors)
{
    struct Context
    {
        std::uint16_t address;
        std::uint8_t value;
    } context{0x50U, 0U};

    auto write = [](void* handle, modern_stm32::I2c::Address address, const modern_stm32::I2c::Byte* data,
                    std::size_t length, modern_stm32::Duration) noexcept -> modern_stm32::ErrorInfo
    {
        auto* ctx = static_cast<Context*>(handle);
        ctx->address = address;
        ctx->value = length > 0U ? data[0] : 0U;
        return modern_stm32::ErrorInfo{};
    };

    auto read = [](void* handle, modern_stm32::I2c::Address, modern_stm32::I2c::Byte* data,
                   std::size_t length, modern_stm32::Duration) noexcept -> modern_stm32::ErrorInfo
    {
        auto* ctx = static_cast<Context*>(handle);
        for (std::size_t i = 0; i < length; ++i)
        {
            data[i] = ctx->value;
        }
        return modern_stm32::ErrorInfo{};
    };

    modern_stm32::I2c i2c(&context, write, read);
    const modern_stm32::I2c::Byte tx[1]{0xAB};
    EXPECT_TRUE(i2c.write(0x50U, tx, 1U).isOk());
    EXPECT_EQ(context.address, 0x50U);

    modern_stm32::I2c::Byte rx[2]{};
    EXPECT_TRUE(i2c.read(0x50U, rx, 2U).isOk());
    EXPECT_EQ(rx[0], 0xAB);
    EXPECT_EQ(rx[1], 0xAB);

    EXPECT_EQ(i2c.writeRead(0x50U, tx, 1U, rx, 2U).error(), modern_stm32::Error::Unsupported);
}

TEST(Logger, WritesPrefixedLine)
{
    UartSink sink;
    modern_stm32::Uart uart(&sink, &sinkTransmit, &sinkReceive);
    modern_stm32::Logger logger(uart, modern_stm32::LogLevel::Info);

    EXPECT_TRUE(logger.info("System started").isOk());
    EXPECT_EQ(sink.data, "[INFO] System started\r\n");
}

TEST(Logger, FiltersBelowMinimumLevel)
{
    UartSink sink;
    modern_stm32::Uart uart(&sink, &sinkTransmit, &sinkReceive);
    modern_stm32::Logger logger(uart, modern_stm32::LogLevel::Warn);

    EXPECT_TRUE(logger.info("ignored").isOk());
    EXPECT_TRUE(logger.debug("ignored too").isOk());
    EXPECT_TRUE(sink.data.empty());

    EXPECT_TRUE(logger.error("failure").isOk());
    EXPECT_EQ(sink.data, "[ERROR] failure\r\n");
}

TEST(Logger, CompileTimeLevelSwitch)
{
    EXPECT_TRUE(modern_stm32::Logger::enabled(modern_stm32::LogLevel::Error));
    EXPECT_TRUE(modern_stm32::Logger::enabled(modern_stm32::LogLevel::Warn));
}

namespace {

struct AsyncContext
{
    std::size_t startedLength{0};
    bool abortCalled{false};
    int txCompleted{0};
    int rxCompleted{0};
};

modern_stm32::ErrorInfo asyncStartTx(void* handle, const modern_stm32::UartAsync::Byte*,
                               std::size_t length) noexcept
{
    static_cast<AsyncContext*>(handle)->startedLength = length;
    return modern_stm32::ErrorInfo{};
}

modern_stm32::ErrorInfo asyncStartRx(void* handle, modern_stm32::UartAsync::Byte*,
                               std::size_t length) noexcept
{
    static_cast<AsyncContext*>(handle)->startedLength = length;
    return modern_stm32::ErrorInfo{};
}

modern_stm32::ErrorInfo asyncAbort(void* handle) noexcept
{
    static_cast<AsyncContext*>(handle)->abortCalled = true;
    return modern_stm32::ErrorInfo{};
}

void asyncTxDone(void* context)
{
    ++static_cast<AsyncContext*>(context)->txCompleted;
}

void asyncRxDone(void* context)
{
    ++static_cast<AsyncContext*>(context)->rxCompleted;
}

}

TEST(UartAsync, TransmitIsNonBlockingAndCompletes)
{
    AsyncContext context;
    modern_stm32::UartAsync uart(&context, &asyncStartTx, &asyncStartRx, &asyncAbort);
    uart.onTransmitComplete(&asyncTxDone, &context);

    const modern_stm32::UartAsync::Byte data[3]{1, 2, 3};
    EXPECT_TRUE(uart.transmit(data, 3U).isOk());
    EXPECT_TRUE(uart.transmitting());
    EXPECT_EQ(context.startedLength, 3U);
    EXPECT_EQ(context.txCompleted, 0);

    EXPECT_EQ(uart.transmit(data, 3U).error(), modern_stm32::Error::Busy);

    uart.handleTransmitComplete();
    EXPECT_FALSE(uart.transmitting());
    EXPECT_EQ(context.txCompleted, 1);
}

TEST(UartAsync, ReceiveCompletesAndAbortResetsState)
{
    AsyncContext context;
    modern_stm32::UartAsync uart(&context, &asyncStartTx, &asyncStartRx, &asyncAbort);
    uart.onReceiveComplete(&asyncRxDone, &context);

    modern_stm32::UartAsync::Byte buffer[2]{};
    EXPECT_TRUE(uart.receive(buffer, 2U).isOk());
    EXPECT_TRUE(uart.receiving());

    uart.handleReceiveComplete();
    EXPECT_FALSE(uart.receiving());
    EXPECT_EQ(context.rxCompleted, 1);

    EXPECT_TRUE(uart.receive(buffer, 2U).isOk());
    EXPECT_TRUE(uart.abort().isOk());
    EXPECT_TRUE(context.abortCalled);
    EXPECT_FALSE(uart.receiving());
}

TEST(UartAsync, RejectsInvalidArguments)
{
    modern_stm32::UartAsync uart(nullptr, nullptr, nullptr, nullptr);
    const modern_stm32::UartAsync::Byte data[1]{0};
    EXPECT_EQ(uart.transmit(data, 1U).error(), modern_stm32::Error::NotInitialized);
    EXPECT_EQ(uart.receive(nullptr, 1U).error(), modern_stm32::Error::NotInitialized);
    EXPECT_EQ(uart.abort().error(), modern_stm32::Error::Unsupported);

    AsyncContext context;
    modern_stm32::UartAsync valid(&context, &asyncStartTx, &asyncStartRx, &asyncAbort);
    EXPECT_EQ(valid.transmit(nullptr, 1U).error(), modern_stm32::Error::InvalidArgument);
}

}
