#include "peripherals/Exti.h"

#include "utils/Interrupt.h"

namespace Exti {

void setPortForExtiLine(uint8_t line, Port port) {
   // Without this guard the register index below runs past EXTICR[3].
   if(line >= gpioLineCount || port == Port::Undefined) {
      return;
   }
   // The AFIO clock must run before the first EXTICR access.
   RCC->APB2PCENR |= RCC_AFIOEN;
   (void)RCC->APB2PCENR;
   const uint8_t shift = (line & 0x3U) * 4U; // 4 bits per line
   volatile uint32_t &reg = AFIO->EXTICR[line >> 2];
   Interrupt::CriticalSection cs;
   reg = (reg & ~(0xFUL << shift)) | (static_cast<uint32_t>(port) << shift);
}

} // namespace Exti
