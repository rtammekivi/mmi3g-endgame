/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:       _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 */
#include "CHBTrace.h"
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbErrorMsg(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");

extern const CHBTraceInfo tr08401584 __asm__("d_09cdb3e4");
extern const char *const names08401584[] __asm__("d_09505ba8");
class F08401584 {
public:
    void trigger() __asm__("FUN_08401584");
    int isInState(int s) __asm__("FUN_08401024");
    void transition(int p, int f, int t) __asm__("FUN_084014f0");
private:
    char m_0[64];
    struct {
        char m_0[12];
        int m_state;
        int m_inAction;
    } m_sub;
};
void F08401584::trigger()
{
    CHBTrace trace(&tr08401584);
    trace.info((const char *)0x9505884, (const char *)0x95058a0);
    if (m_sub.m_state == 9) {
        hbAssertFailed(1221, (const char *)0x9505808);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x95058c0, (const char *)0x95058f4, (const char *)0x95058ac);
        hbErrorMsg(1224, (const char *)0x9505808, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(6)) {
                transition(3, 6, 4);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info((const char *)0x950590c, names08401584[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr084016b0 __asm__("d_09cdb3e4");
extern const char *const names084016b0[] __asm__("d_09505ba8");
class F084016b0 {
public:
    void trigger() __asm__("FUN_084016b0");
    int isInState(int s) __asm__("FUN_08401024");
    void transition(int p, int f, int t) __asm__("FUN_084014f0");
private:
    char m_0[64];
    struct {
        char m_0[12];
        int m_state;
        int m_inAction;
    } m_sub;
};
void F084016b0::trigger()
{
    CHBTrace trace(&tr084016b0);
    trace.info((const char *)0x9505884, (const char *)0x9505928);
    if (m_sub.m_state == 9) {
        hbAssertFailed(1173, (const char *)0x9505808);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x95058c0, (const char *)0x95058f4, (const char *)0x9505930);
        hbErrorMsg(1176, (const char *)0x9505808, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(4)) {
                transition(3, 4, 5);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info((const char *)0x950590c, names084016b0[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr084017dc __asm__("d_09cdb3e4");
extern const char *const names084017dc[] __asm__("d_09505ba8");
class F084017dc {
public:
    void trigger() __asm__("FUN_084017dc");
    int isInState(int s) __asm__("FUN_08401024");
    void transition(int p, int f, int t) __asm__("FUN_084014f0");
private:
    char m_0[64];
    struct {
        char m_0[12];
        int m_state;
        int m_inAction;
    } m_sub;
};
void F084017dc::trigger()
{
    CHBTrace trace(&tr084017dc);
    trace.info((const char *)0x9505884, (const char *)0x9505940);
    if (m_sub.m_state == 9) {
        hbAssertFailed(1125, (const char *)0x9505808);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x95058c0, (const char *)0x95058f4, (const char *)0x950594c);
        hbErrorMsg(1128, (const char *)0x9505808, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(3)) {
                transition(0, 3, 1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info((const char *)0x950590c, names084017dc[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr08404860 __asm__("d_09cdb400");
extern const char *const names08404860[] __asm__("d_095064f0");
class F08404860 {
public:
    void trigger() __asm__("FUN_08404860");
    int isInState(int s) __asm__("FUN_084030b8");
    void transition(int p, int f, int t) __asm__("FUN_084047cc");
private:
    char m_0[124];
    struct {
        char m_0[52];
        int m_state;
        int m_inAction;
    } m_sub;
};
void F08404860::trigger()
{
    CHBTrace trace(&tr08404860);
    trace.info((const char *)0x95061c0, (const char *)0x95061dc);
    if (m_sub.m_state == 34) {
        hbAssertFailed(3273, (const char *)0x9505fc4);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x950604c, (const char *)0x9506080, (const char *)0x95061ec);
        hbErrorMsg(3276, (const char *)0x9505fc4, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(25)) {
                transition(4, 25, 16);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info((const char *)0x95060c0, names08404860[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr085a2604 __asm__("d_09ce145c");
extern const char *const names085a2604[] __asm__("d_0957890c");
class F085a2604 {
public:
    void trigger() __asm__("FUN_085a2604");
    int isInState(int s) __asm__("FUN_085a1dd0");
    void transition(int p, int f, int t) __asm__("FUN_085a2240");
private:
    char m_0[64];
    struct {
        char m_0[32];
        int m_state;
        int m_inAction;
    } m_sub;
};
void F085a2604::trigger()
{
    CHBTrace trace(&tr085a2604);
    trace.info((const char *)0x9578768, (const char *)0x9578794);
    if (m_sub.m_state == 14) {
        hbAssertFailed(303, (const char *)0x95785f4);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x95786ac, (const char *)0x95786e0, (const char *)0x9578794);
        hbErrorMsg(306, (const char *)0x95785f4, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(1)) {
                transition(0, 1, 8);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info((const char *)0x95786f4, names085a2604[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr085a272c __asm__("d_09ce145c");
extern const char *const names085a272c[] __asm__("d_0957890c");
class F085a272c {
public:
    void trigger() __asm__("FUN_085a272c");
    int isInState(int s) __asm__("FUN_085a1dd0");
    void transition(int p, int f, int t) __asm__("FUN_085a2240");
private:
    char m_0[64];
    struct {
        char m_0[32];
        int m_state;
        int m_inAction;
    } m_sub;
};
void F085a272c::trigger()
{
    CHBTrace trace(&tr085a272c);
    trace.info((const char *)0x9578768, (const char *)0x95787a4);
    if (m_sub.m_state == 14) {
        hbAssertFailed(255, (const char *)0x95785f4);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x95786ac, (const char *)0x95786e0, (const char *)0x95787a4);
        hbErrorMsg(258, (const char *)0x95785f4, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(1)) {
                transition(0, 1, 2);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info((const char *)0x95786f4, names085a272c[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}
