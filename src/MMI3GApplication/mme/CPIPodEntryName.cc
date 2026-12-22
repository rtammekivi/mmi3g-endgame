/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 */
#define CHBSTRING_IMPL
#include "CHBString.h"

CHBStringIterator operator+(const CHBStringIterator &it, int n) __asm__("FUN_083be230");
void getEntryName(const CHBString &path, CHBString &name) __asm__("FUN_0878f378");

extern const char separator[] __asm__("s_095f6aec");

void getEntryName(const CHBString &path, CHBString &name)
{
    int first = 0;
    int last = path.length() - 1;
    for (int i = last; i >= 0; i--) {
        if (path.at(i) == '/') {
            if (i == last) {
                last--;
            } else {
                first = i + 1;
                break;
            }
        }
    }
    if (last <= first) {
        name = separator;
    } else {
        name = path.mid(path.begin() + first, last - first + 1);
        if (name.isEmpty())
            name = separator;
    }
}
