#pragma once

#include <stdint.h>
#include <utils/Timekeeping.h>

#if defined(__cplusplus)
extern "C" {
#endif /* __cplusplus */

// Needs a 1 ms tick (SysTick_Config(SystemCoreClock / 1000)).
void delaymS(duration_t msec);
// CH32V20X and CH32V30X: counts the cycles of hw::CycleCounter and starts the counter if it is
// off. CH32V00X: a busy loop for the QingKe V2 core. Both take up to 2^32 - 1 us.
void delayuS(duration_t usec);

#if defined(__cplusplus)
}
#endif /* __cplusplus */
