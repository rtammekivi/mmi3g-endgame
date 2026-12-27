/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN10CValueIterC1ERK6CValue=0x08046884 _ZN6CValueD1Ev=0x08046a20 */
#include "CContainer.h"

class CValueIter {
public:
    CValueIter(const CValue &v);
    void reset(int recurse) __asm__("FUN_0804681c");
    int done() __asm__("FUN_0804680a");
    CValue next(int *key) __asm__("FUN_080468b8");

    CValue mValue;
    char *mCur;
    char *mEnd;
    int mDone;
    int mRecurse;
};

CContainer *rootObject() __asm__("FUN_08048abc");

int CContainer::set(const CValue &v)
{
    int ret = 0;
    if (((CValue &)v).type() == 11) {
        CValueIter it(v);
        it.reset(1);
        while (!it.done()) {
            int key = -1;
            CValue item = it.next(&key);
            if (key != -1)
                rootObject()->member(key)->set(item);
        }
        ret = 1;
    }
    return ret;
}
