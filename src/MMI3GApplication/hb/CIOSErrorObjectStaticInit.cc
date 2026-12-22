/* cflags: -gcc=3.4 -O3 -fno-regmove -fdelayed-branch -fno-strict-aliasing -falign-functions=2 -falign-jumps=1 -falign-loops=1 -falign-labels=1 -fno-exceptions -fno-rtti */
#include "CIOSTraceName.h"

class CIOSErrorObject {
public:
    void construct() __asm__("FUN_08f58a24");
    void destroy() __asm__("FUN_08f58a6c");
};

extern CIOSTraceName traceCIOSErrorObject __asm__("d_09d768ac");
extern CIOSErrorObject errorObject __asm__("d_09d76830");
extern const char textCIOSErrorObject[] __asm__("s_0992f928");

void staticInitCIOSErrorObject(int initialize, int priority) __asm__("FUN_08f58b94");

void staticInitCIOSErrorObject(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        traceCIOSErrorObject.set(textCIOSErrorObject);
    if (int now = priority == 0xffff && initialize == 1)
        errorObject.construct();
    if (int now = priority == 0xffff && initialize == 0)
        errorObject.destroy();
    if (int now = priority == 0xffff && initialize == 0)
        traceCIOSErrorObject.clear();
}
