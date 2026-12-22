/* cflags: -gcc=3.4 -O3 -fno-regmove -fdelayed-branch -fno-strict-aliasing -falign-functions=2 -falign-jumps=1 -falign-loops=1 -falign-labels=1 -fno-exceptions -fno-rtti */
#include "CIOSTraceName.h"

class CIOSErrorObject;

class CThreadInfo {
public:
    void construct(int thread, CIOSErrorObject *error, const char *name, int flags) __asm__("FUN_08f59a2c");
};

extern CIOSTraceName traceCThreadInfo __asm__("d_09d768d0");
extern CThreadInfo errorThreadInfo __asm__("d_09d768d4");
extern CIOSErrorObject errorObject __asm__("d_09d76830");
extern const char textErrorThread[] __asm__("s_0992fe8c");
extern const char textCThreadInfo[] __asm__("s_0992fe98");

void staticInitCThreadInfo(int initialize, int priority) __asm__("FUN_08f59a50");

void staticInitCThreadInfo(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        errorThreadInfo.construct(-1, &errorObject, textErrorThread, 0);
    if (int now = priority == 0xffff && initialize == 1)
        traceCThreadInfo.set(textCThreadInfo);
    if (int now = priority == 0xffff && initialize == 0)
        traceCThreadInfo.clear();
}
