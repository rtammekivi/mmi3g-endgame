/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/fuf -fcheck-new */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 __divdi3_i4=0x0804ab70 */
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char sourceFileNumberText[] __asm__("s_0986e590");
extern char numberText[20] __asm__("d_09d1157c");

CHBString toText(int number) __asm__("FUN_08e7122c");
CHBString toText(int number)
{
    long long value = number;
    numberText[19] = 0;
    if (number < 0)
        value = -value;
    int position = 19;
    do {
        position--;
        numberText[position] = value % 10 + '0';
        value /= 10;
    } while ((position != 0 && value != 0) != 0);
    if (!position)
        hbAssertFailed(50, sourceFileNumberText);
    if (number < 0)
        numberText[--position] = '-';
    return &numberText[position];
}
