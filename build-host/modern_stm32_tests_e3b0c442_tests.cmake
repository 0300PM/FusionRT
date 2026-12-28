add_test([=[EventQueue.InitiallyEmpty]=]  C:/Users/anysz/Documents/GitHub/FusionRT/build-host/modern_stm32_tests.exe [==[--gtest_filter=EventQueue.InitiallyEmpty]==] --gtest_also_run_disabled_tests)
set_tests_properties([=[EventQueue.InitiallyEmpty]=]
  PROPERTIES
    
    DEF_SOURCE_LINE [==[C:/Users/anysz/Documents/GitHub/FusionRT/tests/host/test_core.cpp:27]==]
    WORKING_DIRECTORY [==[C:/Users/anysz/Documents/GitHub/FusionRT/build-host]==]
    SKIP_REGULAR_EXPRESSION [==[\[  SKIPPED \]]==]
    
)
add_test([=[EventQueue.PushIncreasesSize]=]  C:/Users/anysz/Documents/GitHub/FusionRT/build-host/modern_stm32_tests.exe [==[--gtest_filter=EventQueue.PushIncreasesSize]==] --gtest_also_run_disabled_tests)
set_tests_properties([=[EventQueue.PushIncreasesSize]=]
  PROPERTIES
    
    DEF_SOURCE_LINE [==[C:/Users/anysz/Documents/GitHub/FusionRT/tests/host/test_core.cpp:34]==]
    WORKING_DIRECTORY [==[C:/Users/anysz/Documents/GitHub/FusionRT/build-host]==]
    SKIP_REGULAR_EXPRESSION [==[\[  SKIPPED \]]==]
    
)
add_test([=[EventQueue.ReportsFull]=]  C:/Users/anysz/Documents/GitHub/FusionRT/build-host/modern_stm32_tests.exe [==[--gtest_filter=EventQueue.ReportsFull]==] --gtest_also_run_disabled_tests)
set_tests_properties([=[EventQueue.ReportsFull]=]
  PROPERTIES
    
    DEF_SOURCE_LINE [==[C:/Users/anysz/Documents/GitHub/FusionRT/tests/host/test_core.cpp:41]==]
    WORKING_DIRECTORY [==[C:/Users/anysz/Documents/GitHub/FusionRT/build-host]==]
    SKIP_REGULAR_EXPRESSION [==[\[  SKIPPED \]]==]
    
)
add_test([=[EventQueue.PopReturnsFifoOrder]=]  C:/Users/anysz/Documents/GitHub/FusionRT/build-host/modern_stm32_tests.exe [==[--gtest_filter=EventQueue.PopReturnsFifoOrder]==] --gtest_also_run_disabled_tests)
set_tests_properties([=[EventQueue.PopReturnsFifoOrder]=]
  PROPERTIES
    
    DEF_SOURCE_LINE [==[C:/Users/anysz/Documents/GitHub/FusionRT/tests/host/test_core.cpp:54]==]
    WORKING_DIRECTORY [==[C:/Users/anysz/Documents/GitHub/FusionRT/build-host]==]
    SKIP_REGULAR_EXPRESSION [==[\[  SKIPPED \]]==]
    
)
add_test([=[EventQueue.ProcessDrainsQueue]=]  C:/Users/anysz/Documents/GitHub/FusionRT/build-host/modern_stm32_tests.exe [==[--gtest_filter=EventQueue.ProcessDrainsQueue]==] --gtest_also_run_disabled_tests)
set_tests_properties([=[EventQueue.ProcessDrainsQueue]=]
  PROPERTIES
    
    DEF_SOURCE_LINE [==[C:/Users/anysz/Documents/GitHub/FusionRT/tests/host/test_core.cpp:69]==]
    WORKING_DIRECTORY [==[C:/Users/anysz/Documents/GitHub/FusionRT/build-host]==]
    SKIP_REGULAR_EXPRESSION [==[\[  SKIPPED \]]==]
    
)
add_test([=[Result.OkAndError]=]  C:/Users/anysz/Documents/GitHub/FusionRT/build-host/modern_stm32_tests.exe [==[--gtest_filter=Result.OkAndError]==] --gtest_also_run_disabled_tests)
set_tests_properties([=[Result.OkAndError]=]
  PROPERTIES
    
    DEF_SOURCE_LINE [==[C:/Users/anysz/Documents/GitHub/FusionRT/tests/host/test_core.cpp:88]==]
    WORKING_DIRECTORY [==[C:/Users/anysz/Documents/GitHub/FusionRT/build-host]==]
    SKIP_REGULAR_EXPRESSION [==[\[  SKIPPED \]]==]
    
)
add_test([=[Types.TickWrapAround]=]  C:/Users/anysz/Documents/GitHub/FusionRT/build-host/modern_stm32_tests.exe [==[--gtest_filter=Types.TickWrapAround]==] --gtest_also_run_disabled_tests)
set_tests_properties([=[Types.TickWrapAround]=]
  PROPERTIES
    
    DEF_SOURCE_LINE [==[C:/Users/anysz/Documents/GitHub/FusionRT/tests/host/test_core.cpp:101]==]
    WORKING_DIRECTORY [==[C:/Users/anysz/Documents/GitHub/FusionRT/build-host]==]
    SKIP_REGULAR_EXPRESSION [==[\[  SKIPPED \]]==]
    
)
add_test([=[Scheduler.RunsTaskWhenDue]=]  C:/Users/anysz/Documents/GitHub/FusionRT/build-host/modern_stm32_tests.exe [==[--gtest_filter=Scheduler.RunsTaskWhenDue]==] --gtest_also_run_disabled_tests)
set_tests_properties([=[Scheduler.RunsTaskWhenDue]=]
  PROPERTIES
    
    DEF_SOURCE_LINE [==[C:/Users/anysz/Documents/GitHub/FusionRT/tests/host/test_core.cpp:116]==]
    WORKING_DIRECTORY [==[C:/Users/anysz/Documents/GitHub/FusionRT/build-host]==]
    SKIP_REGULAR_EXPRESSION [==[\[  SKIPPED \]]==]
    
)
add_test([=[Scheduler.RejectsInvalidAndRemovesTask]=]  C:/Users/anysz/Documents/GitHub/FusionRT/build-host/modern_stm32_tests.exe [==[--gtest_filter=Scheduler.RejectsInvalidAndRemovesTask]==] --gtest_also_run_disabled_tests)
set_tests_properties([=[Scheduler.RejectsInvalidAndRemovesTask]=]
  PROPERTIES
    
    DEF_SOURCE_LINE [==[C:/Users/anysz/Documents/GitHub/FusionRT/tests/host/test_core.cpp:136]==]
    WORKING_DIRECTORY [==[C:/Users/anysz/Documents/GitHub/FusionRT/build-host]==]
    SKIP_REGULAR_EXPRESSION [==[\[  SKIPPED \]]==]
    
)
add_test([=[Time.MillisDelayAndElapsed]=]  C:/Users/anysz/Documents/GitHub/FusionRT/build-host/modern_stm32_tests.exe [==[--gtest_filter=Time.MillisDelayAndElapsed]==] --gtest_also_run_disabled_tests)
set_tests_properties([=[Time.MillisDelayAndElapsed]=]
  PROPERTIES
    
    DEF_SOURCE_LINE [==[C:/Users/anysz/Documents/GitHub/FusionRT/tests/host/test_core.cpp:150]==]
    WORKING_DIRECTORY [==[C:/Users/anysz/Documents/GitHub/FusionRT/build-host]==]
    SKIP_REGULAR_EXPRESSION [==[\[  SKIPPED \]]==]
    
)
add_test([=[Gpio.ConfigureWriteToggleRead]=]  C:/Users/anysz/Documents/GitHub/FusionRT/build-host/modern_stm32_tests.exe [==[--gtest_filter=Gpio.ConfigureWriteToggleRead]==] --gtest_also_run_disabled_tests)
set_tests_properties([=[Gpio.ConfigureWriteToggleRead]=]
  PROPERTIES
    
    DEF_SOURCE_LINE [==[C:/Users/anysz/Documents/GitHub/FusionRT/tests/host/test_core.cpp:167]==]
    WORKING_DIRECTORY [==[C:/Users/anysz/Documents/GitHub/FusionRT/build-host]==]
    SKIP_REGULAR_EXPRESSION [==[\[  SKIPPED \]]==]
    
)
add_test([=[Gpio.RejectsInvalidPort]=]  C:/Users/anysz/Documents/GitHub/FusionRT/build-host/modern_stm32_tests.exe [==[--gtest_filter=Gpio.RejectsInvalidPort]==] --gtest_also_run_disabled_tests)
set_tests_properties([=[Gpio.RejectsInvalidPort]=]
  PROPERTIES
    
    DEF_SOURCE_LINE [==[C:/Users/anysz/Documents/GitHub/FusionRT/tests/host/test_core.cpp:181]==]
    WORKING_DIRECTORY [==[C:/Users/anysz/Documents/GitHub/FusionRT/build-host]==]
    SKIP_REGULAR_EXPRESSION [==[\[  SKIPPED \]]==]
    
)
add_test([=[Gpio.FromConfiguredKeepsPin]=]  C:/Users/anysz/Documents/GitHub/FusionRT/build-host/modern_stm32_tests.exe [==[--gtest_filter=Gpio.FromConfiguredKeepsPin]==] --gtest_also_run_disabled_tests)
set_tests_properties([=[Gpio.FromConfiguredKeepsPin]=]
  PROPERTIES
    
    DEF_SOURCE_LINE [==[C:/Users/anysz/Documents/GitHub/FusionRT/tests/host/test_core.cpp:188]==]
    WORKING_DIRECTORY [==[C:/Users/anysz/Documents/GitHub/FusionRT/build-host]==]
    SKIP_REGULAR_EXPRESSION [==[\[  SKIPPED \]]==]
    
)
add_test([=[GpioOutput.SetClearToggle]=]  C:/Users/anysz/Documents/GitHub/FusionRT/build-host/modern_stm32_tests.exe [==[--gtest_filter=GpioOutput.SetClearToggle]==] --gtest_also_run_disabled_tests)
set_tests_properties([=[GpioOutput.SetClearToggle]=]
  PROPERTIES
    
    DEF_SOURCE_LINE [==[C:/Users/anysz/Documents/GitHub/FusionRT/tests/host/test_core.cpp:198]==]
    WORKING_DIRECTORY [==[C:/Users/anysz/Documents/GitHub/FusionRT/build-host]==]
    SKIP_REGULAR_EXPRESSION [==[\[  SKIPPED \]]==]
    
)
add_test([=[Uart.SendsTextWithTimeout]=]  C:/Users/anysz/Documents/GitHub/FusionRT/build-host/modern_stm32_tests.exe [==[--gtest_filter=Uart.SendsTextWithTimeout]==] --gtest_also_run_disabled_tests)
set_tests_properties([=[Uart.SendsTextWithTimeout]=]
  PROPERTIES
    
    DEF_SOURCE_LINE [==[C:/Users/anysz/Documents/GitHub/FusionRT/tests/host/test_core.cpp:254]==]
    WORKING_DIRECTORY [==[C:/Users/anysz/Documents/GitHub/FusionRT/build-host]==]
    SKIP_REGULAR_EXPRESSION [==[\[  SKIPPED \]]==]
    
)
add_test([=[Uart.PreservesNativeHalError]=]  C:/Users/anysz/Documents/GitHub/FusionRT/build-host/modern_stm32_tests.exe [==[--gtest_filter=Uart.PreservesNativeHalError]==] --gtest_also_run_disabled_tests)
set_tests_properties([=[Uart.PreservesNativeHalError]=]
  PROPERTIES
    
    DEF_SOURCE_LINE [==[C:/Users/anysz/Documents/GitHub/FusionRT/tests/host/test_core.cpp:265]==]
    WORKING_DIRECTORY [==[C:/Users/anysz/Documents/GitHub/FusionRT/build-host]==]
    SKIP_REGULAR_EXPRESSION [==[\[  SKIPPED \]]==]
    
)
add_test([=[Uart.RejectsNullTransmitter]=]  C:/Users/anysz/Documents/GitHub/FusionRT/build-host/modern_stm32_tests.exe [==[--gtest_filter=Uart.RejectsNullTransmitter]==] --gtest_also_run_disabled_tests)
set_tests_properties([=[Uart.RejectsNullTransmitter]=]
  PROPERTIES
    
    DEF_SOURCE_LINE [==[C:/Users/anysz/Documents/GitHub/FusionRT/tests/host/test_core.cpp:277]==]
    WORKING_DIRECTORY [==[C:/Users/anysz/Documents/GitHub/FusionRT/build-host]==]
    SKIP_REGULAR_EXPRESSION [==[\[  SKIPPED \]]==]
    
)
add_test([=[Uart.ReceivesBlockingBuffer]=]  C:/Users/anysz/Documents/GitHub/FusionRT/build-host/modern_stm32_tests.exe [==[--gtest_filter=Uart.ReceivesBlockingBuffer]==] --gtest_also_run_disabled_tests)
set_tests_properties([=[Uart.ReceivesBlockingBuffer]=]
  PROPERTIES
    
    DEF_SOURCE_LINE [==[C:/Users/anysz/Documents/GitHub/FusionRT/tests/host/test_core.cpp:285]==]
    WORKING_DIRECTORY [==[C:/Users/anysz/Documents/GitHub/FusionRT/build-host]==]
    SKIP_REGULAR_EXPRESSION [==[\[  SKIPPED \]]==]
    
)
add_test([=[Uart.ReadsLineWithStaticBuffer]=]  C:/Users/anysz/Documents/GitHub/FusionRT/build-host/modern_stm32_tests.exe [==[--gtest_filter=Uart.ReadsLineWithStaticBuffer]==] --gtest_also_run_disabled_tests)
set_tests_properties([=[Uart.ReadsLineWithStaticBuffer]=]
  PROPERTIES
    
    DEF_SOURCE_LINE [==[C:/Users/anysz/Documents/GitHub/FusionRT/tests/host/test_core.cpp:297]==]
    WORKING_DIRECTORY [==[C:/Users/anysz/Documents/GitHub/FusionRT/build-host]==]
    SKIP_REGULAR_EXPRESSION [==[\[  SKIPPED \]]==]
    
)
add_test([=[Spi.TransfersWithChipSelect]=]  C:/Users/anysz/Documents/GitHub/FusionRT/build-host/modern_stm32_tests.exe [==[--gtest_filter=Spi.TransfersWithChipSelect]==] --gtest_also_run_disabled_tests)
set_tests_properties([=[Spi.TransfersWithChipSelect]=]
  PROPERTIES
    
    DEF_SOURCE_LINE [==[C:/Users/anysz/Documents/GitHub/FusionRT/tests/host/test_core.cpp:310]==]
    WORKING_DIRECTORY [==[C:/Users/anysz/Documents/GitHub/FusionRT/build-host]==]
    SKIP_REGULAR_EXPRESSION [==[\[  SKIPPED \]]==]
    
)
add_test([=[Spi.RejectsMissingTransfer]=]  C:/Users/anysz/Documents/GitHub/FusionRT/build-host/modern_stm32_tests.exe [==[--gtest_filter=Spi.RejectsMissingTransfer]==] --gtest_also_run_disabled_tests)
set_tests_properties([=[Spi.RejectsMissingTransfer]=]
  PROPERTIES
    
    DEF_SOURCE_LINE [==[C:/Users/anysz/Documents/GitHub/FusionRT/tests/host/test_core.cpp:349]==]
    WORKING_DIRECTORY [==[C:/Users/anysz/Documents/GitHub/FusionRT/build-host]==]
    SKIP_REGULAR_EXPRESSION [==[\[  SKIPPED \]]==]
    
)
add_test([=[I2c.WriteReadAndErrors]=]  C:/Users/anysz/Documents/GitHub/FusionRT/build-host/modern_stm32_tests.exe [==[--gtest_filter=I2c.WriteReadAndErrors]==] --gtest_also_run_disabled_tests)
set_tests_properties([=[I2c.WriteReadAndErrors]=]
  PROPERTIES
    
    DEF_SOURCE_LINE [==[C:/Users/anysz/Documents/GitHub/FusionRT/tests/host/test_core.cpp:356]==]
    WORKING_DIRECTORY [==[C:/Users/anysz/Documents/GitHub/FusionRT/build-host]==]
    SKIP_REGULAR_EXPRESSION [==[\[  SKIPPED \]]==]
    
)
add_test([=[Logger.WritesPrefixedLine]=]  C:/Users/anysz/Documents/GitHub/FusionRT/build-host/modern_stm32_tests.exe [==[--gtest_filter=Logger.WritesPrefixedLine]==] --gtest_also_run_disabled_tests)
set_tests_properties([=[Logger.WritesPrefixedLine]=]
  PROPERTIES
    
    DEF_SOURCE_LINE [==[C:/Users/anysz/Documents/GitHub/FusionRT/tests/host/test_core.cpp:397]==]
    WORKING_DIRECTORY [==[C:/Users/anysz/Documents/GitHub/FusionRT/build-host]==]
    SKIP_REGULAR_EXPRESSION [==[\[  SKIPPED \]]==]
    
)
add_test([=[Logger.FiltersBelowMinimumLevel]=]  C:/Users/anysz/Documents/GitHub/FusionRT/build-host/modern_stm32_tests.exe [==[--gtest_filter=Logger.FiltersBelowMinimumLevel]==] --gtest_also_run_disabled_tests)
set_tests_properties([=[Logger.FiltersBelowMinimumLevel]=]
  PROPERTIES
    
    DEF_SOURCE_LINE [==[C:/Users/anysz/Documents/GitHub/FusionRT/tests/host/test_core.cpp:407]==]
    WORKING_DIRECTORY [==[C:/Users/anysz/Documents/GitHub/FusionRT/build-host]==]
    SKIP_REGULAR_EXPRESSION [==[\[  SKIPPED \]]==]
    
)
add_test([=[Logger.CompileTimeLevelSwitch]=]  C:/Users/anysz/Documents/GitHub/FusionRT/build-host/modern_stm32_tests.exe [==[--gtest_filter=Logger.CompileTimeLevelSwitch]==] --gtest_also_run_disabled_tests)
set_tests_properties([=[Logger.CompileTimeLevelSwitch]=]
  PROPERTIES
    
    DEF_SOURCE_LINE [==[C:/Users/anysz/Documents/GitHub/FusionRT/tests/host/test_core.cpp:421]==]
    WORKING_DIRECTORY [==[C:/Users/anysz/Documents/GitHub/FusionRT/build-host]==]
    SKIP_REGULAR_EXPRESSION [==[\[  SKIPPED \]]==]
    
)
add_test([=[UartAsync.TransmitIsNonBlockingAndCompletes]=]  C:/Users/anysz/Documents/GitHub/FusionRT/build-host/modern_stm32_tests.exe [==[--gtest_filter=UartAsync.TransmitIsNonBlockingAndCompletes]==] --gtest_also_run_disabled_tests)
set_tests_properties([=[UartAsync.TransmitIsNonBlockingAndCompletes]=]
  PROPERTIES
    
    DEF_SOURCE_LINE [==[C:/Users/anysz/Documents/GitHub/FusionRT/tests/host/test_core.cpp:469]==]
    WORKING_DIRECTORY [==[C:/Users/anysz/Documents/GitHub/FusionRT/build-host]==]
    SKIP_REGULAR_EXPRESSION [==[\[  SKIPPED \]]==]
    
)
add_test([=[UartAsync.ReceiveCompletesAndAbortResetsState]=]  C:/Users/anysz/Documents/GitHub/FusionRT/build-host/modern_stm32_tests.exe [==[--gtest_filter=UartAsync.ReceiveCompletesAndAbortResetsState]==] --gtest_also_run_disabled_tests)
set_tests_properties([=[UartAsync.ReceiveCompletesAndAbortResetsState]=]
  PROPERTIES
    
    DEF_SOURCE_LINE [==[C:/Users/anysz/Documents/GitHub/FusionRT/tests/host/test_core.cpp:488]==]
    WORKING_DIRECTORY [==[C:/Users/anysz/Documents/GitHub/FusionRT/build-host]==]
    SKIP_REGULAR_EXPRESSION [==[\[  SKIPPED \]]==]
    
)
add_test([=[UartAsync.RejectsInvalidArguments]=]  C:/Users/anysz/Documents/GitHub/FusionRT/build-host/modern_stm32_tests.exe [==[--gtest_filter=UartAsync.RejectsInvalidArguments]==] --gtest_also_run_disabled_tests)
set_tests_properties([=[UartAsync.RejectsInvalidArguments]=]
  PROPERTIES
    
    DEF_SOURCE_LINE [==[C:/Users/anysz/Documents/GitHub/FusionRT/tests/host/test_core.cpp:508]==]
    WORKING_DIRECTORY [==[C:/Users/anysz/Documents/GitHub/FusionRT/build-host]==]
    SKIP_REGULAR_EXPRESSION [==[\[  SKIPPED \]]==]
    
)
set(modern_stm32_tests_TESTS [==[EventQueue.InitiallyEmpty]==] [==[EventQueue.PushIncreasesSize]==] [==[EventQueue.ReportsFull]==] [==[EventQueue.PopReturnsFifoOrder]==] [==[EventQueue.ProcessDrainsQueue]==] [==[Result.OkAndError]==] [==[Types.TickWrapAround]==] [==[Scheduler.RunsTaskWhenDue]==] [==[Scheduler.RejectsInvalidAndRemovesTask]==] [==[Time.MillisDelayAndElapsed]==] [==[Gpio.ConfigureWriteToggleRead]==] [==[Gpio.RejectsInvalidPort]==] [==[Gpio.FromConfiguredKeepsPin]==] [==[GpioOutput.SetClearToggle]==] [==[Uart.SendsTextWithTimeout]==] [==[Uart.PreservesNativeHalError]==] [==[Uart.RejectsNullTransmitter]==] [==[Uart.ReceivesBlockingBuffer]==] [==[Uart.ReadsLineWithStaticBuffer]==] [==[Spi.TransfersWithChipSelect]==] [==[Spi.RejectsMissingTransfer]==] [==[I2c.WriteReadAndErrors]==] [==[Logger.WritesPrefixedLine]==] [==[Logger.FiltersBelowMinimumLevel]==] [==[Logger.CompileTimeLevelSwitch]==] [==[UartAsync.TransmitIsNonBlockingAndCompletes]==] [==[UartAsync.ReceiveCompletesAndAbortResetsState]==] [==[UartAsync.RejectsInvalidArguments]==])
