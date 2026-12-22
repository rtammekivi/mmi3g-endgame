/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringC1EPKc=0x08078040 */
#include "CDialupPresCtrl.h"

extern const char textTableEmpty[] __asm__("s_096a1208");
extern const char textUnknownValue[] __asm__("s_096a1238");

const char *CDialupPresCtrl::valueToString(const SValueString *table, int value)
{
    int count = 0;
    while (table[count].text != 0) {
        if (value == table[count].value)
            return table[count].text;
        count++;
    }
    CHBString message;
    if (count == 0)
        message = textTableEmpty;
    else
        message.format(textUnknownValue, table[count - 1].text, value);
    return message.text();
}
