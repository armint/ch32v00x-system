#pragma once

#include "utils/Interrupt.h"

#include <stdint.h>
#include <wch_device.h>

// EXTI of all families, used by GpioInterrupt. The family header gives the
// GPIO part: Port, gpioLineCount, gpioIRQs, getPortFromGPIO() and
// setPortForExtiLine(). CH32V20X and CH32V30X have 16 GPIO lines,
// CH32V00X has 8. The lines above the GPIO lines (PVD, AWU, RTC alarm, ...)
// have no port routing and no name yet.
#if __has_include("Exti_V30x.h")
#include "Exti_V30x.h"
#else
#include "Exti_V00x.h"
#endif

namespace Exti {

enum class TriggerEdge : uint8_t { Disabled = 0, Rising = 1, Falling = 2, Both = 3 };

// Connects line (0 to gpioLineCount - 1) to the pin of that number on port.
// Enables the AFIO clock. A higher line or Port::Undefined does nothing.
void setPortForExtiLine(uint8_t line, Port port);

// One bit per line in mask.
void setTriggerEdge(uint32_t mask, TriggerEdge trigger);
TriggerEdge getTriggerEdge(uint32_t mask);

inline void setTriggerEdgeForLine(uint8_t line, TriggerEdge trigger) {
   setTriggerEdge(1UL << line, trigger);
}

inline TriggerEdge getTriggerEdgeForLine(uint8_t line) {
   return getTriggerEdge(1UL << line);
}

void configureExtiInterrupt(uint8_t line, Port port, TriggerEdge edge);

// INTENR and EVENR are shared by all lines, so each change is a
// read-modify-write in a critical section.
inline void enableInterruptMask(uint32_t mask) {
   Interrupt::CriticalSection cs;
   EXTI->INTENR |= mask;
}

inline void disableInterruptMask(uint32_t mask) {
   Interrupt::CriticalSection cs;
   EXTI->INTENR &= ~mask;
}

inline void enableEventMask(uint32_t mask) {
   Interrupt::CriticalSection cs;
   EXTI->EVENR |= mask;
}

inline void disableEventMask(uint32_t mask) {
   Interrupt::CriticalSection cs;
   EXTI->EVENR &= ~mask;
}

inline void enableInterrupt(uint8_t line) {
   enableInterruptMask(1UL << line);
}

inline void disableInterrupt(uint8_t line) {
   disableInterruptMask(1UL << line);
}

inline void enableEvent(uint8_t line) {
   enableEventMask(1UL << line);
}

inline void disableEvent(uint8_t line) {
   disableEventMask(1UL << line);
}

inline bool isInterruptMasked(uint8_t line) {
   return !(EXTI->INTENR & (1UL << line));
}

inline bool isInterruptPending(uint8_t line) {
   return EXTI->INTFR & (1UL << line);
}

// INTFR bits are write-1-to-clear: no read-modify-write.
inline void clearInterruptPending(uint8_t line) {
   EXTI->INTFR = (1UL << line);
}

constexpr IRQn_Type getExtiIRQnForGPIOLine(uint8_t line) {
   if(line >= gpioLineCount) {
      return static_cast<IRQn_Type>(-15); // undefined IRQn
   }
   return gpioIRQs[line];
}

} // namespace Exti
