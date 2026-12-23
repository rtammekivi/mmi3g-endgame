/* cflags: -gcc=3.4 -O3 -fno-regmove -fdelayed-branch -fno-strict-aliasing -falign-functions=2 -falign-jumps=1 -falign-loops=1 -falign-labels=1 -fno-exceptions -fno-rtti -fno-inline-functions -fno-gcse -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: _ZN13CIOSTimerListC1ERKiS1_i=0x08f577d8 _ZN9CNdrMutexC1Ei=0x08f568e0 _ZN9CNdrMutexD1Ev=0x08f56968 memcpy=0x08049910 */
#include "CIOSTimerList.h"
#include "ndrTrace.h"

extern "C" void *memcpy(void *target, const void *source, unsigned size);
void *hbRealloc(void *memory, unsigned size) __asm__("FUN_0805e680");

extern int invalidTimer __asm__("d_09a5c474");
extern CIOSObject errorObject __asm__("d_09d76830");
extern const char sGrowFailed[] __asm__("s_0992f588");

int CIOSTimerList::grow(const int &count)
{
    int capacity = m_capacity + count;
    m_timers = (CIOSTimer *)hbRealloc(m_timers, capacity * sizeof(CIOSTimer));
    if (m_timers == 0) {
        ndrTraceCritical(sGrowFailed);
        return -1;
    }
    for (int i = m_capacity; i < capacity; i++)
        memcpy(&m_timers[i], &m_invalid, sizeof(CIOSTimer));
    int previous = m_capacity;
    m_capacity = capacity;
    return previous;
}

void CIOSTimerList::init(const int &initial, const int &growth)
{
    m_growth = growth;
    m_capacity = 0;
    m_count = 0;
    m_timers = 0;
    grow(initial);
}

CIOSTimerList::CIOSTimerList(const int &initial, const int &growth, int timeout)
    : m_invalid(&invalidTimer, -1, &errorObject), m_mutex(2)
{
    m_timeout = timeout;
    init(int(initial), int(growth));
}
