// clang-format off
/********************************** (C) COPYRIGHT *******************************
 * File Name          : system_ch32v20x.h
 * Author             : WCH
 * Version            : V1.0.0
 * Date               : 2021/06/06
 * Description        : CH32V20x Device Peripheral Access Layer System Header File.
 *********************************************************************************
 * Copyright (c) 2021 Nanjing Qinheng Microelectronics Co., Ltd.
 * SPDX-License-Identifier: Apache-2.0
 * Modified: reformatted with clang-format and adapted for ch32v00x-system. See THIRD_PARTY.md.
 * Attention: This software (modified or not) and binary are used for
 * microcontroller manufactured by Nanjing Qinheng Microelectronics.
 *******************************************************************************/
// clang-format on
#ifndef __SYSTEM_ch32v20x_H
#define __SYSTEM_ch32v20x_H

#ifdef __cplusplus
extern "C" {
#endif

extern uint32_t SystemCoreClock; /* System Clock Frequency (Core Clock) */

/* System_Exported_Functions */
extern void SystemInit(void);
extern void SystemCoreClockUpdate(void);

extern void SetSysClockTo_HSE(void);
extern void SetSysClockTo_48MHz_HSE(void);
extern void SetSysClockTo_56MHz_HSE(void);
extern void SetSysClockTo_72MHz_HSE(void);
extern void SetSysClockTo_96MHz_HSE(void);
extern void SetSysClockTo_120MHz_HSE(void);
extern void SetSysClockTo_144MHz_HSE(void);
extern void SetSysClockTo_48MHz_HSI(void);
extern void SetSysClockTo_56MHz_HSI(void);
extern void SetSysClockTo_72MHz_HSI(void);
extern void SetSysClockTo_96MHz_HSI(void);
extern void SetSysClockTo_120MHz_HSI(void);
extern void SetSysClockTo_144MHz_HSI(void);

#ifdef __cplusplus
}
#endif

#endif /*__CH32V20x_SYSTEM_H */
