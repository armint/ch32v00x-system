#pragma once

// Host stand-in for <wch_device.h> of CH32V00X: the GPIO, TIM, RCC, AFIO and EXTI
// register blocks, with the layout of the family device header. With CH32V003,
// the AFIO layout and the port list of CH32V003; else those of CH32V002 and
// CH32V006. The AFIO, EXTI and RCC registers and the GPIO ports are plain host
// memory that test_exti_afio_v00x.cpp defines. The fake does not model
// write-1-to-clear flags.

#include <stddef.h>
#include <stdint.h>

typedef enum IRQn {
   EXTI7_0_IRQn = 20,
} IRQn_Type;

extern bool hostNvicEnabled[64];
inline void NVIC_EnableIRQ(IRQn_Type irq) {
   hostNvicEnabled[irq] = true;
}
inline void NVIC_DisableIRQ(IRQn_Type irq) {
   hostNvicEnabled[irq] = false;
}
// GpioInterrupt must not clear the pending bit of the shared vector: the test counts the calls.
extern int hostNvicClearPendingCalls;
inline void NVIC_ClearPendingIRQ(IRQn_Type) {
   ++hostNvicClearPendingCalls;
}

typedef struct {
   volatile uint32_t CFGLR; /* 0x00 Port configuration low */
   uint32_t RESERVED;       /* 0x04 No CFGHR: 8 pins per port */
   volatile uint32_t INDR;  /* 0x08 Input data */
   volatile uint32_t OUTDR; /* 0x0C Output data */
   volatile uint32_t BSHR;  /* 0x10 Set and reset */
   volatile uint32_t BCR;   /* 0x14 Reset */
   volatile uint32_t LCKR;  /* 0x18 Configuration lock */
} GPIO_TypeDef;

// CH32V003 has no port B, like its device header.
extern GPIO_TypeDef hostGpio[4];
#define GPIOA (&hostGpio[0])
#if !defined(CH32V003)
#define GPIOB (&hostGpio[1])
#endif
#define GPIOC (&hostGpio[2])
#define GPIOD (&hostGpio[3])

typedef struct {
   volatile uint32_t APB2PCENR;
} RCC_TypeDef;

extern RCC_TypeDef hostRcc;
#define RCC (&hostRcc)
#define RCC_AFIOEN (1ul << 0)

// PCFR1 is at offset 0x04 on CH32V003 and at 0x0C on CH32V002 and CH32V006.
typedef struct {
   uint32_t RESERVED0;
#if defined(CH32V003)
   volatile uint32_t PCFR1;
   volatile uint32_t EXTICR;
#else
   uint32_t RESERVED1;
   volatile uint32_t EXTICR;
   volatile uint32_t PCFR1;
#endif
} AFIO_TypeDef;

extern AFIO_TypeDef hostAfio;
#define AFIO (&hostAfio)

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

/* TIM: the layout of the CH32V00X device header (16-bit fields, 32-bit CHxCVR). */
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
   volatile uint16_t CNT;
   uint16_t RESERVED9;
   volatile uint16_t PSC;
   uint16_t RESERVED10;
   volatile uint16_t ATRLR;
   uint16_t RESERVED11;
   volatile uint16_t RPTCR;
   uint16_t RESERVED12;
   volatile uint32_t CH1CVR;
   volatile uint32_t CH2CVR;
   volatile uint32_t CH3CVR;
   volatile uint32_t CH4CVR;
   volatile uint16_t BDTR;
   uint16_t RESERVED13;
   volatile uint16_t DMACFGR;
   uint16_t RESERVED14;
   volatile uint16_t DMAADR;
   uint16_t RESERVED15;
} TIM_TypeDef;

#define TIM_BIT(value) ((uint16_t)(value))
#include "tim_bits.h"
