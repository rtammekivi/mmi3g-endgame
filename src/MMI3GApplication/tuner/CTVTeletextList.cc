/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdaPv=0x0807e79c _ZN11CTVPageListD1Ev=0x080624a4 _ZN7CHBListI11CTVTeletextED1Ev=0x0847521c */
#include "CHBList.h"
#include "CTVHI01Types.h"

template CHBList<CTVTeletext>::~CHBList();

int compareBytes(const void *a, const void *b, unsigned n) __asm__("FUN_0804b44c");
int equalPages(const unsigned short *a, const unsigned short *b, int n) __asm__("FUN_0847387c");

int equalPages(const unsigned short *a, const unsigned short *b, int n)
{
    int equal = a == b;
    if (!equal) {
        int valid = (a != 0) & (b != 0);
        if (valid) {
            if (n >= 0) {
                equal = 1;
                if (n > 0)
                    equal = compareBytes(a, b, n * 2) == 0;
            }
        }
    }
    return equal;
}
