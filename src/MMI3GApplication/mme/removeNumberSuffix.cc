/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"

int stringToInt(const char *s) __asm__("FUN_0804c9d8");
CHBString leftOf(const CHBString &s, int n) __asm__("FUN_080793a8");

extern const char sSeparator[] __asm__("s_095ffc4c");
extern const char sZero[] __asm__("s_095ffc50");
extern const char sNumber[] __asm__("s_095ffc54");

void removeNumberSuffix(CHBString &name) __asm__("FUN_0879cf80");

void removeNumberSuffix(CHBString &name)
{
    CHBString separator(sSeparator);
    CHBStringIterator at = name.findLast(separator);
    CHBString number;
    if (at != name.end()) {
        int n = at - name.begin();
        if (n > 0) {
            number = name.mid(name.length() - n - 1);
            if (number.isEmpty() || number == CHBString(sZero)) {
                name = leftOf(name, n);
            } else {
                int value = stringToInt(number.c_str());
                int length = number.length();
                if (value > 0) {
                    number.format(sNumber, value);
                    if (number.length() == length)
                        name = leftOf(name, n);
                }
            }
        }
    }
}
