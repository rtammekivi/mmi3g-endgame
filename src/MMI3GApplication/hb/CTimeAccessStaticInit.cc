/* cflags: -gcc=3.4 -O3 -fno-regmove -fdelayed-branch -fno-strict-aliasing -falign-functions=2 -falign-jumps=1 -falign-loops=1 -falign-labels=1 -fno-exceptions -fno-rtti */
#include "CIOSTraceName.h"

class CTimeAccess {
public:
    void construct(const int &interval, const int &tolerance, int limit) __asm__("FUN_08f577d8");
};

class CIOSObjectLock {
public:
    void destroy() __asm__("FUN_08f56968");
};

extern CIOSTraceName traceCTimeAccess __asm__("d_09d767e4");
extern CTimeAccess timeAccess __asm__("d_09d767e8");
extern CIOSObjectLock timeAccessLock __asm__("d_09d76804");
extern const char textCTimeAccess[] __asm__("s_0992f5bc");

void staticInitCTimeAccess(int initialize, int priority) __asm__("FUN_08f5783c");

void staticInitCTimeAccess(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        timeAccess.construct(50, 25, -1);
    if (int now = priority == 0xffff && initialize == 1)
        traceCTimeAccess.set(textCTimeAccess);
    if (int now = priority == 0xffff && initialize == 0)
        traceCTimeAccess.clear();
    if (int now = priority == 0xffff && initialize == 0)
        timeAccessLock.destroy();
}
