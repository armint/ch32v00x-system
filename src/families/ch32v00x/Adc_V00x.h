#pragma once

#include <cstdint>
#include <wch_device.h>

/**
 * ADC of the CH32V002 and CH32V006 (12-bit). Include <Adc.h>.
 *
 * The functions enableClock(), configureClock(), enable(), calibrate(), convert() and
 * enableInternalChannels() have the same names and use as on CH32V20X and CH32V30X:
 *   Adc::enableClock();
 *   Adc::configureClock();   // ADCPRE so that ADCCLK <= maxClockHz
 *   Adc adc(ADC1);
 *   adc.setSamplingTime(Adc::Vrefint, Adc::SamplingCycles::Cycles241);
 *   adc.enable();
 *   adc.calibrate();         // this chip has no calibration: it only checks that the ADC is on
 *   uint16_t raw;
 *   if(adc.convert(Adc::Vrefint, raw)) { ... }
 */
class Adc {
   public:
   enum class SamplingCycles {
      Cycles3 = 0,
      Cycles9,
      Cycles15,
      Cycles30,
      Cycles43,
      Cycles57,
      Cycles73,
      Cycles241
   };

   /// Input channels. Unscoped, as on CH32V20X and CH32V30X: Adc::Vrefint and Adc::Channel::Vrefint both work.
   enum Channel : uint8_t {
      PA2 = 0,
      PA1,
      PC4,
      PD2,
      PD3,
      PD5,
      PD6,
      PD4,
      Vrefint,
      Opa,
      Vcal
   };
   /// Maximum ADC clock that configureClock() selects. In low power mode (ADC_LP = 1, the reset value),
   /// the sampling rate must stay at or below 1 MHz. 16 MHz / (3.5 + 12.5 cycles) is 1 MHz. The data
   /// sheet allows up to 48 MHz. For a faster clock, call setClockDivider().
   static constexpr uint32_t maxClockHz = 16000000;

   enum class ClockDivider {
      div2 = 0b00000,
      div4 = 0b01000,
      div6 = 0b10000,
      div8 = 0b11000,
      div12 = 0b10100,
      div16 = 0b11100,
      div24 = 0b10101,
      div32 = 0b11101,
      div48 = 0b10110,
      div64 = 0b11110,
      div96 = 0b10111,
      div128 = 0b11111,
   };

   enum class RegularTrigger {
      TIM1_TRGO = 0,
      TIM1_CC1 = ADC_EXTSEL_0,
      TIM1_CC2 = ADC_EXTSEL_1,
      TIM2_TRGO = ADC_EXTSEL_1 | ADC_EXTSEL_0,
      TIM2_CC1 = ADC_EXTSEL_2,
      TIM2_CC2 = ADC_EXTSEL_2 | ADC_EXTSEL_0,
      EXT_6 = ADC_EXTSEL_2 | ADC_EXTSEL_1,
      SWSTART = ADC_EXTSEL_2 | ADC_EXTSEL_1 | ADC_EXTSEL_0

   };

   enum class InjectedTrigger {
      TIM1_CC3 = 0,
      TIM1_CC4 = ADC_JEXTSEL_0,
      TIM2_CC3 = ADC_JEXTSEL_1,
      TIM2_CC4 = ADC_JEXTSEL_0 | ADC_JEXTSEL_1,
      EXT_6 = ADC_JEXTSEL_2 | ADC_JEXTSEL_1,
      JSWSTART = ADC_JEXTSEL_2 | ADC_JEXTSEL_1 | ADC_JEXTSEL_0
   };

   enum class CalibrationVoltage { Half = 1 << 24, ThreeQuarters = 2 << 24 };

   private:
   ADC_TypeDef &adc;

   // Upper bound of a busy wait, in loop passes. A pass takes at least 3 core cycles.
   static constexpr uint32_t waitPasses = 100000;

   public:
   Adc(ADC_TypeDef *adc)
      : adc(*adc) {
   }

   inline static void setClockDivider(ClockDivider div) {
      RCC->CFGR0 = (RCC->CFGR0 & ~RCC_ADCPRE) | (static_cast<uint32_t>(div) << 11);
   }

   /// Enable the bus clock of ADC1 (APB2).
   static void enableClock() {
      RCC->APB2PCENR |= RCC_ADC1EN;
   }

   static void disableClock() {
      RCC->APB2PCENR &= ~RCC_ADC1EN;
   }

   /// Reset ADC1 through RCC.
   inline static void reset() {
      RCC->APB2PRSTR |= RCC_ADC1RST;
      RCC->APB2PRSTR &= ~RCC_ADC1RST;
   }

   /**
    * Set ADCPRE to the smallest divider of HCLK that keeps ADCCLK at or below maxClockHz.
    * If /128 is not enough, it uses /128 anyway. No conversion may run while it changes.
    *
    * @return The resulting ADCCLK in Hz.
    */
   static uint32_t configureClock();

   /// Vrefint is always connected on this chip. Does nothing: it exists for the same API on all families.
   void enableInternalChannels() const {
   }

   void disableInternalChannels() const {
   }

   /// Power the ADC down.
   void disable() const {
      adc.CTLR2 &= ~ADC_ADON;
   }

   /**
    * This chip has no calibration bits. Powers the ADC on if it is off.
    *
    * @return true.
    */
   bool calibrate() const;

   /**
    * One blocking, software-triggered conversion of a single channel, right aligned.
    * The ADC must be on.
    *
    * @param channel The channel to convert.
    * @param value Receives the result when the function returns true.
    * @return false if the ADC is off or the conversion did not finish in a bounded time.
    */
   bool convert(Channel channel, uint16_t &value) const;

   void configureRegularChannel(uint8_t sequence, Channel channel) const;

   void setSamplingTime(Channel channel, SamplingCycles cycles) const;

   inline void setRegularConversionCount(uint8_t count) const {
      adc.RSQR1 = (adc.RSQR1 & ~ADC_L) | (static_cast<uint32_t>(count - 1) << 20);
   }

   inline void enableScanConversion() const {
      adc.CTLR1 |= ADC_SCAN;
   }

   inline void disableScanConversion() const {
      adc.CTLR1 &= ~ADC_SCAN;
   }

   inline void enableContinuousConversion() const {
      adc.CTLR2 |= ADC_CONT;
   }

   inline void disableContinuousConversion() const {
      adc.CTLR2 &= ~ADC_CONT;
   }

   inline uint16_t value() const {
      return adc.RDATAR;
   }

   inline void start() const {
      adc.CTLR2 |= ADC_SWSTART;
   }

   inline void setCalibrationVoltage(CalibrationVoltage v) {
      adc.CTLR1 = (adc.CTLR1 & ~(3ul << 24)) | static_cast<uint32_t>(v);
   }

   inline void enableEndOfRegularConversionInterrupt() const {
      adc.CTLR1 |= ADC_EOCIE;
   }

   inline void disableEndOfRegularConversionInterrupt() const {
      adc.CTLR1 &= ~ADC_EOCIE;
   }

   inline void enableWatchdogInterrupt() const {
      adc.CTLR1 |= ADC_AWDIE;
   }

   inline void disableWatchdogInterrupt() const {
      adc.CTLR1 &= ~ADC_AWDIE;
   }

   inline bool isConversionComplete() const {
      return adc.STATR & ADC_EOC;
   }

   /// Power the ADC on and wait for the start-up time. Does nothing if it is on: a write while ADON is 1 starts a conversion.
   void enable() const;

   inline void enableDMA() const {
      adc.CTLR2 |= ADC_DMA;
   }

   inline void setRegularConversionTrigger(RegularTrigger trigger) const {
      adc.CTLR2 = (adc.CTLR2 & ~ADC_EXTSEL) | static_cast<uint32_t>(trigger) | ADC_EXTTRIG;
   }
};
