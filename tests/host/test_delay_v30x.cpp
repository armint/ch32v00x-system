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

// The delay thread can see a torn value (new low word, old high word) for a moment. Thus no step
// of a test may cross the carry of the low word before its final step.
void setCounter(uint64_t value) {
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
   std::atomic<bool> started{false};
   std::atomic<bool> done{false};
   std::thread t([&] {
      started = true;
      delayuS(usec);
      done = true;
   });
   while(!started) {
      std::this_thread::yield();
   }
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
   checkDelay(0x6'0000'0000ull - 10 * 144, 10, 10ull * 144); // ends on the carry of the low word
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

   // A core clock that is not whole MHz, and one below 1 MHz (96 MHz with HPRE /128).
   hostSysTick.CTLR = ctlrStclk | ctlrSte;
   SystemCoreClock = 72500000;
   checkDelay(0, 100, 100ull * 72500 / 1000);
   SystemCoreClock = 750000;
   checkDelay(0, 1'234'567, 1'234'567ull * 750 / 1000);

   return failures;
}
