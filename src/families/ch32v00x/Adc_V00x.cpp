#if defined(CH32V006) || defined(CH32V002)
#include "Adc_V00x.h"

void Adc::configureRegularChannel(uint8_t sequence, Channel channel) const {
   uint32_t regnum = 2 - (sequence / 6);
   uint32_t bitIndex = sequence % 6 * 5;
   auto SQR = &(adc.RSQR1);
   uint32_t tmp = SQR[regnum];
   tmp &= ~(0x1F << bitIndex);
   tmp |= static_cast<uint32_t>(channel) << bitIndex;
   SQR[regnum] = tmp;
}

void Adc::setSamplingTime(Channel channel, SamplingCycles cycles) const {
   uint32_t bitIndex = static_cast<uint32_t>(channel) % 10 * 3;
   adc.SAMPTR2 = ((adc.SAMPTR2 & ~(0x7 << bitIndex)) | static_cast<uint32_t>(cycles) << bitIndex);
}

bool Adc::calibrate() const {
   // The CH32V002 and CH32V006 have no RSTCAL and CAL bits in CTLR2 (CH32V00X RM 9.3.3).
   enable();
   return true;
}

#endif
