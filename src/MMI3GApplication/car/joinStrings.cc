/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZNK7CHBListI9CHBStringEixEi=0x0806c590 */
#include "CHBString.h"
#include "CHBList.h"

extern const char sJoinSeparator[] __asm__("s_096813ec");

void joinStrings(const CHBList<CHBString> &list, CHBString &out) __asm__("FUN_0887de30");
void joinStrings(const CHBList<CHBString> &list, CHBString &out)
{
    for (int i = 0; i < list.count(); i++) {
        if (i)
            out.append(sJoinSeparator);
        out += list[i];
    }
}
