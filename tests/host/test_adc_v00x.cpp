// Host tests for the shared API of the CH32V00X ADC drivers (src/families/ch32v00x/Adc*.cpp):
// enableClock(), reset(), configureClock(), enable(), calibrate() and convert(), the
// unscoped channel names and the sample time and sequence registers. The test runs once with
// CH32V003 (Adc_V003.h) and once with CH32V006 (Adc_V00x.h). The registers are host memory
// (stub <wch_device.h> in stubs-adc-v00x/). The fake has no hardware that clears RSTCAL and CAL,
// and no conversion.

#include "check.h"
#include "Adc.h"

ADC_TypeDef hostAdc1;
RCC_TypeDef hostRcc;
uint32_t SystemCoreClock = 48000000;

int main() {
   // The channel names work unscoped and scoped, as on CH32V20X and CH32V30X. Vrefint is channel 8.
   static_assert(Adc::Vrefint == 8 && Adc::Channel::Vrefint == 8);
   Adc adc(ADC1);

   adc.configureRegularChannel(0, Adc::Vrefint);
   adc.configureRegularChannel(1, Adc::PD4);
   CHECK(hostAdc1.RSQR3 == (8u | (7u << 5)));
   adc.setSamplingTime(Adc::Vrefint, Adc::SamplingCycles::Cycles241);
   CHECK(hostAdc1.SAMPTR2 == (7u << 24));

   // ADC1 clock enable and reset in APB2.
   Adc::enableClock();
   CHECK(hostRcc.APB2PCENR == RCC_ADC1EN);
   Adc::disableClock();
   CHECK(hostRcc.APB2PCENR == 0);
   adc.reset(); // the old call form still compiles
   Adc::reset();
   CHECK((hostRcc.APB2PRSTR & RCC_ADC1RST) == 0);

   // configureClock(): the smallest divider of HCLK that keeps ADCCLK at or below maxClockHz.
   // ADCPRE is CFGR0 bits 15:11. Other bits stay.
   struct Case {
      uint32_t hclk;
      Adc::ClockDivider field;
      uint32_t hz;
   };
#if defined(CH32V003)
   static_assert(Adc::maxClockHz == 6000000);
   const Case clocks[] = {
      { 48000000, Adc::ClockDivider::div8, 6000000 },   // /8 is exactly 6 MHz
      { 24000000, Adc::ClockDivider::div4, 6000000 },
      { 50000000, Adc::ClockDivider::div12, 4166666 },  // /8 is 6.25 MHz
      { 1000000000, Adc::ClockDivider::div128, 7812500 }, // even /128 is too fast, so /128
   };
#else
   static_assert(Adc::maxClockHz == 16000000);
   const Case clocks[] = {
      { 48000000, Adc::ClockDivider::div4, 12000000 }, // /2 is 24 MHz
      { 24000000, Adc::ClockDivider::div2, 12000000 },
      { 32000000, Adc::ClockDivider::div2, 16000000 }, // exactly 16 MHz
      { 96000000, Adc::ClockDivider::div6, 16000000 },
   };
#endif
   for(const auto &c : clocks) {
      SystemCoreClock = c.hclk;
      hostRcc.CFGR0 = 0x7u; // other bits stay
      CHECK(Adc::configureClock() == c.hz);
      CHECK(hostRcc.CFGR0 == (0x7u | (static_cast<uint32_t>(c.field) << 11)));
   }

   // enable() and disable(): no second write while ADON is 1 (it would start a conversion).
   adc.enable();
   CHECK(hostAdc1.CTLR2 == ADC_ADON);
   hostAdc1.CTLR2 = ADC_ADON | ADC_CONT;
   adc.enable();
   CHECK(hostAdc1.CTLR2 == (ADC_ADON | ADC_CONT));
   adc.disable();
   CHECK(hostAdc1.CTLR2 == ADC_CONT);
   hostAdc1.CTLR2 = 0;

   // calibrate() powers the ADC on.
#if defined(CH32V003)
   // The fake never clears RSTCAL: the wait ends with false.
   CHECK(!adc.calibrate());
   CHECK(hostAdc1.CTLR2 == (ADC_ADON | ADC_RSTCAL));
#else
   // No calibration bits on CH32V002 and CH32V006.
   CHECK(adc.calibrate());
   CHECK(hostAdc1.CTLR2 == ADC_ADON);
#endif
   adc.enableInternalChannels(); // does nothing: Vrefint is always connected
   adc.disableInternalChannels();
   hostAdc1.CTLR2 = 0;

   // convert(): the fake never sets EOC, so a conversion that starts ends as a timeout (false).
   uint16_t raw = 0;
   // (a) ADC off: no register changes.
   CHECK(!adc.convert(Adc::PA2, raw));
   CHECK(hostAdc1.CTLR2 == 0);
   // (b) ADC on: the trigger becomes SWSTART, the sequence is one channel at position 0.
   adc.enable();
   CHECK(!adc.convert(Adc::Vrefint, raw));
   CHECK(hostAdc1.CTLR2 == (ADC_ADON | ADC_EXTSEL | ADC_EXTTRIG | ADC_SWSTART));
   CHECK((hostAdc1.RSQR3 & 0x1Fu) == 8u);
   CHECK((hostAdc1.RSQR1 & ADC_L) == 0);
   // (c) Trigger already SWSTART: only SWSTART is added.
   hostAdc1.CTLR2 &= ~ADC_SWSTART;
   const uint32_t before = hostAdc1.CTLR2;
   CHECK(!adc.convert(Adc::PA1, raw));
   CHECK(hostAdc1.CTLR2 == (before | ADC_SWSTART));
   // (d) A stale EOC is cleared before the start: the wait does not end at once.
   hostAdc1.STATR = ADC_EOC;
   hostAdc1.RDATAR = 1234;
   CHECK(!adc.convert(Adc::PA1, raw));
   CHECK((hostAdc1.STATR & ADC_EOC) == 0);
   CHECK(raw == 0);

   if(failures == 0) {
      std::printf("%s: all checks passed\n", TEST_NAME);
   }
   return failures;
}
