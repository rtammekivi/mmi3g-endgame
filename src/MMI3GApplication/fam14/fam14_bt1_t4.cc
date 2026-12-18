/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:      _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 */
#include "CHBTrace.h"
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbErrorMsg(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");

extern const CHBTraceInfo tr080e5d30 __asm__("d_09a6c95c");
extern const char *const names080e5d30[] __asm__("d_093e5a0c");
class F080e5d30 {
public:
    void trigger() __asm__("FUN_080e5d30");
    int isInState(int s) __asm__("FUN_080e58e0");
    void transition(int p, int f, int t) __asm__("FUN_080e59f8");
private:
    char m_0[64];
    struct {
        char m_0[8];
        int m_state;
        int m_inAction;
    } m_sub;
};
void F080e5d30::trigger()
{
    CHBTrace trace(&tr080e5d30);
    trace.info((const char *)0x93e52b8, (const char *)0x93e535c);
    if (m_sub.m_state == 12) {
        hbAssertFailed(1843, (const char *)0x93e5230);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x93e5300, (const char *)0x93e5334, (const char *)0x93e5374);
        hbErrorMsg(1846, (const char *)0x93e5230, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(2)) {
                transition(1, 2, 7);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info((const char *)0x93e5340, names080e5d30[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr080e5fb4 __asm__("d_09a6c95c");
extern const char *const names080e5fb4[] __asm__("d_093e5a0c");
class F080e5fb4 {
public:
    void trigger() __asm__("FUN_080e5fb4");
    int isInState(int s) __asm__("FUN_080e58e0");
    void transition(int p, int f, int t) __asm__("FUN_080e59f8");
private:
    char m_0[64];
    struct {
        char m_0[8];
        int m_state;
        int m_inAction;
    } m_sub;
};
void F080e5fb4::trigger()
{
    CHBTrace trace(&tr080e5fb4);
    trace.info((const char *)0x93e52b8, (const char *)0x93e53c8);
    if (m_sub.m_state == 12) {
        hbAssertFailed(1734, (const char *)0x93e5230);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x93e5300, (const char *)0x93e5334, (const char *)0x93e53dc);
        hbErrorMsg(1737, (const char *)0x93e5230, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(2)) {
                transition(1, 2, 3);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info((const char *)0x93e5340, names080e5fb4[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr083d4cb4 __asm__("d_09cda0d8");
extern const char *const names083d4cb4[] __asm__("d_094f927c");
class F083d4cb4 {
public:
    void trigger() __asm__("FUN_083d4cb4");
    int isInState(int s) __asm__("FUN_083d49ec");
    void transition(int p, int f, int t) __asm__("FUN_083d4ac8");
private:
    char m_0[64];
    struct {
        char m_0[0];
        int m_state;
        int m_inAction;
    } m_sub;
};
void F083d4cb4::trigger()
{
    CHBTrace trace(&tr083d4cb4);
    trace.info((const char *)0x94f9020, (const char *)0x94f903c);
    if (m_sub.m_state == 10) {
        hbAssertFailed(720, (const char *)0x94f8f88);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x94f9070, (const char *)0x94f90a4, (const char *)0x94f9050);
        hbErrorMsg(723, (const char *)0x94f8f88, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(2)) {
                transition(0, 2, 3);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info((const char *)0x94f90b8, names083d4cb4[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr083d4f7c __asm__("d_09cda0d8");
extern const char *const names083d4f7c[] __asm__("d_094f927c");
class F083d4f7c {
public:
    void trigger() __asm__("FUN_083d4f7c");
    int isInState(int s) __asm__("FUN_083d49ec");
    void transition(int p, int f, int t) __asm__("FUN_083d4ac8");
private:
    char m_0[64];
    struct {
        char m_0[0];
        int m_state;
        int m_inAction;
    } m_sub;
};
void F083d4f7c::trigger()
{
    CHBTrace trace(&tr083d4f7c);
    trace.info((const char *)0x94f9134, (const char *)0x94f915c);
    if (m_sub.m_state == 10) {
        hbAssertFailed(615, (const char *)0x94f8f88);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x94f9070, (const char *)0x94f90a4, (const char *)0x94f915c);
        hbErrorMsg(618, (const char *)0x94f8f88, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(3)) {
                transition(0, 3, 4);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info((const char *)0x94f90b8, names083d4f7c[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr083d5654 __asm__("d_09cda0d8");
extern const char *const names083d5654[] __asm__("d_094f927c");
class F083d5654 {
public:
    void trigger() __asm__("FUN_083d5654");
    int isInState(int s) __asm__("FUN_083d49ec");
    void transition(int p, int f, int t) __asm__("FUN_083d4ac8");
private:
    char m_0[64];
    struct {
        char m_0[0];
        int m_state;
        int m_inAction;
    } m_sub;
};
void F083d5654::trigger()
{
    CHBTrace trace(&tr083d5654);
    trace.info((const char *)0x94f9134, (const char *)0x94f91c0);
    if (m_sub.m_state == 10) {
        hbAssertFailed(270, (const char *)0x94f8f88);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x94f9070, (const char *)0x94f90a4, (const char *)0x94f91c0);
        hbErrorMsg(273, (const char *)0x94f8f88, msg.c_str());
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
                trace.info((const char *)0x94f90b8, names083d5654[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}
