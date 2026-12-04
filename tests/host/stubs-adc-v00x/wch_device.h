#pragma once

// Host stand-in for <wch_device.h> of CH32V00X for the ADC driver (src/families/ch32v00x/Adc*.h).
// The ADC and RCC registers and bits are copies from src/families/ch32v00x/ch32v00X.h. The
// CH32V003 header (ch32v003/ch32v00x.h) has the same values for the bits that the driver uses.
// The registers are plain host memory that test_adc_v00x.cpp defines, so a register holds the
// last written value. The fake models no conversion and no calibration.

#include <stddef.h>
#include <stdint.h>

extern uint32_t SystemCoreClock;

typedef struct {
   volatile uint32_t CTLR;
   volatile uint32_t CFGR0;
   volatile uint32_t INTR;
   volatile uint32_t APB2PRSTR;
   volatile uint32_t APB1PRSTR;
   volatile uint32_t AHBPCENR;
   volatile uint32_t APB2PCENR;
   volatile uint32_t APB1PCENR;
} RCC_TypeDef;

extern RCC_TypeDef hostRcc;
#define RCC (&hostRcc)

// Bits of Rcc.h and Rcc_V00x.h.
#define RCC_SWS (3ul << 2)
#define RCC_SWS_HSI (0ul << 2)
#define RCC_SWS_HSE (1ul << 2)
#define RCC_SWS_PLL (2ul << 2)
#define RCC_AFIOEN (1ul << 0)
#define RCC_IOPAEN (1ul << 2)
#define RCC_IOPBEN (1ul << 3)
#define RCC_IOPCEN (1ul << 4)
#define RCC_ADC1EN (1ul << 9)
#define RCC_ADC1RST (1ul << 9)
#define RCC_TIM1EN (1ul << 11)
#define RCC_TIM1RST (1ul << 11)
#define RCC_SPI1EN (1ul << 12)
#define RCC_SPI1RST (1ul << 12)
#define RCC_USART1EN (1ul << 14)
#define RCC_DMA1EN (1ul << 0)
#define RCC_TIM3EN (1ul << 2)
#define RCC_TIM3RST (1ul << 2)
#define RCC_USART2EN (1ul << 13)
#define RCC_ADCPRE (0x1Ful << 11)

typedef struct {
   volatile uint32_t STATR;
   volatile uint32_t CTLR1;
   volatile uint32_t CTLR2;
   volatile uint32_t SAMPTR1;
   volatile uint32_t SAMPTR2;
   volatile uint32_t IOFR[4];
   volatile uint32_t WDHTR;
   volatile uint32_t WDLTR;
   volatile uint32_t RSQR1;
   volatile uint32_t RSQR2;
   volatile uint32_t RSQR3;
   volatile uint32_t ISQR;
   volatile uint32_t IDATAR[4];
   volatile uint32_t RDATAR;
} ADC_TypeDef;

static_assert(offsetof(ADC_TypeDef, SAMPTR2) == 0x10, "ADC layout");
static_assert(offsetof(ADC_TypeDef, RSQR1) == 0x2C, "ADC layout");
static_assert(offsetof(ADC_TypeDef, RDATAR) == 0x4C, "ADC layout");

extern ADC_TypeDef hostAdc1;
#define ADC1 (&hostAdc1)

#define ADC_EOC (1ul << 1)
#define ADC_EOCIE (1ul << 5)
#define ADC_AWDIE (1ul << 6)
#define ADC_SCAN (1ul << 8)
#define ADC_ADON (1ul << 0)
#define ADC_CONT (1ul << 1)
#define ADC_CAL (1ul << 2)    // CH32V003 only
#define ADC_RSTCAL (1ul << 3) // CH32V003 only
#define ADC_DMA (1ul << 8)
#define ADC_JEXTSEL_0 (1ul << 12)
#define ADC_JEXTSEL_1 (1ul << 13)
#define ADC_JEXTSEL_2 (1ul << 14)
#define ADC_EXTSEL (7ul << 17)
#define ADC_EXTSEL_0 (1ul << 17)
#define ADC_EXTSEL_1 (1ul << 18)
#define ADC_EXTSEL_2 (1ul << 19)
#define ADC_EXTTRIG (1ul << 20)
#define ADC_SWSTART (1ul << 22)
#define ADC_L (0xFul << 20)
