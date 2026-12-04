#pragma once

#include <stdint.h>
#include <wch_device.h>

// Alternate-function remap and debug port of CH32V00X. A peripheral has a
// default pin set and one or more remapped pin sets, selected in AFIO_PCFR1.
// All functions enable the AFIO clock themselves.
//
// The PCFR1 fields of CH32V003 differ from the fields of CH32V002 and
// CH32V006 (CH32V003 RM and CH32V00X RM). Use setRemap() with the
// AFIO_PCFR1_* macros of the device header for the fields that have no
// function here.

namespace hw::Afio {

// Debug port (AFIO_PCFR1.SWCFG).
enum class SwjConfig : uint32_t {
   // SWD (SDI) on PD1 (reset state).
   SwdOnly = 0,
   // SWD off. PD1 is GPIO. A debugger cannot connect any more.
   Disabled = 4ul << 24,
};

void setSwjConfig(SwjConfig config);

/**
 * @brief Writes remap bits in AFIO_PCFR1.
 * @param mask the remap field(s) to change, e.g. AFIO_PCFR1_SPI1_REMAP.
 *        Must not include the SWCFG field (bits 26:24); use setSwjConfig().
 * @param value the new field value(s), within mask.
 */
void setRemap(uint32_t mask, uint32_t value);

// USART1 pin sets. Each name gives TX and RX. The value is the
// USART1_RM field in AFIO_PCFR1.
#if defined(CH32V003)
// CH32V003: USART1_RM is bit 2 (low bit) and bit 21 (high bit).
enum class Usart1Remap : uint32_t {
   // TX/RX on PD5/PD6
   Default = 0,
   // TX/RX on PD0/PD1. PD1 is also SWIO, the debug pin.
   TxPD0RxPD1 = 1ul << 2,
   // TX/RX on PD6/PD5
   TxPD6RxPD5 = 1ul << 21,
   // TX/RX on PC0/PC1
   TxPC0RxPC1 = (1ul << 21) | (1ul << 2),
};
constexpr uint32_t usart1RemapMask = (1ul << 21) | (1ul << 2);
#else
// CH32V002 and CH32V006: USART1_RM is bits 9:6. Some pins do not exist in
// the small packages.
enum class Usart1Remap : uint32_t {
   // TX/RX on PD5/PD6
   Default = 0,
   // TX/RX on PD6/PD5
   TxPD6RxPD5 = 1ul << 6,
   // TX/RX on PD0/PD1
   TxPD0RxPD1 = 2ul << 6,
   // TX/RX on PC0/PC1
   TxPC0RxPC1 = 3ul << 6,
   // TX/RX on PD1/PB3. PD1 is also SWIO, the debug pin.
   TxPD1RxPB3 = 4ul << 6,
   // TX/RX on PB3/PD1. PD1 is also SWIO, the debug pin.
   TxPB3RxPD1 = 5ul << 6,
   // TX/RX on PC5/PC6
   TxPC5RxPC6 = 6ul << 6,
   // TX/RX on PB5/PB6
   TxPB5RxPB6 = 7ul << 6,
   // TX/RX on PA0/PA1
   TxPA0RxPA1 = 8ul << 6,
   // TX/RX on PA0/PC4
   TxPA0RxPC4 = 9ul << 6,
};
constexpr uint32_t usart1RemapMask = 0xFul << 6;
#endif

// TxPC0RxPC1 is the same pin set on all chips of the family.
inline void remapUsart1(Usart1Remap remap) {
   setRemap(usart1RemapMask, static_cast<uint32_t>(remap));
}

} // namespace hw::Afio
