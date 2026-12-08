#pragma once

#include <wch_device.h>

namespace Interrupt {

using Handler_t = void (*)();

using AdvancedHandler_t = void (*)(void *);

void connectHandler(IRQn_Type IRQn, Handler_t handler);

void connectHandler(IRQn_Type IRQn, AdvancedHandler_t handler, void *arg);

void releaseHandler(IRQn_Type IRQn);

AdvancedHandler_t getAdvancedHandler(IRQn_Type irq);

Handler_t getHandler(IRQn_Type irq);

// Helper to bind a class member function to an interrupt using
// AdvancedHandler_t
template <typename T, void (T::*Method)()>
static void _memberThunk(void *arg) {
   (static_cast<T *>(arg)->*Method)();
}

template <typename T, void (T::*Method)()>
static void connectMemberHandler(IRQn_Type IRQn, T &instance) {
   connectHandler(IRQn, &_memberThunk<T, Method>, static_cast<void *>(&instance));
}

class BlockingSection {
   int8_t irqn;

   public:
   explicit BlockingSection(IRQn_Type IRQn);

   // Not virtual: a virtual destructor adds a vtable and a deleting destructor,
   // which pull in operator delete.
   ~BlockingSection();

   BlockingSection(const BlockingSection &) = delete;
   BlockingSection &operator=(const BlockingSection &) = delete;
};

namespace detail {
#if defined(__riscv)
// Inline, so that a build without LTO has no function call in each critical section. The WCH
// __get_MSTATUS() and __set_MSTATUS() are not inline, and __disable_irq() has no "memory"
// clobber, so these asm statements are also the compiler barriers of the section.
// always_inline: at -Os GCC keeps them out of line, and a call in an interrupt handler makes it
// save all caller-saved registers, on an FPU core also the FPU ones. The code is rarely larger.
[[gnu::always_inline]] inline uint32_t saveAndDisableInterrupts() {
   uint32_t state;
   asm volatile("csrr %0, mstatus" : "=r"(state) : : "memory");
   __disable_irq();
   asm volatile("" : : : "memory");
   return state;
}

[[gnu::always_inline]] inline void restoreInterrupts(uint32_t state) {
   asm volatile("csrw mstatus, %0" : : "r"(state) : "memory");
}
#else
// The host tests define these.
uint32_t saveAndDisableInterrupts();
void restoreInterrupts(uint32_t state);
#endif
} // namespace detail

class CriticalSection {
   uint32_t _state;

   public:
   [[gnu::always_inline]] CriticalSection()
      : _state(detail::saveAndDisableInterrupts()) {
   }

   [[gnu::always_inline]] ~CriticalSection() {
      detail::restoreInterrupts(_state);
   }

   CriticalSection(const CriticalSection &) = delete;
   CriticalSection &operator=(const CriticalSection &) = delete;
};
} // namespace Interrupt
