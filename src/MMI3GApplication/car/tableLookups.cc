/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceLookup7 __asm__("d_09cfe1f4");
extern const char sLookup7[] __asm__("s_09670264");
extern const unsigned char lookupTable7[] __asm__("d_096713bc");
extern const CHBTraceInfo traceLookup6 __asm__("d_09cfe1dc");
extern const char sLookup6[] __asm__("s_09670274");
extern const unsigned char lookupTable6[] __asm__("d_096713c4");

extern const CHBTraceInfo traceLookup8 __asm__("d_09cfe1e8");
extern const char sLookup8[] __asm__("s_09670250");
extern const unsigned char lookupTable8[] __asm__("d_096713b4");

unsigned char lookup8(void *self, unsigned char *out, unsigned char want) __asm__("FUN_088592a8");
unsigned char lookup7(void *self, unsigned char *out, unsigned char want) __asm__("FUN_08859338");
unsigned char lookup6(void *self, unsigned char *out, unsigned char want) __asm__("FUN_088593b4");

unsigned char lookup7(void *self, unsigned char *out, unsigned char want)
{
    CHBTrace trace(&traceLookup7);
    trace.info(sLookup7);
    for (unsigned char i = 0; i < 7; i++) {
        if (lookupTable7[i] == want) {
            *out = lookupTable7[i];
            return lookupTable7[i];
        }
    }
    return *out;
}

unsigned char lookup6(void *self, unsigned char *out, unsigned char want)
{
    CHBTrace trace(&traceLookup6);
    trace.info(sLookup6);
    for (unsigned char i = 0; i < 6; i++) {
        if (lookupTable6[i] == want) {
            *out = lookupTable6[i];
            return lookupTable6[i];
        }
    }
    return *out;
}

unsigned char lookup8(void *self, unsigned char *out, unsigned char want)
{
    CHBTrace trace(&traceLookup8);
    trace.info(sLookup8);
    for (unsigned char i = 0; i < 8; i++) {
        if (lookupTable8[i] == want) {
            *out = lookupTable8[i];
            return lookupTable8[i];
        }
    }
    return *out;
}

int carLevelKind(void *self) __asm__("FUN_0887734c");
int mapLevelA(void *self, unsigned v) __asm__("FUN_08877378");
int mapLevelB(void *self, unsigned v) __asm__("FUN_08877728");

int mapLevelA(void *self, unsigned v)
{
    if ((unsigned)carLevelKind(self) > 3) {
        switch (v) {
        case 0: return 0;
        case 1: return 3;
        case 2: return 2;
        case 3: return 1;
        case 4: return 4;
        case 5: return 5;
        }
    } else {
        switch (v) {
        case 0: return 0;
        case 2: return 1;
        case 1: return 2;
        case 3: return 3;
        }
    }
    return 0;
}

int mapLevelB(void *self, unsigned v)
{
    if ((unsigned)carLevelKind(self) > 3) {
        switch (v) {
        case 0: return 0;
        case 3: return 1;
        case 2: return 2;
        case 1: return 3;
        case 4: return 4;
        case 5: return 5;
        }
    } else {
        switch (v) {
        case 0: return 0;
        case 1: return 2;
        case 2: return 1;
        case 3: return 3;
        }
    }
    return 0;
}
