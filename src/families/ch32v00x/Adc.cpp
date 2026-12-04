// The Adc functions that CH32V003 (Adc_V003.h) and CH32V002/CH32V006 (Adc_V00x.h) share.
#if defined(CH32V003) || defined(CH32V006) || defined(CH32V002)
#include "Adc.h"
#include <iterator>
#include <peripherals/Rcc.h>

uint32_t Adc::configureClock() {
   // The ADCPRE values in the order of their divider (RM: RCC_CFGR0).
   constexpr struct {
      uint32_t divider;
      ClockDivider field;
   } steps[] = {
      { 2, ClockDivider::div2 },   { 4, ClockDivider::div4 },   { 6, ClockDivider::div6 },
      { 8, ClockDivider::div8 },   { 12, ClockDivider::div12 }, { 16, ClockDivider::div16 },
      { 24, ClockDivider::div24 }, { 32, ClockDivider::div32 }, { 48, ClockDivider::div48 },
      { 64, ClockDivider::div64 }, { 96, ClockDivider::div96 }, { 128, ClockDivider::div128 },
   };
   // The ADC clock comes from HBCLK (RM 9.2.2).
   const uint32_t hclk = Rcc::getAHBClock();
   size_t i = 0;
   while(i + 1 < std::size(steps) && hclk / steps[i].divider > maxClockHz) {
      ++i;
   }
   setClockDivider(steps[i].field);
   return hclk / steps[i].divider;
}

void Adc::enable() const {
   if(adc.CTLR2 & ADC_ADON) {
      return;
   }
   adc.CTLR2 |= ADC_ADON;
   // tSTAB is 7 us on CH32V003 and 1 us on CH32V006 (data sheets). At the maximum HCLK of
   // 48 MHz, 7 us are 336 core cycles. Each loop pass takes at least 2 core cycles.
   for(int i = 0; i < 512; i++) {
      __asm volatile("");
   }
}

bool Adc::convert(Channel channel, uint16_t &value) const {
   if(!(adc.CTLR2 & ADC_ADON)) {
      return false;
   }
   configureRegularChannel(0, channel);
   setRegularConversionCount(1);
   // A CTLR2 write that changes no other bit while ADON is 1 starts a conversion (RM 9.3.3). Thus write
   // the trigger only on a change, and let start() make the only conversion.
   constexpr uint32_t software = static_cast<uint32_t>(RegularTrigger::SWSTART) | ADC_EXTTRIG;
   if((adc.CTLR2 & (ADC_EXTSEL | ADC_EXTTRIG)) != software) {
      setRegularConversionTrigger(RegularTrigger::SWSTART);
   }
   // A stale end-of-conversion flag (an earlier timeout) would end the wait at once. EOC is rc_w0.
   adc.STATR = ~static_cast<uint32_t>(ADC_EOC);
   start();
   // The longest conversion is (241 + 12.5) x 128 = 32k core cycles. A pass takes at least 3 core cycles.
   for(uint32_t i = 0; i < waitPasses; ++i) {
      if(isConversionComplete()) {
         value = this->value();
         return true;
      }
   }
   return false;
}

#endif
