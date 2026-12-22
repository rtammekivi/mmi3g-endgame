/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-loop-optimize */
#include "CGrmWayNumberPool.h"
#include "navTrace.h"

class CGrmWay;

CGrmWay *getWay(int number) __asm__("FUN_08ecfe04");
int isWayUsed(CGrmWay *way) __asm__("FUN_08ecc760");
void clearWay(CGrmWay *way, int mode) __asm__("FUN_08ecc294");
extern const char s_acquireFailed[] __asm__("s_0941ab38");

int CGrmWayNumberPool::acquire()
{
    int number = -1;
    if (m_semaphore.acquire() == 1) {
        int i = 0;
        int last = NumberOfWays - 1;
        int offset = 0;
        do {
            SGrmWayNumber *entry = (SGrmWayNumber *)(offset + (int)this);
            i++;
            if (!entry->m_used) {
                number = entry->m_number;
                entry->m_used = 1;
                break;
            }
            offset += sizeof(SGrmWayNumber);
        } while (i <= last);
        m_semaphore.release();
    }
    CGrmWay *way = getWay(number);
    if (way) {
        if (isWayUsed(way))
            clearWay(way, 0);
    } else {
        navPrint(s_acquireFailed);
        number = -1;
    }
    return number;
}
