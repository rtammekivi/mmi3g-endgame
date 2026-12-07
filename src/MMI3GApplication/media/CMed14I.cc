/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"

extern const char s0_087970ec[] __asm__("s_095fb498");
CHBStringIterator add087970ec(const CHBStringIterator &it, int n) __asm__("FUN_083be230");
CHBString mid087970ec(const CHBString *s, const CHBStringIterator &from, int n) __asm__("FUN_080790b8");

void f087970ec(const CHBString *self, CHBString *out) __asm__("FUN_087970ec");

void f087970ec(const CHBString *self, CHBString *out)
{
    int end = self->length() - 1;
    int start = 0;
    for (int i = end; i >= 0; i--) {
        if (self->at(i) == '/') {
            if (i == end) {
                end--;
            } else {
                start = i + 1;
                break;
            }
        }
    }
    if (end > start) {
        *out = mid087970ec(self, add087970ec(self->begin(), start), end - start + 1);
    } else {
        *out = s0_087970ec;
        return;
    }
    if (out->length() == 0)
        *out = s0_087970ec;
}
