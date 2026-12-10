// Host test of delayuS() on CH32V30x (src/delaybusywait.cpp): it waits for the cycle count of the
// request on hw::CycleCounter. The SysTick registers are host variables (stubs-systick-v30x/). The
// delay runs in a second thread, and the test plays the counter: it moves the count and checks
// that the delay ends at the right count, not before.
//
// Not tested: the real counter speed. The VPP switch-on of OpenMUPP v1 checks it with a scope.

#include "check.h"
#include "delaybusywait.h"
#include <wch_device.h>

#include <atomic>
#include <chrono>
#include <thread>

SysTick_Type hostSysTick;
uint32_t SystemCoreClock = 144000000;

timestamp_t getUptimeTicks() {
   return 0; // delaymS() is not tested here
}

namespace {

constexpr uint32_t ctlrSte = 1u << 0;
constexpr uint32_t ctlrStclk = 1u << 2;

void setCounter(uint64_t value) {
   // Low word first, then high: the delay thread can see a torn value for a moment. count64()
   // reads CNTH again, but the test writes the low word first, so the torn value is lower.
   hostSysTick.CNT = static_cast<uint32_t>(value);
   hostSysTick.CNTH = static_cast<uint32_t>(value >> 32);
}

void settle() {
   std::this_thread::sleep_for(std::chrono::milliseconds(20));
}

// Starts delayuS(usec) at count begin. Checks that it still waits at begin + cycles - 1 and
// that it ends at begin + cycles.
void checkDelay(uint64_t begin, duration_t usec, uint64_t cycles) {
   setCounter(begin);
   std::atomic<bool> done{false};
   std::thread t([&] {
      delayuS(usec);
      done = true;
   });
   settle();
   CHECK(!done);
   setCounter(begin + cycles - 1);
   settle();
   CHECK(!done);
   setCounter(begin + cycles);
   t.join();
   CHECK(done);
}

} // namespace

int main() {
   hostSysTick.CTLR = ctlrStclk | ctlrSte; // as after SysTick_Config()

   checkDelay(1000, 200, 200ull * 144);                 // the VPP overlap of OpenMUPP v1
   checkDelay(0x5'ffff'ff00ull, 10, 10ull * 144);       // across a carry of the low word
   checkDelay(7, 60'000'000, 60'000'000ull * 144);      // 60 s: more than 2^32 cycles
   checkDelay(7, 4'294'967'295u, 4'294'967'295ull * 144); // the largest request

   // delayuS(0) returns at once.
   setCounter(42);
   delayuS(0);
   CHECK(true);

   // A counter that is off: delayuS() starts it at the core clock, without the interrupt.
   hostSysTick.CTLR = 0;
   checkDelay(0, 1, 144);
   CHECK(hostSysTick.CTLR == (ctlrStclk | ctlrSte));

   // A core clock that is not whole MHz: the fraction is dropped (here 0.5 MHz).
   hostSysTick.CTLR = ctlrStclk | ctlrSte;
   SystemCoreClock = 72500000;
   checkDelay(0, 100, 100ull * 72);

   return failures;
}
