/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: _ZN13CNavSemaphoreC1Ev=0x082014ac */
#include "CNavSemaphore.h"
#include "navTrace.h"

extern "C" void *hbMemset(void *to, int value, unsigned size) __asm__("FUN_0804b7cc");
int createSemaphore(void *semaphore) __asm__("FUN_08e88fc0");

extern char navSemaphoreTrace[] __asm__("d_09a5b6a4");
extern const char s_cannotInit[] __asm__("s_0941aa84");

CNavSemaphore::CNavSemaphore()
{
    hbMemset(m_semaphore, 0, sizeof m_semaphore);
    m_timeout = -1;
    int error = createSemaphore(m_semaphore);
    if (error)
        navTrace(navSemaphoreTrace, s_cannotInit, m_semaphore, error);
}
