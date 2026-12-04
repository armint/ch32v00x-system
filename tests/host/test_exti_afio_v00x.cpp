// Host tests for Afio, Exti and GpioInterrupt of CH32V00X: the register
// writes, and the dispatch from the one interrupt EXTI7_0 to the handler of a
// pin. Built with CH32V003 (PCFR1 at 0x04, no port B) and with CH32V006.

#include "check.h"
#include "peripherals/Exti.h"
#include "utils/GpioInterrupt.h"

#include <Afio.h>

bool hostNvicEnabled[64];
int hostNvicClearPendingCalls = 0;
GPIO_TypeDef hostGpio[4];
RCC_TypeDef hostRcc;
AFIO_TypeDef hostAfio;
EXTI_TypeDef hostExti;

// The test side of utils/Interrupt.h: the connected handler of each IRQ.
namespace {
Interrupt::AdvancedHandler_t connectedHandler[64];
void *connectedArg[64];

void resetRegisters() {
   hostRcc = {};
   hostAfio = {};
   hostExti = {};
   for(bool &enabled : hostNvicEnabled) {
      enabled = false;
   }
}

// Runs the interrupt entry of the IRQ, like the vector table does.
void fire(IRQn_Type irq) {
   connectedHandler[irq](connectedArg[irq]);
}

int callsA;
int callsB;
void handlerA(void *) {
   ++callsA;
}
void handlerB(void *) {
   ++callsB;
}
} // namespace

namespace Interrupt {
void connectHandler(IRQn_Type irq, AdvancedHandler_t handler, void *arg) {
   connectedHandler[irq] = handler;
   connectedArg[irq] = arg;
}
namespace detail {
uint32_t saveAndDisableInterrupts() {
   return 0;
}
void restoreInterrupts(uint32_t) {
}
} // namespace detail
} // namespace Interrupt

namespace {

void testAfio() {
   resetRegisters();
   hostAfio.PCFR1 = 0x00FF00FF; // pattern: no field must change by accident
   hostAfio.EXTICR = 0x1234;
   hw::Afio::setSwjConfig(hw::Afio::SwjConfig::Disabled);
   CHECK(hostAfio.PCFR1 == (0x00FF00FFu | (4u << 24)));
   CHECK((hostRcc.APB2PCENR & RCC_AFIOEN) != 0);
   hw::Afio::setSwjConfig(hw::Afio::SwjConfig::SwdOnly);
   CHECK(hostAfio.PCFR1 == 0x00FF00FFu);

   // setRemap() writes only the bits of the mask.
   hw::Afio::setRemap(0x0000F000u, 0xFFFFFFFFu);
   CHECK(hostAfio.PCFR1 == 0x00FFF0FFu);

   hostAfio.PCFR1 = 0x00FF00FF;
#if defined(CH32V003)
   // USART1_RM: low bit 2, high bit 21 (CH32V003 RM, AFIO_PCFR1).
   const uint32_t rest = 0x00FF00FFu & ~((1u << 21) | (1u << 2));
   hw::Afio::remapUsart1(hw::Afio::Usart1Remap::TxPC0RxPC1);
   CHECK(hostAfio.PCFR1 == (rest | (1u << 21) | (1u << 2)));
   hw::Afio::remapUsart1(hw::Afio::Usart1Remap::TxPD0RxPD1);
   CHECK(hostAfio.PCFR1 == (rest | (1u << 2)));
   hw::Afio::remapUsart1(hw::Afio::Usart1Remap::TxPD6RxPD5);
   CHECK(hostAfio.PCFR1 == (rest | (1u << 21)));
   hw::Afio::remapUsart1(hw::Afio::Usart1Remap::Default);
   CHECK(hostAfio.PCFR1 == rest);
#else
   // USART1_RM: bits 9:6 (CH32V00X RM, AFIO_PCFR1).
   const uint32_t rest = 0x00FF00FFu & ~(0xFu << 6);
   hw::Afio::remapUsart1(hw::Afio::Usart1Remap::TxPC0RxPC1);
   CHECK(hostAfio.PCFR1 == (rest | (3u << 6)));
   hw::Afio::remapUsart1(hw::Afio::Usart1Remap::TxPA0RxPC4);
   CHECK(hostAfio.PCFR1 == (rest | (9u << 6)));
   hw::Afio::remapUsart1(hw::Afio::Usart1Remap::TxPD6RxPD5);
   CHECK(hostAfio.PCFR1 == (rest | (1u << 6)));
   hw::Afio::remapUsart1(hw::Afio::Usart1Remap::Default);
   CHECK(hostAfio.PCFR1 == rest);
#endif
   CHECK(hostAfio.EXTICR == 0x1234);
}

void testExtiPort() {
   resetRegisters();
   hostAfio.EXTICR = 0xFFFF0000;
   hostAfio.PCFR1 = 0x5A5A5A5A;
   Exti::setPortForExtiLine(5, Exti::Port::C); // bits 11:10
   CHECK(hostAfio.EXTICR == (0xFFFF0000u | (2u << 10)));
   CHECK((hostRcc.APB2PCENR & RCC_AFIOEN) != 0);
   Exti::setPortForExtiLine(7, Exti::Port::D); // bits 15:14
   CHECK(hostAfio.EXTICR == (0xFFFF0000u | (2u << 10) | (3u << 14)));
   Exti::setPortForExtiLine(5, Exti::Port::A); // a new port replaces the old field
   CHECK(hostAfio.EXTICR == (0xFFFF0000u | (3u << 14)));
   Exti::setPortForExtiLine(8, Exti::Port::D); // no GPIO line 8: no write
   Exti::setPortForExtiLine(0, Exti::Port::Undefined);
   CHECK(hostAfio.EXTICR == (0xFFFF0000u | (3u << 14)));
   CHECK(hostAfio.PCFR1 == 0x5A5A5A5Au);
}

void testExtiRegisters() {
   resetRegisters();
   Exti::setTriggerEdge(0x28, Exti::TriggerEdge::Rising);
   Exti::setTriggerEdge(0x08, Exti::TriggerEdge::Both);
   CHECK(hostExti.RTENR == 0x28 && hostExti.FTENR == 0x08);
   CHECK(Exti::getTriggerEdgeForLine(3) == Exti::TriggerEdge::Both);
   CHECK(Exti::getTriggerEdgeForLine(4) == Exti::TriggerEdge::Disabled);
   Exti::enableInterrupt(2);
   Exti::enableEvent(1);
   CHECK(hostExti.INTENR == 0x4 && hostExti.EVENR == 0x2);
   hostExti.INTFR = 0xFF08;
   Exti::clearInterruptPending(3);
   CHECK(hostExti.INTFR == 0x8);

   CHECK(Exti::getPortFromGPIO(GPIOA) == Exti::Port::A);
   CHECK(Exti::getPortFromGPIO(GPIOC) == Exti::Port::C);
   CHECK(Exti::getPortFromGPIO(GPIOD) == Exti::Port::D);
#if defined(GPIOB)
   CHECK(Exti::getPortFromGPIO(GPIOB) == Exti::Port::B);
#else
   // No port B (CH32V003): its address is not a known port.
   CHECK(Exti::getPortFromGPIO(&hostGpio[1]) == Exti::Port::Undefined);
#endif
   for(uint8_t line = 0; line < 8; ++line) {
      CHECK(Exti::getExtiIRQnForGPIOLine(line) == EXTI7_0_IRQn);
   }
   CHECK(static_cast<int>(Exti::getExtiIRQnForGPIOLine(8)) == -15);
}

void testGpioInterrupt() {
   resetRegisters();
   callsA = callsB = 0;
   CHECK(!GpioInterrupt::connectHandler(&handlerA, nullptr, GPIOC, 8, Exti::TriggerEdge::Falling));
   CHECK(!GpioInterrupt::disconnectHandler(GPIOA, 2)); // never connected

   // PC3, falling edge: line 3 routes to port C, only FTENR, INTENR and the IRQ are on.
   CHECK(GpioInterrupt::connectHandler(&handlerA, nullptr, GPIOC, 3, Exti::TriggerEdge::Falling));
   CHECK(((hostAfio.EXTICR >> 6) & 0x3) == 2);
   CHECK(hostExti.RTENR == 0 && hostExti.FTENR == 0x8 && hostExti.INTENR == 0x8);
   CHECK(hostNvicEnabled[EXTI7_0_IRQn]);
   // Another port on the same line number is refused.
   CHECK(!GpioInterrupt::connectHandler(&handlerB, nullptr, GPIOD, 3, Exti::TriggerEdge::Both));

   // All lines share EXTI7_0: only the pending lines call.
   CHECK(GpioInterrupt::connectHandler(&handlerB, nullptr, GPIOD, 6, Exti::TriggerEdge::Rising));
   hostExti.INTFR = 1u << 3;
   fire(EXTI7_0_IRQn);
   CHECK(callsA == 1 && callsB == 0);
   hostExti.INTFR = 0; // the hardware clears the flag when the code writes the bit
   fire(EXTI7_0_IRQn);
   CHECK(callsA == 1 && callsB == 0);
   hostExti.INTFR = 1u << 6;
   fire(EXTI7_0_IRQn);
   CHECK(callsA == 1 && callsB == 1);

   // A masked line does not call and keeps its flag.
   Exti::disableInterrupt(6);
   hostExti.INTFR = 1u << 6;
   fire(EXTI7_0_IRQn);
   CHECK(callsB == 1);
   CHECK(hostExti.INTFR == (1u << 6));

   // Disconnect keeps the shared IRQ on while line 3 stays connected.
   CHECK(!GpioInterrupt::disconnectHandler(GPIOA, 6)); // wrong port
   CHECK(GpioInterrupt::disconnectHandler(GPIOD, 6));
   CHECK(hostNvicEnabled[EXTI7_0_IRQn]);
   CHECK(GpioInterrupt::disconnectHandler(GPIOC, 3));
   CHECK(!hostNvicEnabled[EXTI7_0_IRQn]);
   CHECK((hostExti.INTENR & ((1u << 3) | (1u << 6))) == 0);
   // After disconnect, another port can use the line.
   CHECK(GpioInterrupt::connectHandler(&handlerB, nullptr, GPIOD, 3, Exti::TriggerEdge::Both));
   CHECK(hostNvicClearPendingCalls == 0);
}

} // namespace

int main() {
   testAfio();
   testExtiPort();
   testExtiRegisters();
   testGpioInterrupt();
   if(failures == 0) {
      std::puts("PASS");
   }
   return failures;
}
