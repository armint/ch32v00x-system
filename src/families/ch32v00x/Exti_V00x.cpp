#include "peripherals/Exti.h"

#include "utils/Interrupt.h"

namespace Exti {

void setPortForExtiLine(uint8_t line, Port port) {
   if(line >= gpioLineCount || port == Port::Undefined) {
      return;
   }
   // The AFIO clock must run before the first EXTICR access.
   RCC->APB2PCENR |= RCC_AFIOEN;
   (void)RCC->APB2PCENR;
   const uint8_t shift = line * 2U; // 2 bits per line
   Interrupt::CriticalSection cs;
   AFIO->EXTICR = (AFIO->EXTICR & ~(0x3UL << shift)) | (static_cast<uint32_t>(port) << shift);
}

} // namespace Exti
