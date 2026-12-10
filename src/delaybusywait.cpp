#include <wch_device.h>

#include "delaybusywait.h"

// SYSTICK_64BIT comes from the family header (wch_device.h)
#if defined(SYSTICK_64BIT)
#include "peripherals/CycleCounter.h"
#endif

void delaymS(duration_t msec) {
   auto end = getUptimeTicks() + msec;
   while(getUptimeTicks() < end)
      ;
}

#if defined(SYSTICK_64BIT)

// CH32V20X and CH32V30X: count core clock cycles. The time does not depend on the loop speed of
// the core, the flash wait states or interrupts during the delay.
void delayuS(duration_t usec) {
   hw::CycleCounter::start();
   const uint64_t begin = hw::CycleCounter::count64();
   // In kHz, because SystemCoreClock is HCLK and the AHB prescaler can make it less than 1 MHz.
   // Whole milliseconds and the rest apart: no 64-bit division in the image. A fraction below
   // 1 kHz is dropped.
   const uint32_t kHz = SystemCoreClock / 1000u;
   const uint64_t cycles = static_cast<uint64_t>(usec / 1000u) * kHz + (usec % 1000u) * kHz / 1000u;
   while(hw::CycleCounter::count64() - begin < cycles)
      ;
}

#else

// CH32V00X: the QingKe V2 core has no cycle counter, and its SysTick counter starts again at each
// tick. Thus a busy loop. This number is processor specific: 6 cycles per loop on the V2 core.
constexpr uint32_t CyclesPerLoop = 6;
// This is the amount of cycles spent in the delayuS method before entering the wait loop. This is also processor specific.
constexpr uint32_t OneTimeCycles = 630;

// loops must not be 0. The local label lets the compiler place the loop more than once.
static inline void spin(uint32_t loops) {
   asm volatile("1:"
                "SUB %[count], %[count], %[dec];"
                "BNEZ %[count], 1b;"
                : [count] "+r"(loops)
                : [dec] "r"(1)
                :);
}

void delayuS(duration_t usec) {
   const uint32_t loopsPerMs = SystemCoreClock / (CyclesPerLoop * 1000);
   // One millisecond at a time: loopsPerMs * usec would overflow 32 bits above about 0.5 s.
   for(; usec >= 1000; usec -= 1000) {
      spin(loopsPerMs);
   }
   uint32_t loops = loopsPerMs * usec / 1000;

   if(loops <= (OneTimeCycles / CyclesPerLoop) + 1) {
      return;
   }
   spin(loops - OneTimeCycles / CyclesPerLoop); // cycle count for entry/exit and above calculations
}

#endif
