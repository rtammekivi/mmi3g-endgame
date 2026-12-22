/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBString.h"

bool equalStrings(const CHBString *left, const CHBString *right, int count) __asm__("FUN_081d7c90");

bool equalStrings(const CHBString *left, const CHBString *right, int count)
{
    bool equal = left == right;
    if (left != right && ((left != 0 && right != 0) != 0)) {
        if (count >= 0) {
            equal = true;
            while (count-- > 0 && equal) {
                if (!(left[count] == right[count]))
                    equal = false;
            }
        }
    }
    return equal;
}
