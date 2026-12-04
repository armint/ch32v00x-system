#pragma once

#include <stdint.h>
#include <wch_device.h>

// The GPIO part of the EXTI of CH32V20X and CH32V30X: 16 GPIO lines, four
// AFIO_EXTICRx registers with 4 bits for each line. peripherals/Exti.h
// includes this file. CH32V20X has no port E: getPortFromGPIO() never
// returns Port::E there.

namespace Exti {

// The value is the port number in AFIO_EXTICRx.
enum class Port : uint8_t { A = 0, B = 1, C = 2, D = 3, E = 4, Undefined = 255 };

enum Line : uint8_t {
   GPIO0,
   GPIO1,
   GPIO2,
   GPIO3,
   GPIO4,
   GPIO5,
   GPIO6,
   GPIO7,
   GPIO8,
   GPIO9,
   GPIO10,
   GPIO11,
   GPIO12,
   GPIO13,
   GPIO14,
   GPIO15,
};

constexpr uint8_t gpioLineCount = 16;

constexpr IRQn_Type gpioIRQs[gpioLineCount] = {
   EXTI0_IRQn,     EXTI1_IRQn,     EXTI2_IRQn,     EXTI3_IRQn,     EXTI4_IRQn,     EXTI9_5_IRQn,
   EXTI9_5_IRQn,   EXTI9_5_IRQn,   EXTI9_5_IRQn,   EXTI9_5_IRQn,   EXTI15_10_IRQn, EXTI15_10_IRQn,
   EXTI15_10_IRQn, EXTI15_10_IRQn, EXTI15_10_IRQn, EXTI15_10_IRQn,
};

inline Port getPortFromGPIO(GPIO_TypeDef *const gpio) {
   if(gpio == GPIOA) {
      return Port::A;
   }
   if(gpio == GPIOB) {
      return Port::B;
   }
   if(gpio == GPIOC) {
      return Port::C;
   }
   if(gpio == GPIOD) {
      return Port::D;
   }
#if defined(GPIOE)
   if(gpio == GPIOE) {
      return Port::E;
   }
#endif
   return Port::Undefined;
}

} // namespace Exti
