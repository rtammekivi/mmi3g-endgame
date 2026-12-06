/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo traceReq __asm__("d_09cdccf8");
extern "C" int lookupName(int, CHBString *) __asm__("FUN_08484efc");
extern "C" int getHandler() __asm__("FUN_08483f60");
extern const char found0848508c[] __asm__("s_0952106c");
extern const char missing0848508c[] __asm__("s_095210a8");
extern "C" int use0848508c(int, int) __asm__("FUN_0848a8f4");
extern const char found0848549c[] __asm__("s_09521238");
extern const char missing0848549c[] __asm__("s_09521270");
extern "C" int use0848549c(int, int) __asm__("FUN_0848a838");
extern const char found08485540[] __asm__("s_095212b4");
extern const char missing08485540[] __asm__("s_095212e8");
extern "C" int use08485540(int, int) __asm__("FUN_0848a7f0");
extern const char found084856e8[] __asm__("s_095213b4");
extern const char missing084856e8[] __asm__("s_095213f0");
extern "C" int use084856e8(int, int) __asm__("FUN_0848a744");
extern const char found0848578c[] __asm__("s_09521438");
extern const char missing0848578c[] __asm__("s_09521470");
extern "C" int use0848578c(int, int) __asm__("FUN_0848a6fc");
extern const char found08485830[] __asm__("s_095214b4");
extern const char missing08485830[] __asm__("s_095214ec");
extern "C" int use08485830(int, int) __asm__("FUN_0848a6b4");

int req0848508c(int self) __asm__("FUN_0848508c");
int req0848508c(int self)
{
    CHBTrace trace(&traceReq);
    CHBString name;
    int obj = lookupName(self, &name);
    if (obj) {
        trace.info(found0848508c, name.c_str());
        use0848508c(obj, getHandler());
    } else {
        trace.warning(missing0848508c, self);
    }
    return 0;
}

int req0848549c(int self) __asm__("FUN_0848549c");
int req0848549c(int self)
{
    CHBTrace trace(&traceReq);
    CHBString name;
    int obj = lookupName(self, &name);
    if (obj) {
        trace.info(found0848549c, name.c_str());
        use0848549c(obj, getHandler());
    } else {
        trace.warning(missing0848549c, self);
    }
    return 0;
}

int req08485540(int self) __asm__("FUN_08485540");
int req08485540(int self)
{
    CHBTrace trace(&traceReq);
    CHBString name;
    int obj = lookupName(self, &name);
    if (obj) {
        trace.info(found08485540, name.c_str());
        use08485540(obj, getHandler());
    } else {
        trace.warning(missing08485540, self);
    }
    return 0;
}

int req084856e8(int self) __asm__("FUN_084856e8");
int req084856e8(int self)
{
    CHBTrace trace(&traceReq);
    CHBString name;
    int obj = lookupName(self, &name);
    if (obj) {
        trace.info(found084856e8, name.c_str());
        use084856e8(obj, getHandler());
    } else {
        trace.warning(missing084856e8, self);
    }
    return 0;
}

int req0848578c(int self) __asm__("FUN_0848578c");
int req0848578c(int self)
{
    CHBTrace trace(&traceReq);
    CHBString name;
    int obj = lookupName(self, &name);
    if (obj) {
        trace.info(found0848578c, name.c_str());
        use0848578c(obj, getHandler());
    } else {
        trace.warning(missing0848578c, self);
    }
    return 0;
}

int req08485830(int self) __asm__("FUN_08485830");
int req08485830(int self)
{
    CHBTrace trace(&traceReq);
    CHBString name;
    int obj = lookupName(self, &name);
    if (obj) {
        trace.info(found08485830, name.c_str());
        use08485830(obj, getHandler());
    } else {
        trace.warning(missing08485830, self);
    }
    return 0;
}
