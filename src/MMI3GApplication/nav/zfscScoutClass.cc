/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/nav */
#include "rgTrace.h"

enum {
    SCOUT_STARTED = 0x01,
    SCOUT_EXTRA = 0x08,
    SCOUT_2 = 0x10,
    SCOUT_1 = 0x20,
    SCOUT_TMC = 0x40
};

extern const unsigned char scoutFlags[] __asm__("d_0945fc38");
extern int currentScout __asm__("d_09cb05d4");
extern const char s_isRequest[] __asm__("s_0946085c");
extern const char s_idle[] __asm__("s_09460cc8");
extern const char s_scout2To1[] __asm__("s_09460ce0");
extern const char s_isScout1[] __asm__("s_09460cec");
extern const char s_unknownScout[] __asm__("s_09460d08");
extern const char s_unknownClass[] __asm__("s_09460d20");

int zfsc_check_scout(int scout, const char *caller) __asm__("FUN_082a2d78");
void setScout(const char *cause, int scout) __asm__("FUN_082a2bf4");

int zfsc_scout_isrequest(int scout) __asm__("FUN_082a2ea0");
int now_sc1(const char *caller) __asm__("FUN_082a39e4");
int same_class(int scout) __asm__("FUN_082a3a94");

int zfsc_scout_isrequest(int scout)
{
    if (zfsc_check_scout(scout, s_isRequest)) {
        if (!(scoutFlags[scout] & SCOUT_STARTED))
            return 0;
        if (scoutFlags[scout] & SCOUT_1)
            return 1;
        if (scoutFlags[scout] & SCOUT_2)
            return 2;
        if (scoutFlags[scout] & SCOUT_EXTRA)
            return 3;
        if (scoutFlags[scout] & SCOUT_TMC)
            return 4;
    }
    return 0;
}

int now_sc1(const char *caller)
{
    switch (currentScout) {
    case 0:
        rgTrace(&traceError, s_idle, caller);
        return 0;
    case 1:
    case 4:
    case 7:
    case 10:
    case 13:
    case 16:
    case 19:
        setScout(s_scout2To1, 22);
        return 1;
    case 2:
    case 5:
    case 8:
    case 11:
    case 14:
    case 17:
    case 20:
        setScout(s_scout2To1, 23);
        return 2;
    case 3:
    case 6:
    case 9:
    case 12:
    case 15:
    case 18:
    case 21:
        setScout(s_scout2To1, 24);
        return 3;
    case 22:
    case 23:
    case 24:
        rgTrace(&traceError, s_isScout1, caller);
        return 0;
    default:
        rgTrace(&traceSpeech, s_unknownScout, caller, currentScout);
        return 0;
    }
}

int same_class(int scout)
{
    if (scout == currentScout)
        return 1;
    switch (currentScout) {
    case 0:
        return 0;
    case 1:
    case 4:
    case 7:
    case 10:
    case 13:
    case 16:
    case 19:
    case 22:
        return currentScout <= scout && scout <= currentScout + 2;
    case 2:
    case 5:
    case 8:
    case 11:
    case 14:
    case 17:
    case 20:
    case 23:
        return currentScout - 1 <= scout && scout <= currentScout - 1 + 2;
    case 3:
    case 6:
    case 9:
    case 12:
    case 15:
    case 18:
    case 21:
    case 24:
        return currentScout - 2 <= scout && scout <= currentScout;
    default:
        rgTrace(&traceSpeech, s_unknownClass, currentScout);
        return 0;
    }
}
