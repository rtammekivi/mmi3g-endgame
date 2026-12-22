/* cflags: -gcc=3.4 -O3 -fno-regmove -fdelayed-branch -fno-strict-aliasing -falign-functions=2 -falign-jumps=1 -falign-loops=1 -falign-labels=1 -fno-exceptions -fno-rtti */
#include "CIOSTraceName.h"

class CIOSObjectLock {
public:
    void construct(const char *name) __asm__("FUN_08f5687c");
    void destroy() __asm__("FUN_08f56968");
};

extern CIOSTraceName traceCIOSObject __asm__("d_09d768b0");
extern CIOSObjectLock globalLock __asm__("d_09d768b4");
extern const char textCIOSObject[] __asm__("s_0992fb50");
extern const char textGlobal[] __asm__("s_0992fb48");

void staticInitCIOSObject(int initialize, int priority) __asm__("FUN_08f5967c");

void staticInitCIOSObject(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        globalLock.construct(textGlobal);
    if (int now = priority == 0xffff && initialize == 1)
        traceCIOSObject.set(textCIOSObject);
    if (int now = priority == 0xffff && initialize == 0)
        traceCIOSObject.clear();
    if (int now = priority == 0xffff && initialize == 0)
        globalLock.destroy();
}
