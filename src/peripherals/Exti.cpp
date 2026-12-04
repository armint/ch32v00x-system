#include "Exti.h"

#include "utils/Interrupt.h"

namespace Exti {

void setTriggerEdge(uint32_t mask, TriggerEdge trigger) {
   const bool rising = trigger == TriggerEdge::Rising || trigger == TriggerEdge::Both;
   const bool falling = trigger == TriggerEdge::Falling || trigger == TriggerEdge::Both;
   Interrupt::CriticalSection cs;
   EXTI->RTENR = rising ? (EXTI->RTENR | mask) : (EXTI->RTENR & ~mask);
   EXTI->FTENR = falling ? (EXTI->FTENR | mask) : (EXTI->FTENR & ~mask);
}

TriggerEdge getTriggerEdge(uint32_t mask) {
   uint8_t edge = 0;
   if(EXTI->RTENR & mask) {
      edge |= static_cast<uint8_t>(TriggerEdge::Rising);
   }
   if(EXTI->FTENR & mask) {
      edge |= static_cast<uint8_t>(TriggerEdge::Falling);
   }
   return static_cast<TriggerEdge>(edge);
}

void configureExtiInterrupt(uint8_t line, Port port, TriggerEdge edge) {
   setPortForExtiLine(line, port);
   setTriggerEdgeForLine(line, edge);
}

} // namespace Exti
