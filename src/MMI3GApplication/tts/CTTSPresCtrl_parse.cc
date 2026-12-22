/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/telephony */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN8CTelListI9CHBStringE6appendERKS0_=0x08064d54 _ZN9CHBStringC1EPKc=0x08078040 _ZN8CTelListI9CHBStringE9removeAllEv=0x0806e1c4 */

#include "CTTSPresCtrl.h"

extern const CHBTraceInfo d_09d07cbc __asm__("d_09d07cbc");
extern const char s_097112d4[] __asm__("s_097112d4");
extern const char s_097112dc[] __asm__("s_097112dc");
extern const char s_097112e0[] __asm__("s_097112e0");

void CTTSPresCtrl::parseString2List(const CHBString &text, CTTSStringList &list)
{
    CHBTrace trace(&d_09d07cbc);
    list.removeAll();
    if (text.isEmpty() || text == CHBString(s_097112d4))
        return;
    for (CHBStringIterator it = text.begin(); *it; it++) {
        if (*it != ' ') {
            CHBStringIterator end = text.find(CHBString(s_097112dc), it);
            CHBString word = text.mid(it, end - it);
            if (trace.isEnabled(64))
                trace.debug(s_097112e0, word.c_str());
            list.append(word);
            if (!*end)
                break;
            it = end;
        }
    }
}
