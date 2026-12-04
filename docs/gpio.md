# GPIO, AFIO and EXTI

This page lists the GPIO APIs of the library and the families that have them.

## API per family

| API | Header | CH32V00X | CH32V20X | CH32V30X |
|---|---|---|---|---|
| `hw::GpioPin` | `peripherals/GpioPin.h` | yes | yes | yes |
| `hw::FastPin` | `peripherals/FastPin.h` | yes (pins 0 to 7) | yes | yes |
| `Exti` (`TriggerEdge`, `Port`, `setPortForExtiLine()`, `configureExtiInterrupt()`, `isInterruptPending()`, ...) | `peripherals/Exti.h` | yes (lines 0 to 7) | yes | yes |
| `GpioInterrupt` | `utils/GpioInterrupt.h` | yes (pins 0 to 7) | yes | yes |
| `hw::Afio` | `Afio.h` | yes (other functions) | yes | yes |

## GpioPin and FastPin

Each pin has one 4-bit field in `CFGLR`
(pins 0 to 7) or `CFGHR` (pins 8 to 15). The encoding is in
`peripherals/GpioConfig.h`. CH32V00X ports have pins 0 to 7 only.

All families have the same EXTI registers. The shared `Exti` code is in
`src/peripherals/Exti.cpp`, and `GpioInterrupt` is in
`src/utils/GpioInterrupt.cpp`. The AFIO registers are different:

- CH32V20X and CH32V30X have the same AFIO registers. Their `Afio` code and
  the port routing of `Exti` are in `src/families/ch32v20x-v30x/`.
- CH32V00X has one `AFIO_EXTICR` register and one `AFIO_PCFR1` register. Its
  `Afio` code and the port routing of `Exti` are in `src/families/ch32v00x/`.

## Afio (CH32V20X and CH32V30X)

`hw::Afio` selects the remapped pin sets in `AFIO_PCFR1` and `AFIO_PCFR2`. All
functions turn on the AFIO clock. The functions are `remapSpi1()`,
`remapSpi3()`, `remapI2c1()`, `remapUsart1()`, `remapUsart2()`,
`remapUsart3()`, `remapTim2()`, `remapTim3()` and `remapUsart7()`. Use
`setRemap()` for other fields of `AFIO_PCFR1`, and `setRemap2()` for other
fields of `AFIO_PCFR2`.

The CH32V20X device header has no `AFIO_PCFR1_SPI3_REMAP` and no
`AFIO_PCFR2_USART7_REMAP`. Thus `remapSpi3()` and `remapUsart7()` do not
exist on CH32V20X.

`setSwjConfig()` sets the debug port. `SwjConfig::Disabled` turns SWD off and
frees PA13 and PA14. A debugger cannot connect then. The chip has no JTAG port:
PA15, PB3 and PB4 are GPIO after reset.

`remapUsart1()` does not change `AFIO_PCFR2.USART1_RM1` (reset value 0). The
CH32V30X has more USART1 pin sets than the two that this function selects.

## Afio (CH32V00X)

`hw::Afio` of CH32V00X has `setSwjConfig()`, `setRemap()` and
`remapUsart1()`. All functions turn on the AFIO clock. Use `setRemap()` with
the `AFIO_PCFR1_*` macros of the device header for the other fields.

`setSwjConfig()` sets the debug port. `SwjConfig::Disabled` turns SWD off and
frees PD1. A debugger cannot connect then.

The `AFIO_PCFR1` fields of CH32V003 are different from the fields of CH32V002
and CH32V006. `remapUsart1()` takes a `Usart1Remap` value. The value names
the TX and RX pins, for example `TxPC0RxPC1`. CH32V003 has 4 USART1 pin sets.
CH32V002 and CH32V006 have 10 pin sets. `TxPC0RxPC1` and `TxPD0RxPD1` exist on
all three chips. Some pin sets use PD1. PD1 is also SWIO, the debug pin.

## Exti

`Exti::gpioLineCount` gives the number of GPIO lines. CH32V20X and CH32V30X
have the GPIO lines 0 to 15. CH32V00X has the GPIO lines 0 to 7. The other
lines (PVD, AWU, RTC alarm, USB wake-up, Ethernet wake-up) have no name yet.

`getPortFromGPIO()` returns only the ports of the chip. CH32V20X has no
port E. CH32V003 has no port B.

## GpioInterrupt

`GpioInterrupt::connectHandler()` does these steps for a pin:

1. It routes the line to the port in `AFIO_EXTICRx` (`AFIO_EXTICR` on CH32V00X).
2. It sets the trigger edge.
3. It connects the handler to the interrupt of the line.
4. It turns on the interrupt of the line in the EXTI and the PFIC.

Your code must configure the pin as an input and turn on the GPIO port clock.
The function does not do this.

Two pins with the same number on different ports share one EXTI line. The
second `connectHandler()` call returns `false`. On CH32V20X and CH32V30X, the
lines 5 to 9 share one interrupt, and so do the lines 10 to 15. On CH32V00X,
the lines 0 to 7 share the interrupt `EXTI7_0`. The dispatch code calls the
handler of each line that has a flag.

The dispatch code clears the EXTI flag before it calls the handler. An edge
during the handler stays pending. The dispatch code does not clear the flag
of a masked line, so code can poll that line with `isInterruptPending()`.
`GpioInterrupt` does not clear the PFIC pending bit. On a shared vector, an edge on another line can set that bit at
any time. A clear can lose that request.

The handler runs in the interrupt. Keep it short.
