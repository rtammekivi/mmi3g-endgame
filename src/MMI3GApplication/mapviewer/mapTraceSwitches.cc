/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"

class CHBTraceArg;
class CHBTraceSwitch;

extern int isDrawJobTraceOn __asm__("d_09a5f718");
extern const char s_drawJobOn[] __asm__("s_09a10224");
extern const char s_drawJobOff[] __asm__("s_09a10228");
extern CHBTraceSwitch drawJobSwitch __asm__("d_09d8a858");
extern CHBTraceArg drawJobSwitchArg __asm__("d_09d8a850");
extern int isProviderTraceOn __asm__("d_09a5f71c");
extern const char s_providerOn[] __asm__("d_09a10fc0");
extern const char s_providerOff[] __asm__("s_09a10fc4");
extern CHBTraceSwitch providerSwitch __asm__("d_09d8a96c");
extern CHBTraceArg providerSwitchArg __asm__("d_09d8a964");

void setSwitchResult(CHBTraceSwitch *result, const CHBTraceArg &arg, const CHBString &value) __asm__("FUN_0807c2c4");
int toggleDrawJobTrace() __asm__("FUN_09338990");
int toggleProviderTrace() __asm__("FUN_0933f29c");

int toggleDrawJobTrace()
{
    isDrawJobTraceOn ^= 1;
    setSwitchResult(&drawJobSwitch, drawJobSwitchArg, isDrawJobTraceOn ? s_drawJobOn : s_drawJobOff);
    return 0;
}

int toggleProviderTrace()
{
    isProviderTraceOn ^= 1;
    setSwitchResult(&providerSwitch, providerSwitchArg, isProviderTraceOn ? s_providerOn : s_providerOff);
    return 0;
}
