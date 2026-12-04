# ADC calibration on CH32V002 and CH32V006

The CH32V002 and the CH32V006 have an internal calibration voltage (Vcal)
on channel 10. ADC (analog-to-digital converter) channel 10 measures this
voltage. Read channel 10 to get the calibration value. Use this value to
correct the other readings in software.

The CH32V003 has its calibration voltage on channel 9 (`Channel::Vcal`).
The steps below apply to CH32V002 and CH32V006 only.

## Steps

1. Read channel 10 (`Channel::Vcal`) at start-up. Store the value.
2. Read your input channel, for example channel 0 on pin PA2.
3. Correct the reading: `corrected = reading x V_ref / reading_Vcal`. `V_ref`
   is the reference voltage of Vcal. This formula is not confirmed. Check it
   against the reference manual before use.

The value depends on VDD (supply voltage). The exact relation is not confirmed.

## Driver functions

- `Adc::calibrate()` does not use Vcal. The CH32V002 and the CH32V006 have
  no calibration bits, so the function only powers the ADC on (see
  [ADC of the CH32V00X](#adc-of-the-ch32v00x)).
- `Adc::setCalibrationVoltage()` selects the calibration voltage. Its two
  values are `Half` and `ThreeQuarters`. The meaning of each value is not
  confirmed in this document.

# Common ADC API

These functions have the same name and the same job on all families. An
example can use them without a family test:

| Function | Job |
|---|---|
| `Adc::enableClock()`, `Adc::disableClock()`, `Adc::reset()` | Static. Turn the bus clock of ADC1 on or off, or reset ADC1. |
| `Adc::configureClock()` | Static. Sets the smallest ADC clock divider that keeps the ADC clock at or below `Adc::maxClockHz`. Returns the ADC clock in Hz. |
| `enable()`, `disable()` | Power the ADC on or off. `enable()` waits for the start-up time. It does nothing when the ADC is on, because a second write of ADON starts a conversion. |
| `calibrate()` | Runs the calibration. Returns false when the calibration does not end. |
| `enableInternalChannels()` | Connects Vrefint. Call it after `calibrate()`. |
| `setSamplingTime()` | Sets the sample time of one channel. |
| `convert(channel, value)` | One blocking conversion with the software trigger. Returns false when the ADC is off or the conversion does not end. |

`Channel` is an unscoped enumeration on all families. `Adc::Vrefint` and
`Adc::Channel::Vrefint` both work. The `SamplingCycles` names and the result
width are different for each family.

# ADC of the CH32V00X

The CH32V003 has a 10-bit ADC (`Adc_V003.h`). The CH32V002 and the CH32V006
have a 12-bit ADC (`Adc_V00x.h`). Each chip has one ADC, ADC1, with 8
external channels. Vrefint is channel 8. The ADC clock comes from HCLK
through the ADCPRE field of `RCC_CFGR0` (`ClockDivider`, /2 to /128).

The common functions do these steps on CH32V00X:

- `configureClock()`: `Adc::maxClockHz` is 6 MHz on CH32V003. The CH32V003
  data sheet allows 6 MHz at VDD 2.8 V or more, 12 MHz at 3.2 V or more and
  24 MHz at 4.5 V or more. At 48 MHz HCLK, the function selects /8.
  On CH32V002 and CH32V006, `Adc::maxClockHz` is 16 MHz. The ADC starts in
  low power mode (`ADC_CTLR3.ADC_LP` = 1). In this mode the sampling rate
  must stay at or below 1 MHz. At 16 MHz, the shortest conversion
  (3.5 + 12.5 cycles) gives 1 MHz. At 48 MHz HCLK, the function selects /4.
  For a faster ADC clock, call `setClockDivider()`.
- `enable()` waits for at least 7 us at 48 MHz HCLK (tSTAB of CH32V003).
- `calibrate()` powers the ADC on when it is off. On CH32V003, it uses the
  RSTCAL and CAL bits. The CH32V002 and the CH32V006 have no calibration
  bits, so `calibrate()` only powers the ADC on and returns true.
- `enableInternalChannels()` and `disableInternalChannels()` do nothing.
  Vrefint is always connected on CH32V00X.
- `reset()` is static now. The call `adc.reset()` still works.

The CH32V00X class also has `setCalibrationVoltage()` and the injected
trigger, which the CH32V20X and CH32V30X class does not have.

# ADC of the CH32V20X and CH32V30X

The CH32V208 and the CH32V307 have the same ADC registers. The driver is in
`src/families/ch32v20x-v30x/`. Each chip has two ADCs, ADC1 and ADC2. Each has 16 external channels
(channel 0 to 15) and a 12-bit result. ADC1 also has two internal channels:
the temperature sensor on channel 16 and Vrefint (internal reference
voltage) on channel 17. Include `<Adc.h>`.

The class has `Channel` (`PA0`, `PB0`, `TempSensor`, `Vrefint`),
`SamplingCycles::Cycles239_5` and the common functions. For sequences and
DMA, it has `configureRegularChannel()`, `start()`, `value()` and the
trigger and interrupt functions.

## Differences from CH32V00X

- `enableClock()`, `disableClock()` and `reset()` take the ADC as an
  optional argument. The default is ADC1. Use `Adc::enableClock(ADC2)` for
  ADC2.
- `configureClock()` sets the smallest PCLK2 divider (2, 4, 6 or 8) that
  keeps the ADC clock at or below 14 MHz. It returns the ADC clock in Hz.
  The start-up code of this library does not divide APB2. At a 144 MHz
  system clock, PCLK2 is 144 MHz. Then even /8 gives 18 MHz, which is too
  fast. Set the APB2 prescaler (`RCC_CFGR0` PPRE2) to 2 before you start
  the USART. Then `configureClock()` selects /6, which gives 12 MHz. The
  `Usart` driver reads the prescaler, so the baud rate stays right. On
  CH32V208, the start-up clock is 48 MHz, so `configureClock()` selects /4
  (12 MHz).
- `calibrate()` returns false when the ADC is off. It does not power the
  ADC on. Call `enable()` first.
- `enableInternalChannels()` sets TSVREFE. It turns on the temperature
  sensor and Vrefint.
- There is no `readSupplyMillivolts()`.
- There is no `setCalibrationVoltage()` and no injected trigger.
- On CH32V20X, `RegularTrigger::EXTI11_TIM8_TRGO` selects EXTI line 11
  only. CH32V20X has no TIM8.

## Steps

1. Set PPRE2 to 2 (`RCC->CFGR0`) before you initialize USART1. Call
   `Adc::enableClock()` and `Adc::configureClock()`.
2. Make an object: `Adc adc(ADC1);`. Call `setSamplingTime()` for each
   channel. Vrefint and the temperature sensor need at least 17.1 us.
3. Call `enable()`, then `calibrate()`. `calibrate()` blocks until the
   calibration ends.
4. Call `enableInternalChannels()` if you use channel 16 or 17. Do it after
   `calibrate()`: with TSVREFE set, the input buffer stays on and the
   calibration offset is wrong for the external channels. Wait for the
   start-up time.
5. For one conversion, call `convert(channel, value)`. It returns false if
   the conversion does not end.
6. For a sequence or for DMA, call `configureRegularChannel(0, channel)`
   and `setRegularConversionTrigger(RegularTrigger::SWSTART)`. Call
   `start()`. Wait for `isConversionComplete()`. Read `value()`.

The `adc-dma` example of ch32v00x-examples uses the driver. The host test
checks the register values, `configureClock()` and the refusal of
`calibrate()` on an ADC that is off.
