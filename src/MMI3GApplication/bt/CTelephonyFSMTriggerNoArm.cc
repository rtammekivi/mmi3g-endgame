/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:            _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 */
#include "CHBTrace.h"
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbErrorMsg(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");

struct FSMSub {
    char m_0[24];
    int m_state;
    int m_inAction;
};
extern const CHBTraceInfo tr09222348 __asm__("d_09d83500");
extern const char *const names09222348[] __asm__("d_099e7044");
class F09222348 {
public:
    void trigger() __asm__("FUN_09222348");
private:
    char m_0[252];
    FSMSub m_sub;
};
void F09222348::trigger()
{
    CHBTrace trace(&tr09222348);
    trace.info((const char *)0x99e615c, (const char *)0x99e6178);
    if (m_sub.m_state == 59) {
        hbAssertFailed(4778, (const char *)0x99e6124);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e61a4, (const char *)0x99e61d8, (const char *)0x99e6188);
        hbErrorMsg(4781, (const char *)0x99e6124, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            if (trace.isEnabled(8))
                trace.info((const char *)0x99e61e8, names09222348[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr0922258c __asm__("d_09d83500");
extern const char *const names0922258c[] __asm__("d_099e7044");
class F0922258c {
public:
    void trigger() __asm__("FUN_0922258c");
private:
    char m_0[252];
    FSMSub m_sub;
};
void F0922258c::trigger()
{
    CHBTrace trace(&tr0922258c);
    trace.info((const char *)0x99e615c, (const char *)0x99e6278);
    if (m_sub.m_state == 59) {
        hbAssertFailed(4184, (const char *)0x99e6124);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e61a4, (const char *)0x99e61d8, (const char *)0x99e6290);
        hbErrorMsg(4187, (const char *)0x99e6124, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            if (trace.isEnabled(8))
                trace.info((const char *)0x99e61e8, names0922258c[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr092227fc __asm__("d_09d83500");
extern const char *const names092227fc[] __asm__("d_099e7044");
class F092227fc {
public:
    void trigger() __asm__("FUN_092227fc");
private:
    char m_0[252];
    FSMSub m_sub;
};
void F092227fc::trigger()
{
    CHBTrace trace(&tr092227fc);
    trace.info((const char *)0x99e615c, (const char *)0x99e62e0);
    if (m_sub.m_state == 59) {
        hbAssertFailed(4032, (const char *)0x99e6124);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e61a4, (const char *)0x99e61d8, (const char *)0x99e62f0);
        hbErrorMsg(4035, (const char *)0x99e6124, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            if (trace.isEnabled(8))
                trace.info((const char *)0x99e61e8, names092227fc[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr092228f8 __asm__("d_09d83500");
extern const char *const names092228f8[] __asm__("d_099e7044");
class F092228f8 {
public:
    void trigger() __asm__("FUN_092228f8");
private:
    char m_0[252];
    FSMSub m_sub;
};
void F092228f8::trigger()
{
    CHBTrace trace(&tr092228f8);
    trace.info((const char *)0x99e615c, (const char *)0x99e6308);
    if (m_sub.m_state == 59) {
        hbAssertFailed(3995, (const char *)0x99e6124);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e61a4, (const char *)0x99e61d8, (const char *)0x99e6318);
        hbErrorMsg(3998, (const char *)0x99e6124, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            if (trace.isEnabled(8))
                trace.info((const char *)0x99e61e8, names092228f8[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr092229f4 __asm__("d_09d83500");
extern const char *const names092229f4[] __asm__("d_099e7044");
class F092229f4 {
public:
    void trigger() __asm__("FUN_092229f4");
private:
    char m_0[252];
    FSMSub m_sub;
};
void F092229f4::trigger()
{
    CHBTrace trace(&tr092229f4);
    trace.info((const char *)0x99e615c, (const char *)0x99e6334);
    if (m_sub.m_state == 59) {
        hbAssertFailed(3958, (const char *)0x99e6124);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e61a4, (const char *)0x99e61d8, (const char *)0x99e6350);
        hbErrorMsg(3961, (const char *)0x99e6124, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            if (trace.isEnabled(8))
                trace.info((const char *)0x99e61e8, names092229f4[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09222af0 __asm__("d_09d83500");
extern const char *const names09222af0[] __asm__("d_099e7044");
class F09222af0 {
public:
    void trigger() __asm__("FUN_09222af0");
private:
    char m_0[252];
    FSMSub m_sub;
};
void F09222af0::trigger()
{
    CHBTrace trace(&tr09222af0);
    trace.info((const char *)0x99e615c, (const char *)0x99e6374);
    if (m_sub.m_state == 59) {
        hbAssertFailed(3794, (const char *)0x99e6124);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e61a4, (const char *)0x99e61d8, (const char *)0x99e6390);
        hbErrorMsg(3797, (const char *)0x99e6124, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            if (trace.isEnabled(8))
                trace.info((const char *)0x99e61e8, names09222af0[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09222bec __asm__("d_09d83500");
extern const char *const names09222bec[] __asm__("d_099e7044");
class F09222bec {
public:
    void trigger() __asm__("FUN_09222bec");
private:
    char m_0[252];
    FSMSub m_sub;
};
void F09222bec::trigger()
{
    CHBTrace trace(&tr09222bec);
    trace.info((const char *)0x99e615c, (const char *)0x99e63b8);
    if (m_sub.m_state == 59) {
        hbAssertFailed(3757, (const char *)0x99e6124);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e61a4, (const char *)0x99e61d8, (const char *)0x99e63d0);
        hbErrorMsg(3760, (const char *)0x99e6124, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            if (trace.isEnabled(8))
                trace.info((const char *)0x99e61e8, names09222bec[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09222ce8 __asm__("d_09d83500");
extern const char *const names09222ce8[] __asm__("d_099e7044");
class F09222ce8 {
public:
    void trigger() __asm__("FUN_09222ce8");
private:
    char m_0[252];
    FSMSub m_sub;
};
void F09222ce8::trigger()
{
    CHBTrace trace(&tr09222ce8);
    trace.info((const char *)0x99e615c, (const char *)0x99e63f0);
    if (m_sub.m_state == 59) {
        hbAssertFailed(3624, (const char *)0x99e6124);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e61a4, (const char *)0x99e61d8, (const char *)0x99e63f8);
        hbErrorMsg(3627, (const char *)0x99e6124, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            if (trace.isEnabled(8))
                trace.info((const char *)0x99e61e8, names09222ce8[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09222de4 __asm__("d_09d83500");
extern const char *const names09222de4[] __asm__("d_099e7044");
class F09222de4 {
public:
    void trigger() __asm__("FUN_09222de4");
private:
    char m_0[252];
    FSMSub m_sub;
};
void F09222de4::trigger()
{
    CHBTrace trace(&tr09222de4);
    trace.info((const char *)0x99e615c, (const char *)0x99e640c);
    if (m_sub.m_state == 59) {
        hbAssertFailed(3469, (const char *)0x99e6124);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e61a4, (const char *)0x99e61d8, (const char *)0x99e641c);
        hbErrorMsg(3472, (const char *)0x99e6124, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            if (trace.isEnabled(8))
                trace.info((const char *)0x99e61e8, names09222de4[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09222ee0 __asm__("d_09d83500");
extern const char *const names09222ee0[] __asm__("d_099e7044");
class F09222ee0 {
public:
    void trigger() __asm__("FUN_09222ee0");
private:
    char m_0[252];
    FSMSub m_sub;
};
void F09222ee0::trigger()
{
    CHBTrace trace(&tr09222ee0);
    trace.info((const char *)0x99e615c, (const char *)0x99e6434);
    if (m_sub.m_state == 59) {
        hbAssertFailed(3327, (const char *)0x99e6124);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e61a4, (const char *)0x99e61d8, (const char *)0x99e6444);
        hbErrorMsg(3330, (const char *)0x99e6124, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            if (trace.isEnabled(8))
                trace.info((const char *)0x99e61e8, names09222ee0[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo tr09222fdc __asm__("d_09d83500");
extern const char *const names09222fdc[] __asm__("d_099e7044");
class F09222fdc {
public:
    void trigger() __asm__("FUN_09222fdc");
private:
    char m_0[252];
    FSMSub m_sub;
};
void F09222fdc::trigger()
{
    CHBTrace trace(&tr09222fdc);
    trace.info((const char *)0x99e615c, (const char *)0x99e6460);
    if (m_sub.m_state == 59) {
        hbAssertFailed(3290, (const char *)0x99e6124);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg((const char *)0x99e61a4, (const char *)0x99e61d8, (const char *)0x99e646c);
        hbErrorMsg(3293, (const char *)0x99e6124, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            if (trace.isEnabled(8))
                trace.info((const char *)0x99e61e8, names09222fdc[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}
