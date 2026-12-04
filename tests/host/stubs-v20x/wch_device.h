#pragma once

// Host stand-in for <wch_device.h> of CH32V20X: the GPIO, TIM, RCC, AFIO and EXTI
// register blocks, with the layout of the family device header. The AFIO,
// EXTI and RCC registers and the GPIO ports are plain host memory that
// test_exti_afio.cpp defines. The fake does not model write-1-to-clear flags.

#include <stddef.h>
#include <stdint.h>

typedef enum IRQn {
   EXTI0_IRQn = 22,
   EXTI1_IRQn = 23,
   EXTI2_IRQn = 24,
   EXTI3_IRQn = 25,
   EXTI4_IRQn = 26,
   EXTI9_5_IRQn = 39,
   EXTI15_10_IRQn = 56,
} IRQn_Type;

extern bool hostNvicEnabled[64];
inline void NVIC_EnableIRQ(IRQn_Type irq) {
   hostNvicEnabled[irq] = true;
}
inline void NVIC_DisableIRQ(IRQn_Type irq) {
   hostNvicEnabled[irq] = false;
}
// GpioInterrupt must not clear the pending bit of a shared vector: the test counts the calls.
extern int hostNvicClearPendingCalls;
inline void NVIC_ClearPendingIRQ(IRQn_Type) {
   ++hostNvicClearPendingCalls;
}

typedef struct {
   volatile uint32_t CFGLR; /* 0x00 Port configuration low */
   volatile uint32_t CFGHR; /* 0x04 Port configuration high */
   volatile uint32_t INDR;  /* 0x08 Input data */
   volatile uint32_t OUTDR; /* 0x0C Output data */
   volatile uint32_t BSHR;  /* 0x10 Set and reset */
   volatile uint32_t BCR;   /* 0x14 Reset */
   volatile uint32_t LCKR;  /* 0x18 Configuration lock */
} GPIO_TypeDef;

// CH32V20X has no port E: the stub has no GPIOE, like the device header.
extern GPIO_TypeDef hostGpio[5];
#define GPIOA (&hostGpio[0])
#define GPIOB (&hostGpio[1])
#define GPIOC (&hostGpio[2])
#define GPIOD (&hostGpio[3])

typedef struct {
   volatile uint32_t APB2PCENR;
} RCC_TypeDef;

extern RCC_TypeDef hostRcc;
#define RCC (&hostRcc)
#define RCC_AFIOEN (1ul << 0)

typedef struct {
   volatile uint32_t ECR;
   volatile uint32_t PCFR1;
   volatile uint32_t EXTICR[4];
   uint32_t RESERVED0;
   volatile uint32_t PCFR2;
} AFIO_TypeDef;

extern AFIO_TypeDef hostAfio;
#define AFIO (&hostAfio)

// The AFIO_PCFR1 fields of the CH32V20X header. It has no SPI3 remap and no
// AFIO_PCFR2 fields.
#define AFIO_PCFR1_SPI1_REMAP (1ul << 0)
#define AFIO_PCFR1_I2C1_REMAP (1ul << 1)
#define AFIO_PCFR1_USART1_REMAP (1ul << 2)
#define AFIO_PCFR1_USART2_REMAP (1ul << 3)
#define AFIO_PCFR1_USART3_REMAP (3ul << 4)
#define AFIO_PCFR1_TIM2_REMAP (3ul << 8)
#define AFIO_PCFR1_TIM3_REMAP (3ul << 10)
#define AFIO_PCFR1_SWJ_CFG (7ul << 24)
#define AFIO_PCFR1_SWJ_CFG_DISABLE (4ul << 24)

typedef struct {
   volatile uint32_t INTENR;
   volatile uint32_t EVENR;
   volatile uint32_t RTENR;
   volatile uint32_t FTENR;
   volatile uint32_t SWIEVR;
   volatile uint32_t INTFR;
} EXTI_TypeDef;

extern EXTI_TypeDef hostExti;
#define EXTI (&hostExti)

/* TIM: the layout of the CH32V20X device header (16-bit fields, CHxCVR with a 32-bit alias). */
typedef struct {
   volatile uint16_t CTLR1;
   uint16_t RESERVED0;
   volatile uint16_t CTLR2;
   uint16_t RESERVED1;
   volatile uint16_t SMCFGR;
   uint16_t RESERVED2;
   volatile uint16_t DMAINTENR;
   uint16_t RESERVED3;
   volatile uint16_t INTFR;
   uint16_t RESERVED4;
   volatile uint16_t SWEVGR;
   uint16_t RESERVED5;
   volatile uint16_t CHCTLR1;
   uint16_t RESERVED6;
   volatile uint16_t CHCTLR2;
   uint16_t RESERVED7;
   volatile uint16_t CCER;
   uint16_t RESERVED8;
   union {
      volatile uint32_t CNT_R32;
      struct {
         volatile uint16_t CNT;
         uint16_t RESERVED9;
      };
   };
   volatile uint16_t PSC;
   uint16_t RESERVED10;
   union {
      volatile uint32_t ATRLR_R32;
      struct {
         volatile uint16_t ATRLR;
         uint16_t RESERVED11;
      };
   };
   volatile uint16_t RPTCR;
   uint16_t RESERVED12;
   union {
      volatile uint32_t CH1CVR_R32;
      struct {
         volatile uint16_t CH1CVR;
         uint16_t RESERVED13;
      };
   };
   union {
      volatile uint32_t CH2CVR_R32;
      struct {
         volatile uint16_t CH2CVR;
         uint16_t RESERVED14;
      };
   };
   union {
      volatile uint32_t CH3CVR_R32;
      struct {
         volatile uint16_t CH3CVR;
         uint16_t RESERVED15;
      };
   };
   union {
      volatile uint32_t CH4CVR_R32;
      struct {
         volatile uint16_t CH4CVR;
         uint16_t RESERVED16;
      };
   };
   volatile uint16_t BDTR;
   uint16_t RESERVED17;
   volatile uint16_t DMACFGR;
   uint16_t RESERVED18;
   volatile uint16_t DMAADR;
   uint16_t RESERVED19;
} TIM_TypeDef;

#define TIM_BIT(value) ((uint16_t)(value))
#include "tim_bits.h"
