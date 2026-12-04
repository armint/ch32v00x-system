#pragma once

#include <stdint.h>
#include <wch_device.h>

// The GPIO part of the EXTI of CH32V00X: 8 GPIO lines (pins 0 to 7), one
// AFIO_EXTICR register with 2 bits for each line, and one interrupt
// EXTI7_0 for all lines. peripherals/Exti.h includes this file. CH32V003
// has no port B: getPortFromGPIO() never returns Port::B there.

namespace Exti {

// The value is the port number in AFIO_EXTICR.
enum class Port : uint8_t { A = 0, B = 1, C = 2, D = 3, Undefined = 255 };

constexpr uint8_t gpioLineCount = 8;

constexpr IRQn_Type gpioIRQs[gpioLineCount] = {
   EXTI7_0_IRQn, EXTI7_0_IRQn, EXTI7_0_IRQn, EXTI7_0_IRQn,
   EXTI7_0_IRQn, EXTI7_0_IRQn, EXTI7_0_IRQn, EXTI7_0_IRQn,
};

inline Port getPortFromGPIO(GPIO_TypeDef *const gpio) {
   if(gpio == GPIOA) {
      return Port::A;
   }
#if defined(GPIOB)
   if(gpio == GPIOB) {
      return Port::B;
   }
#endif
   if(gpio == GPIOC) {
      return Port::C;
   }
   if(gpio == GPIOD) {
      return Port::D;
   }
   return Port::Undefined;
}

} // namespace Exti
