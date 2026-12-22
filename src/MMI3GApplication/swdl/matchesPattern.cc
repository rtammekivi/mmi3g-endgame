/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c strchr=0x0804ce00 strlen=0x0804cc08 */
#include "CASWDLString.h"

extern "C" {
char *strchr(const char *text, int c);
unsigned strlen(const char *text);
}

int matchesPattern(int, const CASWDLString &name, const CASWDLString &pattern) __asm__("FUN_086e5c54");

int matchesPattern(int, const CASWDLString &name, const CASWDLString &pattern)
{
    int isWild = 0;
    const char *text = name.c_str();
    const char *mask = pattern.c_str();
    while (*text && *mask) {
        switch (*mask) {
        case '*':
            mask++;
            isWild = 1;
            break;
        case '?':
            mask++;
            text++;
            break;
        default:
            if (isWild) {
                const char *found = strchr(text, *mask);
                if (found) {
                    text = found;
                    mask++;
                    text++;
                    isWild = 0;
                } else {
                    return 0;
                }
            } else if (*mask == *text) {
                mask++;
                text++;
            } else {
                return 0;
            }
            break;
        }
    }
    if (!*text && *mask == '*' && strlen(mask) == 1)
        return 1;
    if (!*mask) {
        int isMatch = !*text;
        if (!isMatch)
            isMatch = isWild;
        if (isMatch)
            return 1;
    }
    return 0;
}
