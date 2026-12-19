/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 */
#include "CHBTrace.h"
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbErrorMsg(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");

extern const char k093e5164_080e5bec[] __asm__("s_093e5164");
extern const char k093e5174_080e5bec[] __asm__("s_093e5174");
extern const char k093e5290_080e5bec[] __asm__("s_093e5290");
extern const CHBTraceInfo ti_080e5bec __asm__("d_09a6c95c");
extern const char *const names_080e5bec[] __asm__("d_093e5a0c");
extern const char c093e5230_080e5bec[] __asm__("s_093e5230");
extern const char c093e5230_080e5bec[] __asm__("s_093e5230");
extern const char c093e5340_080e5bec[] __asm__("s_093e5340");
extern const char c093e52b8_080e5bec[] __asm__("s_093e52b8");
extern const char c093e52d4_080e5bec[] __asm__("s_093e52d4");
extern const char c093e5300_080e5bec[] __asm__("s_093e5300");
extern const char c093e5334_080e5bec[] __asm__("s_093e5334");
extern const char c093e52e4_080e5bec[] __asm__("s_093e52e4");
int f080e58e0_080e5bec(int, int) __asm__("FUN_080e58e0");
class F080e5bec {
public:
    char m_p0[16];
    char * m_16;
    char m_p20[52];
    int m_72;
    int m_76;
    void trigger() __asm__("FUN_080e5bec");
};
void F080e5bec::trigger()
{
    CHBTrace trace(&ti_080e5bec);
    trace.info(c093e52b8_080e5bec, c093e52d4_080e5bec);
    if (m_72 == 12) {
        hbAssertFailed(1891, c093e5230_080e5bec);
    } else if (m_76) {
        CHBFormatString msg(c093e5300_080e5bec, c093e5334_080e5bec, c093e52e4_080e5bec);
        hbErrorMsg(1894, c093e5230_080e5bec, msg.c_str());
    } else {
        bool done = false;
        do {
            m_76 = 1;
            bool processed = true;
            if (f080e58e0_080e5bec((int)this, 2)) {
                trace.info((const char *)(int)k093e5290_080e5bec, (int)k093e5174_080e5bec, (int)k093e5174_080e5bec, (int)k093e5164_080e5bec);
                (*(void (**)(char *))(*(char **)m_16 + 28))(m_16);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c093e5340_080e5bec, names_080e5bec[m_72]);
            m_76 = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo ti_080e5e5c __asm__("d_09a6c95c");
extern const char *const names_080e5e5c[] __asm__("d_093e5a0c");
extern const char c093e5230_080e5e5c[] __asm__("s_093e5230");
extern const char c093e5230_080e5e5c[] __asm__("s_093e5230");
extern const char c093e5340_080e5e5c[] __asm__("s_093e5340");
extern const char c093e52b8_080e5e5c[] __asm__("s_093e52b8");
extern const char c093e5394_080e5e5c[] __asm__("s_093e5394");
extern const char c093e5300_080e5e5c[] __asm__("s_093e5300");
extern const char c093e5334_080e5e5c[] __asm__("s_093e5334");
extern const char c093e53a8_080e5e5c[] __asm__("s_093e53a8");
int f080e58e0_080e5e5c(int, int) __asm__("FUN_080e58e0");
void v080e59f8_080e5e5c(int, int, int, int) __asm__("FUN_080e59f8");
class F080e5e5c {
public:
    char m_p0[72];
    int m_72;
    int m_76;
    int m_80;
    void trigger() __asm__("FUN_080e5e5c");
};
void F080e5e5c::trigger()
{
    CHBTrace trace(&ti_080e5e5c);
    trace.info(c093e52b8_080e5e5c, c093e5394_080e5e5c);
    if (m_72 == 12) {
        hbAssertFailed(1782, c093e5230_080e5e5c);
    } else if (m_76) {
        CHBFormatString msg(c093e5300_080e5e5c, c093e5334_080e5e5c, c093e53a8_080e5e5c);
        hbErrorMsg(1785, c093e5230_080e5e5c, msg.c_str());
    } else {
        bool done = false;
        do {
            m_76 = 1;
            bool processed = true;
            if (m_80 && f080e58e0_080e5e5c((int)this, 11)) {
                v080e59f8_080e5e5c((int)this, 0, 11, 1);
            } else if (!m_80 && f080e58e0_080e5e5c((int)this, 11)) {
                v080e59f8_080e5e5c((int)this, 0, 11, 10);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c093e5340_080e5e5c, names_080e5e5c[m_72]);
            m_76 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k093e5158_080e62a0[] __asm__("s_093e5158");
extern const char k093e5164_080e62a0[] __asm__("s_093e5164");
extern const char k093e5290_080e62a0[] __asm__("s_093e5290");
extern const CHBTraceInfo ti_080e62a0 __asm__("d_09a6c95c");
extern const char *const names_080e62a0[] __asm__("d_093e5a0c");
extern const char c093e5230_080e62a0[] __asm__("s_093e5230");
extern const char c093e5230_080e62a0[] __asm__("s_093e5230");
extern const char c093e5340_080e62a0[] __asm__("s_093e5340");
extern const char c093e544c_080e62a0[] __asm__("s_093e544c");
extern const char c093e5494_080e62a0[] __asm__("s_093e5494");
extern const char c093e5300_080e62a0[] __asm__("s_093e5300");
extern const char c093e5334_080e62a0[] __asm__("s_093e5334");
extern const char c093e5494_080e62a0[] __asm__("s_093e5494");
int f080e58e0_080e62a0(int, int) __asm__("FUN_080e58e0");
class F080e62a0 {
public:
    char m_p0[16];
    char * m_16;
    char m_p20[52];
    int m_72;
    int m_76;
    void trigger() __asm__("FUN_080e62a0");
};
void F080e62a0::trigger()
{
    CHBTrace trace(&ti_080e62a0);
    trace.info(c093e544c_080e62a0, c093e5494_080e62a0);
    if (m_72 == 12) {
        hbAssertFailed(1630, c093e5230_080e62a0);
    } else if (m_76) {
        CHBFormatString msg(c093e5300_080e62a0, c093e5334_080e62a0, c093e5494_080e62a0);
        hbErrorMsg(1633, c093e5230_080e62a0, msg.c_str());
    } else {
        bool done = false;
        do {
            m_76 = 1;
            bool processed = true;
            if (f080e58e0_080e62a0((int)this, 1)) {
                trace.info((const char *)(int)k093e5290_080e62a0, (int)k093e5164_080e62a0, (int)k093e5164_080e62a0, (int)k093e5158_080e62a0);
                (*(void (**)(char *))(*(char **)m_16 + 116))(m_16);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c093e5340_080e62a0, names_080e62a0[m_72]);
            m_76 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k093e5158_080e6914[] __asm__("s_093e5158");
extern const char k093e5164_080e6914[] __asm__("s_093e5164");
extern const char k093e5290_080e6914[] __asm__("s_093e5290");
extern const CHBTraceInfo ti_080e6914 __asm__("d_09a6c95c");
extern const char *const names_080e6914[] __asm__("d_093e5a0c");
extern const char c093e5230_080e6914[] __asm__("s_093e5230");
extern const char c093e5230_080e6914[] __asm__("s_093e5230");
extern const char c093e5340_080e6914[] __asm__("s_093e5340");
extern const char c093e544c_080e6914[] __asm__("s_093e544c");
extern const char c093e553c_080e6914[] __asm__("s_093e553c");
extern const char c093e5300_080e6914[] __asm__("s_093e5300");
extern const char c093e5334_080e6914[] __asm__("s_093e5334");
extern const char c093e553c_080e6914[] __asm__("s_093e553c");
int f080e58e0_080e6914(int, int) __asm__("FUN_080e58e0");
class F080e6914 {
public:
    char m_p0[16];
    char * m_16;
    char m_p20[52];
    int m_72;
    int m_76;
    void trigger(int a1, int a2, int a3, int a4, int a5, int a6) __asm__("FUN_080e6914");
};
void F080e6914::trigger(int a1, int a2, int a3, int a4, int a5, int a6)
{
    CHBTrace trace(&ti_080e6914);
    trace.info(c093e544c_080e6914, c093e553c_080e6914);
    if (m_72 == 12) {
        hbAssertFailed(1370, c093e5230_080e6914);
    } else if (m_76) {
        CHBFormatString msg(c093e5300_080e6914, c093e5334_080e6914, c093e553c_080e6914);
        hbErrorMsg(1373, c093e5230_080e6914, msg.c_str());
    } else {
        bool done = false;
        do {
            m_76 = 1;
            bool processed = true;
            if (f080e58e0_080e6914((int)this, 1)) {
                trace.info((const char *)(int)k093e5290_080e6914, (int)k093e5164_080e6914, (int)k093e5164_080e6914, (int)k093e5158_080e6914);
                (*(void (**)(char *, int, int, int, int, int, int))(*(char **)m_16 + 92))(m_16, a1, a2, a3, a4, a5, a6);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c093e5340_080e6914, names_080e6914[m_72]);
            m_76 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k093e5158_080e6a88[] __asm__("s_093e5158");
extern const char k093e5164_080e6a88[] __asm__("s_093e5164");
extern const char k093e5290_080e6a88[] __asm__("s_093e5290");
extern const CHBTraceInfo ti_080e6a88 __asm__("d_09a6c95c");
extern const char *const names_080e6a88[] __asm__("d_093e5a0c");
extern const char c093e5230_080e6a88[] __asm__("s_093e5230");
extern const char c093e5230_080e6a88[] __asm__("s_093e5230");
extern const char c093e5340_080e6a88[] __asm__("s_093e5340");
extern const char c093e544c_080e6a88[] __asm__("s_093e544c");
extern const char c093e5594_080e6a88[] __asm__("s_093e5594");
extern const char c093e5300_080e6a88[] __asm__("s_093e5300");
extern const char c093e5334_080e6a88[] __asm__("s_093e5334");
extern const char c093e5594_080e6a88[] __asm__("s_093e5594");
int f080e58e0_080e6a88(int, int) __asm__("FUN_080e58e0");
class F080e6a88 {
public:
    char m_p0[16];
    char * m_16;
    char m_p20[52];
    int m_72;
    int m_76;
    void trigger(int a1, int a2, int a3, int a4) __asm__("FUN_080e6a88");
};
void F080e6a88::trigger(int a1, int a2, int a3, int a4)
{
    CHBTrace trace(&ti_080e6a88);
    trace.info(c093e544c_080e6a88, c093e5594_080e6a88);
    if (m_72 == 12) {
        hbAssertFailed(1318, c093e5230_080e6a88);
    } else if (m_76) {
        CHBFormatString msg(c093e5300_080e6a88, c093e5334_080e6a88, c093e5594_080e6a88);
        hbErrorMsg(1321, c093e5230_080e6a88, msg.c_str());
    } else {
        bool done = false;
        do {
            m_76 = 1;
            bool processed = true;
            if (f080e58e0_080e6a88((int)this, 1)) {
                trace.info((const char *)(int)k093e5290_080e6a88, (int)k093e5164_080e6a88, (int)k093e5164_080e6a88, (int)k093e5158_080e6a88);
                (*(void (**)(char *, int, int, int, int))(*(char **)m_16 + 88))(m_16, a1, a2, a3, a4);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c093e5340_080e6a88, names_080e6a88[m_72]);
            m_76 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k093e5158_080e6bf0[] __asm__("s_093e5158");
extern const char k093e5164_080e6bf0[] __asm__("s_093e5164");
extern const char k093e5290_080e6bf0[] __asm__("s_093e5290");
extern const CHBTraceInfo ti_080e6bf0 __asm__("d_09a6c95c");
extern const char *const names_080e6bf0[] __asm__("d_093e5a0c");
extern const char c093e5230_080e6bf0[] __asm__("s_093e5230");
extern const char c093e5230_080e6bf0[] __asm__("s_093e5230");
extern const char c093e5340_080e6bf0[] __asm__("s_093e5340");
extern const char c093e544c_080e6bf0[] __asm__("s_093e544c");
extern const char c093e55dc_080e6bf0[] __asm__("s_093e55dc");
extern const char c093e5300_080e6bf0[] __asm__("s_093e5300");
extern const char c093e5334_080e6bf0[] __asm__("s_093e5334");
extern const char c093e55dc_080e6bf0[] __asm__("s_093e55dc");
int f080e58e0_080e6bf0(int, int) __asm__("FUN_080e58e0");
class F080e6bf0 {
public:
    char m_p0[16];
    char * m_16;
    char m_p20[52];
    int m_72;
    int m_76;
    void trigger(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8) __asm__("FUN_080e6bf0");
};
void F080e6bf0::trigger(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8)
{
    CHBTrace trace(&ti_080e6bf0);
    trace.info(c093e544c_080e6bf0, c093e55dc_080e6bf0);
    if (m_72 == 12) {
        hbAssertFailed(1266, c093e5230_080e6bf0);
    } else if (m_76) {
        CHBFormatString msg(c093e5300_080e6bf0, c093e5334_080e6bf0, c093e55dc_080e6bf0);
        hbErrorMsg(1269, c093e5230_080e6bf0, msg.c_str());
    } else {
        bool done = false;
        do {
            m_76 = 1;
            bool processed = true;
            if (f080e58e0_080e6bf0((int)this, 1)) {
                trace.info((const char *)(int)k093e5290_080e6bf0, (int)k093e5164_080e6bf0, (int)k093e5164_080e6bf0, (int)k093e5158_080e6bf0);
                (*(void (**)(char *, int, int, int, int, int, int, int, int))(*(char **)m_16 + 84))(m_16, a1, a2, a3, a4, a5, a6, a7, a8);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c093e5340_080e6bf0, names_080e6bf0[m_72]);
            m_76 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k093e5158_080e6d6c[] __asm__("s_093e5158");
extern const char k093e5164_080e6d6c[] __asm__("s_093e5164");
extern const char k093e5290_080e6d6c[] __asm__("s_093e5290");
extern const CHBTraceInfo ti_080e6d6c __asm__("d_09a6c95c");
extern const char *const names_080e6d6c[] __asm__("d_093e5a0c");
extern const char c093e5230_080e6d6c[] __asm__("s_093e5230");
extern const char c093e5230_080e6d6c[] __asm__("s_093e5230");
extern const char c093e5340_080e6d6c[] __asm__("s_093e5340");
extern const char c093e544c_080e6d6c[] __asm__("s_093e544c");
extern const char c093e5664_080e6d6c[] __asm__("s_093e5664");
extern const char c093e5300_080e6d6c[] __asm__("s_093e5300");
extern const char c093e5334_080e6d6c[] __asm__("s_093e5334");
extern const char c093e5664_080e6d6c[] __asm__("s_093e5664");
int f080e58e0_080e6d6c(int, int) __asm__("FUN_080e58e0");
class F080e6d6c {
public:
    char m_p0[16];
    char * m_16;
    char m_p20[52];
    int m_72;
    int m_76;
    void trigger(int a1, int a2, int a3) __asm__("FUN_080e6d6c");
};
void F080e6d6c::trigger(int a1, int a2, int a3)
{
    CHBTrace trace(&ti_080e6d6c);
    trace.info(c093e544c_080e6d6c, c093e5664_080e6d6c);
    if (m_72 == 12) {
        hbAssertFailed(1214, c093e5230_080e6d6c);
    } else if (m_76) {
        CHBFormatString msg(c093e5300_080e6d6c, c093e5334_080e6d6c, c093e5664_080e6d6c);
        hbErrorMsg(1217, c093e5230_080e6d6c, msg.c_str());
    } else {
        bool done = false;
        do {
            m_76 = 1;
            bool processed = true;
            if (f080e58e0_080e6d6c((int)this, 1)) {
                trace.info((const char *)(int)k093e5290_080e6d6c, (int)k093e5164_080e6d6c, (int)k093e5164_080e6d6c, (int)k093e5158_080e6d6c);
                (*(void (**)(char *, int, int, int))(*(char **)m_16 + 80))(m_16, a1, a2, a3);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c093e5340_080e6d6c, names_080e6d6c[m_72]);
            m_76 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k093e5158_080e701c[] __asm__("s_093e5158");
extern const char k093e5164_080e701c[] __asm__("s_093e5164");
extern const char k093e5290_080e701c[] __asm__("s_093e5290");
extern const CHBTraceInfo ti_080e701c __asm__("d_09a6c95c");
extern const char *const names_080e701c[] __asm__("d_093e5a0c");
extern const char c093e5230_080e701c[] __asm__("s_093e5230");
extern const char c093e5230_080e701c[] __asm__("s_093e5230");
extern const char c093e5340_080e701c[] __asm__("s_093e5340");
extern const char c093e544c_080e701c[] __asm__("s_093e544c");
extern const char c093e56c8_080e701c[] __asm__("s_093e56c8");
extern const char c093e5300_080e701c[] __asm__("s_093e5300");
extern const char c093e5334_080e701c[] __asm__("s_093e5334");
extern const char c093e56c8_080e701c[] __asm__("s_093e56c8");
int f080e58e0_080e701c(int, int) __asm__("FUN_080e58e0");
class F080e701c {
public:
    char m_p0[16];
    char * m_16;
    char m_p20[52];
    int m_72;
    int m_76;
    void trigger(int a1, int a2, int a3) __asm__("FUN_080e701c");
};
void F080e701c::trigger(int a1, int a2, int a3)
{
    CHBTrace trace(&ti_080e701c);
    trace.info(c093e544c_080e701c, c093e56c8_080e701c);
    if (m_72 == 12) {
        hbAssertFailed(1110, c093e5230_080e701c);
    } else if (m_76) {
        CHBFormatString msg(c093e5300_080e701c, c093e5334_080e701c, c093e56c8_080e701c);
        hbErrorMsg(1113, c093e5230_080e701c, msg.c_str());
    } else {
        bool done = false;
        do {
            m_76 = 1;
            bool processed = true;
            if (f080e58e0_080e701c((int)this, 1)) {
                trace.info((const char *)(int)k093e5290_080e701c, (int)k093e5164_080e701c, (int)k093e5164_080e701c, (int)k093e5158_080e701c);
                (*(void (**)(char *, int, int, int))(*(char **)m_16 + 72))(m_16, a1, a2, a3);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c093e5340_080e701c, names_080e701c[m_72]);
            m_76 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k093e5158_080e7180[] __asm__("s_093e5158");
extern const char k093e5164_080e7180[] __asm__("s_093e5164");
extern const char k093e5290_080e7180[] __asm__("s_093e5290");
extern const CHBTraceInfo ti_080e7180 __asm__("d_09a6c95c");
extern const char *const names_080e7180[] __asm__("d_093e5a0c");
extern const char c093e5230_080e7180[] __asm__("s_093e5230");
extern const char c093e5230_080e7180[] __asm__("s_093e5230");
extern const char c093e5340_080e7180[] __asm__("s_093e5340");
extern const char c093e544c_080e7180[] __asm__("s_093e544c");
extern const char c093e5710_080e7180[] __asm__("s_093e5710");
extern const char c093e5300_080e7180[] __asm__("s_093e5300");
extern const char c093e5334_080e7180[] __asm__("s_093e5334");
extern const char c093e5710_080e7180[] __asm__("s_093e5710");
int f080e58e0_080e7180(int, int) __asm__("FUN_080e58e0");
class F080e7180 {
public:
    char m_p0[16];
    char * m_16;
    char m_p20[52];
    int m_72;
    int m_76;
    void trigger(int a1, int a2, int a3, int a4) __asm__("FUN_080e7180");
};
void F080e7180::trigger(int a1, int a2, int a3, int a4)
{
    CHBTrace trace(&ti_080e7180);
    trace.info(c093e544c_080e7180, c093e5710_080e7180);
    if (m_72 == 12) {
        hbAssertFailed(1058, c093e5230_080e7180);
    } else if (m_76) {
        CHBFormatString msg(c093e5300_080e7180, c093e5334_080e7180, c093e5710_080e7180);
        hbErrorMsg(1061, c093e5230_080e7180, msg.c_str());
    } else {
        bool done = false;
        do {
            m_76 = 1;
            bool processed = true;
            if (f080e58e0_080e7180((int)this, 1)) {
                trace.info((const char *)(int)k093e5290_080e7180, (int)k093e5164_080e7180, (int)k093e5164_080e7180, (int)k093e5158_080e7180);
                (*(void (**)(char *, int, int, int, int))(*(char **)m_16 + 68))(m_16, a1, a2, a3, a4);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c093e5340_080e7180, names_080e7180[m_72]);
            m_76 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k093e5158_080e7434[] __asm__("s_093e5158");
extern const char k093e5164_080e7434[] __asm__("s_093e5164");
extern const char k093e5290_080e7434[] __asm__("s_093e5290");
extern const CHBTraceInfo ti_080e7434 __asm__("d_09a6c95c");
extern const char *const names_080e7434[] __asm__("d_093e5a0c");
extern const char c093e5230_080e7434[] __asm__("s_093e5230");
extern const char c093e5230_080e7434[] __asm__("s_093e5230");
extern const char c093e5340_080e7434[] __asm__("s_093e5340");
extern const char c093e544c_080e7434[] __asm__("s_093e544c");
extern const char c093e5778_080e7434[] __asm__("s_093e5778");
extern const char c093e5300_080e7434[] __asm__("s_093e5300");
extern const char c093e5334_080e7434[] __asm__("s_093e5334");
extern const char c093e5778_080e7434[] __asm__("s_093e5778");
int f080e58e0_080e7434(int, int) __asm__("FUN_080e58e0");
class F080e7434 {
public:
    char m_p0[16];
    char * m_16;
    char m_p20[52];
    int m_72;
    int m_76;
    void trigger(int a1, int a2, int a3, int a4) __asm__("FUN_080e7434");
};
void F080e7434::trigger(int a1, int a2, int a3, int a4)
{
    CHBTrace trace(&ti_080e7434);
    trace.info(c093e544c_080e7434, c093e5778_080e7434);
    if (m_72 == 12) {
        hbAssertFailed(954, c093e5230_080e7434);
    } else if (m_76) {
        CHBFormatString msg(c093e5300_080e7434, c093e5334_080e7434, c093e5778_080e7434);
        hbErrorMsg(957, c093e5230_080e7434, msg.c_str());
    } else {
        bool done = false;
        do {
            m_76 = 1;
            bool processed = true;
            if (f080e58e0_080e7434((int)this, 1)) {
                trace.info((const char *)(int)k093e5290_080e7434, (int)k093e5164_080e7434, (int)k093e5164_080e7434, (int)k093e5158_080e7434);
                (*(void (**)(char *, int, int, int, int))(*(char **)m_16 + 60))(m_16, a1, a2, a3, a4);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c093e5340_080e7434, names_080e7434[m_72]);
            m_76 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k093e5158_080e759c[] __asm__("s_093e5158");
extern const char k093e5164_080e759c[] __asm__("s_093e5164");
extern const char k093e5290_080e759c[] __asm__("s_093e5290");
extern const CHBTraceInfo ti_080e759c __asm__("d_09a6c95c");
extern const char *const names_080e759c[] __asm__("d_093e5a0c");
extern const char c093e5230_080e759c[] __asm__("s_093e5230");
extern const char c093e5230_080e759c[] __asm__("s_093e5230");
extern const char c093e5340_080e759c[] __asm__("s_093e5340");
extern const char c093e544c_080e759c[] __asm__("s_093e544c");
extern const char c093e57b8_080e759c[] __asm__("s_093e57b8");
extern const char c093e5300_080e759c[] __asm__("s_093e5300");
extern const char c093e5334_080e759c[] __asm__("s_093e5334");
extern const char c093e57b8_080e759c[] __asm__("s_093e57b8");
int f080e58e0_080e759c(int, int) __asm__("FUN_080e58e0");
class F080e759c {
public:
    char m_p0[16];
    char * m_16;
    char m_p20[52];
    int m_72;
    int m_76;
    void trigger(int a1, int a2, int a3) __asm__("FUN_080e759c");
};
void F080e759c::trigger(int a1, int a2, int a3)
{
    CHBTrace trace(&ti_080e759c);
    trace.info(c093e544c_080e759c, c093e57b8_080e759c);
    if (m_72 == 12) {
        hbAssertFailed(902, c093e5230_080e759c);
    } else if (m_76) {
        CHBFormatString msg(c093e5300_080e759c, c093e5334_080e759c, c093e57b8_080e759c);
        hbErrorMsg(905, c093e5230_080e759c, msg.c_str());
    } else {
        bool done = false;
        do {
            m_76 = 1;
            bool processed = true;
            if (f080e58e0_080e759c((int)this, 1)) {
                trace.info((const char *)(int)k093e5290_080e759c, (int)k093e5164_080e759c, (int)k093e5164_080e759c, (int)k093e5158_080e759c);
                (*(void (**)(char *, int, int, int))(*(char **)m_16 + 56))(m_16, a1, a2, a3);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c093e5340_080e759c, names_080e759c[m_72]);
            m_76 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k093e5158_080e76fc[] __asm__("s_093e5158");
extern const char k093e5164_080e76fc[] __asm__("s_093e5164");
extern const char k093e5204_080e76fc[] __asm__("s_093e5204");
extern const char k093e5214_080e76fc[] __asm__("s_093e5214");
extern const char k093e5290_080e76fc[] __asm__("s_093e5290");
extern const CHBTraceInfo ti_080e76fc __asm__("d_09a6c95c");
extern const char *const names_080e76fc[] __asm__("d_093e5a0c");
extern const char c093e5230_080e76fc[] __asm__("s_093e5230");
extern const char c093e5230_080e76fc[] __asm__("s_093e5230");
extern const char c093e5340_080e76fc[] __asm__("s_093e5340");
extern const char c093e544c_080e76fc[] __asm__("s_093e544c");
extern const char c093e57e8_080e76fc[] __asm__("s_093e57e8");
extern const char c093e5300_080e76fc[] __asm__("s_093e5300");
extern const char c093e5334_080e76fc[] __asm__("s_093e5334");
extern const char c093e57e8_080e76fc[] __asm__("s_093e57e8");
int f080e58e0_080e76fc(int, int) __asm__("FUN_080e58e0");
class F080e76fc {
public:
    char m_p0[16];
    char * m_16;
    char m_p20[52];
    int m_72;
    int m_76;
    void trigger(int a1) __asm__("FUN_080e76fc");
};
void F080e76fc::trigger(int a1)
{
    CHBTrace trace(&ti_080e76fc);
    trace.info(c093e544c_080e76fc, c093e57e8_080e76fc);
    if (m_72 == 12) {
        hbAssertFailed(820, c093e5230_080e76fc);
    } else if (m_76) {
        CHBFormatString msg(c093e5300_080e76fc, c093e5334_080e76fc, c093e57e8_080e76fc);
        hbErrorMsg(823, c093e5230_080e76fc, msg.c_str());
    } else {
        bool done = false;
        do {
            m_76 = 1;
            bool processed = true;
            if (f080e58e0_080e76fc((int)this, 1)) {
                trace.info((const char *)(int)k093e5290_080e76fc, (int)k093e5164_080e76fc, (int)k093e5164_080e76fc, (int)k093e5158_080e76fc);
                (*(void (**)(char *, int))(*(char **)m_16 + 52))(m_16, a1);
            } else if (f080e58e0_080e76fc((int)this, 11)) {
                trace.info((const char *)(int)k093e5290_080e76fc, (int)k093e5214_080e76fc, (int)k093e5214_080e76fc, (int)k093e5158_080e76fc);
                (*(void (**)(char *, int))(*(char **)m_16 + 52))(m_16, a1);
            } else if (f080e58e0_080e76fc((int)this, 10)) {
                trace.info((const char *)(int)k093e5290_080e76fc, (int)k093e5204_080e76fc, (int)k093e5204_080e76fc, (int)k093e5158_080e76fc);
                (*(void (**)(char *, int))(*(char **)m_16 + 52))(m_16, a1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c093e5340_080e76fc, names_080e76fc[m_72]);
            m_76 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k093e5158_080e78a4[] __asm__("s_093e5158");
extern const char k093e5164_080e78a4[] __asm__("s_093e5164");
extern const char k093e5290_080e78a4[] __asm__("s_093e5290");
extern const CHBTraceInfo ti_080e78a4 __asm__("d_09a6c95c");
extern const char *const names_080e78a4[] __asm__("d_093e5a0c");
extern const char c093e5230_080e78a4[] __asm__("s_093e5230");
extern const char c093e5230_080e78a4[] __asm__("s_093e5230");
extern const char c093e5340_080e78a4[] __asm__("s_093e5340");
extern const char c093e544c_080e78a4[] __asm__("s_093e544c");
extern const char c093e5808_080e78a4[] __asm__("s_093e5808");
extern const char c093e5300_080e78a4[] __asm__("s_093e5300");
extern const char c093e5334_080e78a4[] __asm__("s_093e5334");
extern const char c093e5808_080e78a4[] __asm__("s_093e5808");
int f080e58e0_080e78a4(int, int) __asm__("FUN_080e58e0");
class F080e78a4 {
public:
    char m_p0[16];
    char * m_16;
    char m_p20[52];
    int m_72;
    int m_76;
    void trigger(int a1, int a2, int a3) __asm__("FUN_080e78a4");
};
void F080e78a4::trigger(int a1, int a2, int a3)
{
    CHBTrace trace(&ti_080e78a4);
    trace.info(c093e544c_080e78a4, c093e5808_080e78a4);
    if (m_72 == 12) {
        hbAssertFailed(768, c093e5230_080e78a4);
    } else if (m_76) {
        CHBFormatString msg(c093e5300_080e78a4, c093e5334_080e78a4, c093e5808_080e78a4);
        hbErrorMsg(771, c093e5230_080e78a4, msg.c_str());
    } else {
        bool done = false;
        do {
            m_76 = 1;
            bool processed = true;
            if (f080e58e0_080e78a4((int)this, 1)) {
                trace.info((const char *)(int)k093e5290_080e78a4, (int)k093e5164_080e78a4, (int)k093e5164_080e78a4, (int)k093e5158_080e78a4);
                (*(void (**)(char *, int, int, int))(*(char **)m_16 + 48))(m_16, a1, a2, a3);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c093e5340_080e78a4, names_080e78a4[m_72]);
            m_76 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k093e5158_080e7a04[] __asm__("s_093e5158");
extern const char k093e5164_080e7a04[] __asm__("s_093e5164");
extern const char k093e5290_080e7a04[] __asm__("s_093e5290");
extern const CHBTraceInfo ti_080e7a04 __asm__("d_09a6c95c");
extern const char *const names_080e7a04[] __asm__("d_093e5a0c");
extern const char c093e5230_080e7a04[] __asm__("s_093e5230");
extern const char c093e5230_080e7a04[] __asm__("s_093e5230");
extern const char c093e5340_080e7a04[] __asm__("s_093e5340");
extern const char c093e544c_080e7a04[] __asm__("s_093e544c");
extern const char c093e5844_080e7a04[] __asm__("s_093e5844");
extern const char c093e5300_080e7a04[] __asm__("s_093e5300");
extern const char c093e5334_080e7a04[] __asm__("s_093e5334");
extern const char c093e5844_080e7a04[] __asm__("s_093e5844");
int f080e58e0_080e7a04(int, int) __asm__("FUN_080e58e0");
class F080e7a04 {
public:
    char m_p0[16];
    char * m_16;
    char m_p20[52];
    int m_72;
    int m_76;
    void trigger(int a1, int a2, int a3, int a4, int a5) __asm__("FUN_080e7a04");
};
void F080e7a04::trigger(int a1, int a2, int a3, int a4, int a5)
{
    CHBTrace trace(&ti_080e7a04);
    trace.info(c093e544c_080e7a04, c093e5844_080e7a04);
    if (m_72 == 12) {
        hbAssertFailed(716, c093e5230_080e7a04);
    } else if (m_76) {
        CHBFormatString msg(c093e5300_080e7a04, c093e5334_080e7a04, c093e5844_080e7a04);
        hbErrorMsg(719, c093e5230_080e7a04, msg.c_str());
    } else {
        bool done = false;
        do {
            m_76 = 1;
            bool processed = true;
            if (f080e58e0_080e7a04((int)this, 1)) {
                trace.info((const char *)(int)k093e5290_080e7a04, (int)k093e5164_080e7a04, (int)k093e5164_080e7a04, (int)k093e5158_080e7a04);
                (*(void (**)(char *, int, int, int, int, int))(*(char **)m_16 + 44))(m_16, a1, a2, a3, a4, a5);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c093e5340_080e7a04, names_080e7a04[m_72]);
            m_76 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k093e5158_080e7b74[] __asm__("s_093e5158");
extern const char k093e5164_080e7b74[] __asm__("s_093e5164");
extern const char k093e5204_080e7b74[] __asm__("s_093e5204");
extern const char k093e5214_080e7b74[] __asm__("s_093e5214");
extern const char k093e5290_080e7b74[] __asm__("s_093e5290");
extern const CHBTraceInfo ti_080e7b74 __asm__("d_09a6c95c");
extern const char *const names_080e7b74[] __asm__("d_093e5a0c");
extern const char c093e5230_080e7b74[] __asm__("s_093e5230");
extern const char c093e5230_080e7b74[] __asm__("s_093e5230");
extern const char c093e5340_080e7b74[] __asm__("s_093e5340");
extern const char c093e544c_080e7b74[] __asm__("s_093e544c");
extern const char c093e589c_080e7b74[] __asm__("s_093e589c");
extern const char c093e5300_080e7b74[] __asm__("s_093e5300");
extern const char c093e5334_080e7b74[] __asm__("s_093e5334");
extern const char c093e589c_080e7b74[] __asm__("s_093e589c");
int f080e58e0_080e7b74(int, int) __asm__("FUN_080e58e0");
class F080e7b74 {
public:
    char m_p0[16];
    char * m_16;
    char m_p20[52];
    int m_72;
    int m_76;
    void trigger(int a1, int a2) __asm__("FUN_080e7b74");
};
void F080e7b74::trigger(int a1, int a2)
{
    CHBTrace trace(&ti_080e7b74);
    trace.info(c093e544c_080e7b74, c093e589c_080e7b74);
    if (m_72 == 12) {
        hbAssertFailed(634, c093e5230_080e7b74);
    } else if (m_76) {
        CHBFormatString msg(c093e5300_080e7b74, c093e5334_080e7b74, c093e589c_080e7b74);
        hbErrorMsg(637, c093e5230_080e7b74, msg.c_str());
    } else {
        bool done = false;
        do {
            m_76 = 1;
            bool processed = true;
            if (f080e58e0_080e7b74((int)this, 1)) {
                trace.info((const char *)(int)k093e5290_080e7b74, (int)k093e5164_080e7b74, (int)k093e5164_080e7b74, (int)k093e5158_080e7b74);
                (*(void (**)(char *, int, int))(*(char **)m_16 + 40))(m_16, a1, a2);
            } else if (f080e58e0_080e7b74((int)this, 11)) {
                trace.info((const char *)(int)k093e5290_080e7b74, (int)k093e5214_080e7b74, (int)k093e5214_080e7b74, (int)k093e5158_080e7b74);
                (*(void (**)(char *, int, int))(*(char **)m_16 + 40))(m_16, a1, a2);
            } else if (f080e58e0_080e7b74((int)this, 10)) {
                trace.info((const char *)(int)k093e5290_080e7b74, (int)k093e5204_080e7b74, (int)k093e5204_080e7b74, (int)k093e5158_080e7b74);
                (*(void (**)(char *, int, int))(*(char **)m_16 + 40))(m_16, a1, a2);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c093e5340_080e7b74, names_080e7b74[m_72]);
            m_76 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k093e5158_080e7d30[] __asm__("s_093e5158");
extern const char k093e5164_080e7d30[] __asm__("s_093e5164");
extern const char k093e5204_080e7d30[] __asm__("s_093e5204");
extern const char k093e5214_080e7d30[] __asm__("s_093e5214");
extern const char k093e5290_080e7d30[] __asm__("s_093e5290");
extern const CHBTraceInfo ti_080e7d30 __asm__("d_09a6c95c");
extern const char *const names_080e7d30[] __asm__("d_093e5a0c");
extern const char c093e5230_080e7d30[] __asm__("s_093e5230");
extern const char c093e5230_080e7d30[] __asm__("s_093e5230");
extern const char c093e5340_080e7d30[] __asm__("s_093e5340");
extern const char c093e544c_080e7d30[] __asm__("s_093e544c");
extern const char c093e58d4_080e7d30[] __asm__("s_093e58d4");
extern const char c093e5300_080e7d30[] __asm__("s_093e5300");
extern const char c093e5334_080e7d30[] __asm__("s_093e5334");
extern const char c093e58d4_080e7d30[] __asm__("s_093e58d4");
int f080e58e0_080e7d30(int, int) __asm__("FUN_080e58e0");
class F080e7d30 {
public:
    char m_p0[16];
    char * m_16;
    char m_p20[52];
    int m_72;
    int m_76;
    void trigger(int a1) __asm__("FUN_080e7d30");
};
void F080e7d30::trigger(int a1)
{
    CHBTrace trace(&ti_080e7d30);
    trace.info(c093e544c_080e7d30, c093e58d4_080e7d30);
    if (m_72 == 12) {
        hbAssertFailed(552, c093e5230_080e7d30);
    } else if (m_76) {
        CHBFormatString msg(c093e5300_080e7d30, c093e5334_080e7d30, c093e58d4_080e7d30);
        hbErrorMsg(555, c093e5230_080e7d30, msg.c_str());
    } else {
        bool done = false;
        do {
            m_76 = 1;
            bool processed = true;
            if (f080e58e0_080e7d30((int)this, 1)) {
                trace.info((const char *)(int)k093e5290_080e7d30, (int)k093e5164_080e7d30, (int)k093e5164_080e7d30, (int)k093e5158_080e7d30);
                (*(void (**)(char *, int))(*(char **)m_16 + 36))(m_16, a1);
            } else if (f080e58e0_080e7d30((int)this, 11)) {
                trace.info((const char *)(int)k093e5290_080e7d30, (int)k093e5214_080e7d30, (int)k093e5214_080e7d30, (int)k093e5158_080e7d30);
                (*(void (**)(char *, int))(*(char **)m_16 + 36))(m_16, a1);
            } else if (f080e58e0_080e7d30((int)this, 10)) {
                trace.info((const char *)(int)k093e5290_080e7d30, (int)k093e5204_080e7d30, (int)k093e5204_080e7d30, (int)k093e5158_080e7d30);
                (*(void (**)(char *, int))(*(char **)m_16 + 36))(m_16, a1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c093e5340_080e7d30, names_080e7d30[m_72]);
            m_76 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k093e5158_080e801c[] __asm__("s_093e5158");
extern const char k093e5204_080e801c[] __asm__("s_093e5204");
extern const char k093e5214_080e801c[] __asm__("s_093e5214");
extern const char k093e5290_080e801c[] __asm__("s_093e5290");
extern const CHBTraceInfo ti_080e801c __asm__("d_09a6c95c");
extern const char *const names_080e801c[] __asm__("d_093e5a0c");
extern const char c093e5230_080e801c[] __asm__("s_093e5230");
extern const char c093e5230_080e801c[] __asm__("s_093e5230");
extern const char c093e5340_080e801c[] __asm__("s_093e5340");
extern const char c093e544c_080e801c[] __asm__("s_093e544c");
extern const char c093e5914_080e801c[] __asm__("s_093e5914");
extern const char c093e5300_080e801c[] __asm__("s_093e5300");
extern const char c093e5334_080e801c[] __asm__("s_093e5334");
extern const char c093e5914_080e801c[] __asm__("s_093e5914");
int f080e58e0_080e801c(int, int) __asm__("FUN_080e58e0");
void v080e5780_080e801c(int, int) __asm__("FUN_080e5780");
void v080e591c_080e801c(int, int) __asm__("FUN_080e591c");
class F080e801c {
public:
    char m_p0[16];
    char * m_16;
    int m_20;
    char m_p24[48];
    int m_72;
    int m_76;
    void trigger(int a1, int a2, int a3, int a4, int a5) __asm__("FUN_080e801c");
};
void F080e801c::trigger(int a1, int a2, int a3, int a4, int a5)
{
    CHBTrace trace(&ti_080e801c);
    trace.info(c093e544c_080e801c, c093e5914_080e801c);
    if (m_72 == 12) {
        hbAssertFailed(436, c093e5230_080e801c);
    } else if (m_76) {
        CHBFormatString msg(c093e5300_080e801c, c093e5334_080e801c, c093e5914_080e801c);
        hbErrorMsg(439, c093e5230_080e801c, msg.c_str());
    } else {
        bool done = false;
        do {
            m_76 = 1;
            bool processed = true;
            if (f080e58e0_080e801c((int)this, 10)) {
                trace.info((const char *)(int)k093e5290_080e801c, (int)k093e5204_080e801c, (int)k093e5214_080e801c, (int)k093e5158_080e801c);
                v080e591c_080e801c((int)this, 10);
                (*(void (**)(char *, int, int, int, int, int))(*(char **)m_16 + 24))(m_16, a1, a2, a3, a4, a5);
                v080e5780_080e801c((int)this, 11);
                m_20 = 11;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c093e5340_080e801c, names_080e801c[m_72]);
            m_76 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k093e517c_080e81ac[] __asm__("s_093e517c");
extern const char k093e51a0_080e81ac[] __asm__("s_093e51a0");
extern const char k093e51b8_080e81ac[] __asm__("s_093e51b8");
extern const char k093e5290_080e81ac[] __asm__("s_093e5290");
extern const CHBTraceInfo ti_080e81ac __asm__("d_09a6c95c");
extern const char *const names_080e81ac[] __asm__("d_093e5a0c");
extern const char c093e5230_080e81ac[] __asm__("s_093e5230");
extern const char c093e5230_080e81ac[] __asm__("s_093e5230");
extern const char c093e5340_080e81ac[] __asm__("s_093e5340");
extern const char c093e544c_080e81ac[] __asm__("s_093e544c");
extern const char c093e5944_080e81ac[] __asm__("s_093e5944");
extern const char c093e5300_080e81ac[] __asm__("s_093e5300");
extern const char c093e5334_080e81ac[] __asm__("s_093e5334");
extern const char c093e5944_080e81ac[] __asm__("s_093e5944");
int f080e58e0_080e81ac(int, int) __asm__("FUN_080e58e0");
void v080e5780_080e81ac(int, int) __asm__("FUN_080e5780");
void v080e591c_080e81ac(int, int) __asm__("FUN_080e591c");
class F080e81ac {
public:
    char m_p0[16];
    char * m_16;
    char m_p20[12];
    int m_32;
    char m_p36[36];
    int m_72;
    int m_76;
    void trigger() __asm__("FUN_080e81ac");
};
void F080e81ac::trigger()
{
    CHBTrace trace(&ti_080e81ac);
    trace.info(c093e544c_080e81ac, c093e5944_080e81ac);
    if (m_72 == 12) {
        hbAssertFailed(379, c093e5230_080e81ac);
    } else if (m_76) {
        CHBFormatString msg(c093e5300_080e81ac, c093e5334_080e81ac, c093e5944_080e81ac);
        hbErrorMsg(382, c093e5230_080e81ac, msg.c_str());
    } else {
        bool done = false;
        do {
            m_76 = 1;
            bool processed = true;
            if (f080e58e0_080e81ac((int)this, 5)) {
                trace.info((const char *)(int)k093e5290_080e81ac, (int)k093e51a0_080e81ac, (int)k093e51b8_080e81ac, (int)k093e517c_080e81ac);
                v080e591c_080e81ac((int)this, 5);
                (*(void (**)(char *))(*(char **)m_16 + 20))(m_16);
                v080e5780_080e81ac((int)this, 6);
                m_32 = 6;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c093e5340_080e81ac, names_080e81ac[m_72]);
            m_76 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k093e517c_080e830c[] __asm__("s_093e517c");
extern const char k093e5190_080e830c[] __asm__("s_093e5190");
extern const char k093e51a0_080e830c[] __asm__("s_093e51a0");
extern const char k093e51c8_080e830c[] __asm__("s_093e51c8");
extern const char k093e51dc_080e830c[] __asm__("s_093e51dc");
extern const char k093e51f0_080e830c[] __asm__("s_093e51f0");
extern const char k093e5290_080e830c[] __asm__("s_093e5290");
extern const CHBTraceInfo ti_080e830c __asm__("d_09a6c95c");
extern const char *const names_080e830c[] __asm__("d_093e5a0c");
extern const char c093e5230_080e830c[] __asm__("s_093e5230");
extern const char c093e5230_080e830c[] __asm__("s_093e5230");
extern const char c093e5340_080e830c[] __asm__("s_093e5340");
extern const char c093e544c_080e830c[] __asm__("s_093e544c");
extern const char c093e5960_080e830c[] __asm__("s_093e5960");
extern const char c093e5300_080e830c[] __asm__("s_093e5300");
extern const char c093e5334_080e830c[] __asm__("s_093e5334");
extern const char c093e5960_080e830c[] __asm__("s_093e5960");
int f080e58e0_080e830c(int, int) __asm__("FUN_080e58e0");
void v080e5780_080e830c(int, int) __asm__("FUN_080e5780");
void v080e591c_080e830c(int, int) __asm__("FUN_080e591c");
class F080e830c {
public:
    char m_p0[16];
    char * m_16;
    char m_p20[12];
    int m_32;
    char m_p36[12];
    int m_48;
    char m_p52[20];
    int m_72;
    int m_76;
    void trigger() __asm__("FUN_080e830c");
};
void F080e830c::trigger()
{
    CHBTrace trace(&ti_080e830c);
    trace.info(c093e544c_080e830c, c093e5960_080e830c);
    if (m_72 == 12) {
        hbAssertFailed(302, c093e5230_080e830c);
    } else if (m_76) {
        CHBFormatString msg(c093e5300_080e830c, c093e5334_080e830c, c093e5960_080e830c);
        hbErrorMsg(305, c093e5230_080e830c, msg.c_str());
    } else {
        bool done = false;
        do {
            m_76 = 1;
            bool processed = true;
            if (f080e58e0_080e830c((int)this, 8)) {
                trace.info((const char *)(int)k093e5290_080e830c, (int)k093e51dc_080e830c, (int)k093e51f0_080e830c, (int)k093e51c8_080e830c);
                v080e591c_080e830c((int)this, 8);
                (*(void (**)(char *))(*(char **)m_16 + 108))(m_16);
                v080e5780_080e830c((int)this, 9);
                m_48 = 9;
            } else if (f080e58e0_080e830c((int)this, 4)) {
                trace.info((const char *)(int)k093e5290_080e830c, (int)k093e5190_080e830c, (int)k093e51a0_080e830c, (int)k093e517c_080e830c);
                v080e591c_080e830c((int)this, 4);
                (*(void (**)(char *))(*(char **)m_16 + 16))(m_16);
                v080e5780_080e830c((int)this, 5);
                m_32 = 5;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c093e5340_080e830c, names_080e830c[m_72]);
            m_76 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k093e5158_080e84bc[] __asm__("s_093e5158");
extern const char k093e5164_080e84bc[] __asm__("s_093e5164");
extern const char k093e5290_080e84bc[] __asm__("s_093e5290");
extern const CHBTraceInfo ti_080e84bc __asm__("d_09a6c95c");
extern const char *const names_080e84bc[] __asm__("d_093e5a0c");
extern const char c093e5230_080e84bc[] __asm__("s_093e5230");
extern const char c093e5230_080e84bc[] __asm__("s_093e5230");
extern const char c093e5340_080e84bc[] __asm__("s_093e5340");
extern const char c093e544c_080e84bc[] __asm__("s_093e544c");
extern const char c093e596c_080e84bc[] __asm__("s_093e596c");
extern const char c093e5300_080e84bc[] __asm__("s_093e5300");
extern const char c093e5334_080e84bc[] __asm__("s_093e5334");
extern const char c093e596c_080e84bc[] __asm__("s_093e596c");
int f080e58e0_080e84bc(int, int) __asm__("FUN_080e58e0");
class F080e84bc {
public:
    char m_p0[16];
    char * m_16;
    char m_p20[52];
    int m_72;
    int m_76;
    void trigger(int a1) __asm__("FUN_080e84bc");
};
void F080e84bc::trigger(int a1)
{
    CHBTrace trace(&ti_080e84bc);
    trace.info(c093e544c_080e84bc, c093e596c_080e84bc);
    if (m_72 == 12) {
        hbAssertFailed(250, c093e5230_080e84bc);
    } else if (m_76) {
        CHBFormatString msg(c093e5300_080e84bc, c093e5334_080e84bc, c093e596c_080e84bc);
        hbErrorMsg(253, c093e5230_080e84bc, msg.c_str());
    } else {
        bool done = false;
        do {
            m_76 = 1;
            bool processed = true;
            if (f080e58e0_080e84bc((int)this, 1)) {
                trace.info((const char *)(int)k093e5290_080e84bc, (int)k093e5164_080e84bc, (int)k093e5164_080e84bc, (int)k093e5158_080e84bc);
                (*(void (**)(char *, int))(*(char **)m_16 + 12))(m_16, a1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c093e5340_080e84bc, names_080e84bc[m_72]);
            m_76 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k093e5158_080e8604[] __asm__("s_093e5158");
extern const char k093e5164_080e8604[] __asm__("s_093e5164");
extern const char k093e5204_080e8604[] __asm__("s_093e5204");
extern const char k093e5214_080e8604[] __asm__("s_093e5214");
extern const char k093e5290_080e8604[] __asm__("s_093e5290");
extern const CHBTraceInfo ti_080e8604 __asm__("d_09a6c95c");
extern const char *const names_080e8604[] __asm__("d_093e5a0c");
extern const char c093e5230_080e8604[] __asm__("s_093e5230");
extern const char c093e5230_080e8604[] __asm__("s_093e5230");
extern const char c093e5340_080e8604[] __asm__("s_093e5340");
extern const char c093e544c_080e8604[] __asm__("s_093e544c");
extern const char c093e5980_080e8604[] __asm__("s_093e5980");
extern const char c093e5300_080e8604[] __asm__("s_093e5300");
extern const char c093e5334_080e8604[] __asm__("s_093e5334");
extern const char c093e5980_080e8604[] __asm__("s_093e5980");
int f080e58e0_080e8604(int, int) __asm__("FUN_080e58e0");
class F080e8604 {
public:
    char m_p0[16];
    char * m_16;
    char m_p20[52];
    int m_72;
    int m_76;
    void trigger(int a1) __asm__("FUN_080e8604");
};
void F080e8604::trigger(int a1)
{
    CHBTrace trace(&ti_080e8604);
    trace.info(c093e544c_080e8604, c093e5980_080e8604);
    if (m_72 == 12) {
        hbAssertFailed(168, c093e5230_080e8604);
    } else if (m_76) {
        CHBFormatString msg(c093e5300_080e8604, c093e5334_080e8604, c093e5980_080e8604);
        hbErrorMsg(171, c093e5230_080e8604, msg.c_str());
    } else {
        bool done = false;
        do {
            m_76 = 1;
            bool processed = true;
            if (f080e58e0_080e8604((int)this, 10)) {
                trace.info((const char *)(int)k093e5290_080e8604, (int)k093e5204_080e8604, (int)k093e5204_080e8604, (int)k093e5158_080e8604);
                (*(void (**)(char *, int))(*(char **)m_16 + 8))(m_16, a1);
            } else if (f080e58e0_080e8604((int)this, 1)) {
                trace.info((const char *)(int)k093e5290_080e8604, (int)k093e5164_080e8604, (int)k093e5164_080e8604, (int)k093e5158_080e8604);
                (*(void (**)(char *, int))(*(char **)m_16 + 8))(m_16, a1);
            } else if (f080e58e0_080e8604((int)this, 11)) {
                trace.info((const char *)(int)k093e5290_080e8604, (int)k093e5214_080e8604, (int)k093e5214_080e8604, (int)k093e5158_080e8604);
                (*(void (**)(char *, int))(*(char **)m_16 + 8))(m_16, a1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c093e5340_080e8604, names_080e8604[m_72]);
            m_76 = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo ti_08316a28 __asm__("d_09cd8b74");
extern const char *const names_08316a28[] __asm__("d_09487914");
extern const char c09487728_08316a28[] __asm__("s_09487728");
extern const char c09487728_08316a28[] __asm__("s_09487728");
extern const char c09487818_08316a28[] __asm__("s_09487818");
extern const char c094877a4_08316a28[] __asm__("s_094877a4");
extern const char c094877bc_08316a28[] __asm__("s_094877bc");
extern const char c094877d4_08316a28[] __asm__("s_094877d4");
extern const char c09487808_08316a28[] __asm__("s_09487808");
extern const char c094877bc_08316a28[] __asm__("s_094877bc");
int f083168bc_08316a28(int, int) __asm__("FUN_083168bc");
void v08316994_08316a28(int, int, int, int) __asm__("FUN_08316994");
class F08316a28 {
public:
    char m_p0[56];
    int m_56;
    int m_60;
    void trigger() __asm__("FUN_08316a28");
};
void F08316a28::trigger()
{
    CHBTrace trace(&ti_08316a28);
    trace.info(c094877a4_08316a28, c094877bc_08316a28);
    if (m_56 == 11) {
        hbAssertFailed(866, c09487728_08316a28);
    } else if (m_60) {
        CHBFormatString msg(c094877d4_08316a28, c09487808_08316a28, c094877bc_08316a28);
        hbErrorMsg(869, c09487728_08316a28, msg.c_str());
    } else {
        bool done = false;
        do {
            m_60 = 1;
            bool processed = true;
            if (f083168bc_08316a28((int)this, 4)) {
                v08316994_08316a28((int)this, 0, 4, 5);
            } else if (f083168bc_08316a28((int)this, 6)) {
                v08316994_08316a28((int)this, 0, 6, 7);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09487818_08316a28, names_08316a28[m_56]);
            m_60 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09487664_08316b60[] __asm__("s_09487664");
extern const char k09487678_08316b60[] __asm__("s_09487678");
extern const char k094876f4_08316b60[] __asm__("s_094876f4");
extern const char k0948777c_08316b60[] __asm__("s_0948777c");
extern const CHBTraceInfo ti_08316b60 __asm__("d_09cd8b74");
extern const char *const names_08316b60[] __asm__("d_09487914");
extern const char c09487728_08316b60[] __asm__("s_09487728");
extern const char c09487728_08316b60[] __asm__("s_09487728");
extern const char c09487818_08316b60[] __asm__("s_09487818");
extern const char c094877a4_08316b60[] __asm__("s_094877a4");
extern const char c09487834_08316b60[] __asm__("s_09487834");
extern const char c094877d4_08316b60[] __asm__("s_094877d4");
extern const char c09487808_08316b60[] __asm__("s_09487808");
extern const char c09487834_08316b60[] __asm__("s_09487834");
int f083168bc_08316b60(int, int) __asm__("FUN_083168bc");
void v08316744_08316b60(int, int) __asm__("FUN_08316744");
void v083168f4_08316b60(int, int) __asm__("FUN_083168f4");
void v08316994_08316b60(int, int, int, int) __asm__("FUN_08316994");
class F08316b60 {
public:
    char m_p0[4];
    char * m_4;
    int m_8;
    char m_p12[44];
    int m_56;
    int m_60;
    void trigger() __asm__("FUN_08316b60");
};
void F08316b60::trigger()
{
    CHBTrace trace(&ti_08316b60);
    trace.info(c094877a4_08316b60, c09487834_08316b60);
    if (m_56 == 11) {
        hbAssertFailed(787, c09487728_08316b60);
    } else if (m_60) {
        CHBFormatString msg(c094877d4_08316b60, c09487808_08316b60, c09487834_08316b60);
        hbErrorMsg(790, c09487728_08316b60, msg.c_str());
    } else {
        bool done = false;
        do {
            m_60 = 1;
            bool processed = true;
            if (f083168bc_08316b60((int)this, 8)) {
                v08316994_08316b60((int)this, 0, 8, 5);
            } else if (f083168bc_08316b60((int)this, 9)) {
                v08316994_08316b60((int)this, 0, 9, 7);
            } else if (f083168bc_08316b60((int)this, 10)) {
                trace.info((const char *)(int)k0948777c_08316b60, (int)k094876f4_08316b60, (int)k09487678_08316b60, (int)k09487664_08316b60);
                v083168f4_08316b60((int)this, 10);
                (*(void (**)(char *))(*(char **)m_4 + 44))(m_4);
                v08316744_08316b60((int)this, 2);
                m_8 = 2;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09487818_08316b60, names_08316b60[m_56]);
            m_60 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09487664_08316cec[] __asm__("s_09487664");
extern const char k09487670_08316cec[] __asm__("s_09487670");
extern const char k09487678_08316cec[] __asm__("s_09487678");
extern const char k09487684_08316cec[] __asm__("s_09487684");
extern const char k0948777c_08316cec[] __asm__("s_0948777c");
extern const CHBTraceInfo ti_08316cec __asm__("d_09cd8b74");
extern const char *const names_08316cec[] __asm__("d_09487914");
extern const char c09487728_08316cec[] __asm__("s_09487728");
extern const char c09487728_08316cec[] __asm__("s_09487728");
extern const char c09487818_08316cec[] __asm__("s_09487818");
extern const char c094877a4_08316cec[] __asm__("s_094877a4");
extern const char c09487840_08316cec[] __asm__("s_09487840");
extern const char c094877d4_08316cec[] __asm__("s_094877d4");
extern const char c09487808_08316cec[] __asm__("s_09487808");
extern const char c09487840_08316cec[] __asm__("s_09487840");
int f083168bc_08316cec(int, int) __asm__("FUN_083168bc");
void v08316744_08316cec(int, int) __asm__("FUN_08316744");
void v083168f4_08316cec(int, int) __asm__("FUN_083168f4");
class F08316cec {
public:
    char m_p0[4];
    char * m_4;
    int m_8;
    char m_p12[44];
    int m_56;
    int m_60;
    void trigger() __asm__("FUN_08316cec");
};
void F08316cec::trigger()
{
    CHBTrace trace(&ti_08316cec);
    trace.info(c094877a4_08316cec, c09487840_08316cec);
    if (m_56 == 11) {
        hbAssertFailed(710, c09487728_08316cec);
    } else if (m_60) {
        CHBFormatString msg(c094877d4_08316cec, c09487808_08316cec, c09487840_08316cec);
        hbErrorMsg(713, c09487728_08316cec, msg.c_str());
    } else {
        bool done = false;
        do {
            m_60 = 1;
            bool processed = true;
            if (f083168bc_08316cec((int)this, 2)) {
                trace.info((const char *)(int)k0948777c_08316cec, (int)k09487678_08316cec, (int)k09487684_08316cec, (int)k09487664_08316cec);
                v083168f4_08316cec((int)this, 2);
                (*(void (**)(char *))(*(char **)m_4 + 28))(m_4);
                v08316744_08316cec((int)this, 3);
                m_8 = 3;
            } else if (f083168bc_08316cec((int)this, 1)) {
                trace.info((const char *)(int)k0948777c_08316cec, (int)k09487670_08316cec, (int)k09487684_08316cec, (int)k09487664_08316cec);
                v083168f4_08316cec((int)this, 1);
                (*(void (**)(char *))(*(char **)m_4 + 28))(m_4);
                v08316744_08316cec((int)this, 3);
                m_8 = 3;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09487818_08316cec, names_08316cec[m_56]);
            m_60 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09487664_08316e84[] __asm__("s_09487664");
extern const char k0948768c_08316e84[] __asm__("s_0948768c");
extern const char k094876ac_08316e84[] __asm__("s_094876ac");
extern const char k094876c8_08316e84[] __asm__("s_094876c8");
extern const char k094876dc_08316e84[] __asm__("s_094876dc");
extern const char k0948777c_08316e84[] __asm__("s_0948777c");
extern const CHBTraceInfo ti_08316e84 __asm__("d_09cd8b74");
extern const char *const names_08316e84[] __asm__("d_09487914");
extern const char c09487728_08316e84[] __asm__("s_09487728");
extern const char c09487728_08316e84[] __asm__("s_09487728");
extern const char c09487818_08316e84[] __asm__("s_09487818");
extern const char c094877a4_08316e84[] __asm__("s_094877a4");
extern const char c0948784c_08316e84[] __asm__("s_0948784c");
extern const char c094877d4_08316e84[] __asm__("s_094877d4");
extern const char c09487808_08316e84[] __asm__("s_09487808");
extern const char c0948784c_08316e84[] __asm__("s_0948784c");
int f083168bc_08316e84(int, int) __asm__("FUN_083168bc");
void v08316744_08316e84(int, int) __asm__("FUN_08316744");
void v083168f4_08316e84(int, int) __asm__("FUN_083168f4");
class F08316e84 {
public:
    char m_p0[4];
    char * m_4;
    int m_8;
    char m_p12[44];
    int m_56;
    int m_60;
    void trigger() __asm__("FUN_08316e84");
};
void F08316e84::trigger()
{
    CHBTrace trace(&ti_08316e84);
    trace.info(c094877a4_08316e84, c0948784c_08316e84);
    if (m_56 == 11) {
        hbAssertFailed(633, c09487728_08316e84);
    } else if (m_60) {
        CHBFormatString msg(c094877d4_08316e84, c09487808_08316e84, c0948784c_08316e84);
        hbErrorMsg(636, c09487728_08316e84, msg.c_str());
    } else {
        bool done = false;
        do {
            m_60 = 1;
            bool processed = true;
            if (f083168bc_08316e84((int)this, 6)) {
                trace.info((const char *)(int)k0948777c_08316e84, (int)k094876ac_08316e84, (int)k094876dc_08316e84, (int)k09487664_08316e84);
                v083168f4_08316e84((int)this, 6);
                (*(void (**)(char *))(*(char **)m_4 + 52))(m_4);
                v08316744_08316e84((int)this, 9);
                m_8 = 9;
            } else if (f083168bc_08316e84((int)this, 4)) {
                trace.info((const char *)(int)k0948777c_08316e84, (int)k0948768c_08316e84, (int)k094876c8_08316e84, (int)k09487664_08316e84);
                v083168f4_08316e84((int)this, 4);
                (*(void (**)(char *))(*(char **)m_4 + 52))(m_4);
                v08316744_08316e84((int)this, 8);
                m_8 = 8;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09487818_08316e84, names_08316e84[m_56]);
            m_60 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09487664_0831713c[] __asm__("s_09487664");
extern const char k09487684_0831713c[] __asm__("s_09487684");
extern const char k0948768c_0831713c[] __asm__("s_0948768c");
extern const char k094876ac_0831713c[] __asm__("s_094876ac");
extern const char k094876bc_0831713c[] __asm__("s_094876bc");
extern const char k094876c8_0831713c[] __asm__("s_094876c8");
extern const char k094876dc_0831713c[] __asm__("s_094876dc");
extern const char k0948777c_0831713c[] __asm__("s_0948777c");
extern const CHBTraceInfo ti_0831713c __asm__("d_09cd8b74");
extern const char *const names_0831713c[] __asm__("d_09487914");
extern const char c09487728_0831713c[] __asm__("s_09487728");
extern const char c09487728_0831713c[] __asm__("s_09487728");
extern const char c09487818_0831713c[] __asm__("s_09487818");
extern const char c094877a4_0831713c[] __asm__("s_094877a4");
extern const char c09487864_0831713c[] __asm__("s_09487864");
extern const char c094877d4_0831713c[] __asm__("s_094877d4");
extern const char c09487808_0831713c[] __asm__("s_09487808");
extern const char c09487864_0831713c[] __asm__("s_09487864");
int f083168bc_0831713c(int, int) __asm__("FUN_083168bc");
void v08316744_0831713c(int, int) __asm__("FUN_08316744");
void v083168f4_0831713c(int, int) __asm__("FUN_083168f4");
void v08316994_0831713c(int, int, int, int) __asm__("FUN_08316994");
class F0831713c {
public:
    char m_p0[4];
    char * m_4;
    int m_8;
    char m_p12[44];
    int m_56;
    int m_60;
    void trigger() __asm__("FUN_0831713c");
};
void F0831713c::trigger()
{
    CHBTrace trace(&ti_0831713c);
    trace.info(c094877a4_0831713c, c09487864_0831713c);
    if (m_56 == 11) {
        hbAssertFailed(451, c09487728_0831713c);
    } else if (m_60) {
        CHBFormatString msg(c094877d4_0831713c, c09487808_0831713c, c09487864_0831713c);
        hbErrorMsg(454, c09487728_0831713c, msg.c_str());
    } else {
        bool done = false;
        do {
            m_60 = 1;
            bool processed = true;
            if (f083168bc_0831713c((int)this, 3)) {
                trace.info((const char *)(int)k0948777c_0831713c, (int)k09487684_0831713c, (int)k094876ac_0831713c, (int)k09487664_0831713c);
                v083168f4_0831713c((int)this, 3);
                (*(void (**)(char *))(*(char **)m_4 + 32))(m_4);
                v08316744_0831713c((int)this, 6);
                m_8 = 6;
            } else if (f083168bc_0831713c((int)this, 5)) {
                v08316994_0831713c((int)this, 0, 5, 7);
            } else if (f083168bc_0831713c((int)this, 7)) {
                trace.info((const char *)(int)k0948777c_0831713c, (int)k094876bc_0831713c, (int)k094876bc_0831713c, (int)k09487664_0831713c);
                (*(void (**)(char *))(*(char **)m_4 + 12))(m_4);
            } else if (f083168bc_0831713c((int)this, 4)) {
                trace.info((const char *)(int)k0948777c_0831713c, (int)k0948768c_0831713c, (int)k094876ac_0831713c, (int)k09487664_0831713c);
                v083168f4_0831713c((int)this, 4);
                (*(void (**)(char *))(*(char **)m_4 + 24))(m_4);
                v08316744_0831713c((int)this, 6);
                m_8 = 6;
            } else if (f083168bc_0831713c((int)this, 8)) {
                trace.info((const char *)(int)k0948777c_0831713c, (int)k094876c8_0831713c, (int)k094876dc_0831713c, (int)k09487664_0831713c);
                v083168f4_0831713c((int)this, 8);
                (*(void (**)(char *))(*(char **)m_4 + 24))(m_4);
                v08316744_0831713c((int)this, 9);
                m_8 = 9;
            } else if (f083168bc_0831713c((int)this, 10)) {
                v08316994_0831713c((int)this, 0, 10, 9);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09487818_0831713c, names_0831713c[m_56]);
            m_60 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09487664_08317380[] __asm__("s_09487664");
extern const char k09487678_08317380[] __asm__("s_09487678");
extern const char k09487684_08317380[] __asm__("s_09487684");
extern const char k0948768c_08317380[] __asm__("s_0948768c");
extern const char k09487698_08317380[] __asm__("s_09487698");
extern const char k094876ac_08317380[] __asm__("s_094876ac");
extern const char k094876bc_08317380[] __asm__("s_094876bc");
extern const char k094876c8_08317380[] __asm__("s_094876c8");
extern const char k094876dc_08317380[] __asm__("s_094876dc");
extern const char k094876f4_08317380[] __asm__("s_094876f4");
extern const char k0948777c_08317380[] __asm__("s_0948777c");
extern const CHBTraceInfo ti_08317380 __asm__("d_09cd8b74");
extern const char *const names_08317380[] __asm__("d_09487914");
extern const char c09487728_08317380[] __asm__("s_09487728");
extern const char c09487728_08317380[] __asm__("s_09487728");
extern const char c09487818_08317380[] __asm__("s_09487818");
extern const char c094877a4_08317380[] __asm__("s_094877a4");
extern const char c09487878_08317380[] __asm__("s_09487878");
extern const char c094877d4_08317380[] __asm__("s_094877d4");
extern const char c09487808_08317380[] __asm__("s_09487808");
extern const char c09487878_08317380[] __asm__("s_09487878");
int f083168bc_08317380(int, int) __asm__("FUN_083168bc");
void v08316744_08317380(int, int) __asm__("FUN_08316744");
void v083168f4_08317380(int, int) __asm__("FUN_083168f4");
class F08317380 {
public:
    char m_p0[4];
    char * m_4;
    int m_8;
    char m_p12[44];
    int m_56;
    int m_60;
    void trigger() __asm__("FUN_08317380");
};
void F08317380::trigger()
{
    CHBTrace trace(&ti_08317380);
    trace.info(c094877a4_08317380, c09487878_08317380);
    if (m_56 == 11) {
        hbAssertFailed(294, c09487728_08317380);
    } else if (m_60) {
        CHBFormatString msg(c094877d4_08317380, c09487808_08317380, c09487878_08317380);
        hbErrorMsg(297, c09487728_08317380, msg.c_str());
    } else {
        bool done = false;
        do {
            m_60 = 1;
            bool processed = true;
            if (f083168bc_08317380((int)this, 3)) {
                trace.info((const char *)(int)k0948777c_08317380, (int)k09487684_08317380, (int)k09487684_08317380, (int)k09487664_08317380);
                (*(void (**)(char *))(*(char **)m_4 + 16))(m_4);
            } else if (f083168bc_08317380((int)this, 7)) {
                trace.info((const char *)(int)k0948777c_08317380, (int)k094876bc_08317380, (int)k094876bc_08317380, (int)k09487664_08317380);
                (*(void (**)(char *))(*(char **)m_4 + 16))(m_4);
            } else if (f083168bc_08317380((int)this, 5)) {
                trace.info((const char *)(int)k0948777c_08317380, (int)k09487698_08317380, (int)k09487678_08317380, (int)k09487664_08317380);
                v083168f4_08317380((int)this, 5);
                (*(void (**)(char *))(*(char **)m_4 + 16))(m_4);
                v08316744_08317380((int)this, 2);
                m_8 = 2;
            } else if (f083168bc_08317380((int)this, 6)) {
                trace.info((const char *)(int)k0948777c_08317380, (int)k094876ac_08317380, (int)k094876ac_08317380, (int)k09487664_08317380);
                (*(void (**)(char *))(*(char **)m_4 + 16))(m_4);
            } else if (f083168bc_08317380((int)this, 4)) {
                trace.info((const char *)(int)k0948777c_08317380, (int)k0948768c_08317380, (int)k09487684_08317380, (int)k09487664_08317380);
                v083168f4_08317380((int)this, 4);
                (*(void (**)(char *))(*(char **)m_4 + 36))(m_4);
                v08316744_08317380((int)this, 3);
                m_8 = 3;
            } else if (f083168bc_08317380((int)this, 9)) {
                trace.info((const char *)(int)k0948777c_08317380, (int)k094876dc_08317380, (int)k094876dc_08317380, (int)k09487664_08317380);
                (*(void (**)(char *))(*(char **)m_4 + 16))(m_4);
            } else if (f083168bc_08317380((int)this, 8)) {
                trace.info((const char *)(int)k0948777c_08317380, (int)k094876c8_08317380, (int)k094876f4_08317380, (int)k09487664_08317380);
                v083168f4_08317380((int)this, 8);
                (*(void (**)(char *))(*(char **)m_4 + 36))(m_4);
                v08316744_08317380((int)this, 10);
                m_8 = 10;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09487818_08317380, names_08317380[m_56]);
            m_60 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09487664_08317624[] __asm__("s_09487664");
extern const char k09487678_08317624[] __asm__("s_09487678");
extern const char k09487684_08317624[] __asm__("s_09487684");
extern const char k0948768c_08317624[] __asm__("s_0948768c");
extern const char k09487698_08317624[] __asm__("s_09487698");
extern const char k094876ac_08317624[] __asm__("s_094876ac");
extern const char k094876bc_08317624[] __asm__("s_094876bc");
extern const char k094876dc_08317624[] __asm__("s_094876dc");
extern const char k0948777c_08317624[] __asm__("s_0948777c");
extern const CHBTraceInfo ti_08317624 __asm__("d_09cd8b74");
extern const char *const names_08317624[] __asm__("d_09487914");
extern const char c09487728_08317624[] __asm__("s_09487728");
extern const char c09487728_08317624[] __asm__("s_09487728");
extern const char c09487818_08317624[] __asm__("s_09487818");
extern const char c094877a4_08317624[] __asm__("s_094877a4");
extern const char c09487888_08317624[] __asm__("s_09487888");
extern const char c094877d4_08317624[] __asm__("s_094877d4");
extern const char c09487808_08317624[] __asm__("s_09487808");
extern const char c09487888_08317624[] __asm__("s_09487888");
int f083168bc_08317624(int, int) __asm__("FUN_083168bc");
void v08316744_08317624(int, int) __asm__("FUN_08316744");
void v083168f4_08317624(int, int) __asm__("FUN_083168f4");
class F08317624 {
public:
    char m_p0[4];
    char * m_4;
    int m_8;
    char m_p12[44];
    int m_56;
    int m_60;
    void trigger() __asm__("FUN_08317624");
};
void F08317624::trigger()
{
    CHBTrace trace(&ti_08317624);
    trace.info(c094877a4_08317624, c09487888_08317624);
    if (m_56 == 11) {
        hbAssertFailed(157, c09487728_08317624);
    } else if (m_60) {
        CHBFormatString msg(c094877d4_08317624, c09487808_08317624, c09487888_08317624);
        hbErrorMsg(160, c09487728_08317624, msg.c_str());
    } else {
        bool done = false;
        do {
            m_60 = 1;
            bool processed = true;
            if (f083168bc_08317624((int)this, 3)) {
                trace.info((const char *)(int)k0948777c_08317624, (int)k09487684_08317624, (int)k0948768c_08317624, (int)k09487664_08317624);
                v083168f4_08317624((int)this, 3);
                (*(void (**)(char *))(*(char **)m_4 + 32))(m_4);
                v08316744_08317624((int)this, 4);
                m_8 = 4;
            } else if (f083168bc_08317624((int)this, 5)) {
                trace.info((const char *)(int)k0948777c_08317624, (int)k09487698_08317624, (int)k09487698_08317624, (int)k09487664_08317624);
                (*(void (**)(char *))(*(char **)m_4 + 8))(m_4);
            } else if (f083168bc_08317624((int)this, 7)) {
                trace.info((const char *)(int)k0948777c_08317624, (int)k094876bc_08317624, (int)k094876bc_08317624, (int)k09487664_08317624);
                (*(void (**)(char *))(*(char **)m_4 + 24))(m_4);
            } else if (f083168bc_08317624((int)this, 6)) {
                trace.info((const char *)(int)k0948777c_08317624, (int)k094876ac_08317624, (int)k094876ac_08317624, (int)k09487664_08317624);
                (*(void (**)(char *))(*(char **)m_4 + 8))(m_4);
            } else if (f083168bc_08317624((int)this, 2)) {
                trace.info((const char *)(int)k0948777c_08317624, (int)k09487678_08317624, (int)k0948768c_08317624, (int)k09487664_08317624);
                v083168f4_08317624((int)this, 2);
                (*(void (**)(char *))(*(char **)m_4 + 32))(m_4);
                v08316744_08317624((int)this, 4);
                m_8 = 4;
            } else if (f083168bc_08317624((int)this, 9)) {
                trace.info((const char *)(int)k0948777c_08317624, (int)k094876dc_08317624, (int)k094876dc_08317624, (int)k09487664_08317624);
                (*(void (**)(char *))(*(char **)m_4 + 8))(m_4);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09487818_08317624, names_08317624[m_56]);
            m_60 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09490934_0834cc90[] __asm__("s_09490934");
extern const char k09490940_0834cc90[] __asm__("s_09490940");
extern const char k094909f8_0834cc90[] __asm__("s_094909f8");
extern const CHBTraceInfo ti_0834cc90 __asm__("d_09cd8e58");
extern const char *const names_0834cc90[] __asm__("d_09490c04");
extern const char c094909a4_0834cc90[] __asm__("s_094909a4");
extern const char c094909a4_0834cc90[] __asm__("s_094909a4");
extern const char c09490a94_0834cc90[] __asm__("s_09490a94");
extern const char c09490a20_0834cc90[] __asm__("s_09490a20");
extern const char c09490a38_0834cc90[] __asm__("s_09490a38");
extern const char c09490a50_0834cc90[] __asm__("s_09490a50");
extern const char c09490a84_0834cc90[] __asm__("s_09490a84");
extern const char c09490a40_0834cc90[] __asm__("s_09490a40");
int f0834ca40_0834cc90(int, int) __asm__("FUN_0834ca40");
class F0834cc90 {
public:
    char m_p0[16];
    char * m_16;
    char m_p20[24];
    int m_44;
    int m_48;
    void trigger() __asm__("FUN_0834cc90");
};
void F0834cc90::trigger()
{
    CHBTrace trace(&ti_0834cc90);
    trace.info(c09490a20_0834cc90, c09490a38_0834cc90);
    if (m_44 == 5) {
        hbAssertFailed(687, c094909a4_0834cc90);
    } else if (m_48) {
        CHBFormatString msg(c09490a50_0834cc90, c09490a84_0834cc90, c09490a40_0834cc90);
        hbErrorMsg(690, c094909a4_0834cc90, msg.c_str());
    } else {
        bool done = false;
        do {
            m_48 = 1;
            bool processed = true;
            if (f0834ca40_0834cc90((int)this, 1)) {
                trace.info((const char *)(int)k094909f8_0834cc90, (int)k09490940_0834cc90, (int)k09490940_0834cc90, (int)k09490934_0834cc90);
                (*(void (**)(char *, int))(*(char **)m_16 + 28))(m_16, (int)((char *)this + 88));
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09490a94_0834cc90, names_0834cc90[m_44]);
            m_48 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09490934_0834ce1c[] __asm__("s_09490934");
extern const char k09490940_0834ce1c[] __asm__("s_09490940");
extern const char k094909f8_0834ce1c[] __asm__("s_094909f8");
extern const CHBTraceInfo ti_0834ce1c __asm__("d_09cd8e58");
extern const char *const names_0834ce1c[] __asm__("d_09490c04");
extern const char c094909a4_0834ce1c[] __asm__("s_094909a4");
extern const char c094909a4_0834ce1c[] __asm__("s_094909a4");
extern const char c09490a94_0834ce1c[] __asm__("s_09490a94");
extern const char c09490afc_0834ce1c[] __asm__("s_09490afc");
extern const char c09490b14_0834ce1c[] __asm__("s_09490b14");
extern const char c09490a50_0834ce1c[] __asm__("s_09490a50");
extern const char c09490a84_0834ce1c[] __asm__("s_09490a84");
extern const char c09490b14_0834ce1c[] __asm__("s_09490b14");
int f0834ca40_0834ce1c(int, int) __asm__("FUN_0834ca40");
void v08094afc_0834ce1c(int, int, int) __asm__("FUN_08094afc");
class F0834ce1c {
public:
    char m_p0[44];
    int m_44;
    int m_48;
    char m_p52[16];
    int m_68;
    void trigger() __asm__("FUN_0834ce1c");
};
void F0834ce1c::trigger()
{
    CHBTrace trace(&ti_0834ce1c);
    trace.info(c09490afc_0834ce1c, c09490b14_0834ce1c);
    if (m_44 == 5) {
        hbAssertFailed(635, c094909a4_0834ce1c);
    } else if (m_48) {
        CHBFormatString msg(c09490a50_0834ce1c, c09490a84_0834ce1c, c09490b14_0834ce1c);
        hbErrorMsg(638, c094909a4_0834ce1c, msg.c_str());
    } else {
        bool done = false;
        do {
            m_48 = 1;
            bool processed = true;
            if (f0834ca40_0834ce1c((int)this, 1)) {
                trace.info((const char *)(int)k094909f8_0834ce1c, (int)k09490940_0834ce1c, (int)k09490940_0834ce1c, (int)k09490934_0834ce1c);
                v08094afc_0834ce1c((int)((char *)this + 52), m_68, 1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09490a94_0834ce1c, names_0834ce1c[m_44]);
            m_48 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09490934_0834cf5c[] __asm__("s_09490934");
extern const char k09490948_0834cf5c[] __asm__("s_09490948");
extern const char k0949095c_0834cf5c[] __asm__("s_0949095c");
extern const char k094909f8_0834cf5c[] __asm__("s_094909f8");
extern const CHBTraceInfo ti_0834cf5c __asm__("d_09cd8e58");
extern const char *const names_0834cf5c[] __asm__("d_09490c04");
extern const char c094909a4_0834cf5c[] __asm__("s_094909a4");
extern const char c094909a4_0834cf5c[] __asm__("s_094909a4");
extern const char c09490a94_0834cf5c[] __asm__("s_09490a94");
extern const char c09490afc_0834cf5c[] __asm__("s_09490afc");
extern const char c09490b28_0834cf5c[] __asm__("s_09490b28");
extern const char c09490a50_0834cf5c[] __asm__("s_09490a50");
extern const char c09490a84_0834cf5c[] __asm__("s_09490a84");
extern const char c09490b28_0834cf5c[] __asm__("s_09490b28");
int f0834ca40_0834cf5c(int, int) __asm__("FUN_0834ca40");
void v0834c91c_0834cf5c(int, int) __asm__("FUN_0834c91c");
void v0834ca78_0834cf5c(int, int) __asm__("FUN_0834ca78");
class F0834cf5c {
public:
    char m_p0[16];
    char * m_16;
    int m_20;
    char m_p24[20];
    int m_44;
    int m_48;
    void trigger() __asm__("FUN_0834cf5c");
};
void F0834cf5c::trigger()
{
    CHBTrace trace(&ti_0834cf5c);
    trace.info(c09490afc_0834cf5c, c09490b28_0834cf5c);
    if (m_44 == 5) {
        hbAssertFailed(578, c094909a4_0834cf5c);
    } else if (m_48) {
        CHBFormatString msg(c09490a50_0834cf5c, c09490a84_0834cf5c, c09490b28_0834cf5c);
        hbErrorMsg(581, c094909a4_0834cf5c, msg.c_str());
    } else {
        bool done = false;
        do {
            m_48 = 1;
            bool processed = true;
            if (f0834ca40_0834cf5c((int)this, 2)) {
                trace.info((const char *)(int)k094909f8_0834cf5c, (int)k09490948_0834cf5c, (int)k0949095c_0834cf5c, (int)k09490934_0834cf5c);
                v0834ca78_0834cf5c((int)this, 2);
                (*(void (**)(char *))(*(char **)m_16 + 16))(m_16);
                v0834c91c_0834cf5c((int)this, 3);
                m_20 = 3;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09490a94_0834cf5c, names_0834cf5c[m_44]);
            m_48 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09490934_0834d0b0[] __asm__("s_09490934");
extern const char k09490940_0834d0b0[] __asm__("s_09490940");
extern const char k09490948_0834d0b0[] __asm__("s_09490948");
extern const char k0949095c_0834d0b0[] __asm__("s_0949095c");
extern const char k09490978_0834d0b0[] __asm__("s_09490978");
extern const char k094909f8_0834d0b0[] __asm__("s_094909f8");
extern const CHBTraceInfo ti_0834d0b0 __asm__("d_09cd8e58");
extern const char *const names_0834d0b0[] __asm__("d_09490c04");
extern const char c094909a4_0834d0b0[] __asm__("s_094909a4");
extern const char c094909a4_0834d0b0[] __asm__("s_094909a4");
extern const char c09490a94_0834d0b0[] __asm__("s_09490a94");
extern const char c09490afc_0834d0b0[] __asm__("s_09490afc");
extern const char c09490b34_0834d0b0[] __asm__("s_09490b34");
extern const char c09490a50_0834d0b0[] __asm__("s_09490a50");
extern const char c09490a84_0834d0b0[] __asm__("s_09490a84");
extern const char c09490b34_0834d0b0[] __asm__("s_09490b34");
int f0834ca40_0834d0b0(int, int) __asm__("FUN_0834ca40");
void v0834c91c_0834d0b0(int, int) __asm__("FUN_0834c91c");
void v0834ca78_0834d0b0(int, int) __asm__("FUN_0834ca78");
class F0834d0b0 {
public:
    char m_p0[16];
    char * m_16;
    int m_20;
    char m_p24[20];
    int m_44;
    int m_48;
    void trigger() __asm__("FUN_0834d0b0");
};
void F0834d0b0::trigger()
{
    CHBTrace trace(&ti_0834d0b0);
    trace.info(c09490afc_0834d0b0, c09490b34_0834d0b0);
    if (m_44 == 5) {
        hbAssertFailed(481, c094909a4_0834d0b0);
    } else if (m_48) {
        CHBFormatString msg(c09490a50_0834d0b0, c09490a84_0834d0b0, c09490b34_0834d0b0);
        hbErrorMsg(484, c094909a4_0834d0b0, msg.c_str());
    } else {
        bool done = false;
        do {
            m_48 = 1;
            bool processed = true;
            if (f0834ca40_0834d0b0((int)this, 2)) {
                trace.info((const char *)(int)k094909f8_0834d0b0, (int)k09490948_0834d0b0, (int)k09490940_0834d0b0, (int)k09490934_0834d0b0);
                v0834ca78_0834d0b0((int)this, 2);
                (*(void (**)(char *))(*(char **)m_16 + 16))(m_16);
                v0834c91c_0834d0b0((int)this, 1);
                m_20 = 1;
            } else if (f0834ca40_0834d0b0((int)this, 3)) {
                trace.info((const char *)(int)k094909f8_0834d0b0, (int)k0949095c_0834d0b0, (int)k09490940_0834d0b0, (int)k09490934_0834d0b0);
                v0834ca78_0834d0b0((int)this, 3);
                (*(void (**)(char *))(*(char **)m_16 + 20))(m_16);
                v0834c91c_0834d0b0((int)this, 1);
                m_20 = 1;
            } else if (f0834ca40_0834d0b0((int)this, 4)) {
                trace.info((const char *)(int)k094909f8_0834d0b0, (int)k09490978_0834d0b0, (int)k09490940_0834d0b0, (int)k09490934_0834d0b0);
                v0834ca78_0834d0b0((int)this, 4);
                (*(void (**)(char *))(*(char **)m_16 + 20))(m_16);
                v0834c91c_0834d0b0((int)this, 1);
                m_20 = 1;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09490a94_0834d0b0, names_0834d0b0[m_44]);
            m_48 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09490934_0834d284[] __asm__("s_09490934");
extern const char k09490940_0834d284[] __asm__("s_09490940");
extern const char k09490948_0834d284[] __asm__("s_09490948");
extern const char k094909f8_0834d284[] __asm__("s_094909f8");
extern const CHBTraceInfo ti_0834d284 __asm__("d_09cd8e58");
extern const char *const names_0834d284[] __asm__("d_09490c04");
extern const char c094909a4_0834d284[] __asm__("s_094909a4");
extern const char c094909a4_0834d284[] __asm__("s_094909a4");
extern const char c09490a94_0834d284[] __asm__("s_09490a94");
extern const char c09490afc_0834d284[] __asm__("s_09490afc");
extern const char c09490b40_0834d284[] __asm__("s_09490b40");
extern const char c09490a50_0834d284[] __asm__("s_09490a50");
extern const char c09490a84_0834d284[] __asm__("s_09490a84");
extern const char c09490b40_0834d284[] __asm__("s_09490b40");
int f0834ca40_0834d284(int, int) __asm__("FUN_0834ca40");
void v0834c91c_0834d284(int, int) __asm__("FUN_0834c91c");
void v0834ca78_0834d284(int, int) __asm__("FUN_0834ca78");
void v0834cb34_0834d284(int, int, int, int) __asm__("FUN_0834cb34");
class F0834d284 {
public:
    char m_p0[16];
    char * m_16;
    int m_20;
    char m_p24[20];
    int m_44;
    int m_48;
    char m_p52[20];
    int m_72;
    void trigger() __asm__("FUN_0834d284");
};
void F0834d284::trigger()
{
    CHBTrace trace(&ti_0834d284);
    trace.info(c09490afc_0834d284, c09490b40_0834d284);
    if (m_44 == 5) {
        hbAssertFailed(411, c094909a4_0834d284);
    } else if (m_48) {
        CHBFormatString msg(c09490a50_0834d284, c09490a84_0834d284, c09490b40_0834d284);
        hbErrorMsg(414, c094909a4_0834d284, msg.c_str());
    } else {
        bool done = false;
        do {
            m_48 = 1;
            bool processed = true;
            if (m_72 != 5 && f0834ca40_0834d284((int)this, 1)) {
                trace.info((const char *)(int)k094909f8_0834d284, (int)k09490940_0834d284, (int)k09490948_0834d284, (int)k09490934_0834d284);
                v0834ca78_0834d284((int)this, 1);
                (*(void (**)(char *, int))(*(char **)m_16 + 12))(m_16, (int)((char *)this + 72));
                v0834c91c_0834d284((int)this, 2);
                m_20 = 2;
            } else if (m_72 == 5 && f0834ca40_0834d284((int)this, 1)) {
                v0834cb34_0834d284((int)this, 0, 1, 4);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09490a94_0834d284, names_0834d284[m_44]);
            m_48 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09490934_0834d748[] __asm__("s_09490934");
extern const char k09490940_0834d748[] __asm__("s_09490940");
extern const char k09490948_0834d748[] __asm__("s_09490948");
extern const char k0949095c_0834d748[] __asm__("s_0949095c");
extern const char k09490978_0834d748[] __asm__("s_09490978");
extern const char k094909f8_0834d748[] __asm__("s_094909f8");
extern const CHBTraceInfo ti_0834d748 __asm__("d_09cd8e58");
extern const char *const names_0834d748[] __asm__("d_09490c04");
extern const char c094909a4_0834d748[] __asm__("s_094909a4");
extern const char c094909a4_0834d748[] __asm__("s_094909a4");
extern const char c09490a94_0834d748[] __asm__("s_09490a94");
extern const char c09490afc_0834d748[] __asm__("s_09490afc");
extern const char c09490b84_0834d748[] __asm__("s_09490b84");
extern const char c09490a50_0834d748[] __asm__("s_09490a50");
extern const char c09490a84_0834d748[] __asm__("s_09490a84");
extern const char c09490b84_0834d748[] __asm__("s_09490b84");
int f0834ca40_0834d748(int, int) __asm__("FUN_0834ca40");
void v0834c91c_0834d748(int, int) __asm__("FUN_0834c91c");
void v0834ca78_0834d748(int, int) __asm__("FUN_0834ca78");
class F0834d748 {
public:
    char m_p0[16];
    char * m_16;
    int m_20;
    char m_p24[20];
    int m_44;
    int m_48;
    void trigger() __asm__("FUN_0834d748");
};
void F0834d748::trigger()
{
    CHBTrace trace(&ti_0834d748);
    trace.info(c09490afc_0834d748, c09490b84_0834d748);
    if (m_44 == 5) {
        hbAssertFailed(150, c094909a4_0834d748);
    } else if (m_48) {
        CHBFormatString msg(c09490a50_0834d748, c09490a84_0834d748, c09490b84_0834d748);
        hbErrorMsg(153, c094909a4_0834d748, msg.c_str());
    } else {
        bool done = false;
        do {
            m_48 = 1;
            bool processed = true;
            if (f0834ca40_0834d748((int)this, 2)) {
                trace.info((const char *)(int)k094909f8_0834d748, (int)k09490948_0834d748, (int)k09490940_0834d748, (int)k09490934_0834d748);
                v0834ca78_0834d748((int)this, 2);
                (*(void (**)(char *))(*(char **)m_16 + 16))(m_16);
                v0834c91c_0834d748((int)this, 1);
                m_20 = 1;
            } else if (f0834ca40_0834d748((int)this, 3)) {
                trace.info((const char *)(int)k094909f8_0834d748, (int)k0949095c_0834d748, (int)k09490940_0834d748, (int)k09490934_0834d748);
                v0834ca78_0834d748((int)this, 3);
                (*(void (**)(char *))(*(char **)m_16 + 16))(m_16);
                v0834c91c_0834d748((int)this, 1);
                m_20 = 1;
            } else if (f0834ca40_0834d748((int)this, 4)) {
                trace.info((const char *)(int)k094909f8_0834d748, (int)k09490978_0834d748, (int)k09490940_0834d748, (int)k09490934_0834d748);
                v0834ca78_0834d748((int)this, 4);
                (*(void (**)(char *))(*(char **)m_16 + 16))(m_16);
                v0834c91c_0834d748((int)this, 1);
                m_20 = 1;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09490a94_0834d748, names_0834d748[m_44]);
            m_48 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09490c8c_0834dd9c[] __asm__("s_09490c8c");
extern const char k09490cac_0834dd9c[] __asm__("s_09490cac");
extern const char k09490dcc_0834dd9c[] __asm__("s_09490dcc");
extern const CHBTraceInfo ti_0834dd9c __asm__("d_09cd8e70");
extern const char *const names_0834dd9c[] __asm__("d_094914a8");
extern const char c09490d08_0834dd9c[] __asm__("s_09490d08");
extern const char c09490d08_0834dd9c[] __asm__("s_09490d08");
extern const char c09490df4_0834dd9c[] __asm__("s_09490df4");
extern const char c09490d44_0834dd9c[] __asm__("s_09490d44");
extern const char c09490d5c_0834dd9c[] __asm__("s_09490d5c");
extern const char c09490d84_0834dd9c[] __asm__("s_09490d84");
extern const char c09490db8_0834dd9c[] __asm__("s_09490db8");
extern const char c09490d6c_0834dd9c[] __asm__("s_09490d6c");
int f0834da80_0834dd9c(int, int) __asm__("FUN_0834da80");
class F0834dd9c {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[36];
    int m_72;
    int m_76;
    void trigger() __asm__("FUN_0834dd9c");
};
void F0834dd9c::trigger()
{
    CHBTrace trace(&ti_0834dd9c);
    trace.info(c09490d44_0834dd9c, c09490d5c_0834dd9c);
    if (m_72 == 8) {
        hbAssertFailed(2406, c09490d08_0834dd9c);
    } else if (m_76) {
        CHBFormatString msg(c09490d84_0834dd9c, c09490db8_0834dd9c, c09490d6c_0834dd9c);
        hbErrorMsg(2409, c09490d08_0834dd9c, msg.c_str());
    } else {
        bool done = false;
        do {
            m_76 = 1;
            bool processed = true;
            if (f0834da80_0834dd9c((int)this, 5)) {
                trace.info((const char *)(int)k09490dcc_0834dd9c, (int)k09490cac_0834dd9c, (int)k09490cac_0834dd9c, (int)k09490c8c_0834dd9c);
                (*(void (**)(char *))(*(char **)m_32 + 64))(m_32);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09490df4_0834dd9c, names_0834dd9c[m_72]);
            m_76 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09490c70_0834e5c0[] __asm__("s_09490c70");
extern const char k09490c8c_0834e5c0[] __asm__("s_09490c8c");
extern const char k09490dcc_0834e5c0[] __asm__("s_09490dcc");
extern const CHBTraceInfo ti_0834e5c0 __asm__("d_09cd8e70");
extern const char *const names_0834e5c0[] __asm__("d_094914a8");
extern const char c09490d08_0834e5c0[] __asm__("s_09490d08");
extern const char c09490d08_0834e5c0[] __asm__("s_09490d08");
extern const char c09490df4_0834e5c0[] __asm__("s_09490df4");
extern const char c09490e60_0834e5c0[] __asm__("s_09490e60");
extern const char c09490f08_0834e5c0[] __asm__("s_09490f08");
extern const char c09490d84_0834e5c0[] __asm__("s_09490d84");
extern const char c09490db8_0834e5c0[] __asm__("s_09490db8");
extern const char c09490f08_0834e5c0[] __asm__("s_09490f08");
int f0834da80_0834e5c0(int, int) __asm__("FUN_0834da80");
class F0834e5c0 {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[36];
    int m_72;
    int m_76;
    void trigger(int a1) __asm__("FUN_0834e5c0");
};
void F0834e5c0::trigger(int a1)
{
    CHBTrace trace(&ti_0834e5c0);
    trace.info(c09490e60_0834e5c0, c09490f08_0834e5c0);
    if (m_72 == 8) {
        hbAssertFailed(2046, c09490d08_0834e5c0);
    } else if (m_76) {
        CHBFormatString msg(c09490d84_0834e5c0, c09490db8_0834e5c0, c09490f08_0834e5c0);
        hbErrorMsg(2049, c09490d08_0834e5c0, msg.c_str());
    } else {
        bool done = false;
        do {
            m_76 = 1;
            bool processed = true;
            if (f0834da80_0834e5c0((int)this, 3)) {
                trace.info((const char *)(int)k09490dcc_0834e5c0, (int)k09490c8c_0834e5c0, (int)k09490c8c_0834e5c0, (int)k09490c70_0834e5c0);
                (*(void (**)(char *, const int &, int))(*(char **)m_32 + 124))(m_32, 1, a1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09490df4_0834e5c0, names_0834e5c0[m_72]);
            m_76 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09490c8c_0834eef8[] __asm__("s_09490c8c");
extern const char k09490cac_0834eef8[] __asm__("s_09490cac");
extern const char k09490dcc_0834eef8[] __asm__("s_09490dcc");
extern const CHBTraceInfo ti_0834eef8 __asm__("d_09cd8e70");
extern const char *const names_0834eef8[] __asm__("d_094914a8");
extern const char c09490d08_0834eef8[] __asm__("s_09490d08");
extern const char c09490d08_0834eef8[] __asm__("s_09490d08");
extern const char c09490df4_0834eef8[] __asm__("s_09490df4");
extern const char c09490e60_0834eef8[] __asm__("s_09490e60");
extern const char c09490fc8_0834eef8[] __asm__("s_09490fc8");
extern const char c09490d84_0834eef8[] __asm__("s_09490d84");
extern const char c09490db8_0834eef8[] __asm__("s_09490db8");
extern const char c09490fc8_0834eef8[] __asm__("s_09490fc8");
int f0834da80_0834eef8(int, int) __asm__("FUN_0834da80");
class F0834eef8 {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[36];
    int m_72;
    int m_76;
    void trigger() __asm__("FUN_0834eef8");
};
void F0834eef8::trigger()
{
    CHBTrace trace(&ti_0834eef8);
    trace.info(c09490e60_0834eef8, c09490fc8_0834eef8);
    if (m_72 == 8) {
        hbAssertFailed(1682, c09490d08_0834eef8);
    } else if (m_76) {
        CHBFormatString msg(c09490d84_0834eef8, c09490db8_0834eef8, c09490fc8_0834eef8);
        hbErrorMsg(1685, c09490d08_0834eef8, msg.c_str());
    } else {
        bool done = false;
        do {
            m_76 = 1;
            bool processed = true;
            if (f0834da80_0834eef8((int)this, 5)) {
                trace.info((const char *)(int)k09490dcc_0834eef8, (int)k09490cac_0834eef8, (int)k09490cac_0834eef8, (int)k09490c8c_0834eef8);
                (*(void (**)(char *, const int &))(*(char **)m_32 + 88))(m_32, 0);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09490df4_0834eef8, names_0834eef8[m_72]);
            m_76 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09490c70_0834f044[] __asm__("s_09490c70");
extern const char k09490c84_0834f044[] __asm__("s_09490c84");
extern const char k09490c8c_0834f044[] __asm__("s_09490c8c");
extern const char k09490dcc_0834f044[] __asm__("s_09490dcc");
extern const CHBTraceInfo ti_0834f044 __asm__("d_09cd8e70");
extern const char *const names_0834f044[] __asm__("d_094914a8");
extern const char c09490d08_0834f044[] __asm__("s_09490d08");
extern const char c09490d08_0834f044[] __asm__("s_09490d08");
extern const char c09490df4_0834f044[] __asm__("s_09490df4");
extern const char c09490e60_0834f044[] __asm__("s_09490e60");
extern const char c09490fdc_0834f044[] __asm__("s_09490fdc");
extern const char c09490d84_0834f044[] __asm__("s_09490d84");
extern const char c09490db8_0834f044[] __asm__("s_09490db8");
extern const char c09490fdc_0834f044[] __asm__("s_09490fdc");
int f0834da80_0834f044(int, int) __asm__("FUN_0834da80");
class F0834f044 {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[36];
    int m_72;
    int m_76;
    void trigger(int *a1) __asm__("FUN_0834f044");
};
void F0834f044::trigger(int *a1)
{
    CHBTrace trace(&ti_0834f044);
    trace.info(c09490e60_0834f044, c09490fdc_0834f044);
    if (m_72 == 8) {
        hbAssertFailed(1614, c09490d08_0834f044);
    } else if (m_76) {
        CHBFormatString msg(c09490d84_0834f044, c09490db8_0834f044, c09490fdc_0834f044);
        hbErrorMsg(1617, c09490d08_0834f044, msg.c_str());
    } else {
        bool done = false;
        do {
            m_76 = 1;
            bool processed = true;
            if (f0834da80_0834f044((int)this, 3)) {
                trace.info((const char *)(int)k09490dcc_0834f044, (int)k09490c8c_0834f044, (int)k09490c8c_0834f044, (int)k09490c70_0834f044);
                (*(void (**)(char *, const int &))(*(char **)m_32 + 100))(m_32, 1);
            } else if (a1[0] && f0834da80_0834f044((int)this, 2)) {
                trace.info((const char *)(int)k09490dcc_0834f044, (int)k09490c84_0834f044, (int)k09490c84_0834f044, (int)k09490c70_0834f044);
                (*(void (**)(char *, const int &))(*(char **)m_32 + 100))(m_32, 1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09490df4_0834f044, names_0834f044[m_72]);
            m_76 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09490c60_0834f324[] __asm__("s_09490c60");
extern const char k09490c70_0834f324[] __asm__("s_09490c70");
extern const char k09490c8c_0834f324[] __asm__("s_09490c8c");
extern const char k09490cac_0834f324[] __asm__("s_09490cac");
extern const char k09490dcc_0834f324[] __asm__("s_09490dcc");
extern const CHBTraceInfo ti_0834f324 __asm__("d_09cd8e70");
extern const char *const names_0834f324[] __asm__("d_094914a8");
extern const char c09490d08_0834f324[] __asm__("s_09490d08");
extern const char c09490d08_0834f324[] __asm__("s_09490d08");
extern const char c09490df4_0834f324[] __asm__("s_09490df4");
extern const char c09490e60_0834f324[] __asm__("s_09490e60");
extern const char c0949101c_0834f324[] __asm__("s_0949101c");
extern const char c09490d84_0834f324[] __asm__("s_09490d84");
extern const char c09490db8_0834f324[] __asm__("s_09490db8");
extern const char c0949101c_0834f324[] __asm__("s_0949101c");
int f0834da80_0834f324(int, int) __asm__("FUN_0834da80");
class F0834f324 {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[36];
    int m_72;
    int m_76;
    void trigger(int a1) __asm__("FUN_0834f324");
};
void F0834f324::trigger(int a1)
{
    CHBTrace trace(&ti_0834f324);
    trace.info(c09490e60_0834f324, c0949101c_0834f324);
    if (m_72 == 8) {
        hbAssertFailed(1495, c09490d08_0834f324);
    } else if (m_76) {
        CHBFormatString msg(c09490d84_0834f324, c09490db8_0834f324, c0949101c_0834f324);
        hbErrorMsg(1498, c09490d08_0834f324, msg.c_str());
    } else {
        bool done = false;
        do {
            m_76 = 1;
            bool processed = true;
            if (f0834da80_0834f324((int)this, 5)) {
                trace.info((const char *)(int)k09490dcc_0834f324, (int)k09490cac_0834f324, (int)k09490cac_0834f324, (int)k09490c8c_0834f324);
                (*(void (**)(char *, int))(*(char **)m_32 + 84))(m_32, a1);
            } else if (f0834da80_0834f324((int)this, 1)) {
                trace.info((const char *)(int)k09490dcc_0834f324, (int)k09490c70_0834f324, (int)k09490c70_0834f324, (int)k09490c60_0834f324);
                (*(void (**)(char *, const int &))(*(char **)m_32 + 140))(m_32, 0);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09490df4_0834f324, names_0834f324[m_72]);
            m_76 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09490c60_0834f4bc[] __asm__("s_09490c60");
extern const char k09490c70_0834f4bc[] __asm__("s_09490c70");
extern const char k09490c8c_0834f4bc[] __asm__("s_09490c8c");
extern const char k09490cac_0834f4bc[] __asm__("s_09490cac");
extern const char k09490dcc_0834f4bc[] __asm__("s_09490dcc");
extern const CHBTraceInfo ti_0834f4bc __asm__("d_09cd8e70");
extern const char *const names_0834f4bc[] __asm__("d_094914a8");
extern const char c09490d08_0834f4bc[] __asm__("s_09490d08");
extern const char c09490d08_0834f4bc[] __asm__("s_09490d08");
extern const char c09490df4_0834f4bc[] __asm__("s_09490df4");
extern const char c09490e60_0834f4bc[] __asm__("s_09490e60");
extern const char c09491044_0834f4bc[] __asm__("s_09491044");
extern const char c09490d84_0834f4bc[] __asm__("s_09490d84");
extern const char c09490db8_0834f4bc[] __asm__("s_09490db8");
extern const char c09491044_0834f4bc[] __asm__("s_09491044");
int f0834da80_0834f4bc(int, int) __asm__("FUN_0834da80");
class F0834f4bc {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[36];
    int m_72;
    int m_76;
    void trigger(int *a1, int a2) __asm__("FUN_0834f4bc");
};
void F0834f4bc::trigger(int *a1, int a2)
{
    CHBTrace trace(&ti_0834f4bc);
    trace.info(c09490e60_0834f4bc, c09491044_0834f4bc);
    if (m_72 == 8) {
        hbAssertFailed(1411, c09490d08_0834f4bc);
    } else if (m_76) {
        CHBFormatString msg(c09490d84_0834f4bc, c09490db8_0834f4bc, c09491044_0834f4bc);
        hbErrorMsg(1414, c09490d08_0834f4bc, msg.c_str());
    } else {
        bool done = false;
        do {
            m_76 = 1;
            bool processed = true;
            if (a1[0] == 1 && f0834da80_0834f4bc((int)this, 5)) {
                trace.info((const char *)(int)k09490dcc_0834f4bc, (int)k09490cac_0834f4bc, (int)k09490cac_0834f4bc, (int)k09490c8c_0834f4bc);
                (*(void (**)(char *, const int &, int))(*(char **)m_32 + 80))(m_32, 2, a2);
            } else if (!a1[0] && f0834da80_0834f4bc((int)this, 3)) {
                trace.info((const char *)(int)k09490dcc_0834f4bc, (int)k09490c8c_0834f4bc, (int)k09490c8c_0834f4bc, (int)k09490c70_0834f4bc);
                (*(void (**)(char *, int, int))(*(char **)m_32 + 80))(m_32, (int)a1, a2);
            } else if (f0834da80_0834f4bc((int)this, 1)) {
                trace.info((const char *)(int)k09490dcc_0834f4bc, (int)k09490c70_0834f4bc, (int)k09490c70_0834f4bc, (int)k09490c60_0834f4bc);
                (*(void (**)(char *, const int &))(*(char **)m_32 + 136))(m_32, 0);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09490df4_0834f4bc, names_0834f4bc[m_72]);
            m_76 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09490c60_0834f934[] __asm__("s_09490c60");
extern const char k09490c70_0834f934[] __asm__("s_09490c70");
extern const char k09490c8c_0834f934[] __asm__("s_09490c8c");
extern const char k09490cac_0834f934[] __asm__("s_09490cac");
extern const char k09490dcc_0834f934[] __asm__("s_09490dcc");
extern const CHBTraceInfo ti_0834f934 __asm__("d_09cd8e70");
extern const char *const names_0834f934[] __asm__("d_094914a8");
extern const char c09490d08_0834f934[] __asm__("s_09490d08");
extern const char c09490d08_0834f934[] __asm__("s_09490d08");
extern const char c09490df4_0834f934[] __asm__("s_09490df4");
extern const char c09490e60_0834f934[] __asm__("s_09490e60");
extern const char c094910c0_0834f934[] __asm__("s_094910c0");
extern const char c09490d84_0834f934[] __asm__("s_09490d84");
extern const char c09490db8_0834f934[] __asm__("s_09490db8");
extern const char c094910c0_0834f934[] __asm__("s_094910c0");
int f0834da80_0834f934(int, int) __asm__("FUN_0834da80");
class F0834f934 {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[36];
    int m_72;
    int m_76;
    void trigger(int a1, int *a2) __asm__("FUN_0834f934");
};
void F0834f934::trigger(int a1, int *a2)
{
    CHBTrace trace(&ti_0834f934);
    trace.info(c09490e60_0834f934, c094910c0_0834f934);
    if (m_72 == 8) {
        hbAssertFailed(1166, c09490d08_0834f934);
    } else if (m_76) {
        CHBFormatString msg(c09490d84_0834f934, c09490db8_0834f934, c094910c0_0834f934);
        hbErrorMsg(1169, c09490d08_0834f934, msg.c_str());
    } else {
        bool done = false;
        do {
            m_76 = 1;
            bool processed = true;
            if (a2[0] && f0834da80_0834f934((int)this, 5)) {
                trace.info((const char *)(int)k09490dcc_0834f934, (int)k09490cac_0834f934, (int)k09490cac_0834f934, (int)k09490c8c_0834f934);
                (*(void (**)(char *, int))(*(char **)m_32 + 68))(m_32, a1);
            } else if (f0834da80_0834f934((int)this, 1)) {
                trace.info((const char *)(int)k09490dcc_0834f934, (int)k09490c70_0834f934, (int)k09490c70_0834f934, (int)k09490c60_0834f934);
                (*(void (**)(char *, const int &))(*(char **)m_32 + 132))(m_32, 0);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09490df4_0834f934, names_0834f934[m_72]);
            m_76 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09490c60_0834fac8[] __asm__("s_09490c60");
extern const char k09490c70_0834fac8[] __asm__("s_09490c70");
extern const char k09490c8c_0834fac8[] __asm__("s_09490c8c");
extern const char k09490cac_0834fac8[] __asm__("s_09490cac");
extern const char k09490dcc_0834fac8[] __asm__("s_09490dcc");
extern const CHBTraceInfo ti_0834fac8 __asm__("d_09cd8e70");
extern const char *const names_0834fac8[] __asm__("d_094914a8");
extern const char c09490d08_0834fac8[] __asm__("s_09490d08");
extern const char c09490d08_0834fac8[] __asm__("s_09490d08");
extern const char c09490df4_0834fac8[] __asm__("s_09490df4");
extern const char c09490e60_0834fac8[] __asm__("s_09490e60");
extern const char c094910f4_0834fac8[] __asm__("s_094910f4");
extern const char c09490d84_0834fac8[] __asm__("s_09490d84");
extern const char c09490db8_0834fac8[] __asm__("s_09490db8");
extern const char c094910f4_0834fac8[] __asm__("s_094910f4");
int f0834da80_0834fac8(int, int) __asm__("FUN_0834da80");
class F0834fac8 {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[36];
    int m_72;
    int m_76;
    void trigger(int *a1, int a2) __asm__("FUN_0834fac8");
};
void F0834fac8::trigger(int *a1, int a2)
{
    CHBTrace trace(&ti_0834fac8);
    trace.info(c09490e60_0834fac8, c094910f4_0834fac8);
    if (m_72 == 8) {
        hbAssertFailed(1082, c09490d08_0834fac8);
    } else if (m_76) {
        CHBFormatString msg(c09490d84_0834fac8, c09490db8_0834fac8, c094910f4_0834fac8);
        hbErrorMsg(1085, c09490d08_0834fac8, msg.c_str());
    } else {
        bool done = false;
        do {
            m_76 = 1;
            bool processed = true;
            if (a1[0] == 1 && f0834da80_0834fac8((int)this, 5)) {
                trace.info((const char *)(int)k09490dcc_0834fac8, (int)k09490cac_0834fac8, (int)k09490cac_0834fac8, (int)k09490c8c_0834fac8);
                (*(void (**)(char *, const int &, int))(*(char **)m_32 + 56))(m_32, 2, a2);
            } else if (!a1[0] && f0834da80_0834fac8((int)this, 3)) {
                trace.info((const char *)(int)k09490dcc_0834fac8, (int)k09490c8c_0834fac8, (int)k09490c8c_0834fac8, (int)k09490c70_0834fac8);
                (*(void (**)(char *, int, int))(*(char **)m_32 + 56))(m_32, (int)a1, a2);
            } else if (f0834da80_0834fac8((int)this, 1)) {
                trace.info((const char *)(int)k09490dcc_0834fac8, (int)k09490c70_0834fac8, (int)k09490c70_0834fac8, (int)k09490c60_0834fac8);
                (*(void (**)(char *, const int &, const int &))(*(char **)m_32 + 124))(m_32, 0, 0);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09490df4_0834fac8, names_0834fac8[m_72]);
            m_76 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09490c60_0834fca0[] __asm__("s_09490c60");
extern const char k09490c70_0834fca0[] __asm__("s_09490c70");
extern const char k09490c8c_0834fca0[] __asm__("s_09490c8c");
extern const char k09490cac_0834fca0[] __asm__("s_09490cac");
extern const char k09490dcc_0834fca0[] __asm__("s_09490dcc");
extern const CHBTraceInfo ti_0834fca0 __asm__("d_09cd8e70");
extern const char *const names_0834fca0[] __asm__("d_094914a8");
extern const char c09490d08_0834fca0[] __asm__("s_09490d08");
extern const char c09490d08_0834fca0[] __asm__("s_09490d08");
extern const char c09490df4_0834fca0[] __asm__("s_09490df4");
extern const char c09490e60_0834fca0[] __asm__("s_09490e60");
extern const char c09491128_0834fca0[] __asm__("s_09491128");
extern const char c09490d84_0834fca0[] __asm__("s_09490d84");
extern const char c09490db8_0834fca0[] __asm__("s_09490db8");
extern const char c09491128_0834fca0[] __asm__("s_09491128");
int f0834da80_0834fca0(int, int) __asm__("FUN_0834da80");
class F0834fca0 {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[36];
    int m_72;
    int m_76;
    void trigger(int *a1, int a2) __asm__("FUN_0834fca0");
};
void F0834fca0::trigger(int *a1, int a2)
{
    CHBTrace trace(&ti_0834fca0);
    trace.info(c09490e60_0834fca0, c09491128_0834fca0);
    if (m_72 == 8) {
        hbAssertFailed(998, c09490d08_0834fca0);
    } else if (m_76) {
        CHBFormatString msg(c09490d84_0834fca0, c09490db8_0834fca0, c09491128_0834fca0);
        hbErrorMsg(1001, c09490d08_0834fca0, msg.c_str());
    } else {
        bool done = false;
        do {
            m_76 = 1;
            bool processed = true;
            if (a1[0] == 1 && f0834da80_0834fca0((int)this, 5)) {
                trace.info((const char *)(int)k09490dcc_0834fca0, (int)k09490cac_0834fca0, (int)k09490cac_0834fca0, (int)k09490c8c_0834fca0);
                (*(void (**)(char *, const int &, int))(*(char **)m_32 + 60))(m_32, 2, a2);
            } else if (!a1[0] && f0834da80_0834fca0((int)this, 3)) {
                trace.info((const char *)(int)k09490dcc_0834fca0, (int)k09490c8c_0834fca0, (int)k09490c8c_0834fca0, (int)k09490c70_0834fca0);
                (*(void (**)(char *, int, int))(*(char **)m_32 + 60))(m_32, (int)a1, a2);
            } else if (f0834da80_0834fca0((int)this, 1)) {
                trace.info((const char *)(int)k09490dcc_0834fca0, (int)k09490c70_0834fca0, (int)k09490c70_0834fca0, (int)k09490c60_0834fca0);
                (*(void (**)(char *, const int &))(*(char **)m_32 + 128))(m_32, 0);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09490df4_0834fca0, names_0834fca0[m_72]);
            m_76 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09490c60_0834fe70[] __asm__("s_09490c60");
extern const char k09490c70_0834fe70[] __asm__("s_09490c70");
extern const char k09490c8c_0834fe70[] __asm__("s_09490c8c");
extern const char k09490cac_0834fe70[] __asm__("s_09490cac");
extern const char k09490dcc_0834fe70[] __asm__("s_09490dcc");
extern const CHBTraceInfo ti_0834fe70 __asm__("d_09cd8e70");
extern const char *const names_0834fe70[] __asm__("d_094914a8");
extern const char c09490d08_0834fe70[] __asm__("s_09490d08");
extern const char c09490d08_0834fe70[] __asm__("s_09490d08");
extern const char c09490df4_0834fe70[] __asm__("s_09490df4");
extern const char c09490e60_0834fe70[] __asm__("s_09490e60");
extern const char c09491164_0834fe70[] __asm__("s_09491164");
extern const char c09490d84_0834fe70[] __asm__("s_09490d84");
extern const char c09490db8_0834fe70[] __asm__("s_09490db8");
extern const char c09491164_0834fe70[] __asm__("s_09491164");
int f0834da80_0834fe70(int, int) __asm__("FUN_0834da80");
class F0834fe70 {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[36];
    int m_72;
    int m_76;
    void trigger(int a1) __asm__("FUN_0834fe70");
};
void F0834fe70::trigger(int a1)
{
    CHBTrace trace(&ti_0834fe70);
    trace.info(c09490e60_0834fe70, c09491164_0834fe70);
    if (m_72 == 8) {
        hbAssertFailed(931, c09490d08_0834fe70);
    } else if (m_76) {
        CHBFormatString msg(c09490d84_0834fe70, c09490db8_0834fe70, c09491164_0834fe70);
        hbErrorMsg(934, c09490d08_0834fe70, msg.c_str());
    } else {
        bool done = false;
        do {
            m_76 = 1;
            bool processed = true;
            if (f0834da80_0834fe70((int)this, 5)) {
                trace.info((const char *)(int)k09490dcc_0834fe70, (int)k09490cac_0834fe70, (int)k09490cac_0834fe70, (int)k09490c8c_0834fe70);
                (*(void (**)(char *, int))(*(char **)m_32 + 32))(m_32, a1);
            } else if (f0834da80_0834fe70((int)this, 1)) {
                trace.info((const char *)(int)k09490dcc_0834fe70, (int)k09490c70_0834fe70, (int)k09490c70_0834fe70, (int)k09490c60_0834fe70);
                (*(void (**)(char *, const int &))(*(char **)m_32 + 120))(m_32, 0);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09490df4_0834fe70, names_0834fe70[m_72]);
            m_76 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09490c60_08350004[] __asm__("s_09490c60");
extern const char k09490c70_08350004[] __asm__("s_09490c70");
extern const char k09490c8c_08350004[] __asm__("s_09490c8c");
extern const char k09490cac_08350004[] __asm__("s_09490cac");
extern const char k09490dcc_08350004[] __asm__("s_09490dcc");
extern const CHBTraceInfo ti_08350004 __asm__("d_09cd8e70");
extern const char *const names_08350004[] __asm__("d_094914a8");
extern const char c09490d08_08350004[] __asm__("s_09490d08");
extern const char c09490d08_08350004[] __asm__("s_09490d08");
extern const char c09490df4_08350004[] __asm__("s_09490df4");
extern const char c09490e60_08350004[] __asm__("s_09490e60");
extern const char c09491184_08350004[] __asm__("s_09491184");
extern const char c09490d84_08350004[] __asm__("s_09490d84");
extern const char c09490db8_08350004[] __asm__("s_09490db8");
extern const char c09491184_08350004[] __asm__("s_09491184");
int f0834da80_08350004(int, int) __asm__("FUN_0834da80");
class F08350004 {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[36];
    int m_72;
    int m_76;
    void trigger(int *a1, int a2) __asm__("FUN_08350004");
};
void F08350004::trigger(int *a1, int a2)
{
    CHBTrace trace(&ti_08350004);
    trace.info(c09490e60_08350004, c09491184_08350004);
    if (m_72 == 8) {
        hbAssertFailed(847, c09490d08_08350004);
    } else if (m_76) {
        CHBFormatString msg(c09490d84_08350004, c09490db8_08350004, c09491184_08350004);
        hbErrorMsg(850, c09490d08_08350004, msg.c_str());
    } else {
        bool done = false;
        do {
            m_76 = 1;
            bool processed = true;
            if (a1[0] == 1 && f0834da80_08350004((int)this, 5)) {
                trace.info((const char *)(int)k09490dcc_08350004, (int)k09490cac_08350004, (int)k09490cac_08350004, (int)k09490c8c_08350004);
                (*(void (**)(char *, int, int))(*(char **)m_32 + 52))(m_32, (int)a1, a2);
            } else if (!a1[0] && f0834da80_08350004((int)this, 3)) {
                trace.info((const char *)(int)k09490dcc_08350004, (int)k09490c8c_08350004, (int)k09490c8c_08350004, (int)k09490c70_08350004);
                (*(void (**)(char *, int, int))(*(char **)m_32 + 52))(m_32, (int)a1, a2);
            } else if (f0834da80_08350004((int)this, 1)) {
                trace.info((const char *)(int)k09490dcc_08350004, (int)k09490c70_08350004, (int)k09490c70_08350004, (int)k09490c60_08350004);
                (*(void (**)(char *, const int &))(*(char **)m_32 + 116))(m_32, 0);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09490df4_08350004, names_08350004[m_72]);
            m_76 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09490c60_083501cc[] __asm__("s_09490c60");
extern const char k09490c70_083501cc[] __asm__("s_09490c70");
extern const char k09490c8c_083501cc[] __asm__("s_09490c8c");
extern const char k09490dcc_083501cc[] __asm__("s_09490dcc");
extern const CHBTraceInfo ti_083501cc __asm__("d_09cd8e70");
extern const char *const names_083501cc[] __asm__("d_094914a8");
extern const char c09490d08_083501cc[] __asm__("s_09490d08");
extern const char c09490d08_083501cc[] __asm__("s_09490d08");
extern const char c09490df4_083501cc[] __asm__("s_09490df4");
extern const char c09490e60_083501cc[] __asm__("s_09490e60");
extern const char c094911b0_083501cc[] __asm__("s_094911b0");
extern const char c09490d84_083501cc[] __asm__("s_09490d84");
extern const char c09490db8_083501cc[] __asm__("s_09490db8");
extern const char c094911b0_083501cc[] __asm__("s_094911b0");
int f0834da80_083501cc(int, int) __asm__("FUN_0834da80");
class F083501cc {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[36];
    int m_72;
    int m_76;
    void trigger(int a1) __asm__("FUN_083501cc");
};
void F083501cc::trigger(int a1)
{
    CHBTrace trace(&ti_083501cc);
    trace.info(c09490e60_083501cc, c094911b0_083501cc);
    if (m_72 == 8) {
        hbAssertFailed(780, c09490d08_083501cc);
    } else if (m_76) {
        CHBFormatString msg(c09490d84_083501cc, c09490db8_083501cc, c094911b0_083501cc);
        hbErrorMsg(783, c09490d08_083501cc, msg.c_str());
    } else {
        bool done = false;
        do {
            m_76 = 1;
            bool processed = true;
            if (f0834da80_083501cc((int)this, 3)) {
                trace.info((const char *)(int)k09490dcc_083501cc, (int)k09490c8c_083501cc, (int)k09490c8c_083501cc, (int)k09490c70_083501cc);
                (*(void (**)(char *, int))(*(char **)m_32 + 48))(m_32, a1);
            } else if (f0834da80_083501cc((int)this, 1)) {
                trace.info((const char *)(int)k09490dcc_083501cc, (int)k09490c70_083501cc, (int)k09490c70_083501cc, (int)k09490c60_083501cc);
                (*(void (**)(char *, const int &))(*(char **)m_32 + 112))(m_32, 0);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09490df4_083501cc, names_083501cc[m_72]);
            m_76 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09490c60_0835035c[] __asm__("s_09490c60");
extern const char k09490c70_0835035c[] __asm__("s_09490c70");
extern const char k09490c8c_0835035c[] __asm__("s_09490c8c");
extern const char k09490cac_0835035c[] __asm__("s_09490cac");
extern const char k09490dcc_0835035c[] __asm__("s_09490dcc");
extern const CHBTraceInfo ti_0835035c __asm__("d_09cd8e70");
extern const char *const names_0835035c[] __asm__("d_094914a8");
extern const char c09490d08_0835035c[] __asm__("s_09490d08");
extern const char c09490d08_0835035c[] __asm__("s_09490d08");
extern const char c09490df4_0835035c[] __asm__("s_09490df4");
extern const char c09490e60_0835035c[] __asm__("s_09490e60");
extern const char c094911d0_0835035c[] __asm__("s_094911d0");
extern const char c09490d84_0835035c[] __asm__("s_09490d84");
extern const char c09490db8_0835035c[] __asm__("s_09490db8");
extern const char c094911d0_0835035c[] __asm__("s_094911d0");
int f0834da80_0835035c(int, int) __asm__("FUN_0834da80");
class F0835035c {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[36];
    int m_72;
    int m_76;
    void trigger(int *a1, int a2, int a3) __asm__("FUN_0835035c");
};
void F0835035c::trigger(int *a1, int a2, int a3)
{
    CHBTrace trace(&ti_0835035c);
    trace.info(c09490e60_0835035c, c094911d0_0835035c);
    if (m_72 == 8) {
        hbAssertFailed(696, c09490d08_0835035c);
    } else if (m_76) {
        CHBFormatString msg(c09490d84_0835035c, c09490db8_0835035c, c094911d0_0835035c);
        hbErrorMsg(699, c09490d08_0835035c, msg.c_str());
    } else {
        bool done = false;
        do {
            m_76 = 1;
            bool processed = true;
            if (a1[0] == 1 && f0834da80_0835035c((int)this, 5)) {
                trace.info((const char *)(int)k09490dcc_0835035c, (int)k09490cac_0835035c, (int)k09490cac_0835035c, (int)k09490c8c_0835035c);
                (*(void (**)(char *, const int &, int, int))(*(char **)m_32 + 44))(m_32, 2, a2, a3);
            } else if (!a1[0] && f0834da80_0835035c((int)this, 3)) {
                trace.info((const char *)(int)k09490dcc_0835035c, (int)k09490c8c_0835035c, (int)k09490c8c_0835035c, (int)k09490c70_0835035c);
                (*(void (**)(char *, int, int, int))(*(char **)m_32 + 44))(m_32, (int)a1, a2, a3);
            } else if (f0834da80_0835035c((int)this, 1)) {
                trace.info((const char *)(int)k09490dcc_0835035c, (int)k09490c70_0835035c, (int)k09490c70_0835035c, (int)k09490c60_0835035c);
                (*(void (**)(char *, const int &))(*(char **)m_32 + 108))(m_32, 0);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09490df4_0835035c, names_0835035c[m_72]);
            m_76 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09490c60_08350540[] __asm__("s_09490c60");
extern const char k09490c70_08350540[] __asm__("s_09490c70");
extern const char k09490c8c_08350540[] __asm__("s_09490c8c");
extern const char k09490dcc_08350540[] __asm__("s_09490dcc");
extern const CHBTraceInfo ti_08350540 __asm__("d_09cd8e70");
extern const char *const names_08350540[] __asm__("d_094914a8");
extern const char c09490d08_08350540[] __asm__("s_09490d08");
extern const char c09490d08_08350540[] __asm__("s_09490d08");
extern const char c09490df4_08350540[] __asm__("s_09490df4");
extern const char c09490e60_08350540[] __asm__("s_09490e60");
extern const char c09491204_08350540[] __asm__("s_09491204");
extern const char c09490d84_08350540[] __asm__("s_09490d84");
extern const char c09490db8_08350540[] __asm__("s_09490db8");
extern const char c09491204_08350540[] __asm__("s_09491204");
int f0834da80_08350540(int, int) __asm__("FUN_0834da80");
class F08350540 {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[36];
    int m_72;
    int m_76;
    void trigger(int a1) __asm__("FUN_08350540");
};
void F08350540::trigger(int a1)
{
    CHBTrace trace(&ti_08350540);
    trace.info(c09490e60_08350540, c09491204_08350540);
    if (m_72 == 8) {
        hbAssertFailed(629, c09490d08_08350540);
    } else if (m_76) {
        CHBFormatString msg(c09490d84_08350540, c09490db8_08350540, c09491204_08350540);
        hbErrorMsg(632, c09490d08_08350540, msg.c_str());
    } else {
        bool done = false;
        do {
            m_76 = 1;
            bool processed = true;
            if (f0834da80_08350540((int)this, 3)) {
                trace.info((const char *)(int)k09490dcc_08350540, (int)k09490c8c_08350540, (int)k09490c8c_08350540, (int)k09490c70_08350540);
                (*(void (**)(char *, int))(*(char **)m_32 + 40))(m_32, a1);
            } else if (f0834da80_08350540((int)this, 1)) {
                trace.info((const char *)(int)k09490dcc_08350540, (int)k09490c70_08350540, (int)k09490c70_08350540, (int)k09490c60_08350540);
                (*(void (**)(char *, const int &))(*(char **)m_32 + 104))(m_32, 0);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09490df4_08350540, names_08350540[m_72]);
            m_76 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09490c8c_083506d0[] __asm__("s_09490c8c");
extern const char k09490cac_083506d0[] __asm__("s_09490cac");
extern const char k09490dcc_083506d0[] __asm__("s_09490dcc");
extern const CHBTraceInfo ti_083506d0 __asm__("d_09cd8e70");
extern const char *const names_083506d0[] __asm__("d_094914a8");
extern const char c09490d08_083506d0[] __asm__("s_09490d08");
extern const char c09490d08_083506d0[] __asm__("s_09490d08");
extern const char c09490df4_083506d0[] __asm__("s_09490df4");
extern const char c09490e60_083506d0[] __asm__("s_09490e60");
extern const char c09491224_083506d0[] __asm__("s_09491224");
extern const char c09490d84_083506d0[] __asm__("s_09490d84");
extern const char c09490db8_083506d0[] __asm__("s_09490db8");
extern const char c09491224_083506d0[] __asm__("s_09491224");
int f0834da80_083506d0(int, int) __asm__("FUN_0834da80");
void v08094a38_083506d0(int) __asm__("FUN_08094a38");
void v08094afc_083506d0(int, int, int) __asm__("FUN_08094afc");
class F083506d0 {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[36];
    int m_72;
    int m_76;
    char m_p80[16];
    int m_96;
    void trigger(int *a1, int a2, int *a3) __asm__("FUN_083506d0");
};
void F083506d0::trigger(int *a1, int a2, int *a3)
{
    CHBTrace trace(&ti_083506d0);
    trace.info(c09490e60_083506d0, c09491224_083506d0);
    if (m_72 == 8) {
        hbAssertFailed(544, c09490d08_083506d0);
    } else if (m_76) {
        CHBFormatString msg(c09490d84_083506d0, c09490db8_083506d0, c09491224_083506d0);
        hbErrorMsg(547, c09490d08_083506d0, msg.c_str());
    } else {
        bool done = false;
        do {
            m_76 = 1;
            bool processed = true;
            if (!a3[0] && f0834da80_083506d0((int)this, 5)) {
                trace.info((const char *)(int)k09490dcc_083506d0, (int)k09490cac_083506d0, (int)k09490cac_083506d0, (int)k09490c8c_083506d0);
                (*(void (**)(char *, int, int))(*(char **)m_32 + 28))(m_32, (int)a1, a2);
            } else if (a3[0] && a1[0] == 9 && f0834da80_083506d0((int)this, 5)) {
                trace.info((const char *)(int)k09490dcc_083506d0, (int)k09490cac_083506d0, (int)k09490cac_083506d0, (int)k09490c8c_083506d0);
                v08094afc_083506d0((int)((char *)this + 80), m_96, -1);
            } else if (a3[0] && a1[0] != 9 && f0834da80_083506d0((int)this, 5)) {
                trace.info((const char *)(int)k09490dcc_083506d0, (int)k09490cac_083506d0, (int)k09490cac_083506d0, (int)k09490c8c_083506d0);
                v08094a38_083506d0((int)((char *)this + 80));
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09490df4_083506d0, names_083506d0[m_72]);
            m_76 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09490c60_083508b0[] __asm__("s_09490c60");
extern const char k09490c70_083508b0[] __asm__("s_09490c70");
extern const char k09490c8c_083508b0[] __asm__("s_09490c8c");
extern const char k09490cac_083508b0[] __asm__("s_09490cac");
extern const char k09490dcc_083508b0[] __asm__("s_09490dcc");
extern const CHBTraceInfo ti_083508b0 __asm__("d_09cd8e70");
extern const char *const names_083508b0[] __asm__("d_094914a8");
extern const char c09490d08_083508b0[] __asm__("s_09490d08");
extern const char c09490d08_083508b0[] __asm__("s_09490d08");
extern const char c09490df4_083508b0[] __asm__("s_09490df4");
extern const char c09490e60_083508b0[] __asm__("s_09490e60");
extern const char c09491260_083508b0[] __asm__("s_09491260");
extern const char c09490d84_083508b0[] __asm__("s_09490d84");
extern const char c09490db8_083508b0[] __asm__("s_09490db8");
extern const char c09491260_083508b0[] __asm__("s_09491260");
int f0834da80_083508b0(int, int) __asm__("FUN_0834da80");
class F083508b0 {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[36];
    int m_72;
    int m_76;
    void trigger(int *a1, int a2, int *a3) __asm__("FUN_083508b0");
};
void F083508b0::trigger(int *a1, int a2, int *a3)
{
    CHBTrace trace(&ti_083508b0);
    trace.info(c09490e60_083508b0, c09491260_083508b0);
    if (m_72 == 8) {
        hbAssertFailed(444, c09490d08_083508b0);
    } else if (m_76) {
        CHBFormatString msg(c09490d84_083508b0, c09490db8_083508b0, c09491260_083508b0);
        hbErrorMsg(447, c09490d08_083508b0, msg.c_str());
    } else {
        bool done = false;
        do {
            m_76 = 1;
            bool processed = true;
            if (a1[0] == 1 && f0834da80_083508b0((int)this, 5)) {
                trace.info((const char *)(int)k09490dcc_083508b0, (int)k09490cac_083508b0, (int)k09490cac_083508b0, (int)k09490c8c_083508b0);
                (*(void (**)(char *, const int &, int))(*(char **)m_32 + 24))(m_32, 2, a2);
            } else if (!a1[0] && f0834da80_083508b0((int)this, 3)) {
                trace.info((const char *)(int)k09490dcc_083508b0, (int)k09490c8c_083508b0, (int)k09490c8c_083508b0, (int)k09490c70_083508b0);
                (*(void (**)(char *, int, int))(*(char **)m_32 + 24))(m_32, (int)a1, a2);
            } else if (a1[0] == 1 && a3[0] && f0834da80_083508b0((int)this, 3)) {
                trace.info((const char *)(int)k09490dcc_083508b0, (int)k09490c8c_083508b0, (int)k09490c8c_083508b0, (int)k09490c70_083508b0);
                (*(void (**)(char *, const int &, int))(*(char **)m_32 + 24))(m_32, 2, a2);
            } else if (f0834da80_083508b0((int)this, 1)) {
                trace.info((const char *)(int)k09490dcc_083508b0, (int)k09490c70_083508b0, (int)k09490c70_083508b0, (int)k09490c60_083508b0);
                (*(void (**)(char *, const int &))(*(char **)m_32 + 100))(m_32, 0);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09490df4_083508b0, names_083508b0[m_72]);
            m_76 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09490c60_08350ad0[] __asm__("s_09490c60");
extern const char k09490c70_08350ad0[] __asm__("s_09490c70");
extern const char k09490c8c_08350ad0[] __asm__("s_09490c8c");
extern const char k09490cac_08350ad0[] __asm__("s_09490cac");
extern const char k09490dcc_08350ad0[] __asm__("s_09490dcc");
extern const CHBTraceInfo ti_08350ad0 __asm__("d_09cd8e70");
extern const char *const names_08350ad0[] __asm__("d_094914a8");
extern const char c09490d08_08350ad0[] __asm__("s_09490d08");
extern const char c09490d08_08350ad0[] __asm__("s_09490d08");
extern const char c09490df4_08350ad0[] __asm__("s_09490df4");
extern const char c09490e60_08350ad0[] __asm__("s_09490e60");
extern const char c094912a4_08350ad0[] __asm__("s_094912a4");
extern const char c09490d84_08350ad0[] __asm__("s_09490d84");
extern const char c09490db8_08350ad0[] __asm__("s_09490db8");
extern const char c094912a4_08350ad0[] __asm__("s_094912a4");
int f0834da80_08350ad0(int, int) __asm__("FUN_0834da80");
class F08350ad0 {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[36];
    int m_72;
    int m_76;
    void trigger(int *a1, int a2) __asm__("FUN_08350ad0");
};
void F08350ad0::trigger(int *a1, int a2)
{
    CHBTrace trace(&ti_08350ad0);
    trace.info(c09490e60_08350ad0, c094912a4_08350ad0);
    if (m_72 == 8) {
        hbAssertFailed(360, c09490d08_08350ad0);
    } else if (m_76) {
        CHBFormatString msg(c09490d84_08350ad0, c09490db8_08350ad0, c094912a4_08350ad0);
        hbErrorMsg(363, c09490d08_08350ad0, msg.c_str());
    } else {
        bool done = false;
        do {
            m_76 = 1;
            bool processed = true;
            if (a1[0] == 1 && f0834da80_08350ad0((int)this, 5)) {
                trace.info((const char *)(int)k09490dcc_08350ad0, (int)k09490cac_08350ad0, (int)k09490cac_08350ad0, (int)k09490c8c_08350ad0);
                (*(void (**)(char *, int, int))(*(char **)m_32 + 20))(m_32, (int)a1, a2);
            } else if (!a1[0] && f0834da80_08350ad0((int)this, 3)) {
                trace.info((const char *)(int)k09490dcc_08350ad0, (int)k09490c8c_08350ad0, (int)k09490c8c_08350ad0, (int)k09490c70_08350ad0);
                (*(void (**)(char *, int, int))(*(char **)m_32 + 20))(m_32, (int)a1, a2);
            } else if (f0834da80_08350ad0((int)this, 1)) {
                trace.info((const char *)(int)k09490dcc_08350ad0, (int)k09490c70_08350ad0, (int)k09490c70_08350ad0, (int)k09490c60_08350ad0);
                (*(void (**)(char *, const int &))(*(char **)m_32 + 96))(m_32, 0);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09490df4_08350ad0, names_08350ad0[m_72]);
            m_76 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09490c8c_08351138[] __asm__("s_09490c8c");
extern const char k09490c98_08351138[] __asm__("s_09490c98");
extern const char k09490cac_08351138[] __asm__("s_09490cac");
extern const char k09490dcc_08351138[] __asm__("s_09490dcc");
extern const CHBTraceInfo ti_08351138 __asm__("d_09cd8e70");
extern const char *const names_08351138[] __asm__("d_094914a8");
extern const char c09490d08_08351138[] __asm__("s_09490d08");
extern const char c09490d08_08351138[] __asm__("s_09490d08");
extern const char c09490df4_08351138[] __asm__("s_09490df4");
extern const char c0949130c_08351138[] __asm__("s_0949130c");
extern const char c09491328_08351138[] __asm__("s_09491328");
extern const char c09490d84_08351138[] __asm__("s_09490d84");
extern const char c09490db8_08351138[] __asm__("s_09490db8");
extern const char c09491334_08351138[] __asm__("s_09491334");
int f0834da80_08351138(int, int) __asm__("FUN_0834da80");
void v0834dabc_08351138(int, int) __asm__("FUN_0834dabc");
void v08350d7c_08351138(int, int) __asm__("FUN_08350d7c");
void v08350e54_08351138(int, int, int, int) __asm__("FUN_08350e54");
class F08351138 {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[12];
    int m_48;
    char m_p52[20];
    int m_72;
    int m_76;
    char m_p80[24];
    int m_104;
    void trigger() __asm__("FUN_08351138");
};
void F08351138::trigger()
{
    CHBTrace trace(&ti_08351138);
    trace.info(c0949130c_08351138, c09491328_08351138);
    if (m_72 == 8) {
        hbAssertFailed(2458, c09490d08_08351138);
    } else if (m_76) {
        CHBFormatString msg(c09490d84_08351138, c09490db8_08351138, c09491334_08351138);
        hbErrorMsg(2461, c09490d08_08351138, msg.c_str());
    } else {
        bool done = false;
        do {
            m_76 = 1;
            bool processed = true;
            if (m_104 && f0834da80_08351138((int)this, 4)) {
                v08350e54_08351138((int)this, 3, 4, 5);
            } else if (!m_104 && f0834da80_08351138((int)this, 5)) {
                trace.info((const char *)(int)k09490dcc_08351138, (int)k09490cac_08351138, (int)k09490c98_08351138, (int)k09490c8c_08351138);
                v0834dabc_08351138((int)this, 5);
                (*(void (**)(char *))(*(char **)m_32 + 12))(m_32);
                v08350d7c_08351138((int)this, 4);
                m_48 = 4;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09490df4_08351138, names_08351138[m_72]);
            m_76 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09490c60_08351310[] __asm__("s_09490c60");
extern const char k09490c70_08351310[] __asm__("s_09490c70");
extern const char k09490cac_08351310[] __asm__("s_09490cac");
extern const char k09490cc0_08351310[] __asm__("s_09490cc0");
extern const char k09490cdc_08351310[] __asm__("s_09490cdc");
extern const char k09490dcc_08351310[] __asm__("s_09490dcc");
extern const CHBTraceInfo ti_08351310 __asm__("d_09cd8e70");
extern const char *const names_08351310[] __asm__("d_094914a8");
extern const char c09490d08_08351310[] __asm__("s_09490d08");
extern const char c09490d08_08351310[] __asm__("s_09490d08");
extern const char c09490df4_08351310[] __asm__("s_09490df4");
extern const char c09490e60_08351310[] __asm__("s_09490e60");
extern const char c094913a4_08351310[] __asm__("s_094913a4");
extern const char c09490d84_08351310[] __asm__("s_09490d84");
extern const char c09490db8_08351310[] __asm__("s_09490db8");
extern const char c094913a4_08351310[] __asm__("s_094913a4");
int f0834da80_08351310(int, int) __asm__("FUN_0834da80");
void v0834dabc_08351310(int, int) __asm__("FUN_0834dabc");
void v08350d7c_08351310(int, int) __asm__("FUN_08350d7c");
class F08351310 {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[20];
    int m_56;
    char m_p60[12];
    int m_72;
    int m_76;
    void trigger(int a1, int *a2) __asm__("FUN_08351310");
};
void F08351310::trigger(int a1, int *a2)
{
    CHBTrace trace(&ti_08351310);
    trace.info(c09490e60_08351310, c094913a4_08351310);
    if (m_72 == 8) {
        hbAssertFailed(1234, c09490d08_08351310);
    } else if (m_76) {
        CHBFormatString msg(c09490d84_08351310, c09490db8_08351310, c094913a4_08351310);
        hbErrorMsg(1237, c09490d08_08351310, msg.c_str());
    } else {
        bool done = false;
        do {
            m_76 = 1;
            bool processed = true;
            if (a2[0] && f0834da80_08351310((int)this, 6)) {
                trace.info((const char *)(int)k09490dcc_08351310, (int)k09490cc0_08351310, (int)k09490cdc_08351310, (int)k09490cac_08351310);
                v0834dabc_08351310((int)this, 6);
                (*(void (**)(char *, const int &, int))(*(char **)m_32 + 72))(m_32, 0, a1);
                v08350d7c_08351310((int)this, 7);
                m_56 = 7;
            } else if (f0834da80_08351310((int)this, 1)) {
                trace.info((const char *)(int)k09490dcc_08351310, (int)k09490c70_08351310, (int)k09490c70_08351310, (int)k09490c60_08351310);
                (*(void (**)(char *, const int &))(*(char **)m_32 + 144))(m_32, 1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09490df4_08351310, names_08351310[m_72]);
            m_76 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09490c8c_083514cc[] __asm__("s_09490c8c");
extern const char k09490c98_083514cc[] __asm__("s_09490c98");
extern const char k09490cac_083514cc[] __asm__("s_09490cac");
extern const char k09490dcc_083514cc[] __asm__("s_09490dcc");
extern const CHBTraceInfo ti_083514cc __asm__("d_09cd8e70");
extern const char *const names_083514cc[] __asm__("d_094914a8");
extern const char c09490d08_083514cc[] __asm__("s_09490d08");
extern const char c09490d08_083514cc[] __asm__("s_09490d08");
extern const char c09490df4_083514cc[] __asm__("s_09490df4");
extern const char c09490e60_083514cc[] __asm__("s_09490e60");
extern const char c094913e0_083514cc[] __asm__("s_094913e0");
extern const char c09490d84_083514cc[] __asm__("s_09490d84");
extern const char c09490db8_083514cc[] __asm__("s_09490db8");
extern const char c094913e0_083514cc[] __asm__("s_094913e0");
int f0834da80_083514cc(int, int) __asm__("FUN_0834da80");
void v0834dabc_083514cc(int, int) __asm__("FUN_0834dabc");
void v08350d7c_083514cc(int, int) __asm__("FUN_08350d7c");
void v08350e54_083514cc(int, int, int, int) __asm__("FUN_08350e54");
class F083514cc {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[12];
    int m_48;
    char m_p52[20];
    int m_72;
    int m_76;
    void trigger(int *a1) __asm__("FUN_083514cc");
};
void F083514cc::trigger(int *a1)
{
    CHBTrace trace(&ti_083514cc);
    trace.info(c09490e60_083514cc, c094913e0_083514cc);
    if (m_72 == 8) {
        hbAssertFailed(274, c09490d08_083514cc);
    } else if (m_76) {
        CHBFormatString msg(c09490d84_083514cc, c09490db8_083514cc, c094913e0_083514cc);
        hbErrorMsg(277, c09490d08_083514cc, msg.c_str());
    } else {
        bool done = false;
        do {
            m_76 = 1;
            bool processed = true;
            if (a1[0] && f0834da80_083514cc((int)this, 4)) {
                v08350e54_083514cc((int)this, 3, 4, 5);
            } else if (!a1[0] && f0834da80_083514cc((int)this, 5)) {
                trace.info((const char *)(int)k09490dcc_083514cc, (int)k09490cac_083514cc, (int)k09490c98_083514cc, (int)k09490c8c_083514cc);
                v0834dabc_083514cc((int)this, 5);
                (*(void (**)(char *))(*(char **)m_32 + 12))(m_32);
                v08350d7c_083514cc((int)this, 4);
                m_48 = 4;
            } else if (a1[0] && f0834da80_083514cc((int)this, 5)) {
                trace.info((const char *)(int)k09490dcc_083514cc, (int)k09490cac_083514cc, (int)k09490cac_083514cc, (int)k09490c8c_083514cc);
                (*(void (**)(char *, int))(*(char **)m_32 + 36))(m_32, (int)((char *)this + 100));
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09490df4_083514cc, names_083514cc[m_72]);
            m_76 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09490c70_08351694[] __asm__("s_09490c70");
extern const char k09490c84_08351694[] __asm__("s_09490c84");
extern const char k09490c8c_08351694[] __asm__("s_09490c8c");
extern const char k09490dcc_08351694[] __asm__("s_09490dcc");
extern const CHBTraceInfo ti_08351694 __asm__("d_09cd8e70");
extern const char *const names_08351694[] __asm__("d_094914a8");
extern const char c09490d08_08351694[] __asm__("s_09490d08");
extern const char c09490d08_08351694[] __asm__("s_09490d08");
extern const char c09490df4_08351694[] __asm__("s_09490df4");
extern const char c09490e60_08351694[] __asm__("s_09490e60");
extern const char c09491400_08351694[] __asm__("s_09491400");
extern const char c09490d84_08351694[] __asm__("s_09490d84");
extern const char c09490db8_08351694[] __asm__("s_09490db8");
extern const char c09491400_08351694[] __asm__("s_09491400");
int f0834da80_08351694(int, int) __asm__("FUN_0834da80");
void v0834dabc_08351694(int, int) __asm__("FUN_0834dabc");
void v08350d7c_08351694(int, int) __asm__("FUN_08350d7c");
class F08351694 {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[4];
    int m_40;
    char m_p44[28];
    int m_72;
    int m_76;
    void trigger() __asm__("FUN_08351694");
};
void F08351694::trigger()
{
    CHBTrace trace(&ti_08351694);
    trace.info(c09490e60_08351694, c09491400_08351694);
    if (m_72 == 8) {
        hbAssertFailed(217, c09490d08_08351694);
    } else if (m_76) {
        CHBFormatString msg(c09490d84_08351694, c09490db8_08351694, c09491400_08351694);
        hbErrorMsg(220, c09490d08_08351694, msg.c_str());
    } else {
        bool done = false;
        do {
            m_76 = 1;
            bool processed = true;
            if (f0834da80_08351694((int)this, 3)) {
                trace.info((const char *)(int)k09490dcc_08351694, (int)k09490c8c_08351694, (int)k09490c84_08351694, (int)k09490c70_08351694);
                v0834dabc_08351694((int)this, 3);
                (*(void (**)(char *))(*(char **)m_32 + 16))(m_32);
                v08350d7c_08351694((int)this, 2);
                m_40 = 2;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09490df4_08351694, names_08351694[m_72]);
            m_76 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09491598_083524a8[] __asm__("s_09491598");
extern const char k094915a4_083524a8[] __asm__("s_094915a4");
extern const char k0949172c_083524a8[] __asm__("s_0949172c");
extern const CHBTraceInfo ti_083524a8 __asm__("d_09cd8e8c");
extern const char *const names_083524a8[] __asm__("d_09491bcc");
extern const char c09491678_083524a8[] __asm__("s_09491678");
extern const char c09491678_083524a8[] __asm__("s_09491678");
extern const char c09491754_083524a8[] __asm__("s_09491754");
extern const char c09491800_083524a8[] __asm__("s_09491800");
extern const char c09491830_083524a8[] __asm__("s_09491830");
extern const char c094916e8_083524a8[] __asm__("s_094916e8");
extern const char c0949171c_083524a8[] __asm__("s_0949171c");
extern const char c09491830_083524a8[] __asm__("s_09491830");
int f08351b5c_083524a8(int, int) __asm__("FUN_08351b5c");
class F083524a8 {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[72];
    int m_108;
    int m_112;
    void trigger(int a1) __asm__("FUN_083524a8");
};
void F083524a8::trigger(int a1)
{
    CHBTrace trace(&ti_083524a8);
    trace.info(c09491800_083524a8, c09491830_083524a8);
    if (m_108 == 17) {
        hbAssertFailed(490, c09491678_083524a8);
    } else if (m_112) {
        CHBFormatString msg(c094916e8_083524a8, c0949171c_083524a8, c09491830_083524a8);
        hbErrorMsg(493, c09491678_083524a8, msg.c_str());
    } else {
        bool done = false;
        do {
            m_112 = 1;
            bool processed = true;
            if (f08351b5c_083524a8((int)this, 3)) {
                trace.info((const char *)(int)k0949172c_083524a8, (int)k094915a4_083524a8, (int)k094915a4_083524a8, (int)k09491598_083524a8);
                (*(void (**)(char *, int))(*(char **)m_32 + 36))(m_32, a1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09491754_083524a8, names_083524a8[m_108]);
            m_112 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k094915a4_08352840[] __asm__("s_094915a4");
extern const char k094915c0_08352840[] __asm__("s_094915c0");
extern const char k0949172c_08352840[] __asm__("s_0949172c");
extern const CHBTraceInfo ti_08352840 __asm__("d_09cd8e8c");
extern const char *const names_08352840[] __asm__("d_09491bcc");
extern const char c09491678_08352840[] __asm__("s_09491678");
extern const char c09491678_08352840[] __asm__("s_09491678");
extern const char c09491754_08352840[] __asm__("s_09491754");
extern const char c09491800_08352840[] __asm__("s_09491800");
extern const char c09491868_08352840[] __asm__("s_09491868");
extern const char c094916e8_08352840[] __asm__("s_094916e8");
extern const char c0949171c_08352840[] __asm__("s_0949171c");
extern const char c09491868_08352840[] __asm__("s_09491868");
int f08351b5c_08352840(int, int) __asm__("FUN_08351b5c");
void v083527ac_08352840(int, int, int, int) __asm__("FUN_083527ac");
class F08352840 {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[72];
    int m_108;
    int m_112;
    char m_p116[44];
    int m_160;
    void trigger() __asm__("FUN_08352840");
};
void F08352840::trigger()
{
    CHBTrace trace(&ti_08352840);
    trace.info(c09491800_08352840, c09491868_08352840);
    if (m_108 == 17) {
        hbAssertFailed(1481, c09491678_08352840);
    } else if (m_112) {
        CHBFormatString msg(c094916e8_08352840, c0949171c_08352840, c09491868_08352840);
        hbErrorMsg(1484, c09491678_08352840, msg.c_str());
    } else {
        bool done = false;
        do {
            m_112 = 1;
            bool processed = true;
            if (!m_160 && f08351b5c_08352840((int)this, 5)) {
                v083527ac_08352840((int)this, 3, 5, 4);
            } else if (m_160 && f08351b5c_08352840((int)this, 5)) {
                trace.info((const char *)(int)k0949172c_08352840, (int)k094915c0_08352840, (int)k094915c0_08352840, (int)k094915a4_08352840);
                (*(void (**)(char *, int))(*(char **)m_32 + 80))(m_32, (int)((char *)this + 156));
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09491754_08352840, names_08352840[m_108]);
            m_112 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09491598_08352c10[] __asm__("s_09491598");
extern const char k094915a4_08352c10[] __asm__("s_094915a4");
extern const char k094915e4_08352c10[] __asm__("s_094915e4");
extern const char k0949172c_08352c10[] __asm__("s_0949172c");
extern const CHBTraceInfo ti_08352c10 __asm__("d_09cd8e8c");
extern const char *const names_08352c10[] __asm__("d_09491bcc");
extern const char c09491678_08352c10[] __asm__("s_09491678");
extern const char c09491678_08352c10[] __asm__("s_09491678");
extern const char c09491754_08352c10[] __asm__("s_09491754");
extern const char c09491894_08352c10[] __asm__("s_09491894");
extern const char c094918ac_08352c10[] __asm__("s_094918ac");
extern const char c094916e8_08352c10[] __asm__("s_094916e8");
extern const char c0949171c_08352c10[] __asm__("s_0949171c");
extern const char c094918c0_08352c10[] __asm__("s_094918c0");
int f08351b5c_08352c10(int, int) __asm__("FUN_08351b5c");
void v08351b98_08352c10(int, int) __asm__("FUN_08351b98");
void v083526d4_08352c10(int, int) __asm__("FUN_083526d4");
class F08352c10 {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[8];
    int m_44;
    char m_p48[60];
    int m_108;
    int m_112;
    void trigger() __asm__("FUN_08352c10");
};
void F08352c10::trigger()
{
    CHBTrace trace(&ti_08352c10);
    trace.info(c09491894_08352c10, c094918ac_08352c10);
    if (m_108 == 17) {
        hbAssertFailed(1713, c09491678_08352c10);
    } else if (m_112) {
        CHBFormatString msg(c094916e8_08352c10, c0949171c_08352c10, c094918c0_08352c10);
        hbErrorMsg(1716, c09491678_08352c10, msg.c_str());
    } else {
        bool done = false;
        do {
            m_112 = 1;
            bool processed = true;
            if (f08351b5c_08352c10((int)this, 8)) {
                trace.info((const char *)(int)k0949172c_08352c10, (int)k094915e4_08352c10, (int)k094915a4_08352c10, (int)k09491598_08352c10);
                v08351b98_08352c10((int)this, 8);
                (*(void (**)(char *, const int &))(*(char **)m_32 + 28))(m_32, 1);
                v083526d4_08352c10((int)this, 3);
                m_44 = 3;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09491754_08352c10, names_08352c10[m_108]);
            m_112 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09491598_08352dd0[] __asm__("s_09491598");
extern const char k094915a4_08352dd0[] __asm__("s_094915a4");
extern const char k094915c8_08352dd0[] __asm__("s_094915c8");
extern const char k0949172c_08352dd0[] __asm__("s_0949172c");
extern const CHBTraceInfo ti_08352dd0 __asm__("d_09cd8e8c");
extern const char *const names_08352dd0[] __asm__("d_09491bcc");
extern const char c09491678_08352dd0[] __asm__("s_09491678");
extern const char c09491678_08352dd0[] __asm__("s_09491678");
extern const char c09491754_08352dd0[] __asm__("s_09491754");
extern const char c09491800_08352dd0[] __asm__("s_09491800");
extern const char c0949192c_08352dd0[] __asm__("s_0949192c");
extern const char c094916e8_08352dd0[] __asm__("s_094916e8");
extern const char c0949171c_08352dd0[] __asm__("s_0949171c");
extern const char c0949192c_08352dd0[] __asm__("s_0949192c");
int f08351b5c_08352dd0(int, int) __asm__("FUN_08351b5c");
void v08351b98_08352dd0(int, int) __asm__("FUN_08351b98");
void v083526d4_08352dd0(int, int) __asm__("FUN_083526d4");
class F08352dd0 {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[8];
    int m_44;
    char m_p48[60];
    int m_108;
    int m_112;
    void trigger(int *a1) __asm__("FUN_08352dd0");
};
void F08352dd0::trigger(int *a1)
{
    CHBTrace trace(&ti_08352dd0);
    trace.info(c09491800_08352dd0, c0949192c_08352dd0);
    if (m_108 == 17) {
        hbAssertFailed(1603, c09491678_08352dd0);
    } else if (m_112) {
        CHBFormatString msg(c094916e8_08352dd0, c0949171c_08352dd0, c0949192c_08352dd0);
        hbErrorMsg(1606, c09491678_08352dd0, msg.c_str());
    } else {
        bool done = false;
        do {
            m_112 = 1;
            bool processed = true;
            if (a1[0] && f08351b5c_08352dd0((int)this, 6)) {
                trace.info((const char *)(int)k0949172c_08352dd0, (int)k094915c8_08352dd0, (int)k094915a4_08352dd0, (int)k09491598_08352dd0);
                v08351b98_08352dd0((int)this, 6);
                (*(void (**)(char *, const int &))(*(char **)m_32 + 28))(m_32, 1);
                v083526d4_08352dd0((int)this, 3);
                m_44 = 3;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09491754_08352dd0, names_08352dd0[m_108]);
            m_112 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09491598_08352f48[] __asm__("s_09491598");
extern const char k094915a4_08352f48[] __asm__("s_094915a4");
extern const char k094915ac_08352f48[] __asm__("s_094915ac");
extern const char k094915c0_08352f48[] __asm__("s_094915c0");
extern const char k094915e4_08352f48[] __asm__("s_094915e4");
extern const char k0949172c_08352f48[] __asm__("s_0949172c");
extern const CHBTraceInfo ti_08352f48 __asm__("d_09cd8e8c");
extern const char *const names_08352f48[] __asm__("d_09491bcc");
extern const char c09491678_08352f48[] __asm__("s_09491678");
extern const char c09491678_08352f48[] __asm__("s_09491678");
extern const char c09491754_08352f48[] __asm__("s_09491754");
extern const char c09491800_08352f48[] __asm__("s_09491800");
extern const char c09491960_08352f48[] __asm__("s_09491960");
extern const char c094916e8_08352f48[] __asm__("s_094916e8");
extern const char c0949171c_08352f48[] __asm__("s_0949171c");
extern const char c09491960_08352f48[] __asm__("s_09491960");
int f08351b5c_08352f48(int, int) __asm__("FUN_08351b5c");
void v08351b98_08352f48(int, int) __asm__("FUN_08351b98");
void v083526d4_08352f48(int, int) __asm__("FUN_083526d4");
class F08352f48 {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[12];
    int m_48;
    char m_p52[56];
    int m_108;
    int m_112;
    char m_p116[44];
    int m_160;
    void trigger() __asm__("FUN_08352f48");
};
void F08352f48::trigger()
{
    CHBTrace trace(&ti_08352f48);
    trace.info(c09491800_08352f48, c09491960_08352f48);
    if (m_108 == 17) {
        hbAssertFailed(1392, c09491678_08352f48);
    } else if (m_112) {
        CHBFormatString msg(c094916e8_08352f48, c0949171c_08352f48, c09491960_08352f48);
        hbErrorMsg(1395, c09491678_08352f48, msg.c_str());
    } else {
        bool done = false;
        do {
            m_112 = 1;
            bool processed = true;
            if (!m_160 && f08351b5c_08352f48((int)this, 5)) {
                trace.info((const char *)(int)k0949172c_08352f48, (int)k094915c0_08352f48, (int)k094915ac_08352f48, (int)k094915a4_08352f48);
                v08351b98_08352f48((int)this, 5);
                (*(void (**)(char *, int))(*(char **)m_32 + 36))(m_32, (int)((char *)this + 148));
                v083526d4_08352f48((int)this, 4);
                m_48 = 4;
            } else if (m_160 && f08351b5c_08352f48((int)this, 5)) {
                trace.info((const char *)(int)k0949172c_08352f48, (int)k094915c0_08352f48, (int)k094915c0_08352f48, (int)k094915a4_08352f48);
                (*(void (**)(char *, int))(*(char **)m_32 + 80))(m_32, (int)((char *)this + 156));
            } else if (f08351b5c_08352f48((int)this, 8)) {
                trace.info((const char *)(int)k0949172c_08352f48, (int)k094915e4_08352f48, (int)k094915e4_08352f48, (int)k09491598_08352f48);
                (*(void (**)(char *, int))(*(char **)m_32 + 36))(m_32, (int)((char *)this + 140));
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09491754_08352f48, names_08352f48[m_108]);
            m_112 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09491598_08353130[] __asm__("s_09491598");
extern const char k094915a4_08353130[] __asm__("s_094915a4");
extern const char k09491620_08353130[] __asm__("s_09491620");
extern const char k0949172c_08353130[] __asm__("s_0949172c");
extern const CHBTraceInfo ti_08353130 __asm__("d_09cd8e8c");
extern const char *const names_08353130[] __asm__("d_09491bcc");
extern const char c09491678_08353130[] __asm__("s_09491678");
extern const char c09491678_08353130[] __asm__("s_09491678");
extern const char c09491754_08353130[] __asm__("s_09491754");
extern const char c09491800_08353130[] __asm__("s_09491800");
extern const char c09491974_08353130[] __asm__("s_09491974");
extern const char c094916e8_08353130[] __asm__("s_094916e8");
extern const char c0949171c_08353130[] __asm__("s_0949171c");
extern const char c09491974_08353130[] __asm__("s_09491974");
int f08351b5c_08353130(int, int) __asm__("FUN_08351b5c");
void v08351b98_08353130(int, int) __asm__("FUN_08351b98");
void v083526d4_08353130(int, int) __asm__("FUN_083526d4");
class F08353130 {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[8];
    int m_44;
    char m_p48[60];
    int m_108;
    int m_112;
    void trigger() __asm__("FUN_08353130");
};
void F08353130::trigger()
{
    CHBTrace trace(&ti_08353130);
    trace.info(c09491800_08353130, c09491974_08353130);
    if (m_108 == 17) {
        hbAssertFailed(1335, c09491678_08353130);
    } else if (m_112) {
        CHBFormatString msg(c094916e8_08353130, c0949171c_08353130, c09491974_08353130);
        hbErrorMsg(1338, c09491678_08353130, msg.c_str());
    } else {
        bool done = false;
        do {
            m_112 = 1;
            bool processed = true;
            if (f08351b5c_08353130((int)this, 12)) {
                trace.info((const char *)(int)k0949172c_08353130, (int)k09491620_08353130, (int)k094915a4_08353130, (int)k09491598_08353130);
                v08351b98_08353130((int)this, 12);
                (*(void (**)(char *))(*(char **)m_32 + 68))(m_32);
                v083526d4_08353130((int)this, 3);
                m_44 = 3;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09491754_08353130, names_08353130[m_108]);
            m_112 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09491598_08353294[] __asm__("s_09491598");
extern const char k094915a4_08353294[] __asm__("s_094915a4");
extern const char k09491610_08353294[] __asm__("s_09491610");
extern const char k09491620_08353294[] __asm__("s_09491620");
extern const char k09491630_08353294[] __asm__("s_09491630");
extern const char k0949164c_08353294[] __asm__("s_0949164c");
extern const char k0949172c_08353294[] __asm__("s_0949172c");
extern const CHBTraceInfo ti_08353294 __asm__("d_09cd8e8c");
extern const char *const names_08353294[] __asm__("d_09491bcc");
extern const char c09491678_08353294[] __asm__("s_09491678");
extern const char c09491678_08353294[] __asm__("s_09491678");
extern const char c09491754_08353294[] __asm__("s_09491754");
extern const char c09491800_08353294[] __asm__("s_09491800");
extern const char c0949198c_08353294[] __asm__("s_0949198c");
extern const char c094916e8_08353294[] __asm__("s_094916e8");
extern const char c0949171c_08353294[] __asm__("s_0949171c");
extern const char c0949198c_08353294[] __asm__("s_0949198c");
int f08351b5c_08353294(int, int) __asm__("FUN_08351b5c");
void v08351b98_08353294(int, int) __asm__("FUN_08351b98");
void v083526d4_08353294(int, int) __asm__("FUN_083526d4");
class F08353294 {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[8];
    int m_44;
    char m_p48[60];
    int m_108;
    int m_112;
    void trigger() __asm__("FUN_08353294");
};
void F08353294::trigger()
{
    CHBTrace trace(&ti_08353294);
    trace.info(c09491800_08353294, c0949198c_08353294);
    if (m_108 == 17) {
        hbAssertFailed(1238, c09491678_08353294);
    } else if (m_112) {
        CHBFormatString msg(c094916e8_08353294, c0949171c_08353294, c0949198c_08353294);
        hbErrorMsg(1241, c09491678_08353294, msg.c_str());
    } else {
        bool done = false;
        do {
            m_112 = 1;
            bool processed = true;
            if (f08351b5c_08353294((int)this, 13)) {
                trace.info((const char *)(int)k0949172c_08353294, (int)k09491630_08353294, (int)k094915a4_08353294, (int)k09491598_08353294);
                v08351b98_08353294((int)this, 13);
                (*(void (**)(char *))(*(char **)m_32 + 60))(m_32);
                v083526d4_08353294((int)this, 3);
                m_44 = 3;
            } else if (f08351b5c_08353294((int)this, 15)) {
                trace.info((const char *)(int)k0949172c_08353294, (int)k0949164c_08353294, (int)k094915a4_08353294, (int)k09491598_08353294);
                v08351b98_08353294((int)this, 15);
                (*(void (**)(char *))(*(char **)m_32 + 68))(m_32);
                v083526d4_08353294((int)this, 3);
                m_44 = 3;
            } else if (f08351b5c_08353294((int)this, 11)) {
                trace.info((const char *)(int)k0949172c_08353294, (int)k09491610_08353294, (int)k09491620_08353294, (int)k09491598_08353294);
                v08351b98_08353294((int)this, 11);
                (*(void (**)(char *))(*(char **)m_32 + 64))(m_32);
                v083526d4_08353294((int)this, 12);
                m_44 = 12;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09491754_08353294, names_08353294[m_108]);
            m_112 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09491598_08353480[] __asm__("s_09491598");
extern const char k094915f0_08353480[] __asm__("s_094915f0");
extern const char k09491608_08353480[] __asm__("s_09491608");
extern const char k0949172c_08353480[] __asm__("s_0949172c");
extern const CHBTraceInfo ti_08353480 __asm__("d_09cd8e8c");
extern const char *const names_08353480[] __asm__("d_09491bcc");
extern const char c09491678_08353480[] __asm__("s_09491678");
extern const char c09491678_08353480[] __asm__("s_09491678");
extern const char c09491754_08353480[] __asm__("s_09491754");
extern const char c09491800_08353480[] __asm__("s_09491800");
extern const char c094919a8_08353480[] __asm__("s_094919a8");
extern const char c094916e8_08353480[] __asm__("s_094916e8");
extern const char c0949171c_08353480[] __asm__("s_0949171c");
extern const char c094919a8_08353480[] __asm__("s_094919a8");
int f08351b5c_08353480(int, int) __asm__("FUN_08351b5c");
void v08351b98_08353480(int, int) __asm__("FUN_08351b98");
void v083526d4_08353480(int, int) __asm__("FUN_083526d4");
class F08353480 {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[8];
    int m_44;
    char m_p48[60];
    int m_108;
    int m_112;
    void trigger(int *a1) __asm__("FUN_08353480");
};
void F08353480::trigger(int *a1)
{
    CHBTrace trace(&ti_08353480);
    trace.info(c09491800_08353480, c094919a8_08353480);
    if (m_108 == 17) {
        hbAssertFailed(1164, c09491678_08353480);
    } else if (m_112) {
        CHBFormatString msg(c094916e8_08353480, c0949171c_08353480, c094919a8_08353480);
        hbErrorMsg(1167, c09491678_08353480, msg.c_str());
    } else {
        bool done = false;
        do {
            m_112 = 1;
            bool processed = true;
            if (!a1[0] && f08351b5c_08353480((int)this, 10)) {
                trace.info((const char *)(int)k0949172c_08353480, (int)k09491608_08353480, (int)k094915f0_08353480, (int)k09491598_08353480);
                v08351b98_08353480((int)this, 10);
                (*(void (**)(char *))(*(char **)m_32 + 72))(m_32);
                v083526d4_08353480((int)this, 9);
                m_44 = 9;
            } else if (a1[0] && f08351b5c_08353480((int)this, 10)) {
                trace.info((const char *)(int)k0949172c_08353480, (int)k09491608_08353480, (int)k09491608_08353480, (int)k09491598_08353480);
                (*(void (**)(char *))(*(char **)m_32 + 44))(m_32);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09491754_08353480, names_08353480[m_108]);
            m_112 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09491598_08353620[] __asm__("s_09491598");
extern const char k094915a4_08353620[] __asm__("s_094915a4");
extern const char k094915c8_08353620[] __asm__("s_094915c8");
extern const char k094915e4_08353620[] __asm__("s_094915e4");
extern const char k0949172c_08353620[] __asm__("s_0949172c");
extern const CHBTraceInfo ti_08353620 __asm__("d_09cd8e8c");
extern const char *const names_08353620[] __asm__("d_09491bcc");
extern const char c09491678_08353620[] __asm__("s_09491678");
extern const char c09491678_08353620[] __asm__("s_09491678");
extern const char c09491754_08353620[] __asm__("s_09491754");
extern const char c09491800_08353620[] __asm__("s_09491800");
extern const char c094919bc_08353620[] __asm__("s_094919bc");
extern const char c094916e8_08353620[] __asm__("s_094916e8");
extern const char c0949171c_08353620[] __asm__("s_0949171c");
extern const char c094919bc_08353620[] __asm__("s_094919bc");
int f08351b5c_08353620(int, int) __asm__("FUN_08351b5c");
void v08351b98_08353620(int, int) __asm__("FUN_08351b98");
void v083526d4_08353620(int, int) __asm__("FUN_083526d4");
void v083527ac_08353620(int, int, int, int) __asm__("FUN_083527ac");
class F08353620 {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[8];
    int m_44;
    char m_p48[60];
    int m_108;
    int m_112;
    char m_p116[20];
    int m_136;
    int m_140;
    void trigger(int *a1, int *a2) __asm__("FUN_08353620");
};
void F08353620::trigger(int *a1, int *a2)
{
    CHBTrace trace(&ti_08353620);
    trace.info(c09491800_08353620, c094919bc_08353620);
    if (m_108 == 17) {
        hbAssertFailed(1061, c09491678_08353620);
    } else if (m_112) {
        CHBFormatString msg(c094916e8_08353620, c0949171c_08353620, c094919bc_08353620);
        hbErrorMsg(1064, c09491678_08353620, msg.c_str());
    } else {
        bool done = false;
        do {
            m_112 = 1;
            bool processed = true;
            if (!m_140 && f08351b5c_08353620((int)this, 6)) {
                trace.info((const char *)(int)k0949172c_08353620, (int)k094915c8_08353620, (int)k094915a4_08353620, (int)k09491598_08353620);
                v08351b98_08353620((int)this, 6);
                (*(void (**)(char *, const int &))(*(char **)m_32 + 28))(m_32, 1);
                v083526d4_08353620((int)this, 3);
                m_44 = 3;
            } else if (m_140 && !a2[0] && f08351b5c_08353620((int)this, 6)) {
                trace.info((const char *)(int)k0949172c_08353620, (int)k094915c8_08353620, (int)k094915e4_08353620, (int)k09491598_08353620);
                v08351b98_08353620((int)this, 6);
                (*(void (**)(char *, int))(*(char **)m_32 + 32))(m_32, (int)((char *)this + 140));
                v083526d4_08353620((int)this, 8);
                m_44 = 8;
            } else if (a1[0] == m_136 && f08351b5c_08353620((int)this, 14)) {
                v083527ac_08353620((int)this, 2, 14, 6);
            } else if (m_140 && a2[0] && f08351b5c_08353620((int)this, 6)) {
                v083527ac_08353620((int)this, 2, 6, 7);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09491754_08353620, names_08353620[m_108]);
            m_112 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09491598_08353860[] __asm__("s_09491598");
extern const char k094915a4_08353860[] __asm__("s_094915a4");
extern const char k094915d4_08353860[] __asm__("s_094915d4");
extern const char k094915e4_08353860[] __asm__("s_094915e4");
extern const char k09491620_08353860[] __asm__("s_09491620");
extern const char k0949172c_08353860[] __asm__("s_0949172c");
extern const CHBTraceInfo ti_08353860 __asm__("d_09cd8e8c");
extern const char *const names_08353860[] __asm__("d_09491bcc");
extern const char c09491678_08353860[] __asm__("s_09491678");
extern const char c09491678_08353860[] __asm__("s_09491678");
extern const char c09491754_08353860[] __asm__("s_09491754");
extern const char c09491800_08353860[] __asm__("s_09491800");
extern const char c094919f4_08353860[] __asm__("s_094919f4");
extern const char c094916e8_08353860[] __asm__("s_094916e8");
extern const char c0949171c_08353860[] __asm__("s_0949171c");
extern const char c094919f4_08353860[] __asm__("s_094919f4");
int f08351b5c_08353860(int, int) __asm__("FUN_08351b5c");
void v08351b98_08353860(int, int) __asm__("FUN_08351b98");
void v083526d4_08353860(int, int) __asm__("FUN_083526d4");
void v083527ac_08353860(int, int, int, int) __asm__("FUN_083527ac");
class F08353860 {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[8];
    int m_44;
    char m_p48[60];
    int m_108;
    int m_112;
    char m_p116[48];
    int m_164;
    void trigger(int *a1) __asm__("FUN_08353860");
};
void F08353860::trigger(int *a1)
{
    CHBTrace trace(&ti_08353860);
    trace.info(c09491800_08353860, c094919f4_08353860);
    if (m_108 == 17) {
        hbAssertFailed(970, c09491678_08353860);
    } else if (m_112) {
        CHBFormatString msg(c094916e8_08353860, c0949171c_08353860, c094919f4_08353860);
        hbErrorMsg(973, c09491678_08353860, msg.c_str());
    } else {
        bool done = false;
        do {
            m_112 = 1;
            bool processed = true;
            if (!a1[0] && f08351b5c_08353860((int)this, 7)) {
                trace.info((const char *)(int)k0949172c_08353860, (int)k094915d4_08353860, (int)k094915e4_08353860, (int)k09491598_08353860);
                v08351b98_08353860((int)this, 7);
                (*(void (**)(char *, int))(*(char **)m_32 + 32))(m_32, (int)((char *)this + 140));
                v083526d4_08353860((int)this, 8);
                m_44 = 8;
            } else if (a1[0] && f08351b5c_08353860((int)this, 11)) {
                v083527ac_08353860((int)this, 2, 11, 15);
            } else if (a1[0] && !m_164 && f08351b5c_08353860((int)this, 12)) {
                trace.info((const char *)(int)k0949172c_08353860, (int)k09491620_08353860, (int)k094915a4_08353860, (int)k09491598_08353860);
                v08351b98_08353860((int)this, 12);
                (*(void (**)(char *))(*(char **)m_32 + 68))(m_32);
                v083526d4_08353860((int)this, 3);
                m_44 = 3;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09491754_08353860, names_08353860[m_108]);
            m_112 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09491598_08353a50[] __asm__("s_09491598");
extern const char k094915a4_08353a50[] __asm__("s_094915a4");
extern const char k094915e4_08353a50[] __asm__("s_094915e4");
extern const char k094915f0_08353a50[] __asm__("s_094915f0");
extern const char k09491608_08353a50[] __asm__("s_09491608");
extern const char k0949172c_08353a50[] __asm__("s_0949172c");
extern const CHBTraceInfo ti_08353a50 __asm__("d_09cd8e8c");
extern const char *const names_08353a50[] __asm__("d_09491bcc");
extern const char c09491678_08353a50[] __asm__("s_09491678");
extern const char c09491678_08353a50[] __asm__("s_09491678");
extern const char c09491754_08353a50[] __asm__("s_09491754");
extern const char c09491800_08353a50[] __asm__("s_09491800");
extern const char c09491a18_08353a50[] __asm__("s_09491a18");
extern const char c094916e8_08353a50[] __asm__("s_094916e8");
extern const char c0949171c_08353a50[] __asm__("s_0949171c");
extern const char c09491a18_08353a50[] __asm__("s_09491a18");
int f08351b5c_08353a50(int, int) __asm__("FUN_08351b5c");
void v08351b98_08353a50(int, int) __asm__("FUN_08351b98");
void v083526d4_08353a50(int, int) __asm__("FUN_083526d4");
class F08353a50 {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[8];
    int m_44;
    char m_p48[60];
    int m_108;
    int m_112;
    void trigger(int a1) __asm__("FUN_08353a50");
};
void F08353a50::trigger(int a1)
{
    CHBTrace trace(&ti_08353a50);
    trace.info(c09491800_08353a50, c09491a18_08353a50);
    if (m_108 == 17) {
        hbAssertFailed(863, c09491678_08353a50);
    } else if (m_112) {
        CHBFormatString msg(c094916e8_08353a50, c0949171c_08353a50, c09491a18_08353a50);
        hbErrorMsg(866, c09491678_08353a50, msg.c_str());
    } else {
        bool done = false;
        do {
            m_112 = 1;
            bool processed = true;
            if (f08351b5c_08353a50((int)this, 3)) {
                trace.info((const char *)(int)k0949172c_08353a50, (int)k094915a4_08353a50, (int)k094915a4_08353a50, (int)k09491598_08353a50);
                (*(void (**)(char *, int))(*(char **)m_32 + 20))(m_32, a1);
            } else if (f08351b5c_08353a50((int)this, 8)) {
                trace.info((const char *)(int)k0949172c_08353a50, (int)k094915e4_08353a50, (int)k094915a4_08353a50, (int)k09491598_08353a50);
                v08351b98_08353a50((int)this, 8);
                (*(void (**)(char *, const int &))(*(char **)m_32 + 28))(m_32, 1);
                v083526d4_08353a50((int)this, 3);
                m_44 = 3;
            } else if (f08351b5c_08353a50((int)this, 9)) {
                trace.info((const char *)(int)k0949172c_08353a50, (int)k094915f0_08353a50, (int)k094915a4_08353a50, (int)k09491598_08353a50);
                v08351b98_08353a50((int)this, 9);
                (*(void (**)(char *))(*(char **)m_32 + 40))(m_32);
                v083526d4_08353a50((int)this, 3);
                m_44 = 3;
            } else if (f08351b5c_08353a50((int)this, 10)) {
                trace.info((const char *)(int)k0949172c_08353a50, (int)k09491608_08353a50, (int)k09491608_08353a50, (int)k09491598_08353a50);
                (*(void (**)(char *, const int &))(*(char **)m_32 + 20))(m_32, 0);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09491754_08353a50, names_08353a50[m_108]);
            m_112 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09491598_08353c64[] __asm__("s_09491598");
extern const char k094915a4_08353c64[] __asm__("s_094915a4");
extern const char k094915ac_08353c64[] __asm__("s_094915ac");
extern const char k094915c0_08353c64[] __asm__("s_094915c0");
extern const char k0949172c_08353c64[] __asm__("s_0949172c");
extern const CHBTraceInfo ti_08353c64 __asm__("d_09cd8e8c");
extern const char *const names_08353c64[] __asm__("d_09491bcc");
extern const char c09491678_08353c64[] __asm__("s_09491678");
extern const char c09491678_08353c64[] __asm__("s_09491678");
extern const char c09491754_08353c64[] __asm__("s_09491754");
extern const char c09491800_08353c64[] __asm__("s_09491800");
extern const char c09491a40_08353c64[] __asm__("s_09491a40");
extern const char c094916e8_08353c64[] __asm__("s_094916e8");
extern const char c0949171c_08353c64[] __asm__("s_0949171c");
extern const char c09491a40_08353c64[] __asm__("s_09491a40");
int f08351b5c_08353c64(int, int) __asm__("FUN_08351b5c");
void v08351b98_08353c64(int, int) __asm__("FUN_08351b98");
void v083526d4_08353c64(int, int) __asm__("FUN_083526d4");
class F08353c64 {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[12];
    int m_48;
    char m_p52[56];
    int m_108;
    int m_112;
    void trigger(int *a1, int *a2) __asm__("FUN_08353c64");
};
void F08353c64::trigger(int *a1, int *a2)
{
    CHBTrace trace(&ti_08353c64);
    trace.info(c09491800_08353c64, c09491a40_08353c64);
    if (m_108 == 17) {
        hbAssertFailed(400, c09491678_08353c64);
    } else if (m_112) {
        CHBFormatString msg(c094916e8_08353c64, c0949171c_08353c64, c09491a40_08353c64);
        hbErrorMsg(403, c09491678_08353c64, msg.c_str());
    } else {
        bool done = false;
        do {
            m_112 = 1;
            bool processed = true;
            if (!a2[0] && a1[1] > 0 && f08351b5c_08353c64((int)this, 4)) {
                trace.info((const char *)(int)k0949172c_08353c64, (int)k094915ac_08353c64, (int)k094915c0_08353c64, (int)k094915a4_08353c64);
                v08351b98_08353c64((int)this, 4);
                (*(void (**)(char *, int))(*(char **)m_32 + 80))(m_32, (int)a1);
                v083526d4_08353c64((int)this, 5);
                m_48 = 5;
            } else if (a2[0] && f08351b5c_08353c64((int)this, 3)) {
                trace.info((const char *)(int)k0949172c_08353c64, (int)k094915a4_08353c64, (int)k094915a4_08353c64, (int)k09491598_08353c64);
                (*(void (**)(char *, int))(*(char **)m_32 + 32))(m_32, (int)a1);
            } else if (!a2[0] && a1[1] <= 0 && f08351b5c_08353c64((int)this, 3)) {
                trace.info((const char *)(int)k0949172c_08353c64, (int)k094915a4_08353c64, (int)k094915a4_08353c64, (int)k09491598_08353c64);
                (*(void (**)(char *, int))(*(char **)m_32 + 36))(m_32, (int)a1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09491754_08353c64, names_08353c64[m_108]);
            m_112 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09491598_08353ed4[] __asm__("s_09491598");
extern const char k094915a4_08353ed4[] __asm__("s_094915a4");
extern const char k0949165c_08353ed4[] __asm__("s_0949165c");
extern const char k0949172c_08353ed4[] __asm__("s_0949172c");
extern const CHBTraceInfo ti_08353ed4 __asm__("d_09cd8e8c");
extern const char *const names_08353ed4[] __asm__("d_09491bcc");
extern const char c09491678_08353ed4[] __asm__("s_09491678");
extern const char c09491678_08353ed4[] __asm__("s_09491678");
extern const char c09491754_08353ed4[] __asm__("s_09491754");
extern const char c09491800_08353ed4[] __asm__("s_09491800");
extern const char c09491a84_08353ed4[] __asm__("s_09491a84");
extern const char c094916e8_08353ed4[] __asm__("s_094916e8");
extern const char c0949171c_08353ed4[] __asm__("s_0949171c");
extern const char c09491a84_08353ed4[] __asm__("s_09491a84");
int f08351b5c_08353ed4(int, int) __asm__("FUN_08351b5c");
void v08351b98_08353ed4(int, int) __asm__("FUN_08351b98");
void v0835269c_08353ed4(int, int) __asm__("FUN_0835269c");
void v083526d4_08353ed4(int, int) __asm__("FUN_083526d4");
class F08353ed4 {
public:
    char m_p0[44];
    int m_44;
    char m_p48[60];
    int m_108;
    int m_112;
    void trigger() __asm__("FUN_08353ed4");
};
void F08353ed4::trigger()
{
    CHBTrace trace(&ti_08353ed4);
    trace.info(c09491800_08353ed4, c09491a84_08353ed4);
    if (m_108 == 17) {
        hbAssertFailed(1546, c09491678_08353ed4);
    } else if (m_112) {
        CHBFormatString msg(c094916e8_08353ed4, c0949171c_08353ed4, c09491a84_08353ed4);
        hbErrorMsg(1549, c09491678_08353ed4, msg.c_str());
    } else {
        bool done = false;
        do {
            m_112 = 1;
            bool processed = true;
            if (f08351b5c_08353ed4((int)this, 16)) {
                trace.info((const char *)(int)k0949172c_08353ed4, (int)k0949165c_08353ed4, (int)k094915a4_08353ed4, (int)k09491598_08353ed4);
                v08351b98_08353ed4((int)this, 16);
                v0835269c_08353ed4((int)this, 1);
                v083526d4_08353ed4((int)this, 3);
                m_44 = 3;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09491754_08353ed4, names_08353ed4[m_108]);
            m_112 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09491598_08354038[] __asm__("s_09491598");
extern const char k094915a4_08354038[] __asm__("s_094915a4");
extern const char k0949165c_08354038[] __asm__("s_0949165c");
extern const char k0949172c_08354038[] __asm__("s_0949172c");
extern const CHBTraceInfo ti_08354038 __asm__("d_09cd8e8c");
extern const char *const names_08354038[] __asm__("d_09491bcc");
extern const char c09491678_08354038[] __asm__("s_09491678");
extern const char c09491678_08354038[] __asm__("s_09491678");
extern const char c09491754_08354038[] __asm__("s_09491754");
extern const char c09491800_08354038[] __asm__("s_09491800");
extern const char c09491aa0_08354038[] __asm__("s_09491aa0");
extern const char c094916e8_08354038[] __asm__("s_094916e8");
extern const char c0949171c_08354038[] __asm__("s_0949171c");
extern const char c09491aa0_08354038[] __asm__("s_09491aa0");
int f08351b5c_08354038(int, int) __asm__("FUN_08351b5c");
void v08351b98_08354038(int, int) __asm__("FUN_08351b98");
void v0835269c_08354038(int, int) __asm__("FUN_0835269c");
void v083526d4_08354038(int, int) __asm__("FUN_083526d4");
class F08354038 {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[8];
    int m_44;
    char m_p48[60];
    int m_108;
    int m_112;
    void trigger(int a1) __asm__("FUN_08354038");
};
void F08354038::trigger(int a1)
{
    CHBTrace trace(&ti_08354038);
    trace.info(c09491800_08354038, c09491aa0_08354038);
    if (m_108 == 17) {
        hbAssertFailed(805, c09491678_08354038);
    } else if (m_112) {
        CHBFormatString msg(c094916e8_08354038, c0949171c_08354038, c09491aa0_08354038);
        hbErrorMsg(808, c09491678_08354038, msg.c_str());
    } else {
        bool done = false;
        do {
            m_112 = 1;
            bool processed = true;
            if (f08351b5c_08354038((int)this, 3)) {
                trace.info((const char *)(int)k0949172c_08354038, (int)k094915a4_08354038, (int)k0949165c_08354038, (int)k09491598_08354038);
                v08351b98_08354038((int)this, 3);
                (*(void (**)(char *, const int &, int))(*(char **)m_32 + 84))(m_32, 1, a1);
                v0835269c_08354038((int)this, 2);
                v083526d4_08354038((int)this, 16);
                m_44 = 16;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09491754_08354038, names_08354038[m_108]);
            m_112 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09491598_083541b8[] __asm__("s_09491598");
extern const char k094915a4_083541b8[] __asm__("s_094915a4");
extern const char k09491610_083541b8[] __asm__("s_09491610");
extern const char k09491620_083541b8[] __asm__("s_09491620");
extern const char k09491630_083541b8[] __asm__("s_09491630");
extern const char k0949172c_083541b8[] __asm__("s_0949172c");
extern const CHBTraceInfo ti_083541b8 __asm__("d_09cd8e8c");
extern const char *const names_083541b8[] __asm__("d_09491bcc");
extern const char c09491678_083541b8[] __asm__("s_09491678");
extern const char c09491678_083541b8[] __asm__("s_09491678");
extern const char c09491754_083541b8[] __asm__("s_09491754");
extern const char c09491800_083541b8[] __asm__("s_09491800");
extern const char c09491ac0_083541b8[] __asm__("s_09491ac0");
extern const char c094916e8_083541b8[] __asm__("s_094916e8");
extern const char c0949171c_083541b8[] __asm__("s_0949171c");
extern const char c09491ac0_083541b8[] __asm__("s_09491ac0");
int f08351b5c_083541b8(int, int) __asm__("FUN_08351b5c");
void v08351b98_083541b8(int, int) __asm__("FUN_08351b98");
void v0835269c_083541b8(int, int) __asm__("FUN_0835269c");
void v083526d4_083541b8(int, int) __asm__("FUN_083526d4");
class F083541b8 {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[8];
    int m_44;
    char m_p48[60];
    int m_108;
    int m_112;
    void trigger() __asm__("FUN_083541b8");
};
void F083541b8::trigger()
{
    CHBTrace trace(&ti_083541b8);
    trace.info(c09491800_083541b8, c09491ac0_083541b8);
    if (m_108 == 17) {
        hbAssertFailed(727, c09491678_083541b8);
    } else if (m_112) {
        CHBFormatString msg(c094916e8_083541b8, c0949171c_083541b8, c09491ac0_083541b8);
        hbErrorMsg(730, c09491678_083541b8, msg.c_str());
    } else {
        bool done = false;
        do {
            m_112 = 1;
            bool processed = true;
            if (f08351b5c_083541b8((int)this, 11)) {
                trace.info((const char *)(int)k0949172c_083541b8, (int)k09491610_083541b8, (int)k09491630_083541b8, (int)k09491598_083541b8);
                v08351b98_083541b8((int)this, 11);
                (*(void (**)(char *))(*(char **)m_32 + 76))(m_32);
                v0835269c_083541b8((int)this, 0);
                v083526d4_083541b8((int)this, 13);
                m_44 = 13;
            } else if (f08351b5c_083541b8((int)this, 12)) {
                trace.info((const char *)(int)k0949172c_083541b8, (int)k09491620_083541b8, (int)k094915a4_083541b8, (int)k09491598_083541b8);
                v08351b98_083541b8((int)this, 12);
                (*(void (**)(char *))(*(char **)m_32 + 68))(m_32);
                v083526d4_083541b8((int)this, 3);
                m_44 = 3;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09491754_083541b8, names_083541b8[m_108]);
            m_112 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09491598_08354370[] __asm__("s_09491598");
extern const char k094915a4_08354370[] __asm__("s_094915a4");
extern const char k09491610_08354370[] __asm__("s_09491610");
extern const char k0949172c_08354370[] __asm__("s_0949172c");
extern const CHBTraceInfo ti_08354370 __asm__("d_09cd8e8c");
extern const char *const names_08354370[] __asm__("d_09491bcc");
extern const char c09491678_08354370[] __asm__("s_09491678");
extern const char c09491678_08354370[] __asm__("s_09491678");
extern const char c09491754_08354370[] __asm__("s_09491754");
extern const char c09491800_08354370[] __asm__("s_09491800");
extern const char c09491ad8_08354370[] __asm__("s_09491ad8");
extern const char c094916e8_08354370[] __asm__("s_094916e8");
extern const char c0949171c_08354370[] __asm__("s_0949171c");
extern const char c09491ad8_08354370[] __asm__("s_09491ad8");
int f08351b5c_08354370(int, int) __asm__("FUN_08351b5c");
void v08351b98_08354370(int, int) __asm__("FUN_08351b98");
void v0835269c_08354370(int, int) __asm__("FUN_0835269c");
void v083526d4_08354370(int, int) __asm__("FUN_083526d4");
class F08354370 {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[8];
    int m_44;
    char m_p48[60];
    int m_108;
    int m_112;
    void trigger() __asm__("FUN_08354370");
};
void F08354370::trigger()
{
    CHBTrace trace(&ti_08354370);
    trace.info(c09491800_08354370, c09491ad8_08354370);
    if (m_108 == 17) {
        hbAssertFailed(669, c09491678_08354370);
    } else if (m_112) {
        CHBFormatString msg(c094916e8_08354370, c0949171c_08354370, c09491ad8_08354370);
        hbErrorMsg(672, c09491678_08354370, msg.c_str());
    } else {
        bool done = false;
        do {
            m_112 = 1;
            bool processed = true;
            if (f08351b5c_08354370((int)this, 3)) {
                trace.info((const char *)(int)k0949172c_08354370, (int)k094915a4_08354370, (int)k09491610_08354370, (int)k09491598_08354370);
                v08351b98_08354370((int)this, 3);
                (*(void (**)(char *))(*(char **)m_32 + 56))(m_32);
                v0835269c_08354370((int)this, 2);
                v083526d4_08354370((int)this, 11);
                m_44 = 11;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09491754_08354370, names_08354370[m_108]);
            m_112 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09491598_083544dc[] __asm__("s_09491598");
extern const char k09491608_083544dc[] __asm__("s_09491608");
extern const char k0949172c_083544dc[] __asm__("s_0949172c");
extern const CHBTraceInfo ti_083544dc __asm__("d_09cd8e8c");
extern const char *const names_083544dc[] __asm__("d_09491bcc");
extern const char c09491678_083544dc[] __asm__("s_09491678");
extern const char c09491678_083544dc[] __asm__("s_09491678");
extern const char c09491754_083544dc[] __asm__("s_09491754");
extern const char c09491800_083544dc[] __asm__("s_09491800");
extern const char c09491af0_083544dc[] __asm__("s_09491af0");
extern const char c094916e8_083544dc[] __asm__("s_094916e8");
extern const char c0949171c_083544dc[] __asm__("s_0949171c");
extern const char c09491af0_083544dc[] __asm__("s_09491af0");
int f08351b5c_083544dc(int, int) __asm__("FUN_08351b5c");
void v0835269c_083544dc(int, int) __asm__("FUN_0835269c");
class F083544dc {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[72];
    int m_108;
    int m_112;
    void trigger() __asm__("FUN_083544dc");
};
void F083544dc::trigger()
{
    CHBTrace trace(&ti_083544dc);
    trace.info(c09491800_083544dc, c09491af0_083544dc);
    if (m_108 == 17) {
        hbAssertFailed(616, c09491678_083544dc);
    } else if (m_112) {
        CHBFormatString msg(c094916e8_083544dc, c0949171c_083544dc, c09491af0_083544dc);
        hbErrorMsg(619, c09491678_083544dc, msg.c_str());
    } else {
        bool done = false;
        do {
            m_112 = 1;
            bool processed = true;
            if (f08351b5c_083544dc((int)this, 10)) {
                trace.info((const char *)(int)k0949172c_083544dc, (int)k09491608_083544dc, (int)k09491608_083544dc, (int)k09491598_083544dc);
                (*(void (**)(char *))(*(char **)m_32 + 52))(m_32);
                v0835269c_083544dc((int)this, 0);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09491754_083544dc, names_083544dc[m_108]);
            m_112 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09491598_08354628[] __asm__("s_09491598");
extern const char k094915a4_08354628[] __asm__("s_094915a4");
extern const char k09491608_08354628[] __asm__("s_09491608");
extern const char k0949172c_08354628[] __asm__("s_0949172c");
extern const CHBTraceInfo ti_08354628 __asm__("d_09cd8e8c");
extern const char *const names_08354628[] __asm__("d_09491bcc");
extern const char c09491678_08354628[] __asm__("s_09491678");
extern const char c09491678_08354628[] __asm__("s_09491678");
extern const char c09491754_08354628[] __asm__("s_09491754");
extern const char c09491800_08354628[] __asm__("s_09491800");
extern const char c09491b04_08354628[] __asm__("s_09491b04");
extern const char c094916e8_08354628[] __asm__("s_094916e8");
extern const char c0949171c_08354628[] __asm__("s_0949171c");
extern const char c09491b04_08354628[] __asm__("s_09491b04");
int f08351b5c_08354628(int, int) __asm__("FUN_08351b5c");
void v08351b98_08354628(int, int) __asm__("FUN_08351b98");
void v0835269c_08354628(int, int) __asm__("FUN_0835269c");
void v083526d4_08354628(int, int) __asm__("FUN_083526d4");
class F08354628 {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[8];
    int m_44;
    char m_p48[60];
    int m_108;
    int m_112;
    void trigger(int *a1) __asm__("FUN_08354628");
};
void F08354628::trigger(int *a1)
{
    CHBTrace trace(&ti_08354628);
    trace.info(c09491800_08354628, c09491b04_08354628);
    if (m_108 == 17) {
        hbAssertFailed(542, c09491678_08354628);
    } else if (m_112) {
        CHBFormatString msg(c094916e8_08354628, c0949171c_08354628, c09491b04_08354628);
        hbErrorMsg(545, c09491678_08354628, msg.c_str());
    } else {
        bool done = false;
        do {
            m_112 = 1;
            bool processed = true;
            if ((unsigned)(a1[0] + -3) > (unsigned)1 && f08351b5c_08354628((int)this, 3)) {
                trace.info((const char *)(int)k0949172c_08354628, (int)k094915a4_08354628, (int)k09491608_08354628, (int)k09491598_08354628);
                v08351b98_08354628((int)this, 3);
                (*(void (**)(char *, int))(*(char **)m_32 + 48))(m_32, (int)a1);
                v0835269c_08354628((int)this, 2);
                v083526d4_08354628((int)this, 10);
                m_44 = 10;
            } else if (f08351b5c_08354628((int)this, 10)) {
                trace.info((const char *)(int)k0949172c_08354628, (int)k09491608_08354628, (int)k09491608_08354628, (int)k09491598_08354628);
                (*(void (**)(char *, int))(*(char **)m_32 + 48))(m_32, (int)a1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09491754_08354628, names_08354628[m_108]);
            m_112 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09491598_083547d0[] __asm__("s_09491598");
extern const char k094915a4_083547d0[] __asm__("s_094915a4");
extern const char k094915e4_083547d0[] __asm__("s_094915e4");
extern const char k0949163c_083547d0[] __asm__("s_0949163c");
extern const char k0949172c_083547d0[] __asm__("s_0949172c");
extern const CHBTraceInfo ti_083547d0 __asm__("d_09cd8e8c");
extern const char *const names_083547d0[] __asm__("d_09491bcc");
extern const char c09491678_083547d0[] __asm__("s_09491678");
extern const char c09491678_083547d0[] __asm__("s_09491678");
extern const char c09491754_083547d0[] __asm__("s_09491754");
extern const char c09491800_083547d0[] __asm__("s_09491800");
extern const char c09491b1c_083547d0[] __asm__("s_09491b1c");
extern const char c094916e8_083547d0[] __asm__("s_094916e8");
extern const char c0949171c_083547d0[] __asm__("s_0949171c");
extern const char c09491b1c_083547d0[] __asm__("s_09491b1c");
int f08351b5c_083547d0(int, int) __asm__("FUN_08351b5c");
void v08351b98_083547d0(int, int) __asm__("FUN_08351b98");
void v0835269c_083547d0(int, int) __asm__("FUN_0835269c");
void v083526d4_083547d0(int, int) __asm__("FUN_083526d4");
class F083547d0 {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[8];
    int m_44;
    char m_p48[60];
    int m_108;
    int m_112;
    void trigger(int *a1, int *a2, int *a3) __asm__("FUN_083547d0");
};
void F083547d0::trigger(int *a1, int *a2, int *a3)
{
    CHBTrace trace(&ti_083547d0);
    trace.info(c09491800_083547d0, c09491b1c_083547d0);
    if (m_108 == 17) {
        hbAssertFailed(303, c09491678_083547d0);
    } else if (m_112) {
        CHBFormatString msg(c094916e8_083547d0, c0949171c_083547d0, c09491b1c_083547d0);
        hbErrorMsg(306, c09491678_083547d0, msg.c_str());
    } else {
        bool done = false;
        do {
            m_112 = 1;
            bool processed = true;
            if (a2[0] == a1[0] && a3[0] && f08351b5c_083547d0((int)this, 3)) {
                trace.info((const char *)(int)k0949172c_083547d0, (int)k094915a4_083547d0, (int)k094915e4_083547d0, (int)k09491598_083547d0);
                v08351b98_083547d0((int)this, 3);
                (*(void (**)(char *, int))(*(char **)m_32 + 32))(m_32, (int)a3);
                v0835269c_083547d0((int)this, 2);
                v083526d4_083547d0((int)this, 8);
                m_44 = 8;
            } else if (a2[0] != a1[0] && f08351b5c_083547d0((int)this, 3)) {
                trace.info((const char *)(int)k0949172c_083547d0, (int)k094915a4_083547d0, (int)k0949163c_083547d0, (int)k09491598_083547d0);
                v08351b98_083547d0((int)this, 3);
                (*(void (**)(char *, int, int))(*(char **)m_32 + 24))(m_32, (int)a2, (int)a3);
                v0835269c_083547d0((int)this, 2);
                v083526d4_083547d0((int)this, 14);
                m_44 = 14;
            } else if (a2[0] == a1[0] && !a3[0] && f08351b5c_083547d0((int)this, 3)) {
                trace.info((const char *)(int)k0949172c_083547d0, (int)k094915a4_083547d0, (int)k094915a4_083547d0, (int)k09491598_083547d0);
                (*(void (**)(char *, const int &))(*(char **)m_32 + 28))(m_32, 0);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09491754_083547d0, names_083547d0[m_108]);
            m_112 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k0949202c_08356500[] __asm__("s_0949202c");
extern const char k09492038_08356500[] __asm__("s_09492038");
extern const char k09492040_08356500[] __asm__("s_09492040");
extern const char k094920d4_08356500[] __asm__("s_094920d4");
extern const CHBTraceInfo ti_08356500 __asm__("d_09cd8ec0");
extern const char *const names_08356500[] __asm__("d_094922b8");
extern const char c09492078_08356500[] __asm__("s_09492078");
extern const char c09492078_08356500[] __asm__("s_09492078");
extern const char c09492188_08356500[] __asm__("s_09492188");
extern const char c094920fc_08356500[] __asm__("s_094920fc");
extern const char c09492114_08356500[] __asm__("s_09492114");
extern const char c09492140_08356500[] __asm__("s_09492140");
extern const char c09492174_08356500[] __asm__("s_09492174");
extern const char c09492114_08356500[] __asm__("s_09492114");
int f08356380_08356500(int, int) __asm__("FUN_08356380");
class F08356500 {
public:
    char m_p0[4];
    char * m_4;
    char m_p8[24];
    int m_32;
    int m_36;
    void trigger(int *a1, int a2) __asm__("FUN_08356500");
};
void F08356500::trigger(int *a1, int a2)
{
    CHBTrace trace(&ti_08356500);
    trace.info(c094920fc_08356500, c09492114_08356500);
    if (m_32 == 5) {
        hbAssertFailed(480, c09492078_08356500);
    } else if (m_36) {
        CHBFormatString msg(c09492140_08356500, c09492174_08356500, c09492114_08356500);
        hbErrorMsg(483, c09492078_08356500, msg.c_str());
    } else {
        bool done = false;
        do {
            m_36 = 1;
            bool processed = true;
            if (a1[0] && f08356380_08356500((int)this, 3)) {
                trace.info((const char *)(int)k094920d4_08356500, (int)k09492038_08356500, (int)k09492038_08356500, (int)k0949202c_08356500);
                (*(void (**)(char *, int))(*(char **)m_4 + 28))(m_4, a2);
            } else if (a1[0] == 2 && f08356380_08356500((int)this, 4)) {
                trace.info((const char *)(int)k094920d4_08356500, (int)k09492040_08356500, (int)k09492040_08356500, (int)k0949202c_08356500);
                (*(void (**)(char *, int))(*(char **)m_4 + 24))(m_4, a2);
            } else if (!a1[0] && f08356380_08356500((int)this, 4)) {
                trace.info((const char *)(int)k094920d4_08356500, (int)k09492040_08356500, (int)k09492040_08356500, (int)k0949202c_08356500);
                (*(void (**)(char *, int))(*(char **)m_4 + 32))(m_4, a2);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09492188_08356500, names_08356500[m_32]);
            m_36 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k0949202c_083566b0[] __asm__("s_0949202c");
extern const char k09492038_083566b0[] __asm__("s_09492038");
extern const char k09492040_083566b0[] __asm__("s_09492040");
extern const char k094920d4_083566b0[] __asm__("s_094920d4");
extern const CHBTraceInfo ti_083566b0 __asm__("d_09cd8ec0");
extern const char *const names_083566b0[] __asm__("d_094922b8");
extern const char c09492078_083566b0[] __asm__("s_09492078");
extern const char c09492078_083566b0[] __asm__("s_09492078");
extern const char c09492188_083566b0[] __asm__("s_09492188");
extern const char c094920fc_083566b0[] __asm__("s_094920fc");
extern const char c094921a4_083566b0[] __asm__("s_094921a4");
extern const char c09492140_083566b0[] __asm__("s_09492140");
extern const char c09492174_083566b0[] __asm__("s_09492174");
extern const char c094921a4_083566b0[] __asm__("s_094921a4");
int f08356380_083566b0(int, int) __asm__("FUN_08356380");
void v08356278_083566b0(int, int) __asm__("FUN_08356278");
void v083563b8_083566b0(int, int) __asm__("FUN_083563b8");
class F083566b0 {
public:
    char m_p0[4];
    char * m_4;
    char m_p8[8];
    int m_16;
    char m_p20[12];
    int m_32;
    int m_36;
    void trigger(int *a1) __asm__("FUN_083566b0");
};
void F083566b0::trigger(int *a1)
{
    CHBTrace trace(&ti_083566b0);
    trace.info(c094920fc_083566b0, c094921a4_083566b0);
    if (m_32 == 5) {
        hbAssertFailed(401, c09492078_083566b0);
    } else if (m_36) {
        CHBFormatString msg(c09492140_083566b0, c09492174_083566b0, c094921a4_083566b0);
        hbErrorMsg(404, c09492078_083566b0, msg.c_str());
    } else {
        bool done = false;
        do {
            m_36 = 1;
            bool processed = true;
            if (a1[0] && f08356380_083566b0((int)this, 3)) {
                trace.info((const char *)(int)k094920d4_083566b0, (int)k09492038_083566b0, (int)k09492040_083566b0, (int)k0949202c_083566b0);
                v083563b8_083566b0((int)this, 3);
                (*(void (**)(char *, int))(*(char **)m_4 + 16))(m_4, (int)a1);
                v08356278_083566b0((int)this, 4);
                m_16 = 4;
            } else if (!a1[0] && f08356380_083566b0((int)this, 4)) {
                trace.info((const char *)(int)k094920d4_083566b0, (int)k09492040_083566b0, (int)k09492038_083566b0, (int)k0949202c_083566b0);
                v083563b8_083566b0((int)this, 4);
                (*(void (**)(char *, int))(*(char **)m_4 + 16))(m_4, (int)a1);
                v08356278_083566b0((int)this, 3);
                m_16 = 3;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09492188_083566b0, names_083566b0[m_32]);
            m_36 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k0949202c_08356abc[] __asm__("s_0949202c");
extern const char k09492038_08356abc[] __asm__("s_09492038");
extern const char k09492040_08356abc[] __asm__("s_09492040");
extern const char k094920d4_08356abc[] __asm__("s_094920d4");
extern const CHBTraceInfo ti_08356abc __asm__("d_09cd8ec0");
extern const char *const names_08356abc[] __asm__("d_094922b8");
extern const char c09492078_08356abc[] __asm__("s_09492078");
extern const char c09492078_08356abc[] __asm__("s_09492078");
extern const char c09492188_08356abc[] __asm__("s_09492188");
extern const char c094920fc_08356abc[] __asm__("s_094920fc");
extern const char c094921f8_08356abc[] __asm__("s_094921f8");
extern const char c09492140_08356abc[] __asm__("s_09492140");
extern const char c09492174_08356abc[] __asm__("s_09492174");
extern const char c094921f8_08356abc[] __asm__("s_094921f8");
int f08356380_08356abc(int, int) __asm__("FUN_08356380");
class F08356abc {
public:
    char m_p0[4];
    char * m_4;
    char m_p8[24];
    int m_32;
    int m_36;
    void trigger(int *a1, int a2) __asm__("FUN_08356abc");
};
void F08356abc::trigger(int *a1, int a2)
{
    CHBTrace trace(&ti_08356abc);
    trace.info(c094920fc_08356abc, c094921f8_08356abc);
    if (m_32 == 5) {
        hbAssertFailed(229, c09492078_08356abc);
    } else if (m_36) {
        CHBFormatString msg(c09492140_08356abc, c09492174_08356abc, c094921f8_08356abc);
        hbErrorMsg(232, c09492078_08356abc, msg.c_str());
    } else {
        bool done = false;
        do {
            m_36 = 1;
            bool processed = true;
            if (f08356380_08356abc((int)this, 3)) {
                trace.info((const char *)(int)k094920d4_08356abc, (int)k09492038_08356abc, (int)k09492038_08356abc, (int)k0949202c_08356abc);
                (*(void (**)(char *, int))(*(char **)m_4 + 8))(m_4, a2);
            } else if (a1[0] && f08356380_08356abc((int)this, 4)) {
                trace.info((const char *)(int)k094920d4_08356abc, (int)k09492040_08356abc, (int)k09492040_08356abc, (int)k0949202c_08356abc);
                (*(void (**)(char *, int))(*(char **)m_4 + 8))(m_4, a2);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09492188_08356abc, names_08356abc[m_32]);
            m_36 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k094922f8_08357a70[] __asm__("s_094922f8");
extern const char k09492310_08357a70[] __asm__("s_09492310");
extern const char k09492398_08357a70[] __asm__("s_09492398");
extern const CHBTraceInfo ti_08357a70 __asm__("d_09cd8ed8");
extern const char *const names_08357a70[] __asm__("d_09492584");
extern const char c0949233c_08357a70[] __asm__("s_0949233c");
extern const char c0949233c_08357a70[] __asm__("s_0949233c");
extern const char c09492434_08357a70[] __asm__("s_09492434");
extern const char c094923c0_08357a70[] __asm__("s_094923c0");
extern const char c094924d0_08357a70[] __asm__("s_094924d0");
extern const char c094923ec_08357a70[] __asm__("s_094923ec");
extern const char c09492420_08357a70[] __asm__("s_09492420");
extern const char c094924d0_08357a70[] __asm__("s_094924d0");
int f08357098_08357a70(int, int) __asm__("FUN_08357098");
class F08357a70 {
public:
    char m_p0[4];
    char * m_4;
    char m_p8[16];
    int m_24;
    int m_28;
    void trigger(int *a1) __asm__("FUN_08357a70");
};
void F08357a70::trigger(int *a1)
{
    CHBTrace trace(&ti_08357a70);
    trace.info(c094923c0_08357a70, c094924d0_08357a70);
    if (m_24 == 3) {
        hbAssertFailed(221, c0949233c_08357a70);
    } else if (m_28) {
        CHBFormatString msg(c094923ec_08357a70, c09492420_08357a70, c094924d0_08357a70);
        hbErrorMsg(224, c0949233c_08357a70, msg.c_str());
    } else {
        bool done = false;
        do {
            m_28 = 1;
            bool processed = true;
            if (a1[0] && f08357098_08357a70((int)this, 2)) {
                trace.info((const char *)(int)k09492398_08357a70, (int)k09492310_08357a70, (int)k09492310_08357a70, (int)k094922f8_08357a70);
                (*(void (**)(char *))(*(char **)m_4 + 8))(m_4);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09492434_08357a70, names_08357a70[m_24]);
            m_28 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k094925c0_0835819c[] __asm__("s_094925c0");
extern const char k094925f8_0835819c[] __asm__("s_094925f8");
extern const char k09492604_0835819c[] __asm__("s_09492604");
extern const char k09492694_0835819c[] __asm__("s_09492694");
extern const CHBTraceInfo ti_0835819c __asm__("d_09cd8ef0");
extern const char *const names_0835819c[] __asm__("d_09492914");
extern const char c09492648_0835819c[] __asm__("s_09492648");
extern const char c09492648_0835819c[] __asm__("s_09492648");
extern const char c09492730_0835819c[] __asm__("s_09492730");
extern const char c094926bc_0835819c[] __asm__("s_094926bc");
extern const char c094926d4_0835819c[] __asm__("s_094926d4");
extern const char c094926f0_0835819c[] __asm__("s_094926f0");
extern const char c09492724_0835819c[] __asm__("s_09492724");
extern const char c094926d4_0835819c[] __asm__("s_094926d4");
int f0835801c_0835819c(int, int) __asm__("FUN_0835801c");
void v08357f14_0835819c(int, int) __asm__("FUN_08357f14");
void v08358054_0835819c(int, int) __asm__("FUN_08358054");
class F0835819c {
public:
    char m_p0[4];
    char * m_4;
    char m_p8[4];
    int m_12;
    char m_p16[32];
    int m_48;
    int m_52;
    void trigger(int *a1) __asm__("FUN_0835819c");
};
void F0835819c::trigger(int *a1)
{
    CHBTrace trace(&ti_0835819c);
    trace.info(c094926bc_0835819c, c094926d4_0835819c);
    if (m_48 == 9) {
        hbAssertFailed(866, c09492648_0835819c);
    } else if (m_52) {
        CHBFormatString msg(c094926f0_0835819c, c09492724_0835819c, c094926d4_0835819c);
        hbErrorMsg(869, c09492648_0835819c, msg.c_str());
    } else {
        bool done = false;
        do {
            m_52 = 1;
            bool processed = true;
            if (a1[0] && f0835801c_0835819c((int)this, 6)) {
                trace.info((const char *)(int)k09492694_0835819c, (int)k09492604_0835819c, (int)k094925f8_0835819c, (int)k094925c0_0835819c);
                v08358054_0835819c((int)this, 6);
                (*(void (**)(char *, const int &))(*(char **)m_4 + 28))(m_4, 1);
                v08357f14_0835819c((int)this, 5);
                m_12 = 5;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09492730_0835819c, names_0835819c[m_48]);
            m_52 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k094925c0_08358308[] __asm__("s_094925c0");
extern const char k094925f8_08358308[] __asm__("s_094925f8");
extern const char k09492694_08358308[] __asm__("s_09492694");
extern const CHBTraceInfo ti_08358308 __asm__("d_09cd8ef0");
extern const char *const names_08358308[] __asm__("d_09492914");
extern const char c09492648_08358308[] __asm__("s_09492648");
extern const char c09492648_08358308[] __asm__("s_09492648");
extern const char c09492730_08358308[] __asm__("s_09492730");
extern const char c094926bc_08358308[] __asm__("s_094926bc");
extern const char c0949274c_08358308[] __asm__("s_0949274c");
extern const char c094926f0_08358308[] __asm__("s_094926f0");
extern const char c09492724_08358308[] __asm__("s_09492724");
extern const char c0949274c_08358308[] __asm__("s_0949274c");
int f0835801c_08358308(int, int) __asm__("FUN_0835801c");
class F08358308 {
public:
    char m_p0[4];
    char * m_4;
    char m_p8[40];
    int m_48;
    int m_52;
    void trigger() __asm__("FUN_08358308");
};
void F08358308::trigger()
{
    CHBTrace trace(&ti_08358308);
    trace.info(c094926bc_08358308, c0949274c_08358308);
    if (m_48 == 9) {
        hbAssertFailed(814, c09492648_08358308);
    } else if (m_52) {
        CHBFormatString msg(c094926f0_08358308, c09492724_08358308, c0949274c_08358308);
        hbErrorMsg(817, c09492648_08358308, msg.c_str());
    } else {
        bool done = false;
        do {
            m_52 = 1;
            bool processed = true;
            if (f0835801c_08358308((int)this, 5)) {
                trace.info((const char *)(int)k09492694_08358308, (int)k094925f8_08358308, (int)k094925f8_08358308, (int)k094925c0_08358308);
                (*(void (**)(char *, const int &))(*(char **)m_4 + 28))(m_4, 0);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09492730_08358308, names_08358308[m_48]);
            m_52 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k094925c0_08358444[] __asm__("s_094925c0");
extern const char k094925cc_08358444[] __asm__("s_094925cc");
extern const char k094925d4_08358444[] __asm__("s_094925d4");
extern const char k094925e8_08358444[] __asm__("s_094925e8");
extern const char k094925f8_08358444[] __asm__("s_094925f8");
extern const char k09492604_08358444[] __asm__("s_09492604");
extern const char k09492694_08358444[] __asm__("s_09492694");
extern const CHBTraceInfo ti_08358444 __asm__("d_09cd8ef0");
extern const char *const names_08358444[] __asm__("d_09492914");
extern const char c09492648_08358444[] __asm__("s_09492648");
extern const char c09492648_08358444[] __asm__("s_09492648");
extern const char c09492730_08358444[] __asm__("s_09492730");
extern const char c094926bc_08358444[] __asm__("s_094926bc");
extern const char c09492760_08358444[] __asm__("s_09492760");
extern const char c094926f0_08358444[] __asm__("s_094926f0");
extern const char c09492724_08358444[] __asm__("s_09492724");
extern const char c09492760_08358444[] __asm__("s_09492760");
int f0835801c_08358444(int, int) __asm__("FUN_0835801c");
void v08357f14_08358444(int, int) __asm__("FUN_08357f14");
void v08358054_08358444(int, int) __asm__("FUN_08358054");
class F08358444 {
public:
    char m_p0[4];
    char * m_4;
    char m_p8[4];
    int m_12;
    char m_p16[32];
    int m_48;
    int m_52;
    void trigger() __asm__("FUN_08358444");
};
void F08358444::trigger()
{
    CHBTrace trace(&ti_08358444);
    trace.info(c094926bc_08358444, c09492760_08358444);
    if (m_48 == 9) {
        hbAssertFailed(702, c09492648_08358444);
    } else if (m_52) {
        CHBFormatString msg(c094926f0_08358444, c09492724_08358444, c09492760_08358444);
        hbErrorMsg(705, c09492648_08358444, msg.c_str());
    } else {
        bool done = false;
        do {
            m_52 = 1;
            bool processed = true;
            if (f0835801c_08358444((int)this, 6)) {
                trace.info((const char *)(int)k09492694_08358444, (int)k09492604_08358444, (int)k094925e8_08358444, (int)k094925c0_08358444);
                v08358054_08358444((int)this, 6);
                (*(void (**)(char *))(*(char **)m_4 + 12))(m_4);
                v08357f14_08358444((int)this, 4);
                m_12 = 4;
            } else if (f0835801c_08358444((int)this, 5)) {
                trace.info((const char *)(int)k09492694_08358444, (int)k094925f8_08358444, (int)k094925e8_08358444, (int)k094925c0_08358444);
                v08358054_08358444((int)this, 5);
                (*(void (**)(char *))(*(char **)m_4 + 12))(m_4);
                v08357f14_08358444((int)this, 4);
                m_12 = 4;
            } else if (f0835801c_08358444((int)this, 4)) {
                trace.info((const char *)(int)k09492694_08358444, (int)k094925e8_08358444, (int)k094925e8_08358444, (int)k094925c0_08358444);
                (*(void (**)(char *))(*(char **)m_4 + 12))(m_4);
            } else if (f0835801c_08358444((int)this, 3)) {
                trace.info((const char *)(int)k09492694_08358444, (int)k094925d4_08358444, (int)k094925cc_08358444, (int)k094925c0_08358444);
                v08358054_08358444((int)this, 3);
                (*(void (**)(char *))(*(char **)m_4 + 12))(m_4);
                v08357f14_08358444((int)this, 2);
                m_12 = 2;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09492730_08358444, names_08358444[m_48]);
            m_52 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k094925c0_08358648[] __asm__("s_094925c0");
extern const char k094925f8_08358648[] __asm__("s_094925f8");
extern const char k09492604_08358648[] __asm__("s_09492604");
extern const char k09492694_08358648[] __asm__("s_09492694");
extern const CHBTraceInfo ti_08358648 __asm__("d_09cd8ef0");
extern const char *const names_08358648[] __asm__("d_09492914");
extern const char c09492648_08358648[] __asm__("s_09492648");
extern const char c09492648_08358648[] __asm__("s_09492648");
extern const char c09492730_08358648[] __asm__("s_09492730");
extern const char c094926bc_08358648[] __asm__("s_094926bc");
extern const char c09492778_08358648[] __asm__("s_09492778");
extern const char c094926f0_08358648[] __asm__("s_094926f0");
extern const char c09492724_08358648[] __asm__("s_09492724");
extern const char c09492778_08358648[] __asm__("s_09492778");
int f0835801c_08358648(int, int) __asm__("FUN_0835801c");
void v08357f14_08358648(int, int) __asm__("FUN_08357f14");
void v08358054_08358648(int, int) __asm__("FUN_08358054");
class F08358648 {
public:
    char m_p0[4];
    char * m_4;
    char m_p8[4];
    int m_12;
    char m_p16[32];
    int m_48;
    int m_52;
    void trigger() __asm__("FUN_08358648");
};
void F08358648::trigger()
{
    CHBTrace trace(&ti_08358648);
    trace.info(c094926bc_08358648, c09492778_08358648);
    if (m_48 == 9) {
        hbAssertFailed(645, c09492648_08358648);
    } else if (m_52) {
        CHBFormatString msg(c094926f0_08358648, c09492724_08358648, c09492778_08358648);
        hbErrorMsg(648, c09492648_08358648, msg.c_str());
    } else {
        bool done = false;
        do {
            m_52 = 1;
            bool processed = true;
            if (f0835801c_08358648((int)this, 5)) {
                trace.info((const char *)(int)k09492694_08358648, (int)k094925f8_08358648, (int)k09492604_08358648, (int)k094925c0_08358648);
                v08358054_08358648((int)this, 5);
                (*(void (**)(char *))(*(char **)m_4 + 8))(m_4);
                v08357f14_08358648((int)this, 6);
                m_12 = 6;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09492730_08358648, names_08358648[m_48]);
            m_52 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k094925c0_0835879c[] __asm__("s_094925c0");
extern const char k094925e8_0835879c[] __asm__("s_094925e8");
extern const char k094925f8_0835879c[] __asm__("s_094925f8");
extern const char k09492604_0835879c[] __asm__("s_09492604");
extern const char k09492694_0835879c[] __asm__("s_09492694");
extern const CHBTraceInfo ti_0835879c __asm__("d_09cd8ef0");
extern const char *const names_0835879c[] __asm__("d_09492914");
extern const char c09492648_0835879c[] __asm__("s_09492648");
extern const char c09492648_0835879c[] __asm__("s_09492648");
extern const char c09492730_0835879c[] __asm__("s_09492730");
extern const char c094926bc_0835879c[] __asm__("s_094926bc");
extern const char c09492794_0835879c[] __asm__("s_09492794");
extern const char c094926f0_0835879c[] __asm__("s_094926f0");
extern const char c09492724_0835879c[] __asm__("s_09492724");
extern const char c09492794_0835879c[] __asm__("s_09492794");
int f0835801c_0835879c(int, int) __asm__("FUN_0835801c");
void v08357f14_0835879c(int, int) __asm__("FUN_08357f14");
void v08358054_0835879c(int, int) __asm__("FUN_08358054");
class F0835879c {
public:
    char m_p0[4];
    char * m_4;
    char m_p8[4];
    int m_12;
    char m_p16[32];
    int m_48;
    int m_52;
    void trigger(int *a1) __asm__("FUN_0835879c");
};
void F0835879c::trigger(int *a1)
{
    CHBTrace trace(&ti_0835879c);
    trace.info(c094926bc_0835879c, c09492794_0835879c);
    if (m_48 == 9) {
        hbAssertFailed(566, c09492648_0835879c);
    } else if (m_52) {
        CHBFormatString msg(c094926f0_0835879c, c09492724_0835879c, c09492794_0835879c);
        hbErrorMsg(569, c09492648_0835879c, msg.c_str());
    } else {
        bool done = false;
        do {
            m_52 = 1;
            bool processed = true;
            if (a1[0] && f0835801c_0835879c((int)this, 4)) {
                trace.info((const char *)(int)k09492694_0835879c, (int)k094925e8_0835879c, (int)k094925f8_0835879c, (int)k094925c0_0835879c);
                v08358054_0835879c((int)this, 4);
                (*(void (**)(char *, const int &))(*(char **)m_4 + 28))(m_4, 0);
                v08357f14_0835879c((int)this, 5);
                m_12 = 5;
            } else if (!a1[0] && f0835801c_0835879c((int)this, 4)) {
                trace.info((const char *)(int)k09492694_0835879c, (int)k094925e8_0835879c, (int)k09492604_0835879c, (int)k094925c0_0835879c);
                v08358054_0835879c((int)this, 4);
                (*(void (**)(char *))(*(char **)m_4 + 8))(m_4);
                v08357f14_0835879c((int)this, 6);
                m_12 = 6;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09492730_0835879c, names_0835879c[m_48]);
            m_52 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k094925c0_0835894c[] __asm__("s_094925c0");
extern const char k094925d4_0835894c[] __asm__("s_094925d4");
extern const char k094925e8_0835894c[] __asm__("s_094925e8");
extern const char k09492694_0835894c[] __asm__("s_09492694");
extern const CHBTraceInfo ti_0835894c __asm__("d_09cd8ef0");
extern const char *const names_0835894c[] __asm__("d_09492914");
extern const char c09492648_0835894c[] __asm__("s_09492648");
extern const char c09492648_0835894c[] __asm__("s_09492648");
extern const char c09492730_0835894c[] __asm__("s_09492730");
extern const char c094926bc_0835894c[] __asm__("s_094926bc");
extern const char c094927c0_0835894c[] __asm__("s_094927c0");
extern const char c094926f0_0835894c[] __asm__("s_094926f0");
extern const char c09492724_0835894c[] __asm__("s_09492724");
extern const char c094927c0_0835894c[] __asm__("s_094927c0");
int f0835801c_0835894c(int, int) __asm__("FUN_0835801c");
void v08357f14_0835894c(int, int) __asm__("FUN_08357f14");
void v08358054_0835894c(int, int) __asm__("FUN_08358054");
class F0835894c {
public:
    char m_p0[4];
    char * m_4;
    char m_p8[4];
    int m_12;
    char m_p16[32];
    int m_48;
    int m_52;
    void trigger(int a1) __asm__("FUN_0835894c");
};
void F0835894c::trigger(int a1)
{
    CHBTrace trace(&ti_0835894c);
    trace.info(c094926bc_0835894c, c094927c0_0835894c);
    if (m_48 == 9) {
        hbAssertFailed(509, c09492648_0835894c);
    } else if (m_52) {
        CHBFormatString msg(c094926f0_0835894c, c09492724_0835894c, c094927c0_0835894c);
        hbErrorMsg(512, c09492648_0835894c, msg.c_str());
    } else {
        bool done = false;
        do {
            m_52 = 1;
            bool processed = true;
            if (f0835801c_0835894c((int)this, 3)) {
                trace.info((const char *)(int)k09492694_0835894c, (int)k094925d4_0835894c, (int)k094925e8_0835894c, (int)k094925c0_0835894c);
                v08358054_0835894c((int)this, 3);
                (*(void (**)(char *, int))(*(char **)m_4 + 24))(m_4, a1);
                v08357f14_0835894c((int)this, 4);
                m_12 = 4;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09492730_0835894c, names_0835894c[m_48]);
            m_52 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k094925c0_08358aa4[] __asm__("s_094925c0");
extern const char k094925d4_08358aa4[] __asm__("s_094925d4");
extern const char k094925e8_08358aa4[] __asm__("s_094925e8");
extern const char k09492610_08358aa4[] __asm__("s_09492610");
extern const char k09492694_08358aa4[] __asm__("s_09492694");
extern const CHBTraceInfo ti_08358aa4 __asm__("d_09cd8ef0");
extern const char *const names_08358aa4[] __asm__("d_09492914");
extern const char c09492648_08358aa4[] __asm__("s_09492648");
extern const char c09492648_08358aa4[] __asm__("s_09492648");
extern const char c09492730_08358aa4[] __asm__("s_09492730");
extern const char c094926bc_08358aa4[] __asm__("s_094926bc");
extern const char c094927f0_08358aa4[] __asm__("s_094927f0");
extern const char c094926f0_08358aa4[] __asm__("s_094926f0");
extern const char c09492724_08358aa4[] __asm__("s_09492724");
extern const char c094927f0_08358aa4[] __asm__("s_094927f0");
int f0835801c_08358aa4(int, int) __asm__("FUN_0835801c");
void v08357f14_08358aa4(int, int) __asm__("FUN_08357f14");
void v08358054_08358aa4(int, int) __asm__("FUN_08358054");
class F08358aa4 {
public:
    char m_p0[4];
    char * m_4;
    char m_p8[4];
    int m_12;
    char m_p16[32];
    int m_48;
    int m_52;
    void trigger(int *a1, int a2) __asm__("FUN_08358aa4");
};
void F08358aa4::trigger(int *a1, int a2)
{
    CHBTrace trace(&ti_08358aa4);
    trace.info(c094926bc_08358aa4, c094927f0_08358aa4);
    if (m_48 == 9) {
        hbAssertFailed(430, c09492648_08358aa4);
    } else if (m_52) {
        CHBFormatString msg(c094926f0_08358aa4, c09492724_08358aa4, c094927f0_08358aa4);
        hbErrorMsg(433, c09492648_08358aa4, msg.c_str());
    } else {
        bool done = false;
        do {
            m_52 = 1;
            bool processed = true;
            if (a1[0] && f0835801c_08358aa4((int)this, 7)) {
                trace.info((const char *)(int)k09492694_08358aa4, (int)k09492610_08358aa4, (int)k094925d4_08358aa4, (int)k094925c0_08358aa4);
                v08358054_08358aa4((int)this, 7);
                (*(void (**)(char *))(*(char **)m_4 + 20))(m_4);
                v08357f14_08358aa4((int)this, 3);
                m_12 = 3;
            } else if (!a1[0] && f0835801c_08358aa4((int)this, 7)) {
                trace.info((const char *)(int)k09492694_08358aa4, (int)k09492610_08358aa4, (int)k094925e8_08358aa4, (int)k094925c0_08358aa4);
                v08358054_08358aa4((int)this, 7);
                (*(void (**)(char *, int))(*(char **)m_4 + 24))(m_4, a2);
                v08357f14_08358aa4((int)this, 4);
                m_12 = 4;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09492730_08358aa4, names_08358aa4[m_48]);
            m_52 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k094925c0_08358c50[] __asm__("s_094925c0");
extern const char k094925cc_08358c50[] __asm__("s_094925cc");
extern const char k094925d4_08358c50[] __asm__("s_094925d4");
extern const char k094925e8_08358c50[] __asm__("s_094925e8");
extern const char k09492610_08358c50[] __asm__("s_09492610");
extern const char k09492694_08358c50[] __asm__("s_09492694");
extern const CHBTraceInfo ti_08358c50 __asm__("d_09cd8ef0");
extern const char *const names_08358c50[] __asm__("d_09492914");
extern const char c09492648_08358c50[] __asm__("s_09492648");
extern const char c09492648_08358c50[] __asm__("s_09492648");
extern const char c09492730_08358c50[] __asm__("s_09492730");
extern const char c094926bc_08358c50[] __asm__("s_094926bc");
extern const char c09492830_08358c50[] __asm__("s_09492830");
extern const char c094926f0_08358c50[] __asm__("s_094926f0");
extern const char c09492724_08358c50[] __asm__("s_09492724");
extern const char c09492830_08358c50[] __asm__("s_09492830");
int f0835801c_08358c50(int, int) __asm__("FUN_0835801c");
void v08357f14_08358c50(int, int) __asm__("FUN_08357f14");
void v08358054_08358c50(int, int) __asm__("FUN_08358054");
class F08358c50 {
public:
    char m_p0[4];
    char * m_4;
    char m_p8[4];
    int m_12;
    char m_p16[32];
    int m_48;
    int m_52;
    void trigger(int *a1, int a2) __asm__("FUN_08358c50");
};
void F08358c50::trigger(int *a1, int a2)
{
    CHBTrace trace(&ti_08358c50);
    trace.info(c094926bc_08358c50, c09492830_08358c50);
    if (m_48 == 9) {
        hbAssertFailed(336, c09492648_08358c50);
    } else if (m_52) {
        CHBFormatString msg(c094926f0_08358c50, c09492724_08358c50, c09492830_08358c50);
        hbErrorMsg(339, c09492648_08358c50, msg.c_str());
    } else {
        bool done = false;
        do {
            m_52 = 1;
            bool processed = true;
            if (!a1[0] && f0835801c_08358c50((int)this, 2)) {
                trace.info((const char *)(int)k09492694_08358c50, (int)k094925cc_08358c50, (int)k094925d4_08358c50, (int)k094925c0_08358c50);
                v08358054_08358c50((int)this, 2);
                (*(void (**)(char *))(*(char **)m_4 + 20))(m_4);
                v08357f14_08358c50((int)this, 3);
                m_12 = 3;
            } else if (f0835801c_08358c50((int)this, 4)) {
                trace.info((const char *)(int)k09492694_08358c50, (int)k094925e8_08358c50, (int)k094925e8_08358c50, (int)k094925c0_08358c50);
                (*(void (**)(char *, int))(*(char **)m_4 + 24))(m_4, a2);
            } else if (a1[0] && f0835801c_08358c50((int)this, 2)) {
                trace.info((const char *)(int)k09492694_08358c50, (int)k094925cc_08358c50, (int)k09492610_08358c50, (int)k094925c0_08358c50);
                v08358054_08358c50((int)this, 2);
                (*(void (**)(char *))(*(char **)m_4 + 16))(m_4);
                v08357f14_08358c50((int)this, 7);
                m_12 = 7;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09492730_08358c50, names_08358c50[m_48]);
            m_52 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k094925c0_08358e30[] __asm__("s_094925c0");
extern const char k094925e8_08358e30[] __asm__("s_094925e8");
extern const char k094925f8_08358e30[] __asm__("s_094925f8");
extern const char k09492604_08358e30[] __asm__("s_09492604");
extern const char k09492694_08358e30[] __asm__("s_09492694");
extern const CHBTraceInfo ti_08358e30 __asm__("d_09cd8ef0");
extern const char *const names_08358e30[] __asm__("d_09492914");
extern const char c09492648_08358e30[] __asm__("s_09492648");
extern const char c09492648_08358e30[] __asm__("s_09492648");
extern const char c09492730_08358e30[] __asm__("s_09492730");
extern const char c094926bc_08358e30[] __asm__("s_094926bc");
extern const char c09492868_08358e30[] __asm__("s_09492868");
extern const char c094926f0_08358e30[] __asm__("s_094926f0");
extern const char c09492724_08358e30[] __asm__("s_09492724");
extern const char c09492868_08358e30[] __asm__("s_09492868");
int f0835801c_08358e30(int, int) __asm__("FUN_0835801c");
class F08358e30 {
public:
    char m_p0[4];
    char * m_4;
    char m_p8[40];
    int m_48;
    int m_52;
    void trigger() __asm__("FUN_08358e30");
};
void F08358e30::trigger()
{
    CHBTrace trace(&ti_08358e30);
    trace.info(c094926bc_08358e30, c09492868_08358e30);
    if (m_48 == 9) {
        hbAssertFailed(254, c09492648_08358e30);
    } else if (m_52) {
        CHBFormatString msg(c094926f0_08358e30, c09492724_08358e30, c09492868_08358e30);
        hbErrorMsg(257, c09492648_08358e30, msg.c_str());
    } else {
        bool done = false;
        do {
            m_52 = 1;
            bool processed = true;
            if (f0835801c_08358e30((int)this, 4)) {
                trace.info((const char *)(int)k09492694_08358e30, (int)k094925e8_08358e30, (int)k094925e8_08358e30, (int)k094925c0_08358e30);
                (*(void (**)(char *))(*(char **)m_4 + 32))(m_4);
            } else if (f0835801c_08358e30((int)this, 6)) {
                trace.info((const char *)(int)k09492694_08358e30, (int)k09492604_08358e30, (int)k09492604_08358e30, (int)k094925c0_08358e30);
                (*(void (**)(char *))(*(char **)m_4 + 32))(m_4);
            } else if (f0835801c_08358e30((int)this, 5)) {
                trace.info((const char *)(int)k09492694_08358e30, (int)k094925f8_08358e30, (int)k094925f8_08358e30, (int)k094925c0_08358e30);
                (*(void (**)(char *))(*(char **)m_4 + 32))(m_4);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09492730_08358e30, names_08358e30[m_48]);
            m_52 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k094925b4_08358fc0[] __asm__("s_094925b4");
extern const char k094925c0_08358fc0[] __asm__("s_094925c0");
extern const char k09492620_08358fc0[] __asm__("s_09492620");
extern const char k09492694_08358fc0[] __asm__("s_09492694");
extern const CHBTraceInfo ti_08358fc0 __asm__("d_09cd8ef0");
extern const char *const names_08358fc0[] __asm__("d_09492914");
extern const char c09492648_08358fc0[] __asm__("s_09492648");
extern const char c09492648_08358fc0[] __asm__("s_09492648");
extern const char c09492730_08358fc0[] __asm__("s_09492730");
extern const char c094926bc_08358fc0[] __asm__("s_094926bc");
extern const char c0949288c_08358fc0[] __asm__("s_0949288c");
extern const char c094926f0_08358fc0[] __asm__("s_094926f0");
extern const char c09492724_08358fc0[] __asm__("s_09492724");
extern const char c0949288c_08358fc0[] __asm__("s_0949288c");
int f0835801c_08358fc0(int, int) __asm__("FUN_0835801c");
void v08357f14_08358fc0(int, int) __asm__("FUN_08357f14");
void v08358054_08358fc0(int, int) __asm__("FUN_08358054");
class F08358fc0 {
public:
    char m_p0[4];
    char * m_4;
    int m_8;
    char m_p12[36];
    int m_48;
    int m_52;
    void trigger() __asm__("FUN_08358fc0");
};
void F08358fc0::trigger()
{
    CHBTrace trace(&ti_08358fc0);
    trace.info(c094926bc_08358fc0, c0949288c_08358fc0);
    if (m_48 == 9) {
        hbAssertFailed(197, c09492648_08358fc0);
    } else if (m_52) {
        CHBFormatString msg(c094926f0_08358fc0, c09492724_08358fc0, c0949288c_08358fc0);
        hbErrorMsg(200, c09492648_08358fc0, msg.c_str());
    } else {
        bool done = false;
        do {
            m_52 = 1;
            bool processed = true;
            if (f0835801c_08358fc0((int)this, 1)) {
                trace.info((const char *)(int)k09492694_08358fc0, (int)k094925c0_08358fc0, (int)k09492620_08358fc0, (int)k094925b4_08358fc0);
                v08358054_08358fc0((int)this, 1);
                (*(void (**)(char *))(*(char **)m_4 + 12))(m_4);
                v08357f14_08358fc0((int)this, 8);
                m_8 = 8;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09492730_08358fc0, names_08358fc0[m_48]);
            m_52 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k094f13a4_083bd9d0[] __asm__("s_094f13a4");
extern const char k094f13b0_083bd9d0[] __asm__("s_094f13b0");
extern const char k094f13c8_083bd9d0[] __asm__("s_094f13c8");
extern const char k094f1460_083bd9d0[] __asm__("s_094f1460");
extern const CHBTraceInfo ti_083bd9d0 __asm__("d_09cd9a2c");
extern const char *const names_083bd9d0[] __asm__("d_094f1650");
extern const char c094f13fc_083bd9d0[] __asm__("s_094f13fc");
extern const char c094f13fc_083bd9d0[] __asm__("s_094f13fc");
extern const char c094f1510_083bd9d0[] __asm__("s_094f1510");
extern const char c094f1488_083bd9d0[] __asm__("s_094f1488");
extern const char c094f14a0_083bd9d0[] __asm__("s_094f14a0");
extern const char c094f14c4_083bd9d0[] __asm__("s_094f14c4");
extern const char c094f14f8_083bd9d0[] __asm__("s_094f14f8");
extern const char c094f14a0_083bd9d0[] __asm__("s_094f14a0");
int f083bd8d0_083bd9d0(int, int) __asm__("FUN_083bd8d0");
void v083bd7c8_083bd9d0(int, int) __asm__("FUN_083bd7c8");
void v083bd908_083bd9d0(int, int) __asm__("FUN_083bd908");
class F083bd9d0 {
public:
    char m_p0[4];
    char * m_4;
    char m_p8[8];
    int m_16;
    char m_p20[12];
    int m_32;
    int m_36;
    void trigger(int a1) __asm__("FUN_083bd9d0");
};
void F083bd9d0::trigger(int a1)
{
    CHBTrace trace(&ti_083bd9d0);
    trace.info(c094f1488_083bd9d0, c094f14a0_083bd9d0);
    if (m_32 == 5) {
        hbAssertFailed(399, c094f13fc_083bd9d0);
    } else if (m_36) {
        CHBFormatString msg(c094f14c4_083bd9d0, c094f14f8_083bd9d0, c094f14a0_083bd9d0);
        hbErrorMsg(402, c094f13fc_083bd9d0, msg.c_str());
    } else {
        bool done = false;
        do {
            m_36 = 1;
            bool processed = true;
            if (f083bd8d0_083bd9d0((int)this, 3)) {
                trace.info((const char *)(int)k094f1460_083bd9d0, (int)k094f13b0_083bd9d0, (int)k094f13c8_083bd9d0, (int)k094f13a4_083bd9d0);
                v083bd908_083bd9d0((int)this, 3);
                (*(void (**)(char *, int))(*(char **)m_4 + 20))(m_4, a1);
                v083bd7c8_083bd9d0((int)this, 4);
                m_16 = 4;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c094f1510_083bd9d0, names_083bd9d0[m_32]);
            m_36 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k094f13a4_083bdb28[] __asm__("s_094f13a4");
extern const char k094f13b0_083bdb28[] __asm__("s_094f13b0");
extern const char k094f13c8_083bdb28[] __asm__("s_094f13c8");
extern const char k094f1460_083bdb28[] __asm__("s_094f1460");
extern const CHBTraceInfo ti_083bdb28 __asm__("d_09cd9a2c");
extern const char *const names_083bdb28[] __asm__("d_094f1650");
extern const char c094f13fc_083bdb28[] __asm__("s_094f13fc");
extern const char c094f13fc_083bdb28[] __asm__("s_094f13fc");
extern const char c094f1510_083bdb28[] __asm__("s_094f1510");
extern const char c094f1488_083bdb28[] __asm__("s_094f1488");
extern const char c094f152c_083bdb28[] __asm__("s_094f152c");
extern const char c094f14c4_083bdb28[] __asm__("s_094f14c4");
extern const char c094f14f8_083bdb28[] __asm__("s_094f14f8");
extern const char c094f152c_083bdb28[] __asm__("s_094f152c");
int f083bd8d0_083bdb28(int, int) __asm__("FUN_083bd8d0");
void v083bd7c8_083bdb28(int, int) __asm__("FUN_083bd7c8");
void v083bd908_083bdb28(int, int) __asm__("FUN_083bd908");
class F083bdb28 {
public:
    char m_p0[4];
    char * m_4;
    char m_p8[8];
    int m_16;
    char m_p20[12];
    int m_32;
    int m_36;
    void trigger(int a1) __asm__("FUN_083bdb28");
};
void F083bdb28::trigger(int a1)
{
    CHBTrace trace(&ti_083bdb28);
    trace.info(c094f1488_083bdb28, c094f152c_083bdb28);
    if (m_32 == 5) {
        hbAssertFailed(342, c094f13fc_083bdb28);
    } else if (m_36) {
        CHBFormatString msg(c094f14c4_083bdb28, c094f14f8_083bdb28, c094f152c_083bdb28);
        hbErrorMsg(345, c094f13fc_083bdb28, msg.c_str());
    } else {
        bool done = false;
        do {
            m_36 = 1;
            bool processed = true;
            if (f083bd8d0_083bdb28((int)this, 4)) {
                trace.info((const char *)(int)k094f1460_083bdb28, (int)k094f13c8_083bdb28, (int)k094f13b0_083bdb28, (int)k094f13a4_083bdb28);
                v083bd908_083bdb28((int)this, 4);
                (*(void (**)(char *, int))(*(char **)m_4 + 16))(m_4, a1);
                v083bd7c8_083bdb28((int)this, 3);
                m_16 = 3;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c094f1510_083bdb28, names_083bdb28[m_32]);
            m_36 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k094f1374_083bdc80[] __asm__("s_094f1374");
extern const char k094f1388_083bdc80[] __asm__("s_094f1388");
extern const char k094f1460_083bdc80[] __asm__("s_094f1460");
extern const CHBTraceInfo ti_083bdc80 __asm__("d_09cd9a2c");
extern const char *const names_083bdc80[] __asm__("d_094f1650");
extern const char c094f13fc_083bdc80[] __asm__("s_094f13fc");
extern const char c094f13fc_083bdc80[] __asm__("s_094f13fc");
extern const char c094f1510_083bdc80[] __asm__("s_094f1510");
extern const char c094f1488_083bdc80[] __asm__("s_094f1488");
extern const char c094f1554_083bdc80[] __asm__("s_094f1554");
extern const char c094f14c4_083bdc80[] __asm__("s_094f14c4");
extern const char c094f14f8_083bdc80[] __asm__("s_094f14f8");
extern const char c094f1554_083bdc80[] __asm__("s_094f1554");
int f083bd8d0_083bdc80(int, int) __asm__("FUN_083bd8d0");
class F083bdc80 {
public:
    char m_p0[4];
    char * m_4;
    char m_p8[24];
    int m_32;
    int m_36;
    void trigger() __asm__("FUN_083bdc80");
};
void F083bdc80::trigger()
{
    CHBTrace trace(&ti_083bdc80);
    trace.info(c094f1488_083bdc80, c094f1554_083bdc80);
    if (m_32 == 5) {
        hbAssertFailed(290, c094f13fc_083bdc80);
    } else if (m_36) {
        CHBFormatString msg(c094f14c4_083bdc80, c094f14f8_083bdc80, c094f1554_083bdc80);
        hbErrorMsg(293, c094f13fc_083bdc80, msg.c_str());
    } else {
        bool done = false;
        do {
            m_36 = 1;
            bool processed = true;
            if (f083bd8d0_083bdc80((int)this, 1)) {
                trace.info((const char *)(int)k094f1460_083bdc80, (int)k094f1388_083bdc80, (int)k094f1388_083bdc80, (int)k094f1374_083bdc80);
                (*(void (**)(char *, const int &))(*(char **)m_4 + 12))(m_4, 2);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c094f1510_083bdc80, names_083bdc80[m_32]);
            m_36 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k094f1374_083bddbc[] __asm__("s_094f1374");
extern const char k094f1388_083bddbc[] __asm__("s_094f1388");
extern const char k094f1460_083bddbc[] __asm__("s_094f1460");
extern const CHBTraceInfo ti_083bddbc __asm__("d_09cd9a2c");
extern const char *const names_083bddbc[] __asm__("d_094f1650");
extern const char c094f13fc_083bddbc[] __asm__("s_094f13fc");
extern const char c094f13fc_083bddbc[] __asm__("s_094f13fc");
extern const char c094f1510_083bddbc[] __asm__("s_094f1510");
extern const char c094f1488_083bddbc[] __asm__("s_094f1488");
extern const char c094f156c_083bddbc[] __asm__("s_094f156c");
extern const char c094f14c4_083bddbc[] __asm__("s_094f14c4");
extern const char c094f14f8_083bddbc[] __asm__("s_094f14f8");
extern const char c094f156c_083bddbc[] __asm__("s_094f156c");
int f083bd8d0_083bddbc(int, int) __asm__("FUN_083bd8d0");
class F083bddbc {
public:
    char m_p0[4];
    char * m_4;
    char m_p8[24];
    int m_32;
    int m_36;
    void trigger() __asm__("FUN_083bddbc");
};
void F083bddbc::trigger()
{
    CHBTrace trace(&ti_083bddbc);
    trace.info(c094f1488_083bddbc, c094f156c_083bddbc);
    if (m_32 == 5) {
        hbAssertFailed(238, c094f13fc_083bddbc);
    } else if (m_36) {
        CHBFormatString msg(c094f14c4_083bddbc, c094f14f8_083bddbc, c094f156c_083bddbc);
        hbErrorMsg(241, c094f13fc_083bddbc, msg.c_str());
    } else {
        bool done = false;
        do {
            m_36 = 1;
            bool processed = true;
            if (f083bd8d0_083bddbc((int)this, 1)) {
                trace.info((const char *)(int)k094f1460_083bddbc, (int)k094f1388_083bddbc, (int)k094f1388_083bddbc, (int)k094f1374_083bddbc);
                (*(void (**)(char *, const int &))(*(char **)m_4 + 12))(m_4, 1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c094f1510_083bddbc, names_083bddbc[m_32]);
            m_36 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k094f1374_083bdefc[] __asm__("s_094f1374");
extern const char k094f1388_083bdefc[] __asm__("s_094f1388");
extern const char k094f1460_083bdefc[] __asm__("s_094f1460");
extern const CHBTraceInfo ti_083bdefc __asm__("d_09cd9a2c");
extern const char *const names_083bdefc[] __asm__("d_094f1650");
extern const char c094f13fc_083bdefc[] __asm__("s_094f13fc");
extern const char c094f13fc_083bdefc[] __asm__("s_094f13fc");
extern const char c094f1510_083bdefc[] __asm__("s_094f1510");
extern const char c094f1488_083bdefc[] __asm__("s_094f1488");
extern const char c094f1588_083bdefc[] __asm__("s_094f1588");
extern const char c094f14c4_083bdefc[] __asm__("s_094f14c4");
extern const char c094f14f8_083bdefc[] __asm__("s_094f14f8");
extern const char c094f1588_083bdefc[] __asm__("s_094f1588");
int f083bd8d0_083bdefc(int, int) __asm__("FUN_083bd8d0");
class F083bdefc {
public:
    char m_p0[4];
    char * m_4;
    char m_p8[24];
    int m_32;
    int m_36;
    void trigger() __asm__("FUN_083bdefc");
};
void F083bdefc::trigger()
{
    CHBTrace trace(&ti_083bdefc);
    trace.info(c094f1488_083bdefc, c094f1588_083bdefc);
    if (m_32 == 5) {
        hbAssertFailed(186, c094f13fc_083bdefc);
    } else if (m_36) {
        CHBFormatString msg(c094f14c4_083bdefc, c094f14f8_083bdefc, c094f1588_083bdefc);
        hbErrorMsg(189, c094f13fc_083bdefc, msg.c_str());
    } else {
        bool done = false;
        do {
            m_36 = 1;
            bool processed = true;
            if (f083bd8d0_083bdefc((int)this, 1)) {
                trace.info((const char *)(int)k094f1460_083bdefc, (int)k094f1388_083bdefc, (int)k094f1388_083bdefc, (int)k094f1374_083bdefc);
                (*(void (**)(char *, const int &))(*(char **)m_4 + 12))(m_4, 0);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c094f1510_083bdefc, names_083bdefc[m_32]);
            m_36 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k094f1374_083be038[] __asm__("s_094f1374");
extern const char k094f1388_083be038[] __asm__("s_094f1388");
extern const char k094f1460_083be038[] __asm__("s_094f1460");
extern const CHBTraceInfo ti_083be038 __asm__("d_09cd9a2c");
extern const char *const names_083be038[] __asm__("d_094f1650");
extern const char c094f13fc_083be038[] __asm__("s_094f13fc");
extern const char c094f13fc_083be038[] __asm__("s_094f13fc");
extern const char c094f1510_083be038[] __asm__("s_094f1510");
extern const char c094f1488_083be038[] __asm__("s_094f1488");
extern const char c094f15a0_083be038[] __asm__("s_094f15a0");
extern const char c094f14c4_083be038[] __asm__("s_094f14c4");
extern const char c094f14f8_083be038[] __asm__("s_094f14f8");
extern const char c094f15a0_083be038[] __asm__("s_094f15a0");
int f083bd8d0_083be038(int, int) __asm__("FUN_083bd8d0");
class F083be038 {
public:
    char m_p0[4];
    char * m_4;
    char m_p8[24];
    int m_32;
    int m_36;
    void trigger() __asm__("FUN_083be038");
};
void F083be038::trigger()
{
    CHBTrace trace(&ti_083be038);
    trace.info(c094f1488_083be038, c094f15a0_083be038);
    if (m_32 == 5) {
        hbAssertFailed(134, c094f13fc_083be038);
    } else if (m_36) {
        CHBFormatString msg(c094f14c4_083be038, c094f14f8_083be038, c094f15a0_083be038);
        hbErrorMsg(137, c094f13fc_083be038, msg.c_str());
    } else {
        bool done = false;
        do {
            m_36 = 1;
            bool processed = true;
            if (f083bd8d0_083be038((int)this, 1)) {
                trace.info((const char *)(int)k094f1460_083be038, (int)k094f1388_083be038, (int)k094f1388_083be038, (int)k094f1374_083be038);
                (*(void (**)(char *))(*(char **)m_4 + 8))(m_4);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c094f1510_083be038, names_083be038[m_32]);
            m_36 = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo ti_083cb910 __asm__("d_09cd9e84");
extern const char *const names_083cb910[] __asm__("d_094f6600");
extern const char c094f63b8_083cb910[] __asm__("s_094f63b8");
extern const char c094f63b8_083cb910[] __asm__("s_094f63b8");
extern const char c094f64a0_083cb910[] __asm__("s_094f64a0");
extern const char c094f6434_083cb910[] __asm__("s_094f6434");
extern const char c094f64d4_083cb910[] __asm__("s_094f64d4");
extern const char c094f645c_083cb910[] __asm__("s_094f645c");
extern const char c094f6490_083cb910[] __asm__("s_094f6490");
extern const char c094f64d4_083cb910[] __asm__("s_094f64d4");
int f083cb64c_083cb910(int, int) __asm__("FUN_083cb64c");
void v083cb760_083cb910(int, int, int, int) __asm__("FUN_083cb760");
class F083cb910 {
public:
    char m_p0[52];
    int m_52;
    int m_56;
    void trigger() __asm__("FUN_083cb910");
};
void F083cb910::trigger()
{
    CHBTrace trace(&ti_083cb910);
    trace.info(c094f6434_083cb910, c094f64d4_083cb910);
    if (m_52 == 10) {
        hbAssertFailed(577, c094f63b8_083cb910);
    } else if (m_56) {
        CHBFormatString msg(c094f645c_083cb910, c094f6490_083cb910, c094f64d4_083cb910);
        hbErrorMsg(580, c094f63b8_083cb910, msg.c_str());
    } else {
        bool done = false;
        do {
            m_56 = 1;
            bool processed = true;
            if (f083cb64c_083cb910((int)this, 5)) {
                v083cb760_083cb910((int)this, 0, 5, 8);
            } else if (f083cb64c_083cb910((int)this, 1)) {
                v083cb760_083cb910((int)this, 0, 1, 8);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c094f64a0_083cb910, names_083cb910[m_52]);
            m_56 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k094f62f0_083cba48[] __asm__("s_094f62f0");
extern const char k094f62fc_083cba48[] __asm__("s_094f62fc");
extern const char k094f6380_083cba48[] __asm__("s_094f6380");
extern const char k094f6390_083cba48[] __asm__("s_094f6390");
extern const char k094f640c_083cba48[] __asm__("s_094f640c");
extern const CHBTraceInfo ti_083cba48 __asm__("d_09cd9e84");
extern const char *const names_083cba48[] __asm__("d_094f6600");
extern const char c094f63b8_083cba48[] __asm__("s_094f63b8");
extern const char c094f63b8_083cba48[] __asm__("s_094f63b8");
extern const char c094f64a0_083cba48[] __asm__("s_094f64a0");
extern const char c094f6434_083cba48[] __asm__("s_094f6434");
extern const char c094f64e4_083cba48[] __asm__("s_094f64e4");
extern const char c094f645c_083cba48[] __asm__("s_094f645c");
extern const char c094f6490_083cba48[] __asm__("s_094f6490");
extern const char c094f64e4_083cba48[] __asm__("s_094f64e4");
int f083cb64c_083cba48(int, int) __asm__("FUN_083cb64c");
void v083cb4c8_083cba48(int, int) __asm__("FUN_083cb4c8");
void v083cb684_083cba48(int, int) __asm__("FUN_083cb684");
class F083cba48 {
public:
    char m_p0[4];
    char * m_4;
    int m_8;
    char m_p12[40];
    int m_52;
    int m_56;
    void trigger() __asm__("FUN_083cba48");
};
void F083cba48::trigger()
{
    CHBTrace trace(&ti_083cba48);
    trace.info(c094f6434_083cba48, c094f64e4_083cba48);
    if (m_52 == 10) {
        hbAssertFailed(500, c094f63b8_083cba48);
    } else if (m_56) {
        CHBFormatString msg(c094f645c_083cba48, c094f6490_083cba48, c094f64e4_083cba48);
        hbErrorMsg(503, c094f63b8_083cba48, msg.c_str());
    } else {
        bool done = false;
        do {
            m_56 = 1;
            bool processed = true;
            if (f083cb64c_083cba48((int)this, 8)) {
                trace.info((const char *)(int)k094f640c_083cba48, (int)k094f6380_083cba48, (int)k094f6390_083cba48, (int)k094f62f0_083cba48);
                v083cb684_083cba48((int)this, 8);
                (*(void (**)(char *))(*(char **)m_4 + 28))(m_4);
                v083cb4c8_083cba48((int)this, 9);
                m_8 = 9;
            } else if (f083cb64c_083cba48((int)this, 1)) {
                trace.info((const char *)(int)k094f640c_083cba48, (int)k094f62fc_083cba48, (int)k094f6390_083cba48, (int)k094f62f0_083cba48);
                v083cb684_083cba48((int)this, 1);
                (*(void (**)(char *))(*(char **)m_4 + 28))(m_4);
                v083cb4c8_083cba48((int)this, 9);
                m_8 = 9;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c094f64a0_083cba48, names_083cba48[m_52]);
            m_56 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k094f6340_083cbcfc[] __asm__("s_094f6340");
extern const char k094f6354_083cbcfc[] __asm__("s_094f6354");
extern const char k094f636c_083cbcfc[] __asm__("s_094f636c");
extern const char k094f640c_083cbcfc[] __asm__("s_094f640c");
extern const CHBTraceInfo ti_083cbcfc __asm__("d_09cd9e84");
extern const char *const names_083cbcfc[] __asm__("d_094f6600");
extern const char c094f63b8_083cbcfc[] __asm__("s_094f63b8");
extern const char c094f63b8_083cbcfc[] __asm__("s_094f63b8");
extern const char c094f64a0_083cbcfc[] __asm__("s_094f64a0");
extern const char c094f6434_083cbcfc[] __asm__("s_094f6434");
extern const char c094f650c_083cbcfc[] __asm__("s_094f650c");
extern const char c094f645c_083cbcfc[] __asm__("s_094f645c");
extern const char c094f6490_083cbcfc[] __asm__("s_094f6490");
extern const char c094f650c_083cbcfc[] __asm__("s_094f650c");
int f083cb64c_083cbcfc(int, int) __asm__("FUN_083cb64c");
class F083cbcfc {
public:
    char m_p0[4];
    char * m_4;
    char m_p8[44];
    int m_52;
    int m_56;
    void trigger(int *a1) __asm__("FUN_083cbcfc");
};
void F083cbcfc::trigger(int *a1)
{
    CHBTrace trace(&ti_083cbcfc);
    trace.info(c094f6434_083cbcfc, c094f650c_083cbcfc);
    if (m_52 == 10) {
        hbAssertFailed(347, c094f63b8_083cbcfc);
    } else if (m_56) {
        CHBFormatString msg(c094f645c_083cbcfc, c094f6490_083cbcfc, c094f650c_083cbcfc);
        hbErrorMsg(350, c094f63b8_083cbcfc, msg.c_str());
    } else {
        bool done = false;
        do {
            m_56 = 1;
            bool processed = true;
            if (f083cb64c_083cbcfc((int)this, 6)) {
                trace.info((const char *)(int)k094f640c_083cbcfc, (int)k094f6354_083cbcfc, (int)k094f6354_083cbcfc, (int)k094f6340_083cbcfc);
                (*(void (**)(char *))(*(char **)m_4 + 24))(m_4);
            } else if (a1[0] >= 0 && f083cb64c_083cbcfc((int)this, 7)) {
                trace.info((const char *)(int)k094f640c_083cbcfc, (int)k094f636c_083cbcfc, (int)k094f636c_083cbcfc, (int)k094f6340_083cbcfc);
                (*(void (**)(char *))(*(char **)m_4 + 24))(m_4);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c094f64a0_083cbcfc, names_083cbcfc[m_52]);
            m_56 = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo ti_083cbf88 __asm__("d_09cd9e84");
extern const char *const names_083cbf88[] __asm__("d_094f6600");
extern const char c094f63b8_083cbf88[] __asm__("s_094f63b8");
extern const char c094f63b8_083cbf88[] __asm__("s_094f63b8");
extern const char c094f64a0_083cbf88[] __asm__("s_094f64a0");
extern const char c094f6434_083cbf88[] __asm__("s_094f6434");
extern const char c094f655c_083cbf88[] __asm__("s_094f655c");
extern const char c094f645c_083cbf88[] __asm__("s_094f645c");
extern const char c094f6490_083cbf88[] __asm__("s_094f6490");
extern const char c094f655c_083cbf88[] __asm__("s_094f655c");
int f083cb64c_083cbf88(int, int) __asm__("FUN_083cb64c");
void v083cb760_083cbf88(int, int, int, int) __asm__("FUN_083cb760");
class F083cbf88 {
public:
    char m_p0[52];
    int m_52;
    int m_56;
    void trigger(int *a1) __asm__("FUN_083cbf88");
};
void F083cbf88::trigger(int *a1)
{
    CHBTrace trace(&ti_083cbf88);
    trace.info(c094f6434_083cbf88, c094f655c_083cbf88);
    if (m_52 == 10) {
        hbAssertFailed(201, c094f63b8_083cbf88);
    } else if (m_56) {
        CHBFormatString msg(c094f645c_083cbf88, c094f6490_083cbf88, c094f655c_083cbf88);
        hbErrorMsg(204, c094f63b8_083cbf88, msg.c_str());
    } else {
        bool done = false;
        do {
            m_56 = 1;
            bool processed = true;
            if (a1[10] && f083cb64c_083cbf88((int)this, 4)) {
                v083cb760_083cbf88((int)this, 1, 4, 2);
            } else if (!a1[10] && f083cb64c_083cbf88((int)this, 4)) {
                v083cb760_083cbf88((int)this, 1, 4, 3);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c094f64a0_083cbf88, names_083cbf88[m_52]);
            m_56 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k094f8ec8_083d4e18[] __asm__("s_094f8ec8");
extern const char k094f8edc_083d4e18[] __asm__("s_094f8edc");
extern const char k094f8f10_083d4e18[] __asm__("s_094f8f10");
extern const char k094f8ff8_083d4e18[] __asm__("s_094f8ff8");
extern const CHBTraceInfo ti_083d4e18 __asm__("d_09cda0d8");
extern const char *const names_083d4e18[] __asm__("d_094f927c");
extern const char c094f8f88_083d4e18[] __asm__("s_094f8f88");
extern const char c094f8f88_083d4e18[] __asm__("s_094f8f88");
extern const char c094f90b8_083d4e18[] __asm__("s_094f90b8");
extern const char c094f9134_083d4e18[] __asm__("s_094f9134");
extern const char c094f914c_083d4e18[] __asm__("s_094f914c");
extern const char c094f9070_083d4e18[] __asm__("s_094f9070");
extern const char c094f90a4_083d4e18[] __asm__("s_094f90a4");
extern const char c094f914c_083d4e18[] __asm__("s_094f914c");
int f083d49ec_083d4e18(int, int) __asm__("FUN_083d49ec");
void v083d4834_083d4e18(int, int) __asm__("FUN_083d4834");
void v083d4a28_083d4e18(int, int) __asm__("FUN_083d4a28");
class F083d4e18 {
public:
    char m_p0[16];
    char * m_16;
    int m_20;
    char m_p24[40];
    int m_64;
    int m_68;
    void trigger() __asm__("FUN_083d4e18");
};
void F083d4e18::trigger()
{
    CHBTrace trace(&ti_083d4e18);
    trace.info(c094f9134_083d4e18, c094f914c_083d4e18);
    if (m_64 == 10) {
        hbAssertFailed(663, c094f8f88_083d4e18);
    } else if (m_68) {
        CHBFormatString msg(c094f9070_083d4e18, c094f90a4_083d4e18, c094f914c_083d4e18);
        hbErrorMsg(666, c094f8f88_083d4e18, msg.c_str());
    } else {
        bool done = false;
        do {
            m_68 = 1;
            bool processed = true;
            if (f083d49ec_083d4e18((int)this, 4)) {
                trace.info((const char *)(int)k094f8ff8_083d4e18, (int)k094f8f10_083d4e18, (int)k094f8edc_083d4e18, (int)k094f8ec8_083d4e18);
                v083d4a28_083d4e18((int)this, 4);
                (*(void (**)(char *))(*(char **)m_16 + 8))(m_16);
                v083d4834_083d4e18((int)this, 1);
                m_20 = 1;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c094f90b8_083d4e18, names_083d4e18[m_64]);
            m_68 = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo ti_083d50a4 __asm__("d_09cda0d8");
extern const char *const names_083d50a4[] __asm__("d_094f927c");
extern const char c094f8f88_083d50a4[] __asm__("s_094f8f88");
extern const char c094f8f88_083d50a4[] __asm__("s_094f8f88");
extern const char c094f90b8_083d50a4[] __asm__("s_094f90b8");
extern const char c094f9134_083d50a4[] __asm__("s_094f9134");
extern const char c094f9178_083d50a4[] __asm__("s_094f9178");
extern const char c094f9070_083d50a4[] __asm__("s_094f9070");
extern const char c094f90a4_083d50a4[] __asm__("s_094f90a4");
extern const char c094f9178_083d50a4[] __asm__("s_094f9178");
int f083d49ec_083d50a4(int, int) __asm__("FUN_083d49ec");
void v083d4ac8_083d50a4(int, int, int, int) __asm__("FUN_083d4ac8");
class F083d50a4 {
public:
    char m_p0[64];
    int m_64;
    int m_68;
    void trigger(int *a1) __asm__("FUN_083d50a4");
};
void F083d50a4::trigger(int *a1)
{
    CHBTrace trace(&ti_083d50a4);
    trace.info(c094f9134_083d50a4, c094f9178_083d50a4);
    if (m_64 == 10) {
        hbAssertFailed(554, c094f8f88_083d50a4);
    } else if (m_68) {
        CHBFormatString msg(c094f9070_083d50a4, c094f90a4_083d50a4, c094f9178_083d50a4);
        hbErrorMsg(557, c094f8f88_083d50a4, msg.c_str());
    } else {
        bool done = false;
        do {
            m_68 = 1;
            bool processed = true;
            if (a1[0] && f083d49ec_083d50a4((int)this, 2)) {
                v083d4ac8_083d50a4((int)this, 0, 2, 3);
            } else if (!a1[0] && f083d49ec_083d50a4((int)this, 2)) {
                v083d4ac8_083d50a4((int)this, 0, 2, 7);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c094f90b8_083d50a4, names_083d50a4[m_64]);
            m_68 = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo ti_083d51fc __asm__("d_09cda0d8");
extern const char *const names_083d51fc[] __asm__("d_094f927c");
extern const char c094f8f88_083d51fc[] __asm__("s_094f8f88");
extern const char c094f8f88_083d51fc[] __asm__("s_094f8f88");
extern const char c094f90b8_083d51fc[] __asm__("s_094f90b8");
extern const char c094f9134_083d51fc[] __asm__("s_094f9134");
extern const char c094f9198_083d51fc[] __asm__("s_094f9198");
extern const char c094f9070_083d51fc[] __asm__("s_094f9070");
extern const char c094f90a4_083d51fc[] __asm__("s_094f90a4");
extern const char c094f9198_083d51fc[] __asm__("s_094f9198");
int f083d49ec_083d51fc(int, int) __asm__("FUN_083d49ec");
void v083d4ac8_083d51fc(int, int, int, int) __asm__("FUN_083d4ac8");
class F083d51fc {
public:
    char m_p0[64];
    int m_64;
    int m_68;
    int m_72;
    void trigger() __asm__("FUN_083d51fc");
};
void F083d51fc::trigger()
{
    CHBTrace trace(&ti_083d51fc);
    trace.info(c094f9134_083d51fc, c094f9198_083d51fc);
    if (m_64 == 10) {
        hbAssertFailed(493, c094f8f88_083d51fc);
    } else if (m_68) {
        CHBFormatString msg(c094f9070_083d51fc, c094f90a4_083d51fc, c094f9198_083d51fc);
        hbErrorMsg(496, c094f8f88_083d51fc, msg.c_str());
    } else {
        bool done = false;
        do {
            m_68 = 1;
            bool processed = true;
            if (m_72 != 1 && f083d49ec_083d51fc((int)this, 6)) {
                v083d4ac8_083d51fc((int)this, 0, 6, 5);
            } else if (m_72 == 1 && f083d49ec_083d51fc((int)this, 6)) {
                v083d4ac8_083d51fc((int)this, 0, 6, 9);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c094f90b8_083d51fc, names_083d51fc[m_64]);
            m_68 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k094f8ec8_083d5350[] __asm__("s_094f8ec8");
extern const char k094f8edc_083d5350[] __asm__("s_094f8edc");
extern const char k094f8eec_083d5350[] __asm__("s_094f8eec");
extern const char k094f8f00_083d5350[] __asm__("s_094f8f00");
extern const char k094f8f3c_083d5350[] __asm__("s_094f8f3c");
extern const char k094f8f4c_083d5350[] __asm__("s_094f8f4c");
extern const char k094f8f58_083d5350[] __asm__("s_094f8f58");
extern const char k094f8ff8_083d5350[] __asm__("s_094f8ff8");
extern const CHBTraceInfo ti_083d5350 __asm__("d_09cda0d8");
extern const char *const names_083d5350[] __asm__("d_094f927c");
extern const char c094f8f88_083d5350[] __asm__("s_094f8f88");
extern const char c094f8f88_083d5350[] __asm__("s_094f8f88");
extern const char c094f90b8_083d5350[] __asm__("s_094f90b8");
extern const char c094f9134_083d5350[] __asm__("s_094f9134");
extern const char c094f91ac_083d5350[] __asm__("s_094f91ac");
extern const char c094f9070_083d5350[] __asm__("s_094f9070");
extern const char c094f90a4_083d5350[] __asm__("s_094f90a4");
extern const char c094f91ac_083d5350[] __asm__("s_094f91ac");
int f083d49ec_083d5350(int, int) __asm__("FUN_083d49ec");
void v083d4834_083d5350(int, int) __asm__("FUN_083d4834");
void v083d4a28_083d5350(int, int) __asm__("FUN_083d4a28");
void v083d4ac8_083d5350(int, int, int, int) __asm__("FUN_083d4ac8");
class F083d5350 {
public:
    char m_p0[16];
    char * m_16;
    int m_20;
    char m_p24[40];
    int m_64;
    int m_68;
    void trigger(int *a1) __asm__("FUN_083d5350");
};
void F083d5350::trigger(int *a1)
{
    CHBTrace trace(&ti_083d5350);
    trace.info(c094f9134_083d5350, c094f91ac_083d5350);
    if (m_64 == 10) {
        hbAssertFailed(318, c094f8f88_083d5350);
    } else if (m_68) {
        CHBFormatString msg(c094f9070_083d5350, c094f90a4_083d5350, c094f91ac_083d5350);
        hbErrorMsg(321, c094f8f88_083d5350, msg.c_str());
    } else {
        bool done = false;
        do {
            m_68 = 1;
            bool processed = true;
            if (f083d49ec_083d5350((int)this, 3)) {
                trace.info((const char *)(int)k094f8ff8_083d5350, (int)k094f8f00_083d5350, (int)k094f8f3c_083d5350, (int)k094f8ec8_083d5350);
                v083d4a28_083d5350((int)this, 3);
                (*(void (**)(char *, int))(*(char **)m_16 + 12))(m_16, (int)a1);
                v083d4834_083d5350((int)this, 6);
                m_20 = 6;
            } else if (f083d49ec_083d5350((int)this, 7)) {
                trace.info((const char *)(int)k094f8ff8_083d5350, (int)k094f8f4c_083d5350, (int)k094f8f3c_083d5350, (int)k094f8ec8_083d5350);
                v083d4a28_083d5350((int)this, 7);
                (*(void (**)(char *, int))(*(char **)m_16 + 12))(m_16, (int)a1);
                v083d4834_083d5350((int)this, 6);
                m_20 = 6;
            } else if (!a1[0] && f083d49ec_083d5350((int)this, 4)) {
                v083d4ac8_083d5350((int)this, 0, 4, 9);
            } else if (!a1[0] && f083d49ec_083d5350((int)this, 5)) {
                v083d4ac8_083d5350((int)this, 0, 5, 9);
            } else if (a1[0] && f083d49ec_083d5350((int)this, 4)) {
                v083d4ac8_083d5350((int)this, 0, 4, 5);
            } else if (a1[0] && f083d49ec_083d5350((int)this, 8)) {
                trace.info((const char *)(int)k094f8ff8_083d5350, (int)k094f8f58_083d5350, (int)k094f8edc_083d5350, (int)k094f8ec8_083d5350);
                v083d4a28_083d5350((int)this, 8);
                (*(void (**)(char *))(*(char **)m_16 + 16))(m_16);
                v083d4834_083d5350((int)this, 1);
                m_20 = 1;
            } else if (f083d49ec_083d5350((int)this, 2)) {
                trace.info((const char *)(int)k094f8ff8_083d5350, (int)k094f8eec_083d5350, (int)k094f8f3c_083d5350, (int)k094f8ec8_083d5350);
                v083d4a28_083d5350((int)this, 2);
                (*(void (**)(char *, int))(*(char **)m_16 + 12))(m_16, (int)a1);
                v083d4834_083d5350((int)this, 6);
                m_20 = 6;
            } else if (!a1[0] && f083d49ec_083d5350((int)this, 1)) {
                trace.info((const char *)(int)k094f8ff8_083d5350, (int)k094f8edc_083d5350, (int)k094f8f58_083d5350, (int)k094f8ec8_083d5350);
                v083d4a28_083d5350((int)this, 1);
                (*(void (**)(char *, int))(*(char **)m_16 + 12))(m_16, (int)a1);
                v083d4834_083d5350((int)this, 8);
                m_20 = 8;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c094f90b8_083d5350, names_083d5350[m_64]);
            m_68 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k094f8ec8_083d577c[] __asm__("s_094f8ec8");
extern const char k094f8edc_083d577c[] __asm__("s_094f8edc");
extern const char k094f8f00_083d577c[] __asm__("s_094f8f00");
extern const char k094f8f10_083d577c[] __asm__("s_094f8f10");
extern const char k094f8f1c_083d577c[] __asm__("s_094f8f1c");
extern const char k094f8ff8_083d577c[] __asm__("s_094f8ff8");
extern const CHBTraceInfo ti_083d577c __asm__("d_09cda0d8");
extern const char *const names_083d577c[] __asm__("d_094f927c");
extern const char c094f8f88_083d577c[] __asm__("s_094f8f88");
extern const char c094f8f88_083d577c[] __asm__("s_094f8f88");
extern const char c094f90b8_083d577c[] __asm__("s_094f90b8");
extern const char c094f9134_083d577c[] __asm__("s_094f9134");
extern const char c094f91d8_083d577c[] __asm__("s_094f91d8");
extern const char c094f9070_083d577c[] __asm__("s_094f9070");
extern const char c094f90a4_083d577c[] __asm__("s_094f90a4");
extern const char c094f91d8_083d577c[] __asm__("s_094f91d8");
int f083d49ec_083d577c(int, int) __asm__("FUN_083d49ec");
void v083d4834_083d577c(int, int) __asm__("FUN_083d4834");
void v083d4a28_083d577c(int, int) __asm__("FUN_083d4a28");
void v083d4ac8_083d577c(int, int, int, int) __asm__("FUN_083d4ac8");
class F083d577c {
public:
    char m_p0[16];
    char * m_16;
    int m_20;
    char m_p24[40];
    int m_64;
    int m_68;
    void trigger() __asm__("FUN_083d577c");
};
void F083d577c::trigger()
{
    CHBTrace trace(&ti_083d577c);
    trace.info(c094f9134_083d577c, c094f91d8_083d577c);
    if (m_64 == 10) {
        hbAssertFailed(162, c094f8f88_083d577c);
    } else if (m_68) {
        CHBFormatString msg(c094f9070_083d577c, c094f90a4_083d577c, c094f91d8_083d577c);
        hbErrorMsg(165, c094f8f88_083d577c, msg.c_str());
    } else {
        bool done = false;
        do {
            m_68 = 1;
            bool processed = true;
            if (f083d49ec_083d577c((int)this, 5)) {
                trace.info((const char *)(int)k094f8ff8_083d577c, (int)k094f8f1c_083d577c, (int)k094f8edc_083d577c, (int)k094f8ec8_083d577c);
                v083d4a28_083d577c((int)this, 5);
                (*(void (**)(char *))(*(char **)m_16 + 8))(m_16);
                v083d4834_083d577c((int)this, 1);
                m_20 = 1;
            } else if (f083d49ec_083d577c((int)this, 4)) {
                trace.info((const char *)(int)k094f8ff8_083d577c, (int)k094f8f10_083d577c, (int)k094f8edc_083d577c, (int)k094f8ec8_083d577c);
                v083d4a28_083d577c((int)this, 4);
                (*(void (**)(char *))(*(char **)m_16 + 8))(m_16);
                v083d4834_083d577c((int)this, 1);
                m_20 = 1;
            } else if (f083d49ec_083d577c((int)this, 3)) {
                trace.info((const char *)(int)k094f8ff8_083d577c, (int)k094f8f00_083d577c, (int)k094f8edc_083d577c, (int)k094f8ec8_083d577c);
                v083d4a28_083d577c((int)this, 3);
                (*(void (**)(char *))(*(char **)m_16 + 8))(m_16);
                v083d4834_083d577c((int)this, 1);
                m_20 = 1;
            } else if (f083d49ec_083d577c((int)this, 9)) {
                v083d4ac8_083d577c((int)this, 0, 9, 8);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c094f90b8_083d577c, names_083d577c[m_64]);
            m_68 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k0950576c_0840279c[] __asm__("s_0950576c");
extern const char k09505780_0840279c[] __asm__("s_09505780");
extern const char k09505788_0840279c[] __asm__("s_09505788");
extern const char k09505794_0840279c[] __asm__("s_09505794");
extern const char k095057e0_0840279c[] __asm__("s_095057e0");
extern const char k095057f0_0840279c[] __asm__("s_095057f0");
extern const char k0950585c_0840279c[] __asm__("s_0950585c");
extern const CHBTraceInfo ti_0840279c __asm__("d_09cdb3e4");
extern const char *const names_0840279c[] __asm__("d_09505ba8");
extern const char c09505808_0840279c[] __asm__("s_09505808");
extern const char c09505808_0840279c[] __asm__("s_09505808");
extern const char c0950590c_0840279c[] __asm__("s_0950590c");
extern const char c09505a4c_0840279c[] __asm__("s_09505a4c");
extern const char c09505ae4_0840279c[] __asm__("s_09505ae4");
extern const char c095058c0_0840279c[] __asm__("s_095058c0");
extern const char c095058f4_0840279c[] __asm__("s_095058f4");
extern const char c09505ae4_0840279c[] __asm__("s_09505ae4");
int f08401024_0840279c(int, int) __asm__("FUN_08401024");
void v08094a38_0840279c(int) __asm__("FUN_08094a38");
void v08401060_0840279c(int, int) __asm__("FUN_08401060");
void v08401418_0840279c(int, int) __asm__("FUN_08401418");
class F0840279c {
public:
    char m_p0[32];
    char * m_32;
    int m_36;
    char m_p40[36];
    int m_76;
    int m_80;
    char m_p84[80];
    int m_164;
    void trigger(int a1) __asm__("FUN_0840279c");
};
void F0840279c::trigger(int a1)
{
    CHBTrace trace(&ti_0840279c);
    trace.info(c09505a4c_0840279c, c09505ae4_0840279c);
    if (m_76 == 9) {
        hbAssertFailed(315, c09505808_0840279c);
    } else if (m_80) {
        CHBFormatString msg(c095058c0_0840279c, c095058f4_0840279c, c09505ae4_0840279c);
        hbErrorMsg(318, c09505808_0840279c, msg.c_str());
    } else {
        bool done = false;
        do {
            m_80 = 1;
            bool processed = true;
            if (f08401024_0840279c((int)this, 1)) {
                trace.info((const char *)(int)k0950585c_0840279c, (int)k09505780_0840279c, (int)k09505794_0840279c, (int)k0950576c_0840279c);
                v08401060_0840279c((int)this, 1);
                (*(void (**)(char *, int))(*(char **)m_32 + 8))(m_32, a1);
                v08401418_0840279c((int)this, 3);
                m_36 = 3;
            } else if (f08401024_0840279c((int)this, 2)) {
                trace.info((const char *)(int)k0950585c_0840279c, (int)k09505788_0840279c, (int)k09505794_0840279c, (int)k0950576c_0840279c);
                v08401060_0840279c((int)this, 2);
                (*(void (**)(char *, int))(*(char **)m_32 + 8))(m_32, a1);
                v08094a38_0840279c((int)((char *)this + 84));
                v08401418_0840279c((int)this, 3);
                m_36 = 3;
            } else if (f08401024_0840279c((int)this, 7)) {
                trace.info((const char *)(int)k0950585c_0840279c, (int)k095057e0_0840279c, (int)k095057f0_0840279c, (int)k0950576c_0840279c);
                v08401060_0840279c((int)this, 7);
                (*(void (**)(char *, int))(*(char **)m_32 + 8))(m_32, a1);
                v08094a38_0840279c((int)((char *)this + 84));
                v08401418_0840279c((int)this, 8);
                m_36 = 8;
            } else if (!m_164 && f08401024_0840279c((int)this, 3)) {
                trace.info((const char *)(int)k0950585c_0840279c, (int)k09505794_0840279c, (int)k095057f0_0840279c, (int)k0950576c_0840279c);
                v08401060_0840279c((int)this, 3);
                (*(void (**)(char *, int))(*(char **)m_32 + 8))(m_32, a1);
                v08401418_0840279c((int)this, 8);
                m_36 = 8;
            } else if (f08401024_0840279c((int)this, 8)) {
                trace.info((const char *)(int)k0950585c_0840279c, (int)k095057f0_0840279c, (int)k095057f0_0840279c, (int)k0950576c_0840279c);
                (*(void (**)(char *, int))(*(char **)m_32 + 8))(m_32, a1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c0950590c_0840279c, names_0840279c[m_76]);
            m_80 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k0950576c_08402a24[] __asm__("s_0950576c");
extern const char k09505780_08402a24[] __asm__("s_09505780");
extern const char k09505788_08402a24[] __asm__("s_09505788");
extern const char k09505794_08402a24[] __asm__("s_09505794");
extern const char k095057e0_08402a24[] __asm__("s_095057e0");
extern const char k095057f0_08402a24[] __asm__("s_095057f0");
extern const char k0950585c_08402a24[] __asm__("s_0950585c");
extern const CHBTraceInfo ti_08402a24 __asm__("d_09cdb3e4");
extern const char *const names_08402a24[] __asm__("d_09505ba8");
extern const char c09505808_08402a24[] __asm__("s_09505808");
extern const char c09505808_08402a24[] __asm__("s_09505808");
extern const char c0950590c_08402a24[] __asm__("s_0950590c");
extern const char c09505a4c_08402a24[] __asm__("s_09505a4c");
extern const char c09505af8_08402a24[] __asm__("s_09505af8");
extern const char c095058c0_08402a24[] __asm__("s_095058c0");
extern const char c095058f4_08402a24[] __asm__("s_095058f4");
extern const char c09505af8_08402a24[] __asm__("s_09505af8");
int f08401024_08402a24(int, int) __asm__("FUN_08401024");
void v08094afc_08402a24(int, int, int) __asm__("FUN_08094afc");
void v08401060_08402a24(int, int) __asm__("FUN_08401060");
void v08401418_08402a24(int, int) __asm__("FUN_08401418");
class F08402a24 {
public:
    char m_p0[32];
    char * m_32;
    int m_36;
    char m_p40[36];
    int m_76;
    int m_80;
    char m_p84[16];
    int m_100;
    char m_p104[60];
    int m_164;
    void trigger(int a1) __asm__("FUN_08402a24");
};
void F08402a24::trigger(int a1)
{
    CHBTrace trace(&ti_08402a24);
    trace.info(c09505a4c_08402a24, c09505af8_08402a24);
    if (m_76 == 9) {
        hbAssertFailed(182, c09505808_08402a24);
    } else if (m_80) {
        CHBFormatString msg(c095058c0_08402a24, c095058f4_08402a24, c09505af8_08402a24);
        hbErrorMsg(185, c09505808_08402a24, msg.c_str());
    } else {
        bool done = false;
        do {
            m_80 = 1;
            bool processed = true;
            if (f08401024_08402a24((int)this, 1)) {
                trace.info((const char *)(int)k0950585c_08402a24, (int)k09505780_08402a24, (int)k09505788_08402a24, (int)k0950576c_08402a24);
                v08401060_08402a24((int)this, 1);
                (*(void (**)(char *, int))(*(char **)m_32 + 8))(m_32, a1);
                v08094afc_08402a24((int)((char *)this + 84), m_100, 1);
                v08401418_08402a24((int)this, 2);
                m_36 = 2;
            } else if (f08401024_08402a24((int)this, 2)) {
                trace.info((const char *)(int)k0950585c_08402a24, (int)k09505788_08402a24, (int)k09505788_08402a24, (int)k0950576c_08402a24);
                (*(void (**)(char *, int))(*(char **)m_32 + 8))(m_32, a1);
                v08094afc_08402a24((int)((char *)this + 84), m_100, 1);
            } else if (!m_164 && f08401024_08402a24((int)this, 3)) {
                trace.info((const char *)(int)k0950585c_08402a24, (int)k09505794_08402a24, (int)k095057e0_08402a24, (int)k0950576c_08402a24);
                v08401060_08402a24((int)this, 3);
                (*(void (**)(char *, int))(*(char **)m_32 + 8))(m_32, a1);
                v08094afc_08402a24((int)((char *)this + 84), m_100, 1);
                v08401418_08402a24((int)this, 7);
                m_36 = 7;
            } else if (f08401024_08402a24((int)this, 7)) {
                trace.info((const char *)(int)k0950585c_08402a24, (int)k095057e0_08402a24, (int)k095057e0_08402a24, (int)k0950576c_08402a24);
                (*(void (**)(char *, int))(*(char **)m_32 + 8))(m_32, a1);
                v08094afc_08402a24((int)((char *)this + 84), m_100, 1);
            } else if (f08401024_08402a24((int)this, 8)) {
                trace.info((const char *)(int)k0950585c_08402a24, (int)k095057f0_08402a24, (int)k095057e0_08402a24, (int)k0950576c_08402a24);
                v08401060_08402a24((int)this, 8);
                (*(void (**)(char *, int))(*(char **)m_32 + 8))(m_32, a1);
                v08094afc_08402a24((int)((char *)this + 84), m_100, 1);
                v08401418_08402a24((int)this, 7);
                m_36 = 7;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c0950590c_08402a24, names_08402a24[m_76]);
            m_80 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09505dc0_0840354c[] __asm__("s_09505dc0");
extern const char k09505dd8_0840354c[] __asm__("s_09505dd8");
extern const char k09505e34_0840354c[] __asm__("s_09505e34");
extern const char k09506098_0840354c[] __asm__("s_09506098");
extern const CHBTraceInfo ti_0840354c __asm__("d_09cdb400");
extern const char *const names_0840354c[] __asm__("d_095064f0");
extern const char c09505fc4_0840354c[] __asm__("s_09505fc4");
extern const char c09505fc4_0840354c[] __asm__("s_09505fc4");
extern const char c095060c0_0840354c[] __asm__("s_095060c0");
extern const char c09506004_0840354c[] __asm__("s_09506004");
extern const char c0950601c_0840354c[] __asm__("s_0950601c");
extern const char c0950604c_0840354c[] __asm__("s_0950604c");
extern const char c09506080_0840354c[] __asm__("s_09506080");
extern const char c09506030_0840354c[] __asm__("s_09506030");
int f084030b8_0840354c(int, int) __asm__("FUN_084030b8");
class F0840354c {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[140];
    int m_176;
    int m_180;
    void trigger() __asm__("FUN_0840354c");
};
void F0840354c::trigger()
{
    CHBTrace trace(&ti_0840354c);
    trace.info(c09506004_0840354c, c0950601c_0840354c);
    if (m_176 == 34) {
        hbAssertFailed(2864, c09505fc4_0840354c);
    } else if (m_180) {
        CHBFormatString msg(c0950604c_0840354c, c09506080_0840354c, c09506030_0840354c);
        hbErrorMsg(2867, c09505fc4_0840354c, msg.c_str());
    } else {
        bool done = false;
        do {
            m_180 = 1;
            bool processed = true;
            if (f084030b8_0840354c((int)this, 11)) {
                trace.info((const char *)(int)k09506098_0840354c, (int)k09505dd8_0840354c, (int)k09505dd8_0840354c, (int)k09505dc0_0840354c);
                (*(void (**)(char *))(*(char **)m_32 + 140))(m_32);
            } else if (f084030b8_0840354c((int)this, 15)) {
                trace.info((const char *)(int)k09506098_0840354c, (int)k09505e34_0840354c, (int)k09505e34_0840354c, (int)k09505dc0_0840354c);
                (*(void (**)(char *))(*(char **)m_32 + 140))(m_32);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c095060c0_0840354c, names_0840354c[m_176]);
            m_180 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09505d28_08404140[] __asm__("s_09505d28");
extern const char k09505d3c_08404140[] __asm__("s_09505d3c");
extern const char k09505d44_08404140[] __asm__("s_09505d44");
extern const char k09505d54_08404140[] __asm__("s_09505d54");
extern const char k09505dc0_08404140[] __asm__("s_09505dc0");
extern const char k09505dd8_08404140[] __asm__("s_09505dd8");
extern const char k09505dec_08404140[] __asm__("s_09505dec");
extern const char k09505e4c_08404140[] __asm__("s_09505e4c");
extern const char k09505e54_08404140[] __asm__("s_09505e54");
extern const char k09505e68_08404140[] __asm__("s_09505e68");
extern const char k09505e8c_08404140[] __asm__("s_09505e8c");
extern const char k09506098_08404140[] __asm__("s_09506098");
extern const CHBTraceInfo ti_08404140 __asm__("d_09cdb400");
extern const char *const names_08404140[] __asm__("d_095064f0");
extern const char c09505fc4_08404140[] __asm__("s_09505fc4");
extern const char c09505fc4_08404140[] __asm__("s_09505fc4");
extern const char c095060c0_08404140[] __asm__("s_095060c0");
extern const char c0950610c_08404140[] __asm__("s_0950610c");
extern const char c09506190_08404140[] __asm__("s_09506190");
extern const char c0950604c_08404140[] __asm__("s_0950604c");
extern const char c09506080_08404140[] __asm__("s_09506080");
extern const char c09506190_08404140[] __asm__("s_09506190");
int f084030b8_08404140(int, int) __asm__("FUN_084030b8");
class F08404140 {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[140];
    int m_176;
    int m_180;
    void trigger(int a1, int a2) __asm__("FUN_08404140");
};
void F08404140::trigger(int a1, int a2)
{
    CHBTrace trace(&ti_08404140);
    trace.info(c0950610c_08404140, c09506190_08404140);
    if (m_176 == 34) {
        hbAssertFailed(1085, c09505fc4_08404140);
    } else if (m_180) {
        CHBFormatString msg(c0950604c_08404140, c09506080_08404140, c09506190_08404140);
        hbErrorMsg(1088, c09505fc4_08404140, msg.c_str());
    } else {
        bool done = false;
        do {
            m_180 = 1;
            bool processed = true;
            if (f084030b8_08404140((int)this, 17)) {
                trace.info((const char *)(int)k09506098_08404140, (int)k09505e54_08404140, (int)k09505e54_08404140, (int)k09505e4c_08404140);
                (*(void (**)(char *, int, int))(*(char **)m_32 + 52))(m_32, a1, a2);
            } else if (f084030b8_08404140((int)this, 18)) {
                trace.info((const char *)(int)k09506098_08404140, (int)k09505e68_08404140, (int)k09505e68_08404140, (int)k09505e4c_08404140);
                (*(void (**)(char *, int, int))(*(char **)m_32 + 52))(m_32, a1, a2);
            } else if (f084030b8_08404140((int)this, 20)) {
                trace.info((const char *)(int)k09506098_08404140, (int)k09505e8c_08404140, (int)k09505e8c_08404140, (int)k09505e4c_08404140);
                (*(void (**)(char *, int, int))(*(char **)m_32 + 52))(m_32, a1, a2);
            } else if (f084030b8_08404140((int)this, 11)) {
                trace.info((const char *)(int)k09506098_08404140, (int)k09505dd8_08404140, (int)k09505dd8_08404140, (int)k09505dc0_08404140);
                (*(void (**)(char *, int, int))(*(char **)m_32 + 56))(m_32, a1, a2);
            } else if (f084030b8_08404140((int)this, 12)) {
                trace.info((const char *)(int)k09506098_08404140, (int)k09505dec_08404140, (int)k09505dec_08404140, (int)k09505dc0_08404140);
                (*(void (**)(char *, int, int))(*(char **)m_32 + 56))(m_32, a1, a2);
            } else if (f084030b8_08404140((int)this, 3)) {
                trace.info((const char *)(int)k09506098_08404140, (int)k09505d54_08404140, (int)k09505d54_08404140, (int)k09505d44_08404140);
                (*(void (**)(char *))(*(char **)m_32 + 12))(m_32);
            } else if (f084030b8_08404140((int)this, 1)) {
                trace.info((const char *)(int)k09506098_08404140, (int)k09505d3c_08404140, (int)k09505d3c_08404140, (int)k09505d28_08404140);
                (*(void (**)(char *))(*(char **)m_32 + 16))(m_32);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c095060c0_08404140, names_08404140[m_176]);
            m_180 = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo ti_0840498c __asm__("d_09cdb400");
extern const char *const names_0840498c[] __asm__("d_095064f0");
extern const char c09505fc4_0840498c[] __asm__("s_09505fc4");
extern const char c09505fc4_0840498c[] __asm__("s_09505fc4");
extern const char c095060c0_0840498c[] __asm__("s_095060c0");
extern const char c095061c0_0840498c[] __asm__("s_095061c0");
extern const char c09506208_0840498c[] __asm__("s_09506208");
extern const char c0950604c_0840498c[] __asm__("s_0950604c");
extern const char c09506080_0840498c[] __asm__("s_09506080");
extern const char c09506210_0840498c[] __asm__("s_09506210");
int f084030b8_0840498c(int, int) __asm__("FUN_084030b8");
void v084047cc_0840498c(int, int, int, int) __asm__("FUN_084047cc");
class F0840498c {
public:
    char m_p0[176];
    int m_176;
    int m_180;
    void trigger() __asm__("FUN_0840498c");
};
void F0840498c::trigger()
{
    CHBTrace trace(&ti_0840498c);
    trace.info(c095061c0_0840498c, c09506208_0840498c);
    if (m_176 == 34) {
        hbAssertFailed(3203, c09505fc4_0840498c);
    } else if (m_180) {
        CHBFormatString msg(c0950604c_0840498c, c09506080_0840498c, c09506210_0840498c);
        hbErrorMsg(3206, c09505fc4_0840498c, msg.c_str());
    } else {
        bool done = false;
        do {
            m_180 = 1;
            bool processed = true;
            if (f084030b8_0840498c((int)this, 17)) {
                v084047cc_0840498c((int)this, 16, 17, 24);
            } else if (f084030b8_0840498c((int)this, 18)) {
                v084047cc_0840498c((int)this, 16, 18, 24);
            } else if (f084030b8_0840498c((int)this, 11)) {
                v084047cc_0840498c((int)this, 9, 11, 13);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c095060c0_0840498c, names_0840498c[m_176]);
            m_180 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09505d28_08404c78[] __asm__("s_09505d28");
extern const char k09505d3c_08404c78[] __asm__("s_09505d3c");
extern const char k09505d44_08404c78[] __asm__("s_09505d44");
extern const char k09505d54_08404c78[] __asm__("s_09505d54");
extern const char k09505d80_08404c78[] __asm__("s_09505d80");
extern const char k09505d98_08404c78[] __asm__("s_09505d98");
extern const char k09505dac_08404c78[] __asm__("s_09505dac");
extern const char k09506098_08404c78[] __asm__("s_09506098");
extern const CHBTraceInfo ti_08404c78 __asm__("d_09cdb400");
extern const char *const names_08404c78[] __asm__("d_095064f0");
extern const char c09505fc4_08404c78[] __asm__("s_09505fc4");
extern const char c09505fc4_08404c78[] __asm__("s_09505fc4");
extern const char c095060c0_08404c78[] __asm__("s_095060c0");
extern const char c0950610c_08404c78[] __asm__("s_0950610c");
extern const char c09506254_08404c78[] __asm__("s_09506254");
extern const char c0950604c_08404c78[] __asm__("s_0950604c");
extern const char c09506080_08404c78[] __asm__("s_09506080");
extern const char c09506254_08404c78[] __asm__("s_09506254");
int f084030b8_08404c78(int, int) __asm__("FUN_084030b8");
void v084047cc_08404c78(int, int, int, int) __asm__("FUN_084047cc");
class F08404c78 {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[140];
    int m_176;
    int m_180;
    void trigger() __asm__("FUN_08404c78");
};
void F08404c78::trigger()
{
    CHBTrace trace(&ti_08404c78);
    trace.info(c0950610c_08404c78, c09506254_08404c78);
    if (m_176 == 34) {
        hbAssertFailed(637, c09505fc4_08404c78);
    } else if (m_180) {
        CHBFormatString msg(c0950604c_08404c78, c09506080_08404c78, c09506254_08404c78);
        hbErrorMsg(640, c09505fc4_08404c78, msg.c_str());
    } else {
        bool done = false;
        do {
            m_180 = 1;
            bool processed = true;
            if (f084030b8_08404c78((int)this, 7)) {
                trace.info((const char *)(int)k09506098_08404c78, (int)k09505d98_08404c78, (int)k09505d98_08404c78, (int)k09505d80_08404c78);
                (*(void (**)(char *))(*(char **)m_32 + 36))(m_32);
            } else if (f084030b8_08404c78((int)this, 8)) {
                trace.info((const char *)(int)k09506098_08404c78, (int)k09505dac_08404c78, (int)k09505dac_08404c78, (int)k09505d80_08404c78);
                (*(void (**)(char *))(*(char **)m_32 + 36))(m_32);
            } else if (f084030b8_08404c78((int)this, 16)) {
                v084047cc_08404c78((int)this, 4, 16, 5);
            } else if (f084030b8_08404c78((int)this, 9)) {
                v084047cc_08404c78((int)this, 4, 9, 5);
            } else if (f084030b8_08404c78((int)this, 25)) {
                v084047cc_08404c78((int)this, 4, 25, 5);
            } else if (f084030b8_08404c78((int)this, 3)) {
                trace.info((const char *)(int)k09506098_08404c78, (int)k09505d54_08404c78, (int)k09505d54_08404c78, (int)k09505d44_08404c78);
                (*(void (**)(char *))(*(char **)m_32 + 12))(m_32);
            } else if (f084030b8_08404c78((int)this, 1)) {
                trace.info((const char *)(int)k09506098_08404c78, (int)k09505d3c_08404c78, (int)k09505d3c_08404c78, (int)k09505d28_08404c78);
                (*(void (**)(char *))(*(char **)m_32 + 16))(m_32);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c095060c0_08404c78, names_08404c78[m_176]);
            m_180 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09505d28_08404e94[] __asm__("s_09505d28");
extern const char k09505d3c_08404e94[] __asm__("s_09505d3c");
extern const char k09505d44_08404e94[] __asm__("s_09505d44");
extern const char k09505d54_08404e94[] __asm__("s_09505d54");
extern const char k09505dc0_08404e94[] __asm__("s_09505dc0");
extern const char k09505dd8_08404e94[] __asm__("s_09505dd8");
extern const char k09505dec_08404e94[] __asm__("s_09505dec");
extern const char k09506098_08404e94[] __asm__("s_09506098");
extern const CHBTraceInfo ti_08404e94 __asm__("d_09cdb400");
extern const char *const names_08404e94[] __asm__("d_095064f0");
extern const char c09505fc4_08404e94[] __asm__("s_09505fc4");
extern const char c09505fc4_08404e94[] __asm__("s_09505fc4");
extern const char c095060c0_08404e94[] __asm__("s_095060c0");
extern const char c0950610c_08404e94[] __asm__("s_0950610c");
extern const char c0950625c_08404e94[] __asm__("s_0950625c");
extern const char c0950604c_08404e94[] __asm__("s_0950604c");
extern const char c09506080_08404e94[] __asm__("s_09506080");
extern const char c0950625c_08404e94[] __asm__("s_0950625c");
int f084030b8_08404e94(int, int) __asm__("FUN_084030b8");
void v084047cc_08404e94(int, int, int, int) __asm__("FUN_084047cc");
class F08404e94 {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[140];
    int m_176;
    int m_180;
    void trigger() __asm__("FUN_08404e94");
};
void F08404e94::trigger()
{
    CHBTrace trace(&ti_08404e94);
    trace.info(c0950610c_08404e94, c0950625c_08404e94);
    if (m_176 == 34) {
        hbAssertFailed(509, c09505fc4_08404e94);
    } else if (m_180) {
        CHBFormatString msg(c0950604c_08404e94, c09506080_08404e94, c0950625c_08404e94);
        hbErrorMsg(512, c09505fc4_08404e94, msg.c_str());
    } else {
        bool done = false;
        do {
            m_180 = 1;
            bool processed = true;
            if (f084030b8_08404e94((int)this, 11)) {
                trace.info((const char *)(int)k09506098_08404e94, (int)k09505dd8_08404e94, (int)k09505dd8_08404e94, (int)k09505dc0_08404e94);
            } else if (f084030b8_08404e94((int)this, 12)) {
                trace.info((const char *)(int)k09506098_08404e94, (int)k09505dec_08404e94, (int)k09505dec_08404e94, (int)k09505dc0_08404e94);
            } else if (f084030b8_08404e94((int)this, 16)) {
                v084047cc_08404e94((int)this, 4, 16, 9);
            } else if (f084030b8_08404e94((int)this, 25)) {
                v084047cc_08404e94((int)this, 4, 25, 9);
            } else if (f084030b8_08404e94((int)this, 5)) {
                v084047cc_08404e94((int)this, 4, 5, 9);
            } else if (f084030b8_08404e94((int)this, 3)) {
                trace.info((const char *)(int)k09506098_08404e94, (int)k09505d54_08404e94, (int)k09505d54_08404e94, (int)k09505d44_08404e94);
                (*(void (**)(char *))(*(char **)m_32 + 12))(m_32);
            } else if (f084030b8_08404e94((int)this, 1)) {
                trace.info((const char *)(int)k09506098_08404e94, (int)k09505d3c_08404e94, (int)k09505d3c_08404e94, (int)k09505d28_08404e94);
                (*(void (**)(char *))(*(char **)m_32 + 16))(m_32);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c095060c0_08404e94, names_08404e94[m_176]);
            m_180 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09505d3c_08406288[] __asm__("s_09505d3c");
extern const char k09505d44_08406288[] __asm__("s_09505d44");
extern const char k09505d6c_08406288[] __asm__("s_09505d6c");
extern const char k09506098_08406288[] __asm__("s_09506098");
extern const CHBTraceInfo ti_08406288 __asm__("d_09cdb400");
extern const char *const names_08406288[] __asm__("d_095064f0");
extern const char c09505fc4_08406288[] __asm__("s_09505fc4");
extern const char c09505fc4_08406288[] __asm__("s_09505fc4");
extern const char c095060c0_08406288[] __asm__("s_095060c0");
extern const char c0950610c_08406288[] __asm__("s_0950610c");
extern const char c0950634c_08406288[] __asm__("s_0950634c");
extern const char c0950604c_08406288[] __asm__("s_0950604c");
extern const char c09506080_08406288[] __asm__("s_09506080");
extern const char c0950634c_08406288[] __asm__("s_0950634c");
int f084030b8_08406288(int, int) __asm__("FUN_084030b8");
void v084030f4_08406288(int, int) __asm__("FUN_084030f4");
void v084044b0_08406288(int, int) __asm__("FUN_084044b0");
class F08406288 {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[4];
    int m_40;
    char m_p44[132];
    int m_176;
    int m_180;
    void trigger(int *a1) __asm__("FUN_08406288");
};
void F08406288::trigger(int *a1)
{
    CHBTrace trace(&ti_08406288);
    trace.info(c0950610c_08406288, c0950634c_08406288);
    if (m_176 == 34) {
        hbAssertFailed(1518, c09505fc4_08406288);
    } else if (m_180) {
        CHBFormatString msg(c0950604c_08406288, c09506080_08406288, c0950634c_08406288);
        hbErrorMsg(1521, c09505fc4_08406288, msg.c_str());
    } else {
        bool done = false;
        do {
            m_180 = 1;
            bool processed = true;
            if (a1[0] && f084030b8_08406288((int)this, 2)) {
                trace.info((const char *)(int)k09506098_08406288, (int)k09505d44_08406288, (int)k09505d6c_08406288, (int)k09505d3c_08406288);
                v084030f4_08406288((int)this, 2);
                (*(void (**)(char *))(*(char **)m_32 + 20))(m_32);
                v084044b0_08406288((int)this, 4);
                m_40 = 4;
            } else if (!a1[0] && f084030b8_08406288((int)this, 4)) {
                trace.info((const char *)(int)k09506098_08406288, (int)k09505d6c_08406288, (int)k09505d44_08406288, (int)k09505d3c_08406288);
                v084030f4_08406288((int)this, 4);
                (*(void (**)(char *))(*(char **)m_32 + 24))(m_32);
                v084044b0_08406288((int)this, 2);
                m_40 = 2;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c095060c0_08406288, names_08406288[m_176]);
            m_180 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09505d28_08406a68[] __asm__("s_09505d28");
extern const char k09505d3c_08406a68[] __asm__("s_09505d3c");
extern const char k09505d44_08406a68[] __asm__("s_09505d44");
extern const char k09505d54_08406a68[] __asm__("s_09505d54");
extern const char k09505e4c_08406a68[] __asm__("s_09505e4c");
extern const char k09505e54_08406a68[] __asm__("s_09505e54");
extern const char k09505e68_08406a68[] __asm__("s_09505e68");
extern const char k09505e8c_08406a68[] __asm__("s_09505e8c");
extern const char k09505eb0_08406a68[] __asm__("s_09505eb0");
extern const char k09505ee0_08406a68[] __asm__("s_09505ee0");
extern const char k09506098_08406a68[] __asm__("s_09506098");
extern const CHBTraceInfo ti_08406a68 __asm__("d_09cdb400");
extern const char *const names_08406a68[] __asm__("d_095064f0");
extern const char c09505fc4_08406a68[] __asm__("s_09505fc4");
extern const char c09505fc4_08406a68[] __asm__("s_09505fc4");
extern const char c095060c0_08406a68[] __asm__("s_095060c0");
extern const char c0950610c_08406a68[] __asm__("s_0950610c");
extern const char c095063a4_08406a68[] __asm__("s_095063a4");
extern const char c0950604c_08406a68[] __asm__("s_0950604c");
extern const char c09506080_08406a68[] __asm__("s_09506080");
extern const char c095063a4_08406a68[] __asm__("s_095063a4");
int f084030b8_08406a68(int, int) __asm__("FUN_084030b8");
void v084030f4_08406a68(int, int) __asm__("FUN_084030f4");
void v084044b0_08406a68(int, int) __asm__("FUN_084044b0");
void v084047cc_08406a68(int, int, int, int) __asm__("FUN_084047cc");
class F08406a68 {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[64];
    int m_100;
    char m_p104[72];
    int m_176;
    int m_180;
    void trigger() __asm__("FUN_08406a68");
};
void F08406a68::trigger()
{
    CHBTrace trace(&ti_08406a68);
    trace.info(c0950610c_08406a68, c095063a4_08406a68);
    if (m_176 == 34) {
        hbAssertFailed(322, c09505fc4_08406a68);
    } else if (m_180) {
        CHBFormatString msg(c0950604c_08406a68, c09506080_08406a68, c095063a4_08406a68);
        hbErrorMsg(325, c09505fc4_08406a68, msg.c_str());
    } else {
        bool done = false;
        do {
            m_180 = 1;
            bool processed = true;
            if (f084030b8_08406a68((int)this, 18)) {
                trace.info((const char *)(int)k09506098_08406a68, (int)k09505e68_08406a68, (int)k09505e68_08406a68, (int)k09505e4c_08406a68);
            } else if (f084030b8_08406a68((int)this, 17)) {
                trace.info((const char *)(int)k09506098_08406a68, (int)k09505e54_08406a68, (int)k09505e54_08406a68, (int)k09505e4c_08406a68);
            } else if (f084030b8_08406a68((int)this, 20)) {
                trace.info((const char *)(int)k09506098_08406a68, (int)k09505e8c_08406a68, (int)k09505e8c_08406a68, (int)k09505e4c_08406a68);
            } else if (f084030b8_08406a68((int)this, 22)) {
                trace.info((const char *)(int)k09506098_08406a68, (int)k09505eb0_08406a68, (int)k09505e54_08406a68, (int)k09505e4c_08406a68);
                v084030f4_08406a68((int)this, 22);
                (*(void (**)(char *))(*(char **)m_32 + 28))(m_32);
                v084044b0_08406a68((int)this, 17);
                m_100 = 17;
            } else if (f084030b8_08406a68((int)this, 21)) {
                v084047cc_08406a68((int)this, 16, 21, 24);
            } else if (f084030b8_08406a68((int)this, 24)) {
                trace.info((const char *)(int)k09506098_08406a68, (int)k09505ee0_08406a68, (int)k09505ee0_08406a68, (int)k09505e4c_08406a68);
            } else if (f084030b8_08406a68((int)this, 5)) {
                v084047cc_08406a68((int)this, 4, 5, 16);
            } else if (f084030b8_08406a68((int)this, 9)) {
                v084047cc_08406a68((int)this, 4, 9, 16);
            } else if (f084030b8_08406a68((int)this, 25)) {
                v084047cc_08406a68((int)this, 4, 25, 16);
            } else if (f084030b8_08406a68((int)this, 3)) {
                trace.info((const char *)(int)k09506098_08406a68, (int)k09505d54_08406a68, (int)k09505d54_08406a68, (int)k09505d44_08406a68);
                (*(void (**)(char *))(*(char **)m_32 + 12))(m_32);
            } else if (f084030b8_08406a68((int)this, 1)) {
                trace.info((const char *)(int)k09506098_08406a68, (int)k09505d3c_08406a68, (int)k09505d3c_08406a68, (int)k09505d28_08406a68);
                (*(void (**)(char *))(*(char **)m_32 + 16))(m_32);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c095060c0_08406a68, names_08406a68[m_176]);
            m_180 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09505ef8_08406dac[] __asm__("s_09505ef8");
extern const char k09505f90_08406dac[] __asm__("s_09505f90");
extern const char k09506098_08406dac[] __asm__("s_09506098");
extern const CHBTraceInfo ti_08406dac __asm__("d_09cdb400");
extern const char *const names_08406dac[] __asm__("d_095064f0");
extern const char c09505fc4_08406dac[] __asm__("s_09505fc4");
extern const char c09505fc4_08406dac[] __asm__("s_09505fc4");
extern const char c095060c0_08406dac[] __asm__("s_095060c0");
extern const char c09506004_08406dac[] __asm__("s_09506004");
extern const char c095063d0_08406dac[] __asm__("s_095063d0");
extern const char c0950604c_08406dac[] __asm__("s_0950604c");
extern const char c09506080_08406dac[] __asm__("s_09506080");
extern const char c095063e4_08406dac[] __asm__("s_095063e4");
int f084030b8_08406dac(int, int) __asm__("FUN_084030b8");
void v08404478_08406dac(int, int) __asm__("FUN_08404478");
class F08406dac {
public:
    char m_p0[176];
    int m_176;
    int m_180;
    void trigger() __asm__("FUN_08406dac");
};
void F08406dac::trigger()
{
    CHBTrace trace(&ti_08406dac);
    trace.info(c09506004_08406dac, c095063d0_08406dac);
    if (m_176 == 34) {
        hbAssertFailed(2931, c09505fc4_08406dac);
    } else if (m_180) {
        CHBFormatString msg(c0950604c_08406dac, c09506080_08406dac, c095063e4_08406dac);
        hbErrorMsg(2934, c09505fc4_08406dac, msg.c_str());
    } else {
        bool done = false;
        do {
            m_180 = 1;
            bool processed = true;
            if (f084030b8_08406dac((int)this, 32)) {
                trace.info((const char *)(int)k09506098_08406dac, (int)k09505f90_08406dac, (int)k09505f90_08406dac, (int)k09505ef8_08406dac);
                v08404478_08406dac((int)this, 2);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c095060c0_08406dac, names_08406dac[m_176]);
            m_180 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09505d3c_08406fa0[] __asm__("s_09505d3c");
extern const char k09505d6c_08406fa0[] __asm__("s_09505d6c");
extern const char k09506098_08406fa0[] __asm__("s_09506098");
extern const CHBTraceInfo ti_08406fa0 __asm__("d_09cdb400");
extern const char *const names_08406fa0[] __asm__("d_095064f0");
extern const char c09505fc4_08406fa0[] __asm__("s_09505fc4");
extern const char c09505fc4_08406fa0[] __asm__("s_09505fc4");
extern const char c095060c0_08406fa0[] __asm__("s_095060c0");
extern const char c0950610c_08406fa0[] __asm__("s_0950610c");
extern const char c09506458_08406fa0[] __asm__("s_09506458");
extern const char c0950604c_08406fa0[] __asm__("s_0950604c");
extern const char c09506080_08406fa0[] __asm__("s_09506080");
extern const char c09506458_08406fa0[] __asm__("s_09506458");
int f084030b8_08406fa0(int, int) __asm__("FUN_084030b8");
void v08404478_08406fa0(int, int) __asm__("FUN_08404478");
class F08406fa0 {
public:
    char m_p0[176];
    int m_176;
    int m_180;
    void trigger() __asm__("FUN_08406fa0");
};
void F08406fa0::trigger()
{
    CHBTrace trace(&ti_08406fa0);
    trace.info(c0950610c_08406fa0, c09506458_08406fa0);
    if (m_176 == 34) {
        hbAssertFailed(2760, c09505fc4_08406fa0);
    } else if (m_180) {
        CHBFormatString msg(c0950604c_08406fa0, c09506080_08406fa0, c09506458_08406fa0);
        hbErrorMsg(2763, c09505fc4_08406fa0, msg.c_str());
    } else {
        bool done = false;
        do {
            m_180 = 1;
            bool processed = true;
            if (f084030b8_08406fa0((int)this, 4)) {
                trace.info((const char *)(int)k09506098_08406fa0, (int)k09505d6c_08406fa0, (int)k09505d6c_08406fa0, (int)k09505d3c_08406fa0);
                v08404478_08406fa0((int)this, 1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c095060c0_08406fa0, names_08406fa0[m_176]);
            m_180 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k0950c874_0841b354[] __asm__("s_0950c874");
extern const char k0950c884_0841b354[] __asm__("s_0950c884");
extern const char k0950c93c_0841b354[] __asm__("s_0950c93c");
extern const char k0950c950_0841b354[] __asm__("s_0950c950");
extern const char k0950ca2c_0841b354[] __asm__("s_0950ca2c");
extern const CHBTraceInfo ti_0841b354 __asm__("d_09cdb51c");
extern const char *const names_0841b354[] __asm__("d_0950d61c");
extern const char c0950c9d0_0841b354[] __asm__("s_0950c9d0");
extern const char c0950c9d0_0841b354[] __asm__("s_0950c9d0");
extern const char c0950cac4_0841b354[] __asm__("s_0950cac4");
extern const char c0950ca54_0841b354[] __asm__("s_0950ca54");
extern const char c0950cc24_0841b354[] __asm__("s_0950cc24");
extern const char c0950ca7c_0841b354[] __asm__("s_0950ca7c");
extern const char c0950cab0_0841b354[] __asm__("s_0950cab0");
extern const char c0950cc24_0841b354[] __asm__("s_0950cc24");
int f0841a240_0841b354(int, int) __asm__("FUN_0841a240");
class F0841b354 {
public:
    char m_p0[4];
    char * m_4;
    char m_p8[68];
    int m_76;
    int m_80;
    void trigger(int a1, int a2, int a3, int a4, int a5) __asm__("FUN_0841b354");
};
void F0841b354::trigger(int a1, int a2, int a3, int a4, int a5)
{
    CHBTrace trace(&ti_0841b354);
    trace.info(c0950ca54_0841b354, c0950cc24_0841b354);
    if (m_76 == 16) {
        hbAssertFailed(5010, c0950c9d0_0841b354);
    } else if (m_80) {
        CHBFormatString msg(c0950ca7c_0841b354, c0950cab0_0841b354, c0950cc24_0841b354);
        hbErrorMsg(5013, c0950c9d0_0841b354, msg.c_str());
    } else {
        bool done = false;
        do {
            m_80 = 1;
            bool processed = true;
            if (f0841a240_0841b354((int)this, 11)) {
                trace.info((const char *)(int)k0950ca2c_0841b354, (int)k0950c950_0841b354, (int)k0950c950_0841b354, (int)k0950c93c_0841b354);
                (*(void (**)(char *, int, int, int, int, int))(*(char **)m_4 + 460))(m_4, a1, a2, a3, a4, a5);
            } else if (f0841a240_0841b354((int)this, 1)) {
                trace.info((const char *)(int)k0950ca2c_0841b354, (int)k0950c884_0841b354, (int)k0950c884_0841b354, (int)k0950c874_0841b354);
                (*(void (**)(char *))(*(char **)m_4 + 464))(m_4);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c0950cac4_0841b354, names_0841b354[m_76]);
            m_80 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k0950c874_0841b64c[] __asm__("s_0950c874");
extern const char k0950c884_0841b64c[] __asm__("s_0950c884");
extern const char k0950c8f0_0841b64c[] __asm__("s_0950c8f0");
extern const char k0950c918_0841b64c[] __asm__("s_0950c918");
extern const char k0950ca2c_0841b64c[] __asm__("s_0950ca2c");
extern const CHBTraceInfo ti_0841b64c __asm__("d_09cdb51c");
extern const char *const names_0841b64c[] __asm__("d_0950d61c");
extern const char c0950c9d0_0841b64c[] __asm__("s_0950c9d0");
extern const char c0950c9d0_0841b64c[] __asm__("s_0950c9d0");
extern const char c0950cac4_0841b64c[] __asm__("s_0950cac4");
extern const char c0950ca54_0841b64c[] __asm__("s_0950ca54");
extern const char c0950cc98_0841b64c[] __asm__("s_0950cc98");
extern const char c0950ca7c_0841b64c[] __asm__("s_0950ca7c");
extern const char c0950cab0_0841b64c[] __asm__("s_0950cab0");
extern const char c0950cc98_0841b64c[] __asm__("s_0950cc98");
int f0841a240_0841b64c(int, int) __asm__("FUN_0841a240");
class F0841b64c {
public:
    char m_p0[4];
    char * m_4;
    char m_p8[68];
    int m_76;
    int m_80;
    void trigger(int a1, int a2, int a3) __asm__("FUN_0841b64c");
};
void F0841b64c::trigger(int a1, int a2, int a3)
{
    CHBTrace trace(&ti_0841b64c);
    trace.info(c0950ca54_0841b64c, c0950cc98_0841b64c);
    if (m_76 == 16) {
        hbAssertFailed(4891, c0950c9d0_0841b64c);
    } else if (m_80) {
        CHBFormatString msg(c0950ca7c_0841b64c, c0950cab0_0841b64c, c0950cc98_0841b64c);
        hbErrorMsg(4894, c0950c9d0_0841b64c, msg.c_str());
    } else {
        bool done = false;
        do {
            m_80 = 1;
            bool processed = true;
            if (f0841a240_0841b64c((int)this, 8)) {
                trace.info((const char *)(int)k0950ca2c_0841b64c, (int)k0950c918_0841b64c, (int)k0950c918_0841b64c, (int)k0950c8f0_0841b64c);
                (*(void (**)(char *, int, int, int))(*(char **)m_4 + 448))(m_4, a1, a2, a3);
            } else if (f0841a240_0841b64c((int)this, 1)) {
                trace.info((const char *)(int)k0950ca2c_0841b64c, (int)k0950c884_0841b64c, (int)k0950c884_0841b64c, (int)k0950c874_0841b64c);
                (*(void (**)(char *))(*(char **)m_4 + 452))(m_4);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c0950cac4_0841b64c, names_0841b64c[m_76]);
            m_80 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k0950c874_0841be90[] __asm__("s_0950c874");
extern const char k0950c884_0841be90[] __asm__("s_0950c884");
extern const char k0950c93c_0841be90[] __asm__("s_0950c93c");
extern const char k0950c950_0841be90[] __asm__("s_0950c950");
extern const char k0950ca2c_0841be90[] __asm__("s_0950ca2c");
extern const CHBTraceInfo ti_0841be90 __asm__("d_09cdb51c");
extern const char *const names_0841be90[] __asm__("d_0950d61c");
extern const char c0950c9d0_0841be90[] __asm__("s_0950c9d0");
extern const char c0950c9d0_0841be90[] __asm__("s_0950c9d0");
extern const char c0950cac4_0841be90[] __asm__("s_0950cac4");
extern const char c0950ca54_0841be90[] __asm__("s_0950ca54");
extern const char c0950cd68_0841be90[] __asm__("s_0950cd68");
extern const char c0950ca7c_0841be90[] __asm__("s_0950ca7c");
extern const char c0950cab0_0841be90[] __asm__("s_0950cab0");
extern const char c0950cd68_0841be90[] __asm__("s_0950cd68");
int f0841a240_0841be90(int, int) __asm__("FUN_0841a240");
class F0841be90 {
public:
    char m_p0[4];
    char * m_4;
    char m_p8[68];
    int m_76;
    int m_80;
    void trigger(int a1, int a2) __asm__("FUN_0841be90");
};
void F0841be90::trigger(int a1, int a2)
{
    CHBTrace trace(&ti_0841be90);
    trace.info(c0950ca54_0841be90, c0950cd68_0841be90);
    if (m_76 == 16) {
        hbAssertFailed(4549, c0950c9d0_0841be90);
    } else if (m_80) {
        CHBFormatString msg(c0950ca7c_0841be90, c0950cab0_0841be90, c0950cd68_0841be90);
        hbErrorMsg(4552, c0950c9d0_0841be90, msg.c_str());
    } else {
        bool done = false;
        do {
            m_80 = 1;
            bool processed = true;
            if (f0841a240_0841be90((int)this, 11)) {
                trace.info((const char *)(int)k0950ca2c_0841be90, (int)k0950c950_0841be90, (int)k0950c950_0841be90, (int)k0950c93c_0841be90);
                (*(void (**)(char *, int, int))(*(char **)m_4 + 416))(m_4, a1, a2);
            } else if (f0841a240_0841be90((int)this, 1)) {
                trace.info((const char *)(int)k0950ca2c_0841be90, (int)k0950c884_0841be90, (int)k0950c884_0841be90, (int)k0950c874_0841be90);
                (*(void (**)(char *))(*(char **)m_4 + 420))(m_4);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c0950cac4_0841be90, names_0841be90[m_76]);
            m_80 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k0950c874_0841c6bc[] __asm__("s_0950c874");
extern const char k0950c884_0841c6bc[] __asm__("s_0950c884");
extern const char k0950c93c_0841c6bc[] __asm__("s_0950c93c");
extern const char k0950c950_0841c6bc[] __asm__("s_0950c950");
extern const char k0950ca2c_0841c6bc[] __asm__("s_0950ca2c");
extern const CHBTraceInfo ti_0841c6bc __asm__("d_09cdb51c");
extern const char *const names_0841c6bc[] __asm__("d_0950d61c");
extern const char c0950c9d0_0841c6bc[] __asm__("s_0950c9d0");
extern const char c0950c9d0_0841c6bc[] __asm__("s_0950c9d0");
extern const char c0950cac4_0841c6bc[] __asm__("s_0950cac4");
extern const char c0950ca54_0841c6bc[] __asm__("s_0950ca54");
extern const char c0950ce50_0841c6bc[] __asm__("s_0950ce50");
extern const char c0950ca7c_0841c6bc[] __asm__("s_0950ca7c");
extern const char c0950cab0_0841c6bc[] __asm__("s_0950cab0");
extern const char c0950ce50_0841c6bc[] __asm__("s_0950ce50");
int f0841a240_0841c6bc(int, int) __asm__("FUN_0841a240");
class F0841c6bc {
public:
    char m_p0[4];
    char * m_4;
    char m_p8[68];
    int m_76;
    int m_80;
    void trigger(int a1, int a2, int a3) __asm__("FUN_0841c6bc");
};
void F0841c6bc::trigger(int a1, int a2, int a3)
{
    CHBTrace trace(&ti_0841c6bc);
    trace.info(c0950ca54_0841c6bc, c0950ce50_0841c6bc);
    if (m_76 == 16) {
        hbAssertFailed(4207, c0950c9d0_0841c6bc);
    } else if (m_80) {
        CHBFormatString msg(c0950ca7c_0841c6bc, c0950cab0_0841c6bc, c0950ce50_0841c6bc);
        hbErrorMsg(4210, c0950c9d0_0841c6bc, msg.c_str());
    } else {
        bool done = false;
        do {
            m_80 = 1;
            bool processed = true;
            if (f0841a240_0841c6bc((int)this, 11)) {
                trace.info((const char *)(int)k0950ca2c_0841c6bc, (int)k0950c950_0841c6bc, (int)k0950c950_0841c6bc, (int)k0950c93c_0841c6bc);
                (*(void (**)(char *, int, int, int))(*(char **)m_4 + 312))(m_4, a1, a2, a3);
            } else if (f0841a240_0841c6bc((int)this, 1)) {
                trace.info((const char *)(int)k0950ca2c_0841c6bc, (int)k0950c884_0841c6bc, (int)k0950c884_0841c6bc, (int)k0950c874_0841c6bc);
                (*(void (**)(char *))(*(char **)m_4 + 144))(m_4);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c0950cac4_0841c6bc, names_0841c6bc[m_76]);
            m_80 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k0950c874_0841f8e0[] __asm__("s_0950c874");
extern const char k0950c884_0841f8e0[] __asm__("s_0950c884");
extern const char k0950c918_0841f8e0[] __asm__("s_0950c918");
extern const char k0950c960_0841f8e0[] __asm__("s_0950c960");
extern const char k0950ca2c_0841f8e0[] __asm__("s_0950ca2c");
extern const CHBTraceInfo ti_0841f8e0 __asm__("d_09cdb51c");
extern const char *const names_0841f8e0[] __asm__("d_0950d61c");
extern const char c0950c9d0_0841f8e0[] __asm__("s_0950c9d0");
extern const char c0950c9d0_0841f8e0[] __asm__("s_0950c9d0");
extern const char c0950cac4_0841f8e0[] __asm__("s_0950cac4");
extern const char c0950ca54_0841f8e0[] __asm__("s_0950ca54");
extern const char c0950d294_0841f8e0[] __asm__("s_0950d294");
extern const char c0950ca7c_0841f8e0[] __asm__("s_0950ca7c");
extern const char c0950cab0_0841f8e0[] __asm__("s_0950cab0");
extern const char c0950d294_0841f8e0[] __asm__("s_0950d294");
int f0841a240_0841f8e0(int, int) __asm__("FUN_0841a240");
class F0841f8e0 {
public:
    char m_p0[4];
    char * m_4;
    char m_p8[68];
    int m_76;
    int m_80;
    void trigger(int a1, int a2) __asm__("FUN_0841f8e0");
};
void F0841f8e0::trigger(int a1, int a2)
{
    CHBTrace trace(&ti_0841f8e0);
    trace.info(c0950ca54_0841f8e0, c0950d294_0841f8e0);
    if (m_76 == 16) {
        hbAssertFailed(2103, c0950c9d0_0841f8e0);
    } else if (m_80) {
        CHBFormatString msg(c0950ca7c_0841f8e0, c0950cab0_0841f8e0, c0950d294_0841f8e0);
        hbErrorMsg(2106, c0950c9d0_0841f8e0, msg.c_str());
    } else {
        bool done = false;
        do {
            m_80 = 1;
            bool processed = true;
            if (f0841a240_0841f8e0((int)this, 12)) {
                trace.info((const char *)(int)k0950ca2c_0841f8e0, (int)k0950c960_0841f8e0, (int)k0950c960_0841f8e0, (int)k0950c918_0841f8e0);
                (*(void (**)(char *, int, int))(*(char **)m_4 + 124))(m_4, a1, a2);
            } else if (f0841a240_0841f8e0((int)this, 1)) {
                trace.info((const char *)(int)k0950ca2c_0841f8e0, (int)k0950c884_0841f8e0, (int)k0950c884_0841f8e0, (int)k0950c874_0841f8e0);
                (*(void (**)(char *))(*(char **)m_4 + 132))(m_4);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c0950cac4_0841f8e0, names_0841f8e0[m_76]);
            m_80 = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo ti_085a2460 __asm__("d_09ce145c");
extern const char *const names_085a2460[] __asm__("d_0957890c");
extern const char c095785f4_085a2460[] __asm__("s_095785f4");
extern const char c095785f4_085a2460[] __asm__("s_095785f4");
extern const char c095786f4_085a2460[] __asm__("s_095786f4");
extern const char c09578768_085a2460[] __asm__("s_09578768");
extern const char c09578780_085a2460[] __asm__("s_09578780");
extern const char c095786ac_085a2460[] __asm__("s_095786ac");
extern const char c095786e0_085a2460[] __asm__("s_095786e0");
extern const char c09578780_085a2460[] __asm__("s_09578780");
int f085a1dd0_085a2460(int, int) __asm__("FUN_085a1dd0");
void v085a2240_085a2460(int, int, int, int) __asm__("FUN_085a2240");
class F085a2460 {
public:
    char m_p0[96];
    int m_96;
    int m_100;
    void trigger() __asm__("FUN_085a2460");
};
void F085a2460::trigger()
{
    CHBTrace trace(&ti_085a2460);
    trace.info(c09578768_085a2460, c09578780_085a2460);
    if (m_96 == 14) {
        hbAssertFailed(351, c095785f4_085a2460);
    } else if (m_100) {
        CHBFormatString msg(c095786ac_085a2460, c095786e0_085a2460, c09578780_085a2460);
        hbErrorMsg(354, c095785f4_085a2460, msg.c_str());
    } else {
        bool done = false;
        do {
            m_100 = 1;
            bool processed = true;
            if (f085a1dd0_085a2460((int)this, 9)) {
                v085a2240_085a2460((int)this, 8, 9, 10);
            } else if (f085a1dd0_085a2460((int)this, 10)) {
                v085a2240_085a2460((int)this, 8, 10, 11);
            } else if (f085a1dd0_085a2460((int)this, 11)) {
                v085a2240_085a2460((int)this, 8, 11, 12);
            } else if (f085a1dd0_085a2460((int)this, 3)) {
                v085a2240_085a2460((int)this, 2, 3, 4);
            } else if (f085a1dd0_085a2460((int)this, 4)) {
                v085a2240_085a2460((int)this, 2, 4, 5);
            } else if (f085a1dd0_085a2460((int)this, 5)) {
                v085a2240_085a2460((int)this, 2, 5, 7);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c095786f4_085a2460, names_085a2460[m_96]);
            m_100 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09578460_085a2998[] __asm__("s_09578460");
extern const char k09578474_085a2998[] __asm__("s_09578474");
extern const char k095784a0_085a2998[] __asm__("s_095784a0");
extern const char k095784c4_085a2998[] __asm__("s_095784c4");
extern const char k095784ec_085a2998[] __asm__("s_095784ec");
extern const char k09578528_085a2998[] __asm__("s_09578528");
extern const char k0957853c_085a2998[] __asm__("s_0957853c");
extern const char k09578564_085a2998[] __asm__("s_09578564");
extern const char k09578584_085a2998[] __asm__("s_09578584");
extern const char k095785a8_085a2998[] __asm__("s_095785a8");
extern const char k09578644_085a2998[] __asm__("s_09578644");
extern const CHBTraceInfo ti_085a2998 __asm__("d_09ce145c");
extern const char *const names_085a2998[] __asm__("d_0957890c");
extern const char c095785f4_085a2998[] __asm__("s_095785f4");
extern const char c095785f4_085a2998[] __asm__("s_095785f4");
extern const char c095786f4_085a2998[] __asm__("s_095786f4");
extern const char c095787c8_085a2998[] __asm__("s_095787c8");
extern const char c095787e0_085a2998[] __asm__("s_095787e0");
extern const char c095786ac_085a2998[] __asm__("s_095786ac");
extern const char c095786e0_085a2998[] __asm__("s_095786e0");
extern const char c095787e8_085a2998[] __asm__("s_095787e8");
int f085a1dd0_085a2998(int, int) __asm__("FUN_085a1dd0");
void v085a1e0c_085a2998(int, int) __asm__("FUN_085a1e0c");
void v085a2054_085a2998(int, int) __asm__("FUN_085a2054");
class F085a2998 {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[8];
    int m_44;
    char m_p48[20];
    int m_68;
    char m_p72[24];
    int m_96;
    int m_100;
    void trigger() __asm__("FUN_085a2998");
};
void F085a2998::trigger()
{
    CHBTrace trace(&ti_085a2998);
    trace.info(c095787c8_085a2998, c095787e0_085a2998);
    if (m_96 == 14) {
        hbAssertFailed(454, c095785f4_085a2998);
    } else if (m_100) {
        CHBFormatString msg(c095786ac_085a2998, c095786e0_085a2998, c095787e8_085a2998);
        hbErrorMsg(457, c095785f4_085a2998, msg.c_str());
    } else {
        bool done = false;
        do {
            m_100 = 1;
            bool processed = true;
            if (f085a1dd0_085a2998((int)this, 11)) {
                trace.info((const char *)(int)k09578644_085a2998, (int)k09578584_085a2998, (int)k095785a8_085a2998, (int)k09578528_085a2998);
                v085a1e0c_085a2998((int)this, 11);
                (*(void (**)(char *, const int &))(*(char **)m_32 + 8))(m_32, 0);
                v085a2054_085a2998((int)this, 12);
                m_68 = 12;
            } else if (f085a1dd0_085a2998((int)this, 10)) {
                trace.info((const char *)(int)k09578644_085a2998, (int)k09578564_085a2998, (int)k095785a8_085a2998, (int)k09578528_085a2998);
                v085a1e0c_085a2998((int)this, 10);
                (*(void (**)(char *, const int &))(*(char **)m_32 + 8))(m_32, 0);
                v085a2054_085a2998((int)this, 12);
                m_68 = 12;
            } else if (f085a1dd0_085a2998((int)this, 9)) {
                trace.info((const char *)(int)k09578644_085a2998, (int)k0957853c_085a2998, (int)k095785a8_085a2998, (int)k09578528_085a2998);
                v085a1e0c_085a2998((int)this, 9);
                (*(void (**)(char *, const int &))(*(char **)m_32 + 8))(m_32, 0);
                v085a2054_085a2998((int)this, 12);
                m_68 = 12;
            } else if (f085a1dd0_085a2998((int)this, 5)) {
                trace.info((const char *)(int)k09578644_085a2998, (int)k095784c4_085a2998, (int)k095784ec_085a2998, (int)k09578460_085a2998);
                v085a1e0c_085a2998((int)this, 5);
                (*(void (**)(char *, const int &))(*(char **)m_32 + 8))(m_32, 0);
                v085a2054_085a2998((int)this, 6);
                m_44 = 6;
            } else if (f085a1dd0_085a2998((int)this, 4)) {
                trace.info((const char *)(int)k09578644_085a2998, (int)k095784a0_085a2998, (int)k095784ec_085a2998, (int)k09578460_085a2998);
                v085a1e0c_085a2998((int)this, 4);
                (*(void (**)(char *, const int &))(*(char **)m_32 + 8))(m_32, 0);
                v085a2054_085a2998((int)this, 6);
                m_44 = 6;
            } else if (f085a1dd0_085a2998((int)this, 3)) {
                trace.info((const char *)(int)k09578644_085a2998, (int)k09578474_085a2998, (int)k095784ec_085a2998, (int)k09578460_085a2998);
                v085a1e0c_085a2998((int)this, 3);
                (*(void (**)(char *, const int &))(*(char **)m_32 + 8))(m_32, 0);
                v085a2054_085a2998((int)this, 6);
                m_44 = 6;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c095786f4_085a2998, names_085a2998[m_96]);
            m_100 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09578a18_085a3644[] __asm__("s_09578a18");
extern const char k09578a2c_085a3644[] __asm__("s_09578a2c");
extern const char k09578adc_085a3644[] __asm__("s_09578adc");
extern const char k09578b78_085a3644[] __asm__("s_09578b78");
extern const CHBTraceInfo ti_085a3644 __asm__("d_09ce1478");
extern const char *const names_085a3644[] __asm__("d_09578db4");
extern const char c09578b1c_085a3644[] __asm__("s_09578b1c");
extern const char c09578b1c_085a3644[] __asm__("s_09578b1c");
extern const char c09578c18_085a3644[] __asm__("s_09578c18");
extern const char c09578ba0_085a3644[] __asm__("s_09578ba0");
extern const char c09578bb8_085a3644[] __asm__("s_09578bb8");
extern const char c09578bd0_085a3644[] __asm__("s_09578bd0");
extern const char c09578c04_085a3644[] __asm__("s_09578c04");
extern const char c09578bb8_085a3644[] __asm__("s_09578bb8");
int f085a33cc_085a3644(int, int) __asm__("FUN_085a33cc");
void v085a3278_085a3644(int, int) __asm__("FUN_085a3278");
void v085a3404_085a3644(int, int) __asm__("FUN_085a3404");
class F085a3644 {
public:
    char m_p0[4];
    char * m_4;
    int m_8;
    char m_p12[28];
    int m_40;
    int m_44;
    void trigger() __asm__("FUN_085a3644");
};
void F085a3644::trigger()
{
    CHBTrace trace(&ti_085a3644);
    trace.info(c09578ba0_085a3644, c09578bb8_085a3644);
    if (m_40 == 7) {
        hbAssertFailed(505, c09578b1c_085a3644);
    } else if (m_44) {
        CHBFormatString msg(c09578bd0_085a3644, c09578c04_085a3644, c09578bb8_085a3644);
        hbErrorMsg(508, c09578b1c_085a3644, msg.c_str());
    } else {
        bool done = false;
        do {
            m_44 = 1;
            bool processed = true;
            if (f085a33cc_085a3644((int)this, 6)) {
                trace.info((const char *)(int)k09578b78_085a3644, (int)k09578adc_085a3644, (int)k09578a2c_085a3644, (int)k09578a18_085a3644);
                v085a3404_085a3644((int)this, 6);
                (*(void (**)(char *, int, int, int))(*(char **)m_4 + 12))(m_4, (int)((char *)this + 48), (int)((char *)this + 256), (int)((char *)this + 260));
                v085a3278_085a3644((int)this, 1);
                m_8 = 1;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09578c18_085a3644, names_085a3644[m_40]);
            m_44 = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo ti_085a37a8 __asm__("d_09ce1478");
extern const char *const names_085a37a8[] __asm__("d_09578db4");
extern const char c09578b1c_085a37a8[] __asm__("s_09578b1c");
extern const char c09578b1c_085a37a8[] __asm__("s_09578b1c");
extern const char c09578c18_085a37a8[] __asm__("s_09578c18");
extern const char c09578ba0_085a37a8[] __asm__("s_09578ba0");
extern const char c09578c34_085a37a8[] __asm__("s_09578c34");
extern const char c09578bd0_085a37a8[] __asm__("s_09578bd0");
extern const char c09578c04_085a37a8[] __asm__("s_09578c04");
extern const char c09578c34_085a37a8[] __asm__("s_09578c34");
int f085a33cc_085a37a8(int, int) __asm__("FUN_085a33cc");
void v085a34a4_085a37a8(int, int, int, int) __asm__("FUN_085a34a4");
class F085a37a8 {
public:
    char m_p0[40];
    int m_40;
    int m_44;
    char m_p48[200];
    int m_248;
    int m_252;
    void trigger() __asm__("FUN_085a37a8");
};
void F085a37a8::trigger()
{
    CHBTrace trace(&ti_085a37a8);
    trace.info(c09578ba0_085a37a8, c09578c34_085a37a8);
    if (m_40 == 7) {
        hbAssertFailed(408, c09578b1c_085a37a8);
    } else if (m_44) {
        CHBFormatString msg(c09578bd0_085a37a8, c09578c04_085a37a8, c09578c34_085a37a8);
        hbErrorMsg(411, c09578b1c_085a37a8, msg.c_str());
    } else {
        bool done = false;
        do {
            m_44 = 1;
            bool processed = true;
            if (!m_252 && f085a33cc_085a37a8((int)this, 2)) {
                v085a34a4_085a37a8((int)this, 0, 2, 3);
            } else if (m_252 && !m_248 && f085a33cc_085a37a8((int)this, 2)) {
                v085a34a4_085a37a8((int)this, 0, 2, 4);
            } else if (!m_248 && f085a33cc_085a37a8((int)this, 4)) {
                v085a34a4_085a37a8((int)this, 0, 4, 5);
            } else if (m_248 && f085a33cc_085a37a8((int)this, 4)) {
                v085a34a4_085a37a8((int)this, 0, 4, 6);
            } else if (m_252 && m_248 && f085a33cc_085a37a8((int)this, 2)) {
                v085a34a4_085a37a8((int)this, 0, 2, 6);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09578c18_085a37a8, names_085a37a8[m_40]);
            m_44 = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo ti_085a3970 __asm__("d_09ce1478");
extern const char *const names_085a3970[] __asm__("d_09578db4");
extern const char c09578b1c_085a3970[] __asm__("s_09578b1c");
extern const char c09578b1c_085a3970[] __asm__("s_09578b1c");
extern const char c09578c18_085a3970[] __asm__("s_09578c18");
extern const char c09578ba0_085a3970[] __asm__("s_09578ba0");
extern const char c09578c54_085a3970[] __asm__("s_09578c54");
extern const char c09578bd0_085a3970[] __asm__("s_09578bd0");
extern const char c09578c04_085a3970[] __asm__("s_09578c04");
extern const char c09578c54_085a3970[] __asm__("s_09578c54");
int f085a33cc_085a3970(int, int) __asm__("FUN_085a33cc");
void v085a34a4_085a3970(int, int, int, int) __asm__("FUN_085a34a4");
class F085a3970 {
public:
    char m_p0[40];
    int m_40;
    int m_44;
    void trigger() __asm__("FUN_085a3970");
};
void F085a3970::trigger()
{
    CHBTrace trace(&ti_085a3970);
    trace.info(c09578ba0_085a3970, c09578c54_085a3970);
    if (m_40 == 7) {
        hbAssertFailed(349, c09578b1c_085a3970);
    } else if (m_44) {
        CHBFormatString msg(c09578bd0_085a3970, c09578c04_085a3970, c09578c54_085a3970);
        hbErrorMsg(352, c09578b1c_085a3970, msg.c_str());
    } else {
        bool done = false;
        do {
            m_44 = 1;
            bool processed = true;
            if (f085a33cc_085a3970((int)this, 3)) {
                v085a34a4_085a3970((int)this, 0, 3, 2);
            } else if (f085a33cc_085a3970((int)this, 5)) {
                v085a34a4_085a3970((int)this, 0, 5, 4);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09578c18_085a3970, names_085a3970[m_40]);
            m_44 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09578a18_085a3aa8[] __asm__("s_09578a18");
extern const char k09578a2c_085a3aa8[] __asm__("s_09578a2c");
extern const char k09578a94_085a3aa8[] __asm__("s_09578a94");
extern const char k09578b78_085a3aa8[] __asm__("s_09578b78");
extern const CHBTraceInfo ti_085a3aa8 __asm__("d_09ce1478");
extern const char *const names_085a3aa8[] __asm__("d_09578db4");
extern const char c09578b1c_085a3aa8[] __asm__("s_09578b1c");
extern const char c09578b1c_085a3aa8[] __asm__("s_09578b1c");
extern const char c09578c18_085a3aa8[] __asm__("s_09578c18");
extern const char c09578ba0_085a3aa8[] __asm__("s_09578ba0");
extern const char c09578c64_085a3aa8[] __asm__("s_09578c64");
extern const char c09578bd0_085a3aa8[] __asm__("s_09578bd0");
extern const char c09578c04_085a3aa8[] __asm__("s_09578c04");
extern const char c09578c64_085a3aa8[] __asm__("s_09578c64");
int f085a33cc_085a3aa8(int, int) __asm__("FUN_085a33cc");
void v085a3278_085a3aa8(int, int) __asm__("FUN_085a3278");
void v085a3404_085a3aa8(int, int) __asm__("FUN_085a3404");
class F085a3aa8 {
public:
    char m_p0[4];
    char * m_4;
    int m_8;
    char m_p12[28];
    int m_40;
    int m_44;
    void trigger() __asm__("FUN_085a3aa8");
};
void F085a3aa8::trigger()
{
    CHBTrace trace(&ti_085a3aa8);
    trace.info(c09578ba0_085a3aa8, c09578c64_085a3aa8);
    if (m_40 == 7) {
        hbAssertFailed(292, c09578b1c_085a3aa8);
    } else if (m_44) {
        CHBFormatString msg(c09578bd0_085a3aa8, c09578c04_085a3aa8, c09578c64_085a3aa8);
        hbErrorMsg(295, c09578b1c_085a3aa8, msg.c_str());
    } else {
        bool done = false;
        do {
            m_44 = 1;
            bool processed = true;
            if (f085a33cc_085a3aa8((int)this, 4)) {
                trace.info((const char *)(int)k09578b78_085a3aa8, (int)k09578a94_085a3aa8, (int)k09578a2c_085a3aa8, (int)k09578a18_085a3aa8);
                v085a3404_085a3aa8((int)this, 4);
                (*(void (**)(char *))(*(char **)m_4 + 16))(m_4);
                v085a3278_085a3aa8((int)this, 1);
                m_8 = 1;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09578c18_085a3aa8, names_085a3aa8[m_40]);
            m_44 = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo ti_085a51b0 __asm__("d_09ce1490");
extern const char *const names_085a51b0[] __asm__("d_095799ec");
extern const char c095794dc_085a51b0[] __asm__("s_095794dc");
extern const char c095794dc_085a51b0[] __asm__("s_095794dc");
extern const char c095795d0_085a51b0[] __asm__("s_095795d0");
extern const char c09579550_085a51b0[] __asm__("s_09579550");
extern const char c09579648_085a51b0[] __asm__("s_09579648");
extern const char c09579590_085a51b0[] __asm__("s_09579590");
extern const char c095795c4_085a51b0[] __asm__("s_095795c4");
extern const char c09579648_085a51b0[] __asm__("s_09579648");
int f085a4078_085a51b0(int, int) __asm__("FUN_085a4078");
void v085a475c_085a51b0(int, int, int, int) __asm__("FUN_085a475c");
class F085a51b0 {
public:
    char m_p0[228];
    int m_228;
    int m_232;
    void trigger(int *a1) __asm__("FUN_085a51b0");
};
void F085a51b0::trigger(int *a1)
{
    CHBTrace trace(&ti_085a51b0);
    trace.info(c09579550_085a51b0, c09579648_085a51b0);
    if (m_228 == 54) {
        hbAssertFailed(2718, c095794dc_085a51b0);
    } else if (m_232) {
        CHBFormatString msg(c09579590_085a51b0, c095795c4_085a51b0, c09579648_085a51b0);
        hbErrorMsg(2721, c095794dc_085a51b0, msg.c_str());
    } else {
        bool done = false;
        do {
            m_232 = 1;
            bool processed = true;
            if (a1[0] == 32769 && f085a4078_085a51b0((int)this, 1)) {
                v085a475c_085a51b0((int)this, 0, 1, 45);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c095795d0_085a51b0, names_085a51b0[m_228]);
            m_232 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09578ed0_085a6054[] __asm__("s_09578ed0");
extern const char k09578edc_085a6054[] __asm__("s_09578edc");
extern const char k09579084_085a6054[] __asm__("s_09579084");
extern const char k095790b0_085a6054[] __asm__("s_095790b0");
extern const char k09579510_085a6054[] __asm__("s_09579510");
extern const CHBTraceInfo ti_085a6054 __asm__("d_09ce1490");
extern const char *const names_085a6054[] __asm__("d_095799ec");
extern const char c095794dc_085a6054[] __asm__("s_095794dc");
extern const char c095794dc_085a6054[] __asm__("s_095794dc");
extern const char c095795d0_085a6054[] __asm__("s_095795d0");
extern const char c09579550_085a6054[] __asm__("s_09579550");
extern const char c095796dc_085a6054[] __asm__("s_095796dc");
extern const char c09579590_085a6054[] __asm__("s_09579590");
extern const char c095795c4_085a6054[] __asm__("s_095795c4");
extern const char c095796dc_085a6054[] __asm__("s_095796dc");
int f085a4078_085a6054(int, int) __asm__("FUN_085a4078");
void v085a40b4_085a6054(int, int) __asm__("FUN_085a40b4");
void v085a4174_085a6054(int, int) __asm__("FUN_085a4174");
void v085a475c_085a6054(int, int, int, int) __asm__("FUN_085a475c");
class F085a6054 {
public:
    char m_p0[4];
    char * m_4;
    char m_p8[4];
    int m_12;
    char m_p16[212];
    int m_228;
    int m_232;
    void trigger() __asm__("FUN_085a6054");
};
void F085a6054::trigger()
{
    CHBTrace trace(&ti_085a6054);
    trace.info(c09579550_085a6054, c095796dc_085a6054);
    if (m_228 == 54) {
        hbAssertFailed(2026, c095794dc_085a6054);
    } else if (m_232) {
        CHBFormatString msg(c09579590_085a6054, c095795c4_085a6054, c095796dc_085a6054);
        hbErrorMsg(2029, c095794dc_085a6054, msg.c_str());
    } else {
        bool done = false;
        do {
            m_232 = 1;
            bool processed = true;
            if (f085a4078_085a6054((int)this, 42)) {
                v085a475c_085a6054((int)this, 25, 42, 37);
            } else if (f085a4078_085a6054((int)this, 18)) {
                trace.info((const char *)(int)k09579510_085a6054, (int)k09579084_085a6054, (int)k09578edc_085a6054, (int)k09578ed0_085a6054);
                v085a40b4_085a6054((int)this, 18);
                (*(void (**)(char *, int, int, int, int))(*(char **)m_4 + 108))(m_4, (int)((char *)this + 520), (int)((char *)this + 476), (int)((char *)this + 480), (int)((char *)this + 488));
                v085a4174_085a6054((int)this, 2);
                m_12 = 2;
            } else if (f085a4078_085a6054((int)this, 19)) {
                trace.info((const char *)(int)k09579510_085a6054, (int)k095790b0_085a6054, (int)k09578edc_085a6054, (int)k09578ed0_085a6054);
                v085a40b4_085a6054((int)this, 19);
                (*(void (**)(char *, int, int))(*(char **)m_4 + 112))(m_4, (int)((char *)this + 264), (int)((char *)this + 268));
                v085a4174_085a6054((int)this, 2);
                m_12 = 2;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c095795d0_085a6054, names_085a6054[m_228]);
            m_232 = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo ti_085a687c __asm__("d_09ce1490");
extern const char *const names_085a687c[] __asm__("d_095799ec");
extern const char c095794dc_085a687c[] __asm__("s_095794dc");
extern const char c095794dc_085a687c[] __asm__("s_095794dc");
extern const char c095795d0_085a687c[] __asm__("s_095795d0");
extern const char c09579550_085a687c[] __asm__("s_09579550");
extern const char c09579790_085a687c[] __asm__("s_09579790");
extern const char c09579590_085a687c[] __asm__("s_09579590");
extern const char c095795c4_085a687c[] __asm__("s_095795c4");
extern const char c09579790_085a687c[] __asm__("s_09579790");
int f085a4078_085a687c(int, int) __asm__("FUN_085a4078");
void v085a475c_085a687c(int, int, int, int) __asm__("FUN_085a475c");
class F085a687c {
public:
    char m_p0[228];
    int m_228;
    int m_232;
    void trigger(int *a1) __asm__("FUN_085a687c");
};
void F085a687c::trigger(int *a1)
{
    CHBTrace trace(&ti_085a687c);
    trace.info(c09579550_085a687c, c09579790_085a687c);
    if (m_228 == 54) {
        hbAssertFailed(1621, c095794dc_085a687c);
    } else if (m_232) {
        CHBFormatString msg(c09579590_085a687c, c095795c4_085a687c, c09579790_085a687c);
        hbErrorMsg(1624, c095794dc_085a687c, msg.c_str());
    } else {
        bool done = false;
        do {
            m_232 = 1;
            bool processed = true;
            if (a1[0] == 32769 && f085a4078_085a687c((int)this, 48)) {
                v085a475c_085a687c((int)this, 0, 48, 49);
            } else if (a1[0] == 32771 && f085a4078_085a687c((int)this, 48)) {
                v085a475c_085a687c((int)this, 0, 48, 51);
            } else if (a1[0] == 32776 && f085a4078_085a687c((int)this, 48)) {
                v085a475c_085a687c((int)this, 0, 48, 52);
            } else if (a1[0] == 32770 && f085a4078_085a687c((int)this, 48)) {
                v085a475c_085a687c((int)this, 0, 48, 50);
            } else if (a1[0] == 32777 && f085a4078_085a687c((int)this, 48)) {
                v085a475c_085a687c((int)this, 0, 48, 53);
            } else if (a1[0] == 32774 && f085a4078_085a687c((int)this, 48)) {
                v085a475c_085a687c((int)this, 0, 48, 46);
            } else if (a1[0] == 32775 && f085a4078_085a687c((int)this, 48)) {
                v085a475c_085a687c((int)this, 0, 48, 47);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c095795d0_085a687c, names_085a687c[m_228]);
            m_232 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09578ed0_085a7440[] __asm__("s_09578ed0");
extern const char k09578edc_085a7440[] __asm__("s_09578edc");
extern const char k09579038_085a7440[] __asm__("s_09579038");
extern const char k09579510_085a7440[] __asm__("s_09579510");
extern const CHBTraceInfo ti_085a7440 __asm__("d_09ce1490");
extern const char *const names_085a7440[] __asm__("d_095799ec");
extern const char c095794dc_085a7440[] __asm__("s_095794dc");
extern const char c095794dc_085a7440[] __asm__("s_095794dc");
extern const char c095795d0_085a7440[] __asm__("s_095795d0");
extern const char c09579550_085a7440[] __asm__("s_09579550");
extern const char c095798bc_085a7440[] __asm__("s_095798bc");
extern const char c09579590_085a7440[] __asm__("s_09579590");
extern const char c095795c4_085a7440[] __asm__("s_095795c4");
extern const char c095798bc_085a7440[] __asm__("s_095798bc");
int f085a4078_085a7440(int, int) __asm__("FUN_085a4078");
void v085a40b4_085a7440(int, int) __asm__("FUN_085a40b4");
void v085a4174_085a7440(int, int) __asm__("FUN_085a4174");
void v085a475c_085a7440(int, int, int, int) __asm__("FUN_085a475c");
class F085a7440 {
public:
    char m_p0[4];
    char * m_4;
    char m_p8[4];
    int m_12;
    char m_p16[212];
    int m_228;
    int m_232;
    char m_p236[12];
    int m_248;
    void trigger() __asm__("FUN_085a7440");
};
void F085a7440::trigger()
{
    CHBTrace trace(&ti_085a7440);
    trace.info(c09579550_085a7440, c095798bc_085a7440);
    if (m_228 == 54) {
        hbAssertFailed(1110, c095794dc_085a7440);
    } else if (m_232) {
        CHBFormatString msg(c09579590_085a7440, c095795c4_085a7440, c095798bc_085a7440);
        hbErrorMsg(1113, c095794dc_085a7440, msg.c_str());
    } else {
        bool done = false;
        do {
            m_232 = 1;
            bool processed = true;
            if (m_248 && f085a4078_085a7440((int)this, 38)) {
                v085a475c_085a7440((int)this, 25, 38, 37);
            } else if (!m_248 && f085a4078_085a7440((int)this, 38)) {
                v085a475c_085a7440((int)this, 25, 38, 42);
            } else if (m_248 && f085a4078_085a7440((int)this, 16)) {
                trace.info((const char *)(int)k09579510_085a7440, (int)k09579038_085a7440, (int)k09578edc_085a7440, (int)k09578ed0_085a7440);
                v085a40b4_085a7440((int)this, 16);
                (*(void (**)(char *, int, int, int, int))(*(char **)m_4 + 108))(m_4, (int)((char *)this + 520), (int)((char *)this + 476), (int)((char *)this + 480), (int)((char *)this + 488));
                v085a4174_085a7440((int)this, 2);
                m_12 = 2;
            } else if (!m_248 && f085a4078_085a7440((int)this, 16)) {
                v085a475c_085a7440((int)this, 1, 16, 18);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c095795d0_085a7440, names_085a7440[m_228]);
            m_232 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09578ed0_085a763c[] __asm__("s_09578ed0");
extern const char k09578edc_085a763c[] __asm__("s_09578edc");
extern const char k09578fb4_085a763c[] __asm__("s_09578fb4");
extern const char k09579124_085a763c[] __asm__("s_09579124");
extern const char k09579168_085a763c[] __asm__("s_09579168");
extern const char k09579190_085a763c[] __asm__("s_09579190");
extern const char k095791b8_085a763c[] __asm__("s_095791b8");
extern const char k095792a4_085a763c[] __asm__("s_095792a4");
extern const char k09579390_085a763c[] __asm__("s_09579390");
extern const char k09579510_085a763c[] __asm__("s_09579510");
extern const CHBTraceInfo ti_085a763c __asm__("d_09ce1490");
extern const char *const names_085a763c[] __asm__("d_095799ec");
extern const char c095794dc_085a763c[] __asm__("s_095794dc");
extern const char c095794dc_085a763c[] __asm__("s_095794dc");
extern const char c095795d0_085a763c[] __asm__("s_095795d0");
extern const char c09579550_085a763c[] __asm__("s_09579550");
extern const char c095798f0_085a763c[] __asm__("s_095798f0");
extern const char c09579590_085a763c[] __asm__("s_09579590");
extern const char c095795c4_085a763c[] __asm__("s_095795c4");
extern const char c095798f0_085a763c[] __asm__("s_095798f0");
int f085a4078_085a763c(int, int) __asm__("FUN_085a4078");
void v085a40b4_085a763c(int, int) __asm__("FUN_085a40b4");
void v085a4174_085a763c(int, int) __asm__("FUN_085a4174");
void v085a475c_085a763c(int, int, int, int) __asm__("FUN_085a475c");
class F085a763c {
public:
    char m_p0[4];
    char * m_4;
    char m_p8[4];
    int m_12;
    char m_p16[92];
    int m_108;
    char m_p112[116];
    int m_228;
    int m_232;
    void trigger() __asm__("FUN_085a763c");
};
void F085a763c::trigger()
{
    CHBTrace trace(&ti_085a763c);
    trace.info(c09579550_085a763c, c095798f0_085a763c);
    if (m_228 == 54) {
        hbAssertFailed(951, c095794dc_085a763c);
    } else if (m_232) {
        CHBFormatString msg(c09579590_085a763c, c095795c4_085a763c, c095798f0_085a763c);
        hbErrorMsg(954, c095794dc_085a763c, msg.c_str());
    } else {
        bool done = false;
        do {
            m_232 = 1;
            bool processed = true;
            if (f085a4078_085a763c((int)this, 36)) {
                trace.info((const char *)(int)k09579510_085a763c, (int)k095792a4_085a763c, (int)k095791b8_085a763c, (int)k09579190_085a763c);
                v085a40b4_085a763c((int)this, 36);
                (*(void (**)(char *, int, int))(*(char **)m_4 + 180))(m_4, (int)((char *)this + 552), (int)((char *)this + 348));
                v085a4174_085a763c((int)this, 27);
                m_108 = 27;
            } else if (f085a4078_085a763c((int)this, 43)) {
                trace.info((const char *)(int)k09579510_085a763c, (int)k09579390_085a763c, (int)k095791b8_085a763c, (int)k09579190_085a763c);
                v085a40b4_085a763c((int)this, 43);
                (*(void (**)(char *, int))(*(char **)m_4 + 184))(m_4, (int)((char *)this + 584));
                v085a4174_085a763c((int)this, 27);
                m_108 = 27;
            } else if (f085a4078_085a763c((int)this, 11)) {
                trace.info((const char *)(int)k09579510_085a763c, (int)k09578fb4_085a763c, (int)k09578edc_085a763c, (int)k09578ed0_085a763c);
                v085a40b4_085a763c((int)this, 11);
                (*(void (**)(char *, int, int))(*(char **)m_4 + 180))(m_4, (int)((char *)this + 552), (int)((char *)this + 348));
                v085a4174_085a763c((int)this, 2);
                m_12 = 2;
            } else if (f085a4078_085a763c((int)this, 20)) {
                v085a475c_085a763c((int)this, 1, 20, 21);
            } else if (f085a4078_085a763c((int)this, 22)) {
                trace.info((const char *)(int)k09579510_085a763c, (int)k09579124_085a763c, (int)k09578edc_085a763c, (int)k09578ed0_085a763c);
                v085a40b4_085a763c((int)this, 22);
                (*(void (**)(char *, int, int, int, int, int, int))(*(char **)m_4 + 104))(m_4, (int)((char *)this + 736), (int)((char *)this + 620), (int)((char *)this + 624), (int)((char *)this + 704), (int)((char *)this + 648), (int)((char *)this + 652));
                v085a4174_085a763c((int)this, 2);
                m_12 = 2;
            } else if (f085a4078_085a763c((int)this, 17)) {
                v085a475c_085a763c((int)this, 1, 17, 23);
            } else if (f085a4078_085a763c((int)this, 24)) {
                trace.info((const char *)(int)k09579510_085a763c, (int)k09579168_085a763c, (int)k09578edc_085a763c, (int)k09578ed0_085a763c);
                v085a40b4_085a763c((int)this, 24);
                (*(void (**)(char *, int))(*(char **)m_4 + 184))(m_4, (int)((char *)this + 584));
                v085a4174_085a763c((int)this, 2);
                m_12 = 2;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c095795d0_085a763c, names_085a763c[m_228]);
            m_232 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09579bfc_085a918c[] __asm__("s_09579bfc");
extern const char k09579c10_085a918c[] __asm__("s_09579c10");
extern const char k09579c70_085a918c[] __asm__("s_09579c70");
extern const char k09579d08_085a918c[] __asm__("s_09579d08");
extern const CHBTraceInfo ti_085a918c __asm__("d_09ce14a8");
extern const char *const names_085a918c[] __asm__("d_09579f14");
extern const char c09579cb4_085a918c[] __asm__("s_09579cb4");
extern const char c09579cb4_085a918c[] __asm__("s_09579cb4");
extern const char c09579dac_085a918c[] __asm__("s_09579dac");
extern const char c09579d30_085a918c[] __asm__("s_09579d30");
extern const char c09579e40_085a918c[] __asm__("s_09579e40");
extern const char c09579d68_085a918c[] __asm__("s_09579d68");
extern const char c09579d9c_085a918c[] __asm__("s_09579d9c");
extern const char c09579e40_085a918c[] __asm__("s_09579e40");
int f085a8a84_085a918c(int, int) __asm__("FUN_085a8a84");
void v085a88e4_085a918c(int, int) __asm__("FUN_085a88e4");
void v085a8abc_085a918c(int, int) __asm__("FUN_085a8abc");
class F085a918c {
public:
    char m_p0[4];
    char * m_4;
    char m_p8[4];
    int m_12;
    char m_p16[28];
    int m_44;
    int m_48;
    void trigger() __asm__("FUN_085a918c");
};
void F085a918c::trigger()
{
    CHBTrace trace(&ti_085a918c);
    trace.info(c09579d30_085a918c, c09579e40_085a918c);
    if (m_44 == 8) {
        hbAssertFailed(274, c09579cb4_085a918c);
    } else if (m_48) {
        CHBFormatString msg(c09579d68_085a918c, c09579d9c_085a918c, c09579e40_085a918c);
        hbErrorMsg(277, c09579cb4_085a918c, msg.c_str());
    } else {
        bool done = false;
        do {
            m_48 = 1;
            bool processed = true;
            if (f085a8a84_085a918c((int)this, 6)) {
                trace.info((const char *)(int)k09579d08_085a918c, (int)k09579c70_085a918c, (int)k09579c10_085a918c, (int)k09579bfc_085a918c);
                v085a8abc_085a918c((int)this, 6);
                (*(void (**)(char *, int, int))(*(char **)m_4 + 36))(m_4, (int)((char *)this + 360), (int)((char *)this + 64));
                v085a88e4_085a918c((int)this, 2);
                m_12 = 2;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09579dac_085a918c, names_085a918c[m_44]);
            m_48 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09579bfc_085a92e8[] __asm__("s_09579bfc");
extern const char k09579c10_085a92e8[] __asm__("s_09579c10");
extern const char k09579c1c_085a92e8[] __asm__("s_09579c1c");
extern const char k09579c34_085a92e8[] __asm__("s_09579c34");
extern const char k09579c50_085a92e8[] __asm__("s_09579c50");
extern const char k09579c88_085a92e8[] __asm__("s_09579c88");
extern const char k09579d08_085a92e8[] __asm__("s_09579d08");
extern const CHBTraceInfo ti_085a92e8 __asm__("d_09ce14a8");
extern const char *const names_085a92e8[] __asm__("d_09579f14");
extern const char c09579cb4_085a92e8[] __asm__("s_09579cb4");
extern const char c09579cb4_085a92e8[] __asm__("s_09579cb4");
extern const char c09579dac_085a92e8[] __asm__("s_09579dac");
extern const char c09579d30_085a92e8[] __asm__("s_09579d30");
extern const char c09579e60_085a92e8[] __asm__("s_09579e60");
extern const char c09579d68_085a92e8[] __asm__("s_09579d68");
extern const char c09579d9c_085a92e8[] __asm__("s_09579d9c");
extern const char c09579e60_085a92e8[] __asm__("s_09579e60");
int f085a8a84_085a92e8(int, int) __asm__("FUN_085a8a84");
void v085a88e4_085a92e8(int, int) __asm__("FUN_085a88e4");
void v085a8abc_085a92e8(int, int) __asm__("FUN_085a8abc");
class F085a92e8 {
public:
    char m_p0[4];
    char * m_4;
    char m_p8[4];
    int m_12;
    char m_p16[28];
    int m_44;
    int m_48;
    void trigger() __asm__("FUN_085a92e8");
};
void F085a92e8::trigger()
{
    CHBTrace trace(&ti_085a92e8);
    trace.info(c09579d30_085a92e8, c09579e60_085a92e8);
    if (m_44 == 8) {
        hbAssertFailed(157, c09579cb4_085a92e8);
    } else if (m_48) {
        CHBFormatString msg(c09579d68_085a92e8, c09579d9c_085a92e8, c09579e60_085a92e8);
        hbErrorMsg(160, c09579cb4_085a92e8, msg.c_str());
    } else {
        bool done = false;
        do {
            m_48 = 1;
            bool processed = true;
            if (f085a8a84_085a92e8((int)this, 3)) {
                trace.info((const char *)(int)k09579d08_085a92e8, (int)k09579c1c_085a92e8, (int)k09579c10_085a92e8, (int)k09579bfc_085a92e8);
                v085a8abc_085a92e8((int)this, 3);
                (*(void (**)(char *, int, int))(*(char **)m_4 + 12))(m_4, (int)((char *)this + 52), (int)((char *)this + 56));
                v085a88e4_085a92e8((int)this, 2);
                m_12 = 2;
            } else if (f085a8a84_085a92e8((int)this, 4)) {
                trace.info((const char *)(int)k09579d08_085a92e8, (int)k09579c34_085a92e8, (int)k09579c10_085a92e8, (int)k09579bfc_085a92e8);
                v085a8abc_085a92e8((int)this, 4);
                (*(void (**)(char *, int))(*(char **)m_4 + 20))(m_4, (int)((char *)this + 52));
                v085a88e4_085a92e8((int)this, 2);
                m_12 = 2;
            } else if (f085a8a84_085a92e8((int)this, 5)) {
                trace.info((const char *)(int)k09579d08_085a92e8, (int)k09579c50_085a92e8, (int)k09579c10_085a92e8, (int)k09579bfc_085a92e8);
                v085a8abc_085a92e8((int)this, 5);
                (*(void (**)(char *, int))(*(char **)m_4 + 28))(m_4, (int)((char *)this + 52));
                v085a88e4_085a92e8((int)this, 2);
                m_12 = 2;
            } else if (f085a8a84_085a92e8((int)this, 7)) {
                trace.info((const char *)(int)k09579d08_085a92e8, (int)k09579c88_085a92e8, (int)k09579c10_085a92e8, (int)k09579bfc_085a92e8);
                v085a8abc_085a92e8((int)this, 7);
                (*(void (**)(char *, int))(*(char **)m_4 + 44))(m_4, (int)((char *)this + 52));
                v085a88e4_085a92e8((int)this, 2);
                m_12 = 2;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c09579dac_085a92e8, names_085a92e8[m_44]);
            m_48 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09579f90_085a99c4[] __asm__("s_09579f90");
extern const char k09579f98_085a99c4[] __asm__("s_09579f98");
extern const char k0957a018_085a99c4[] __asm__("s_0957a018");
extern const char k0957a0a0_085a99c4[] __asm__("s_0957a0a0");
extern const CHBTraceInfo ti_085a99c4 __asm__("d_09ce14c0");
extern const char *const names_085a99c4[] __asm__("d_0957a29c");
extern const char c0957a05c_085a99c4[] __asm__("s_0957a05c");
extern const char c0957a05c_085a99c4[] __asm__("s_0957a05c");
extern const char c0957a13c_085a99c4[] __asm__("s_0957a13c");
extern const char c0957a0c8_085a99c4[] __asm__("s_0957a0c8");
extern const char c0957a0e0_085a99c4[] __asm__("s_0957a0e0");
extern const char c0957a100_085a99c4[] __asm__("s_0957a100");
extern const char c0957a134_085a99c4[] __asm__("s_0957a134");
extern const char c0957a0e0_085a99c4[] __asm__("s_0957a0e0");
int f085a9788_085a99c4(int, int) __asm__("FUN_085a9788");
void v085a9638_085a99c4(int, int) __asm__("FUN_085a9638");
void v085a97c0_085a99c4(int, int) __asm__("FUN_085a97c0");
class F085a99c4 {
public:
    char m_p0[4];
    char * m_4;
    int m_8;
    char m_p12[28];
    int m_40;
    int m_44;
    void trigger() __asm__("FUN_085a99c4");
};
void F085a99c4::trigger()
{
    CHBTrace trace(&ti_085a99c4);
    trace.info(c0957a0c8_085a99c4, c0957a0e0_085a99c4);
    if (m_40 == 7) {
        hbAssertFailed(422, c0957a05c_085a99c4);
    } else if (m_44) {
        CHBFormatString msg(c0957a100_085a99c4, c0957a134_085a99c4, c0957a0e0_085a99c4);
        hbErrorMsg(425, c0957a05c_085a99c4, msg.c_str());
    } else {
        bool done = false;
        do {
            m_44 = 1;
            bool processed = true;
            if (f085a9788_085a99c4((int)this, 6)) {
                trace.info((const char *)(int)k0957a0a0_085a99c4, (int)k0957a018_085a99c4, (int)k09579f98_085a99c4, (int)k09579f90_085a99c4);
                v085a97c0_085a99c4((int)this, 6);
                (*(void (**)(char *, int))(*(char **)m_4 + 24))(m_4, (int)((char *)this + 84));
                v085a9638_085a99c4((int)this, 1);
                m_8 = 1;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c0957a13c_085a99c4, names_085a99c4[m_40]);
            m_44 = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo ti_085a9e70 __asm__("d_09ce14c0");
extern const char *const names_085a9e70[] __asm__("d_0957a29c");
extern const char c0957a05c_085a9e70[] __asm__("s_0957a05c");
extern const char c0957a05c_085a9e70[] __asm__("s_0957a05c");
extern const char c0957a13c_085a9e70[] __asm__("s_0957a13c");
extern const char c0957a0c8_085a9e70[] __asm__("s_0957a0c8");
extern const char c0957a1cc_085a9e70[] __asm__("s_0957a1cc");
extern const char c0957a100_085a9e70[] __asm__("s_0957a100");
extern const char c0957a134_085a9e70[] __asm__("s_0957a134");
extern const char c0957a1cc_085a9e70[] __asm__("s_0957a1cc");
class F085a9e70 {
public:
    char m_p0[40];
    int m_40;
    int m_44;
    void trigger() __asm__("FUN_085a9e70");
};
void F085a9e70::trigger()
{
    CHBTrace trace(&ti_085a9e70);
    trace.info(c0957a0c8_085a9e70, c0957a1cc_085a9e70);
    if (m_40 == 7) {
        hbAssertFailed(241, c0957a05c_085a9e70);
    } else if (m_44) {
        CHBFormatString msg(c0957a100_085a9e70, c0957a134_085a9e70, c0957a1cc_085a9e70);
        hbErrorMsg(244, c0957a05c_085a9e70, msg.c_str());
    } else {
        bool done = false;
        do {
            m_44 = 1;
            bool processed = true;
            processed = false;
            if (trace.isEnabled(8) && !processed)
                trace.info(c0957a13c_085a9e70, names_085a9e70[m_40]);
            m_44 = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo ti_085aa078 __asm__("d_09ce14c0");
extern const char *const names_085aa078[] __asm__("d_0957a29c");
extern const char c0957a05c_085aa078[] __asm__("s_0957a05c");
extern const char c0957a05c_085aa078[] __asm__("s_0957a05c");
extern const char c0957a13c_085aa078[] __asm__("s_0957a13c");
extern const char c0957a0c8_085aa078[] __asm__("s_0957a0c8");
extern const char c0957a208_085aa078[] __asm__("s_0957a208");
extern const char c0957a100_085aa078[] __asm__("s_0957a100");
extern const char c0957a134_085aa078[] __asm__("s_0957a134");
extern const char c0957a208_085aa078[] __asm__("s_0957a208");
int f085a9788_085aa078(int, int) __asm__("FUN_085a9788");
void v085a9874_085aa078(int, int, int, int) __asm__("FUN_085a9874");
class F085aa078 {
public:
    char m_p0[40];
    int m_40;
    int m_44;
    int m_48;
    void trigger() __asm__("FUN_085aa078");
};
void F085aa078::trigger()
{
    CHBTrace trace(&ti_085aa078);
    trace.info(c0957a0c8_085aa078, c0957a208_085aa078);
    if (m_40 == 7) {
        hbAssertFailed(144, c0957a05c_085aa078);
    } else if (m_44) {
        CHBFormatString msg(c0957a100_085aa078, c0957a134_085aa078, c0957a208_085aa078);
        hbErrorMsg(147, c0957a05c_085aa078, msg.c_str());
    } else {
        bool done = false;
        do {
            m_44 = 1;
            bool processed = true;
            if (!m_48 && f085a9788_085aa078((int)this, 1)) {
                v085a9874_085aa078((int)this, 0, 1, 2);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c0957a13c_085aa078, names_085aa078[m_40]);
            m_44 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k0957a344_085aa6d0[] __asm__("s_0957a344");
extern const char k0957a358_085aa6d0[] __asm__("s_0957a358");
extern const char k0957a43c_085aa6d0[] __asm__("s_0957a43c");
extern const char k0957a4d8_085aa6d0[] __asm__("s_0957a4d8");
extern const CHBTraceInfo ti_085aa6d0 __asm__("d_09ce14d8");
extern const char *const names_085aa6d0[] __asm__("d_0957a7a8");
extern const char c0957a48c_085aa6d0[] __asm__("s_0957a48c");
extern const char c0957a48c_085aa6d0[] __asm__("s_0957a48c");
extern const char c0957a58c_085aa6d0[] __asm__("s_0957a58c");
extern const char c0957a500_085aa6d0[] __asm__("s_0957a500");
extern const char c0957a518_085aa6d0[] __asm__("s_0957a518");
extern const char c0957a54c_085aa6d0[] __asm__("s_0957a54c");
extern const char c0957a580_085aa6d0[] __asm__("s_0957a580");
extern const char c0957a518_085aa6d0[] __asm__("s_0957a518");
int f085aa554_085aa6d0(int, int) __asm__("FUN_085aa554");
void v085aa3b4_085aa6d0(int, int) __asm__("FUN_085aa3b4");
void v085aa58c_085aa6d0(int, int) __asm__("FUN_085aa58c");
class F085aa6d0 {
public:
    char m_p0[4];
    char * m_4;
    char m_p8[4];
    int m_12;
    char m_p16[40];
    int m_56;
    int m_60;
    void trigger() __asm__("FUN_085aa6d0");
};
void F085aa6d0::trigger()
{
    CHBTrace trace(&ti_085aa6d0);
    trace.info(c0957a500_085aa6d0, c0957a518_085aa6d0);
    if (m_56 == 11) {
        hbAssertFailed(805, c0957a48c_085aa6d0);
    } else if (m_60) {
        CHBFormatString msg(c0957a54c_085aa6d0, c0957a580_085aa6d0, c0957a518_085aa6d0);
        hbErrorMsg(808, c0957a48c_085aa6d0, msg.c_str());
    } else {
        bool done = false;
        do {
            m_60 = 1;
            bool processed = true;
            if (f085aa554_085aa6d0((int)this, 10)) {
                trace.info((const char *)(int)k0957a4d8_085aa6d0, (int)k0957a43c_085aa6d0, (int)k0957a358_085aa6d0, (int)k0957a344_085aa6d0);
                v085aa58c_085aa6d0((int)this, 10);
                (*(void (**)(char *, int))(*(char **)m_4 + 68))(m_4, (int)((char *)this + 64));
                v085aa3b4_085aa6d0((int)this, 2);
                m_12 = 2;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c0957a58c_085aa6d0, names_085aa6d0[m_56]);
            m_60 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k0957a344_085aaed0[] __asm__("s_0957a344");
extern const char k0957a358_085aaed0[] __asm__("s_0957a358");
extern const char k0957a3c4_085aaed0[] __asm__("s_0957a3c4");
extern const char k0957a4d8_085aaed0[] __asm__("s_0957a4d8");
extern const CHBTraceInfo ti_085aaed0 __asm__("d_09ce14d8");
extern const char *const names_085aaed0[] __asm__("d_0957a7a8");
extern const char c0957a48c_085aaed0[] __asm__("s_0957a48c");
extern const char c0957a48c_085aaed0[] __asm__("s_0957a48c");
extern const char c0957a58c_085aaed0[] __asm__("s_0957a58c");
extern const char c0957a500_085aaed0[] __asm__("s_0957a500");
extern const char c0957a67c_085aaed0[] __asm__("s_0957a67c");
extern const char c0957a54c_085aaed0[] __asm__("s_0957a54c");
extern const char c0957a580_085aaed0[] __asm__("s_0957a580");
extern const char c0957a67c_085aaed0[] __asm__("s_0957a67c");
int f085aa554_085aaed0(int, int) __asm__("FUN_085aa554");
void v085aa3b4_085aaed0(int, int) __asm__("FUN_085aa3b4");
void v085aa58c_085aaed0(int, int) __asm__("FUN_085aa58c");
class F085aaed0 {
public:
    char m_p0[4];
    char * m_4;
    char m_p8[4];
    int m_12;
    char m_p16[40];
    int m_56;
    int m_60;
    void trigger() __asm__("FUN_085aaed0");
};
void F085aaed0::trigger()
{
    CHBTrace trace(&ti_085aaed0);
    trace.info(c0957a500_085aaed0, c0957a67c_085aaed0);
    if (m_56 == 11) {
        hbAssertFailed(460, c0957a48c_085aaed0);
    } else if (m_60) {
        CHBFormatString msg(c0957a54c_085aaed0, c0957a580_085aaed0, c0957a67c_085aaed0);
        hbErrorMsg(463, c0957a48c_085aaed0, msg.c_str());
    } else {
        bool done = false;
        do {
            m_60 = 1;
            bool processed = true;
            if (f085aa554_085aaed0((int)this, 6)) {
                trace.info((const char *)(int)k0957a4d8_085aaed0, (int)k0957a3c4_085aaed0, (int)k0957a358_085aaed0, (int)k0957a344_085aaed0);
                v085aa58c_085aaed0((int)this, 6);
                (*(void (**)(char *, int, int))(*(char **)m_4 + 36))(m_4, (int)((char *)this + 96), (int)((char *)this + 124));
                v085aa3b4_085aaed0((int)this, 2);
                m_12 = 2;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c0957a58c_085aaed0, names_085aaed0[m_56]);
            m_60 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k0957a344_085ab028[] __asm__("s_0957a344");
extern const char k0957a358_085ab028[] __asm__("s_0957a358");
extern const char k0957a3ac_085ab028[] __asm__("s_0957a3ac");
extern const char k0957a3e0_085ab028[] __asm__("s_0957a3e0");
extern const char k0957a400_085ab028[] __asm__("s_0957a400");
extern const char k0957a41c_085ab028[] __asm__("s_0957a41c");
extern const char k0957a4d8_085ab028[] __asm__("s_0957a4d8");
extern const CHBTraceInfo ti_085ab028 __asm__("d_09ce14d8");
extern const char *const names_085ab028[] __asm__("d_0957a7a8");
extern const char c0957a48c_085ab028[] __asm__("s_0957a48c");
extern const char c0957a48c_085ab028[] __asm__("s_0957a48c");
extern const char c0957a58c_085ab028[] __asm__("s_0957a58c");
extern const char c0957a500_085ab028[] __asm__("s_0957a500");
extern const char c0957a69c_085ab028[] __asm__("s_0957a69c");
extern const char c0957a54c_085ab028[] __asm__("s_0957a54c");
extern const char c0957a580_085ab028[] __asm__("s_0957a580");
extern const char c0957a69c_085ab028[] __asm__("s_0957a69c");
int f085aa554_085ab028(int, int) __asm__("FUN_085aa554");
void v085aa3b4_085ab028(int, int) __asm__("FUN_085aa3b4");
void v085aa58c_085ab028(int, int) __asm__("FUN_085aa58c");
class F085ab028 {
public:
    char m_p0[4];
    char * m_4;
    char m_p8[4];
    int m_12;
    char m_p16[40];
    int m_56;
    int m_60;
    void trigger() __asm__("FUN_085ab028");
};
void F085ab028::trigger()
{
    CHBTrace trace(&ti_085ab028);
    trace.info(c0957a500_085ab028, c0957a69c_085ab028);
    if (m_56 == 11) {
        hbAssertFailed(343, c0957a48c_085ab028);
    } else if (m_60) {
        CHBFormatString msg(c0957a54c_085ab028, c0957a580_085ab028, c0957a69c_085ab028);
        hbErrorMsg(346, c0957a48c_085ab028, msg.c_str());
    } else {
        bool done = false;
        do {
            m_60 = 1;
            bool processed = true;
            if (f085aa554_085ab028((int)this, 5)) {
                trace.info((const char *)(int)k0957a4d8_085ab028, (int)k0957a3ac_085ab028, (int)k0957a358_085ab028, (int)k0957a344_085ab028);
                v085aa58c_085ab028((int)this, 5);
                (*(void (**)(char *, int, int, int))(*(char **)m_4 + 28))(m_4, (int)((char *)this + 64), (int)((char *)this + 88), (int)((char *)this + 72));
                v085aa3b4_085ab028((int)this, 2);
                m_12 = 2;
            } else if (f085aa554_085ab028((int)this, 7)) {
                trace.info((const char *)(int)k0957a4d8_085ab028, (int)k0957a3e0_085ab028, (int)k0957a358_085ab028, (int)k0957a344_085ab028);
                v085aa58c_085ab028((int)this, 7);
                (*(void (**)(char *, int, int))(*(char **)m_4 + 44))(m_4, (int)((char *)this + 64), (int)((char *)this + 72));
                v085aa3b4_085ab028((int)this, 2);
                m_12 = 2;
            } else if (f085aa554_085ab028((int)this, 8)) {
                trace.info((const char *)(int)k0957a4d8_085ab028, (int)k0957a400_085ab028, (int)k0957a358_085ab028, (int)k0957a344_085ab028);
                v085aa58c_085ab028((int)this, 8);
                (*(void (**)(char *, int, int))(*(char **)m_4 + 52))(m_4, (int)((char *)this + 64), (int)((char *)this + 72));
                v085aa3b4_085ab028((int)this, 2);
                m_12 = 2;
            } else if (f085aa554_085ab028((int)this, 9)) {
                trace.info((const char *)(int)k0957a4d8_085ab028, (int)k0957a41c_085ab028, (int)k0957a358_085ab028, (int)k0957a344_085ab028);
                v085aa58c_085ab028((int)this, 9);
                (*(void (**)(char *, int, int))(*(char **)m_4 + 60))(m_4, (int)((char *)this + 64), (int)((char *)this + 72));
                v085aa3b4_085ab028((int)this, 2);
                m_12 = 2;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c0957a58c_085ab028, names_085ab028[m_56]);
            m_60 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k0957a344_085ab37c[] __asm__("s_0957a344");
extern const char k0957a358_085ab37c[] __asm__("s_0957a358");
extern const char k0957a364_085ab37c[] __asm__("s_0957a364");
extern const char k0957a388_085ab37c[] __asm__("s_0957a388");
extern const char k0957a4d8_085ab37c[] __asm__("s_0957a4d8");
extern const CHBTraceInfo ti_085ab37c __asm__("d_09ce14d8");
extern const char *const names_085ab37c[] __asm__("d_0957a7a8");
extern const char c0957a48c_085ab37c[] __asm__("s_0957a48c");
extern const char c0957a48c_085ab37c[] __asm__("s_0957a48c");
extern const char c0957a58c_085ab37c[] __asm__("s_0957a58c");
extern const char c0957a500_085ab37c[] __asm__("s_0957a500");
extern const char c0957a6dc_085ab37c[] __asm__("s_0957a6dc");
extern const char c0957a54c_085ab37c[] __asm__("s_0957a54c");
extern const char c0957a580_085ab37c[] __asm__("s_0957a580");
extern const char c0957a6dc_085ab37c[] __asm__("s_0957a6dc");
int f085aa554_085ab37c(int, int) __asm__("FUN_085aa554");
void v085aa3b4_085ab37c(int, int) __asm__("FUN_085aa3b4");
void v085aa58c_085ab37c(int, int) __asm__("FUN_085aa58c");
class F085ab37c {
public:
    char m_p0[4];
    char * m_4;
    char m_p8[4];
    int m_12;
    char m_p16[40];
    int m_56;
    int m_60;
    void trigger() __asm__("FUN_085ab37c");
};
void F085ab37c::trigger()
{
    CHBTrace trace(&ti_085ab37c);
    trace.info(c0957a500_085ab37c, c0957a6dc_085ab37c);
    if (m_56 == 11) {
        hbAssertFailed(218, c0957a48c_085ab37c);
    } else if (m_60) {
        CHBFormatString msg(c0957a54c_085ab37c, c0957a580_085ab37c, c0957a6dc_085ab37c);
        hbErrorMsg(221, c0957a48c_085ab37c, msg.c_str());
    } else {
        bool done = false;
        do {
            m_60 = 1;
            bool processed = true;
            if (f085aa554_085ab37c((int)this, 3)) {
                trace.info((const char *)(int)k0957a4d8_085ab37c, (int)k0957a364_085ab37c, (int)k0957a358_085ab37c, (int)k0957a344_085ab37c);
                v085aa58c_085ab37c((int)this, 3);
                (*(void (**)(char *, int, int, int))(*(char **)m_4 + 12))(m_4, (int)((char *)this + 64), (int)((char *)this + 68), (int)((char *)this + 72));
                v085aa3b4_085ab37c((int)this, 2);
                m_12 = 2;
            } else if (f085aa554_085ab37c((int)this, 4)) {
                trace.info((const char *)(int)k0957a4d8_085ab37c, (int)k0957a388_085ab37c, (int)k0957a358_085ab37c, (int)k0957a344_085ab37c);
                v085aa58c_085ab37c((int)this, 4);
                (*(void (**)(char *, int, int, int))(*(char **)m_4 + 20))(m_4, (int)((char *)this + 64), (int)((char *)this + 68), (int)((char *)this + 72));
                v085aa3b4_085ab37c((int)this, 2);
                m_12 = 2;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c0957a58c_085ab37c, names_085ab37c[m_56]);
            m_60 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09656564_0881c4f0[] __asm__("s_09656564");
extern const char k09656570_0881c4f0[] __asm__("s_09656570");
extern const char k096565a0_0881c4f0[] __asm__("s_096565a0");
extern const char k096565ac_0881c4f0[] __asm__("s_096565ac");
extern const char k09656860_0881c4f0[] __asm__("s_09656860");
extern const CHBTraceInfo ti_0881c4f0 __asm__("d_09cfc71c");
extern const char *const names_0881c4f0[] __asm__("d_096570c8");
extern const char c09656800_0881c4f0[] __asm__("s_09656800");
extern const char c09656800_0881c4f0[] __asm__("s_09656800");
extern const char c0965691c_0881c4f0[] __asm__("s_0965691c");
extern const char c09656bdc_0881c4f0[] __asm__("s_09656bdc");
extern const char c09656d70_0881c4f0[] __asm__("s_09656d70");
extern const char c096568dc_0881c4f0[] __asm__("s_096568dc");
extern const char c09656910_0881c4f0[] __asm__("s_09656910");
extern const char c09656d70_0881c4f0[] __asm__("s_09656d70");
int f0881a738_0881c4f0(int, int) __asm__("FUN_0881a738");
class F0881c4f0 {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[128];
    int m_164;
    int m_168;
    void trigger(int a1, int a2) __asm__("FUN_0881c4f0");
};
void F0881c4f0::trigger(int a1, int a2)
{
    CHBTrace trace(&ti_0881c4f0);
    trace.info(c09656bdc_0881c4f0, c09656d70_0881c4f0);
    if (m_164 == 31) {
        hbAssertFailed(1824, c09656800_0881c4f0);
    } else if (m_168) {
        CHBFormatString msg(c096568dc_0881c4f0, c09656910_0881c4f0, c09656d70_0881c4f0);
        hbErrorMsg(1827, c09656800_0881c4f0, msg.c_str());
    } else {
        bool done = false;
        do {
            m_168 = 1;
            bool processed = true;
            if (f0881a738_0881c4f0((int)this, 5)) {
                trace.info((const char *)(int)k09656860_0881c4f0, (int)k096565ac_0881c4f0, (int)k096565ac_0881c4f0, (int)k096565a0_0881c4f0);
                (*(void (**)(char *, int, int))(*(char **)m_32 + 88))(m_32, a1, a2);
            } else if (f0881a738_0881c4f0((int)this, 1)) {
                trace.info((const char *)(int)k09656860_0881c4f0, (int)k09656570_0881c4f0, (int)k09656570_0881c4f0, (int)k09656564_0881c4f0);
                (*(void (**)(char *))(*(char **)m_32 + 24))(m_32);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c0965691c_0881c4f0, names_0881c4f0[m_164]);
            m_168 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09656570_0881d51c[] __asm__("s_09656570");
extern const char k096565e8_0881d51c[] __asm__("s_096565e8");
extern const char k09656618_0881d51c[] __asm__("s_09656618");
extern const char k09656860_0881d51c[] __asm__("s_09656860");
extern const CHBTraceInfo ti_0881d51c __asm__("d_09cfc71c");
extern const char *const names_0881d51c[] __asm__("d_096570c8");
extern const char c09656800_0881d51c[] __asm__("s_09656800");
extern const char c09656800_0881d51c[] __asm__("s_09656800");
extern const char c0965691c_0881d51c[] __asm__("s_0965691c");
extern const char c09656bdc_0881d51c[] __asm__("s_09656bdc");
extern const char c09656ed0_0881d51c[] __asm__("s_09656ed0");
extern const char c096568dc_0881d51c[] __asm__("s_096568dc");
extern const char c09656910_0881d51c[] __asm__("s_09656910");
extern const char c09656ed0_0881d51c[] __asm__("s_09656ed0");
int f0881a738_0881d51c(int, int) __asm__("FUN_0881a738");
void v0881a4d8_0881d51c(int, int) __asm__("FUN_0881a4d8");
void v0881a774_0881d51c(int, int) __asm__("FUN_0881a774");
void v0881a85c_0881d51c(int, int, int, int) __asm__("FUN_0881a85c");
class F0881d51c {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[4];
    int m_40;
    char m_p44[120];
    int m_164;
    int m_168;
    void trigger(int *a1) __asm__("FUN_0881d51c");
};
void F0881d51c::trigger(int *a1)
{
    CHBTrace trace(&ti_0881d51c);
    trace.info(c09656bdc_0881d51c, c09656ed0_0881d51c);
    if (m_164 == 31) {
        hbAssertFailed(1036, c09656800_0881d51c);
    } else if (m_168) {
        CHBFormatString msg(c096568dc_0881d51c, c09656910_0881d51c, c09656ed0_0881d51c);
        hbErrorMsg(1039, c09656800_0881d51c, msg.c_str());
    } else {
        bool done = false;
        do {
            m_168 = 1;
            bool processed = true;
            if (!a1[0] && f0881a738_0881d51c((int)this, 10)) {
                v0881a85c_0881d51c((int)this, 1, 10, 2);
            } else if (f0881a738_0881d51c((int)this, 20)) {
                v0881a85c_0881d51c((int)this, 1, 20, 13);
            } else if (a1[0] == 1 && f0881a738_0881d51c((int)this, 10)) {
                trace.info((const char *)(int)k09656860_0881d51c, (int)k09656618_0881d51c, (int)k096565e8_0881d51c, (int)k09656570_0881d51c);
                v0881a774_0881d51c((int)this, 10);
                (*(void (**)(char *))(*(char **)m_32 + 36))(m_32);
                v0881a4d8_0881d51c((int)this, 8);
                m_40 = 8;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c0965691c_0881d51c, names_0881d51c[m_164]);
            m_168 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09656564_0881ddfc[] __asm__("s_09656564");
extern const char k09656570_0881ddfc[] __asm__("s_09656570");
extern const char k09656580_0881ddfc[] __asm__("s_09656580");
extern const char k096565c0_0881ddfc[] __asm__("s_096565c0");
extern const char k096565d0_0881ddfc[] __asm__("s_096565d0");
extern const char k096565e8_0881ddfc[] __asm__("s_096565e8");
extern const char k096565fc_0881ddfc[] __asm__("s_096565fc");
extern const char k09656618_0881ddfc[] __asm__("s_09656618");
extern const char k0965662c_0881ddfc[] __asm__("s_0965662c");
extern const char k09656860_0881ddfc[] __asm__("s_09656860");
extern const CHBTraceInfo ti_0881ddfc __asm__("d_09cfc71c");
extern const char *const names_0881ddfc[] __asm__("d_096570c8");
extern const char c09656800_0881ddfc[] __asm__("s_09656800");
extern const char c09656800_0881ddfc[] __asm__("s_09656800");
extern const char c0965691c_0881ddfc[] __asm__("s_0965691c");
extern const char c09656bdc_0881ddfc[] __asm__("s_09656bdc");
extern const char c09656f9c_0881ddfc[] __asm__("s_09656f9c");
extern const char c096568dc_0881ddfc[] __asm__("s_096568dc");
extern const char c09656910_0881ddfc[] __asm__("s_09656910");
extern const char c09656f9c_0881ddfc[] __asm__("s_09656f9c");
int f0881a738_0881ddfc(int, int) __asm__("FUN_0881a738");
void v0881a4d8_0881ddfc(int, int) __asm__("FUN_0881a4d8");
void v0881a774_0881ddfc(int, int) __asm__("FUN_0881a774");
class F0881ddfc {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[4];
    int m_40;
    char m_p44[120];
    int m_164;
    int m_168;
    void trigger(int *a1) __asm__("FUN_0881ddfc");
};
void F0881ddfc::trigger(int *a1)
{
    CHBTrace trace(&ti_0881ddfc);
    trace.info(c09656bdc_0881ddfc, c09656f9c_0881ddfc);
    if (m_164 == 31) {
        hbAssertFailed(532, c09656800_0881ddfc);
    } else if (m_168) {
        CHBFormatString msg(c096568dc_0881ddfc, c09656910_0881ddfc, c09656f9c_0881ddfc);
        hbErrorMsg(535, c09656800_0881ddfc, msg.c_str());
    } else {
        bool done = false;
        do {
            m_168 = 1;
            bool processed = true;
            if (a1[0] == 1 && f0881a738_0881ddfc((int)this, 11)) {
                trace.info((const char *)(int)k09656860_0881ddfc, (int)k0965662c_0881ddfc, (int)k0965662c_0881ddfc, (int)k09656618_0881ddfc);
                (*(void (**)(char *))(*(char **)m_32 + 168))(m_32);
            } else if (a1[0] == 1 && f0881a738_0881ddfc((int)this, 9)) {
                trace.info((const char *)(int)k09656860_0881ddfc, (int)k096565fc_0881ddfc, (int)k096565fc_0881ddfc, (int)k096565e8_0881ddfc);
                (*(void (**)(char *))(*(char **)m_32 + 168))(m_32);
            } else if (a1[0] == 1 && f0881a738_0881ddfc((int)this, 7)) {
                trace.info((const char *)(int)k09656860_0881ddfc, (int)k096565d0_0881ddfc, (int)k096565d0_0881ddfc, (int)k096565c0_0881ddfc);
                (*(void (**)(char *))(*(char **)m_32 + 168))(m_32);
            } else if (a1[0] == 1 && f0881a738_0881ddfc((int)this, 2)) {
                trace.info((const char *)(int)k09656860_0881ddfc, (int)k09656580_0881ddfc, (int)k096565e8_0881ddfc, (int)k09656570_0881ddfc);
                v0881a774_0881ddfc((int)this, 2);
                (*(void (**)(char *))(*(char **)m_32 + 36))(m_32);
                v0881a4d8_0881ddfc((int)this, 8);
                m_40 = 8;
            } else if (!a1[0] && f0881a738_0881ddfc((int)this, 1)) {
                trace.info((const char *)(int)k09656860_0881ddfc, (int)k09656570_0881ddfc, (int)k09656570_0881ddfc, (int)k09656564_0881ddfc);
                (*(void (**)(char *))(*(char **)m_32 + 24))(m_32);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c0965691c_0881ddfc, names_0881ddfc[m_164]);
            m_168 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09656564_0881e04c[] __asm__("s_09656564");
extern const char k09656570_0881e04c[] __asm__("s_09656570");
extern const char k096565c0_0881e04c[] __asm__("s_096565c0");
extern const char k09656618_0881e04c[] __asm__("s_09656618");
extern const char k09656648_0881e04c[] __asm__("s_09656648");
extern const char k09656860_0881e04c[] __asm__("s_09656860");
extern const CHBTraceInfo ti_0881e04c __asm__("d_09cfc71c");
extern const char *const names_0881e04c[] __asm__("d_096570c8");
extern const char c09656800_0881e04c[] __asm__("s_09656800");
extern const char c09656800_0881e04c[] __asm__("s_09656800");
extern const char c0965691c_0881e04c[] __asm__("s_0965691c");
extern const char c09656bdc_0881e04c[] __asm__("s_09656bdc");
extern const char c09657004_0881e04c[] __asm__("s_09657004");
extern const char c096568dc_0881e04c[] __asm__("s_096568dc");
extern const char c09656910_0881e04c[] __asm__("s_09656910");
extern const char c09657004_0881e04c[] __asm__("s_09657004");
int f0881a738_0881e04c(int, int) __asm__("FUN_0881a738");
void v0881a4d8_0881e04c(int, int) __asm__("FUN_0881a4d8");
void v0881a774_0881e04c(int, int) __asm__("FUN_0881a774");
class F0881e04c {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[4];
    int m_40;
    char m_p44[120];
    int m_164;
    int m_168;
    void trigger(int *a1, int *a2) __asm__("FUN_0881e04c");
};
void F0881e04c::trigger(int *a1, int *a2)
{
    CHBTrace trace(&ti_0881e04c);
    trace.info(c09656bdc_0881e04c, c09657004_0881e04c);
    if (m_164 == 31) {
        hbAssertFailed(363, c09656800_0881e04c);
    } else if (m_168) {
        CHBFormatString msg(c096568dc_0881e04c, c09656910_0881e04c, c09657004_0881e04c);
        hbErrorMsg(366, c09656800_0881e04c, msg.c_str());
    } else {
        bool done = false;
        do {
            m_168 = 1;
            bool processed = true;
            if (a1[0] == 1 && a2[0] == 1 && f0881a738_0881e04c((int)this, 6)) {
                trace.info((const char *)(int)k09656860_0881e04c, (int)k096565c0_0881e04c, (int)k09656648_0881e04c, (int)k09656570_0881e04c);
                v0881a774_0881e04c((int)this, 6);
                (*(void (**)(char *))(*(char **)m_32 + 96))(m_32);
                v0881a4d8_0881e04c((int)this, 12);
                m_40 = 12;
            } else if (a1[0] == 1 && !a2[0] && f0881a738_0881e04c((int)this, 6)) {
                trace.info((const char *)(int)k09656860_0881e04c, (int)k096565c0_0881e04c, (int)k09656618_0881e04c, (int)k09656570_0881e04c);
                v0881a774_0881e04c((int)this, 6);
                (*(void (**)(char *))(*(char **)m_32 + 28))(m_32);
                v0881a4d8_0881e04c((int)this, 10);
                m_40 = 10;
            } else if (!a1[0] && f0881a738_0881e04c((int)this, 1)) {
                trace.info((const char *)(int)k09656860_0881e04c, (int)k09656570_0881e04c, (int)k09656570_0881e04c, (int)k09656564_0881e04c);
                (*(void (**)(char *))(*(char **)m_32 + 24))(m_32);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c0965691c_0881e04c, names_0881e04c[m_164]);
            m_168 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k09656570_0881e248[] __asm__("s_09656570");
extern const char k09656580_0881e248[] __asm__("s_09656580");
extern const char k096565e8_0881e248[] __asm__("s_096565e8");
extern const char k09656618_0881e248[] __asm__("s_09656618");
extern const char k09656860_0881e248[] __asm__("s_09656860");
extern const CHBTraceInfo ti_0881e248 __asm__("d_09cfc71c");
extern const char *const names_0881e248[] __asm__("d_096570c8");
extern const char c09656800_0881e248[] __asm__("s_09656800");
extern const char c09656800_0881e248[] __asm__("s_09656800");
extern const char c0965691c_0881e248[] __asm__("s_0965691c");
extern const char c09656bdc_0881e248[] __asm__("s_09656bdc");
extern const char c0965702c_0881e248[] __asm__("s_0965702c");
extern const char c096568dc_0881e248[] __asm__("s_096568dc");
extern const char c09656910_0881e248[] __asm__("s_09656910");
extern const char c0965702c_0881e248[] __asm__("s_0965702c");
int f0881a738_0881e248(int, int) __asm__("FUN_0881a738");
void v0881a4d8_0881e248(int, int) __asm__("FUN_0881a4d8");
void v0881a774_0881e248(int, int) __asm__("FUN_0881a774");
void v0881a85c_0881e248(int, int, int, int) __asm__("FUN_0881a85c");
class F0881e248 {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[4];
    int m_40;
    char m_p44[120];
    int m_164;
    int m_168;
    void trigger(int *a1, int *a2) __asm__("FUN_0881e248");
};
void F0881e248::trigger(int *a1, int *a2)
{
    CHBTrace trace(&ti_0881e248);
    trace.info(c09656bdc_0881e248, c0965702c_0881e248);
    if (m_164 == 31) {
        hbAssertFailed(272, c09656800_0881e248);
    } else if (m_168) {
        CHBFormatString msg(c096568dc_0881e248, c09656910_0881e248, c0965702c_0881e248);
        hbErrorMsg(275, c09656800_0881e248, msg.c_str());
    } else {
        bool done = false;
        do {
            m_168 = 1;
            bool processed = true;
            if (a1[0] == 1 && a2[0] == 1 && f0881a738_0881e248((int)this, 8)) {
                v0881a85c_0881e248((int)this, 1, 8, 6);
            } else if (!a1[0] && f0881a738_0881e248((int)this, 8)) {
                trace.info((const char *)(int)k09656860_0881e248, (int)k096565e8_0881e248, (int)k09656580_0881e248, (int)k09656570_0881e248);
                v0881a774_0881e248((int)this, 8);
                (*(void (**)(char *))(*(char **)m_32 + 20))(m_32);
                v0881a4d8_0881e248((int)this, 2);
                m_40 = 2;
            } else if (a1[0] == 1 && !a2[0] && f0881a738_0881e248((int)this, 8)) {
                trace.info((const char *)(int)k09656860_0881e248, (int)k096565e8_0881e248, (int)k09656618_0881e248, (int)k09656570_0881e248);
                v0881a774_0881e248((int)this, 8);
                (*(void (**)(char *))(*(char **)m_32 + 28))(m_32);
                v0881a4d8_0881e248((int)this, 10);
                m_40 = 10;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c0965691c_0881e248, names_0881e248[m_164]);
            m_168 = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo ti_088ec0d4 __asm__("d_09d026b8");
extern const char *const names_088ec0d4[] __asm__("d_096b0ee8");
extern const char c096b0b0c_088ec0d4[] __asm__("s_096b0b0c");
extern const char c096b0b0c_088ec0d4[] __asm__("s_096b0b0c");
extern const char c096b0bc4_088ec0d4[] __asm__("s_096b0bc4");
extern const char c096b0b40_088ec0d4[] __asm__("s_096b0b40");
extern const char c096b0b5c_088ec0d4[] __asm__("s_096b0b5c");
extern const char c096b0b84_088ec0d4[] __asm__("s_096b0b84");
extern const char c096b0bb8_088ec0d4[] __asm__("s_096b0bb8");
extern const char c096b0b6c_088ec0d4[] __asm__("s_096b0b6c");
class F088ec0d4 {
public:
    char m_p0[172];
    int m_172;
    int m_176;
    void trigger() __asm__("FUN_088ec0d4");
};
void F088ec0d4::trigger()
{
    CHBTrace trace(&ti_088ec0d4);
    trace.info(c096b0b40_088ec0d4, c096b0b5c_088ec0d4);
    if (m_172 == 33) {
        hbAssertFailed(3984, c096b0b0c_088ec0d4);
    } else if (m_176) {
        CHBFormatString msg(c096b0b84_088ec0d4, c096b0bb8_088ec0d4, c096b0b6c_088ec0d4);
        hbErrorMsg(3987, c096b0b0c_088ec0d4, msg.c_str());
    } else {
        bool done = false;
        do {
            m_176 = 1;
            bool processed = true;
            processed = false;
            if (trace.isEnabled(8) && !processed)
                trace.info(c096b0bc4_088ec0d4, names_088ec0d4[m_172]);
            m_176 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k096b0880_088ec1c4[] __asm__("s_096b0880");
extern const char k096b0960_088ec1c4[] __asm__("s_096b0960");
extern const char k096b0a3c_088ec1c4[] __asm__("s_096b0a3c");
extern const char k096b0aa8_088ec1c4[] __asm__("s_096b0aa8");
extern const char k096b0c30_088ec1c4[] __asm__("s_096b0c30");
extern const CHBTraceInfo ti_088ec1c4 __asm__("d_09d026b8");
extern const char *const names_088ec1c4[] __asm__("d_096b0ee8");
extern const char c096b0b0c_088ec1c4[] __asm__("s_096b0b0c");
extern const char c096b0b0c_088ec1c4[] __asm__("s_096b0b0c");
extern const char c096b0bc4_088ec1c4[] __asm__("s_096b0bc4");
extern const char c096b0be0_088ec1c4[] __asm__("s_096b0be0");
extern const char c096b0bf8_088ec1c4[] __asm__("s_096b0bf8");
extern const char c096b0b84_088ec1c4[] __asm__("s_096b0b84");
extern const char c096b0bb8_088ec1c4[] __asm__("s_096b0bb8");
extern const char c096b0c10_088ec1c4[] __asm__("s_096b0c10");
int f088ebce0_088ec1c4(int, int) __asm__("FUN_088ebce0");
class F088ec1c4 {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[136];
    int m_172;
    int m_176;
    void trigger() __asm__("FUN_088ec1c4");
};
void F088ec1c4::trigger()
{
    CHBTrace trace(&ti_088ec1c4);
    trace.info(c096b0be0_088ec1c4, c096b0bf8_088ec1c4);
    if (m_172 == 33) {
        hbAssertFailed(3134, c096b0b0c_088ec1c4);
    } else if (m_176) {
        CHBFormatString msg(c096b0b84_088ec1c4, c096b0bb8_088ec1c4, c096b0c10_088ec1c4);
        hbErrorMsg(3137, c096b0b0c_088ec1c4, msg.c_str());
    } else {
        bool done = false;
        do {
            m_176 = 1;
            bool processed = true;
            if (f088ebce0_088ec1c4((int)this, 30)) {
                trace.info((const char *)(int)k096b0c30_088ec1c4, (int)k096b0aa8_088ec1c4, (int)k096b0aa8_088ec1c4, (int)k096b0a3c_088ec1c4);
                (*(void (**)(char *))(*(char **)m_32 + 164))(m_32);
            } else if (f088ebce0_088ec1c4((int)this, 17)) {
                trace.info((const char *)(int)k096b0c30_088ec1c4, (int)k096b0960_088ec1c4, (int)k096b0960_088ec1c4, (int)k096b0880_088ec1c4);
                (*(void (**)(char *))(*(char **)m_32 + 164))(m_32);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c096b0bc4_088ec1c4, names_088ec1c4[m_172]);
            m_176 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k096b0880_088ec340[] __asm__("s_096b0880");
extern const char k096b0904_088ec340[] __asm__("s_096b0904");
extern const char k096b0c30_088ec340[] __asm__("s_096b0c30");
extern const CHBTraceInfo ti_088ec340 __asm__("d_09d026b8");
extern const char *const names_088ec340[] __asm__("d_096b0ee8");
extern const char c096b0b0c_088ec340[] __asm__("s_096b0b0c");
extern const char c096b0b0c_088ec340[] __asm__("s_096b0b0c");
extern const char c096b0bc4_088ec340[] __asm__("s_096b0bc4");
extern const char c096b0c58_088ec340[] __asm__("s_096b0c58");
extern const char c096b0c70_088ec340[] __asm__("s_096b0c70");
extern const char c096b0b84_088ec340[] __asm__("s_096b0b84");
extern const char c096b0bb8_088ec340[] __asm__("s_096b0bb8");
extern const char c096b0c70_088ec340[] __asm__("s_096b0c70");
int f088ebce0_088ec340(int, int) __asm__("FUN_088ebce0");
class F088ec340 {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[136];
    int m_172;
    int m_176;
    void trigger() __asm__("FUN_088ec340");
};
void F088ec340::trigger()
{
    CHBTrace trace(&ti_088ec340);
    trace.info(c096b0c58_088ec340, c096b0c70_088ec340);
    if (m_172 == 33) {
        hbAssertFailed(2923, c096b0b0c_088ec340);
    } else if (m_176) {
        CHBFormatString msg(c096b0b84_088ec340, c096b0bb8_088ec340, c096b0c70_088ec340);
        hbErrorMsg(2926, c096b0b0c_088ec340, msg.c_str());
    } else {
        bool done = false;
        do {
            m_176 = 1;
            bool processed = true;
            if (f088ebce0_088ec340((int)this, 14)) {
                trace.info((const char *)(int)k096b0c30_088ec340, (int)k096b0904_088ec340, (int)k096b0904_088ec340, (int)k096b0880_088ec340);
                (*(void (**)(char *))(*(char **)m_32 + 116))(m_32);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c096b0bc4_088ec340, names_088ec340[m_172]);
            m_176 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k096b0880_088ec484[] __asm__("s_096b0880");
extern const char k096b08ac_088ec484[] __asm__("s_096b08ac");
extern const char k096b0c30_088ec484[] __asm__("s_096b0c30");
extern const CHBTraceInfo ti_088ec484 __asm__("d_09d026b8");
extern const char *const names_088ec484[] __asm__("d_096b0ee8");
extern const char c096b0b0c_088ec484[] __asm__("s_096b0b0c");
extern const char c096b0b0c_088ec484[] __asm__("s_096b0b0c");
extern const char c096b0bc4_088ec484[] __asm__("s_096b0bc4");
extern const char c096b0c58_088ec484[] __asm__("s_096b0c58");
extern const char c096b0c8c_088ec484[] __asm__("s_096b0c8c");
extern const char c096b0b84_088ec484[] __asm__("s_096b0b84");
extern const char c096b0bb8_088ec484[] __asm__("s_096b0bb8");
extern const char c096b0c8c_088ec484[] __asm__("s_096b0c8c");
int f088ebce0_088ec484(int, int) __asm__("FUN_088ebce0");
void v08094a38_088ec484(int) __asm__("FUN_08094a38");
class F088ec484 {
public:
    char m_p0[172];
    int m_172;
    int m_176;
    void trigger() __asm__("FUN_088ec484");
};
void F088ec484::trigger()
{
    CHBTrace trace(&ti_088ec484);
    trace.info(c096b0c58_088ec484, c096b0c8c_088ec484);
    if (m_172 == 33) {
        hbAssertFailed(2871, c096b0b0c_088ec484);
    } else if (m_176) {
        CHBFormatString msg(c096b0b84_088ec484, c096b0bb8_088ec484, c096b0c8c_088ec484);
        hbErrorMsg(2874, c096b0b0c_088ec484, msg.c_str());
    } else {
        bool done = false;
        do {
            m_176 = 1;
            bool processed = true;
            if (f088ebce0_088ec484((int)this, 11)) {
                trace.info((const char *)(int)k096b0c30_088ec484, (int)k096b08ac_088ec484, (int)k096b08ac_088ec484, (int)k096b0880_088ec484);
                v08094a38_088ec484((int)((char *)this + 180));
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c096b0bc4_088ec484, names_088ec484[m_172]);
            m_176 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k099e3c24_09219650[] __asm__("d_099e3c24");
extern const char k099e3c50_09219650[] __asm__("s_099e3c50");
extern const char k099e3e08_09219650[] __asm__("s_099e3e08");
extern const CHBTraceInfo ti_09219650 __asm__("d_09d834ac");
extern const char *const names_09219650[] __asm__("d_099e4328");
extern const char c099e3d98_09219650[] __asm__("s_099e3d98");
extern const char c099e3d98_09219650[] __asm__("s_099e3d98");
extern const char c099e3ebc_09219650[] __asm__("s_099e3ebc");
extern const char c099e403c_09219650[] __asm__("s_099e403c");
extern const char c099e4054_09219650[] __asm__("s_099e4054");
extern const char c099e3e74_09219650[] __asm__("s_099e3e74");
extern const char c099e3ea8_09219650[] __asm__("s_099e3ea8");
extern const char c099e4054_09219650[] __asm__("s_099e4054");
int f092184f0_09219650(int, int) __asm__("FUN_092184f0");
class F09219650 {
public:
    char m_p0[16];
    char * m_16;
    char m_p20[64];
    int m_84;
    int m_88;
    void trigger(int a1, int a2, int a3) __asm__("FUN_09219650");
};
void F09219650::trigger(int a1, int a2, int a3)
{
    CHBTrace trace(&ti_09219650);
    trace.info(c099e403c_09219650, c099e4054_09219650);
    if (m_84 == 15) {
        hbAssertFailed(630, c099e3d98_09219650);
    } else if (m_88) {
        CHBFormatString msg(c099e3e74_09219650, c099e3ea8_09219650, c099e4054_09219650);
        hbErrorMsg(633, c099e3d98_09219650, msg.c_str());
    } else {
        bool done = false;
        do {
            m_88 = 1;
            bool processed = true;
            if (f092184f0_09219650((int)this, 2)) {
                trace.info((const char *)(int)k099e3e08_09219650, (int)k099e3c50_09219650, (int)k099e3c50_09219650, (int)k099e3c24_09219650);
                (*(void (**)(char *, int, int, int))(*(char **)m_16 + 68))(m_16, a1, a2, a3);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c099e3ebc_09219650, names_09219650[m_84]);
            m_88 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k099e3c24_092197b4[] __asm__("d_099e3c24");
extern const char k099e3c50_092197b4[] __asm__("s_099e3c50");
extern const char k099e3e08_092197b4[] __asm__("s_099e3e08");
extern const CHBTraceInfo ti_092197b4 __asm__("d_09d834ac");
extern const char *const names_092197b4[] __asm__("d_099e4328");
extern const char c099e3d98_092197b4[] __asm__("s_099e3d98");
extern const char c099e3d98_092197b4[] __asm__("s_099e3d98");
extern const char c099e3ebc_092197b4[] __asm__("s_099e3ebc");
extern const char c099e403c_092197b4[] __asm__("s_099e403c");
extern const char c099e4080_092197b4[] __asm__("s_099e4080");
extern const char c099e3e74_092197b4[] __asm__("s_099e3e74");
extern const char c099e3ea8_092197b4[] __asm__("s_099e3ea8");
extern const char c099e4080_092197b4[] __asm__("s_099e4080");
int f092184f0_092197b4(int, int) __asm__("FUN_092184f0");
class F092197b4 {
public:
    char m_p0[16];
    char * m_16;
    char m_p20[64];
    int m_84;
    int m_88;
    void trigger(int a1, int a2, int a3) __asm__("FUN_092197b4");
};
void F092197b4::trigger(int a1, int a2, int a3)
{
    CHBTrace trace(&ti_092197b4);
    trace.info(c099e403c_092197b4, c099e4080_092197b4);
    if (m_84 == 15) {
        hbAssertFailed(578, c099e3d98_092197b4);
    } else if (m_88) {
        CHBFormatString msg(c099e3e74_092197b4, c099e3ea8_092197b4, c099e4080_092197b4);
        hbErrorMsg(581, c099e3d98_092197b4, msg.c_str());
    } else {
        bool done = false;
        do {
            m_88 = 1;
            bool processed = true;
            if (f092184f0_092197b4((int)this, 2)) {
                trace.info((const char *)(int)k099e3e08_092197b4, (int)k099e3c50_092197b4, (int)k099e3c50_092197b4, (int)k099e3c24_092197b4);
                (*(void (**)(char *, int, int, int))(*(char **)m_16 + 60))(m_16, a1, a2, a3);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c099e3ebc_092197b4, names_092197b4[m_84]);
            m_88 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k099e3c24_09219a64[] __asm__("d_099e3c24");
extern const char k099e3c50_09219a64[] __asm__("s_099e3c50");
extern const char k099e3e08_09219a64[] __asm__("s_099e3e08");
extern const CHBTraceInfo ti_09219a64 __asm__("d_09d834ac");
extern const char *const names_09219a64[] __asm__("d_099e4328");
extern const char c099e3d98_09219a64[] __asm__("s_099e3d98");
extern const char c099e3d98_09219a64[] __asm__("s_099e3d98");
extern const char c099e3ebc_09219a64[] __asm__("s_099e3ebc");
extern const char c099e403c_09219a64[] __asm__("s_099e403c");
extern const char c099e4104_09219a64[] __asm__("s_099e4104");
extern const char c099e3e74_09219a64[] __asm__("s_099e3e74");
extern const char c099e3ea8_09219a64[] __asm__("s_099e3ea8");
extern const char c099e4104_09219a64[] __asm__("s_099e4104");
int f092184f0_09219a64(int, int) __asm__("FUN_092184f0");
class F09219a64 {
public:
    char m_p0[16];
    char * m_16;
    char m_p20[64];
    int m_84;
    int m_88;
    void trigger(int a1, int a2, int a3, int a4, int a5, int a6) __asm__("FUN_09219a64");
};
void F09219a64::trigger(int a1, int a2, int a3, int a4, int a5, int a6)
{
    CHBTrace trace(&ti_09219a64);
    trace.info(c099e403c_09219a64, c099e4104_09219a64);
    if (m_84 == 15) {
        hbAssertFailed(304, c099e3d98_09219a64);
    } else if (m_88) {
        CHBFormatString msg(c099e3e74_09219a64, c099e3ea8_09219a64, c099e4104_09219a64);
        hbErrorMsg(307, c099e3d98_09219a64, msg.c_str());
    } else {
        bool done = false;
        do {
            m_88 = 1;
            bool processed = true;
            if (f092184f0_09219a64((int)this, 2)) {
                trace.info((const char *)(int)k099e3e08_09219a64, (int)k099e3c50_09219a64, (int)k099e3c50_09219a64, (int)k099e3c24_09219a64);
                (*(void (**)(char *, int, int, int, int, int, int))(*(char **)m_16 + 36))(m_16, a1, a2, a3, a4, a5, a6);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c099e3ebc_09219a64, names_09219a64[m_84]);
            m_88 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k099e3c24_0921a30c[] __asm__("d_099e3c24");
extern const char k099e3c50_0921a30c[] __asm__("s_099e3c50");
extern const char k099e3e08_0921a30c[] __asm__("s_099e3e08");
extern const CHBTraceInfo ti_0921a30c __asm__("d_09d834ac");
extern const char *const names_0921a30c[] __asm__("d_099e4328");
extern const char c099e3d98_0921a30c[] __asm__("s_099e3d98");
extern const char c099e3d98_0921a30c[] __asm__("s_099e3d98");
extern const char c099e3ebc_0921a30c[] __asm__("s_099e3ebc");
extern const char c099e403c_0921a30c[] __asm__("s_099e403c");
extern const char c099e4268_0921a30c[] __asm__("s_099e4268");
extern const char c099e3e74_0921a30c[] __asm__("s_099e3e74");
extern const char c099e3ea8_0921a30c[] __asm__("s_099e3ea8");
extern const char c099e4268_0921a30c[] __asm__("s_099e4268");
int f092184f0_0921a30c(int, int) __asm__("FUN_092184f0");
void v09218674_0921a30c(int, int, int, int) __asm__("FUN_09218674");
void v09219f44_0921a30c(int, int) __asm__("FUN_09219f44");
class F0921a30c {
public:
    char m_p0[16];
    char * m_16;
    char m_p20[64];
    int m_84;
    int m_88;
    char m_p92[16];
    int m_108;
    void trigger(int a1, int a2) __asm__("FUN_0921a30c");
};
void F0921a30c::trigger(int a1, int a2)
{
    CHBTrace trace(&ti_0921a30c);
    trace.info(c099e403c_0921a30c, c099e4268_0921a30c);
    if (m_84 == 15) {
        hbAssertFailed(356, c099e3d98_0921a30c);
    } else if (m_88) {
        CHBFormatString msg(c099e3e74_0921a30c, c099e3ea8_0921a30c, c099e4268_0921a30c);
        hbErrorMsg(359, c099e3d98_0921a30c, msg.c_str());
    } else {
        bool done = false;
        do {
            m_88 = 1;
            bool processed = true;
            if (m_108 != 2 && f092184f0_0921a30c((int)this, 9)) {
                v09218674_0921a30c((int)this, 8, 9, 10);
            } else if (f092184f0_0921a30c((int)this, 2)) {
                trace.info((const char *)(int)k099e3e08_0921a30c, (int)k099e3c50_0921a30c, (int)k099e3c50_0921a30c, (int)k099e3c24_0921a30c);
                (*(void (**)(char *, int, int))(*(char **)m_16 + 16))(m_16, a1, a2);
                v09219f44_0921a30c((int)this, 8);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c099e3ebc_0921a30c, names_0921a30c[m_84]);
            m_88 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k099e4fa0_0921df7c[] __asm__("d_099e4fa0");
extern const char k099e4fb8_0921df7c[] __asm__("s_099e4fb8");
extern const char k099e4fcc_0921df7c[] __asm__("s_099e4fcc");
extern const char k099e5138_0921df7c[] __asm__("s_099e5138");
extern const char k099e520c_0921df7c[] __asm__("s_099e520c");
extern const char k099e5380_0921df7c[] __asm__("s_099e5380");
extern const CHBTraceInfo ti_0921df7c __asm__("d_09d834e4");
extern const char *const names_0921df7c[] __asm__("d_099e5928");
extern const char c099e5248_0921df7c[] __asm__("s_099e5248");
extern const char c099e5248_0921df7c[] __asm__("s_099e5248");
extern const char c099e5324_0921df7c[] __asm__("s_099e5324");
extern const char c099e5400_0921df7c[] __asm__("s_099e5400");
extern const char c099e5454_0921df7c[] __asm__("s_099e5454");
extern const char c099e52d4_0921df7c[] __asm__("s_099e52d4");
extern const char c099e5308_0921df7c[] __asm__("s_099e5308");
extern const char c099e5454_0921df7c[] __asm__("s_099e5454");
int f0921d560_0921df7c(int, int) __asm__("FUN_0921d560");
class F0921df7c {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[128];
    int m_164;
    int m_168;
    char m_p172[56];
    int m_228;
    void trigger(int a1, int a2, int a3) __asm__("FUN_0921df7c");
};
void F0921df7c::trigger(int a1, int a2, int a3)
{
    CHBTrace trace(&ti_0921df7c);
    trace.info(c099e5400_0921df7c, c099e5454_0921df7c);
    if (m_164 == 31) {
        hbAssertFailed(1396, c099e5248_0921df7c);
    } else if (m_168) {
        CHBFormatString msg(c099e52d4_0921df7c, c099e5308_0921df7c, c099e5454_0921df7c);
        hbErrorMsg(1399, c099e5248_0921df7c, msg.c_str());
    } else {
        bool done = false;
        do {
            m_168 = 1;
            bool processed = true;
            if (f0921d560_0921df7c((int)this, 2)) {
                trace.info((const char *)(int)k099e5380_0921df7c, (int)k099e4fcc_0921df7c, (int)k099e4fcc_0921df7c, (int)k099e4fb8_0921df7c);
                (*(void (**)(char *, int, int, int))(*(char **)m_32 + 92))(m_32, a1, a2, a3);
            } else if (f0921d560_0921df7c((int)this, 20)) {
                trace.info((const char *)(int)k099e5380_0921df7c, (int)k099e5138_0921df7c, (int)k099e5138_0921df7c, (int)k099e4fb8_0921df7c);
                (*(void (**)(char *, int, int, int))(*(char **)m_32 + 92))(m_32, a1, a2, a3);
            } else if (m_228 && f0921d560_0921df7c((int)this, 1)) {
                trace.info((const char *)(int)k099e5380_0921df7c, (int)k099e4fb8_0921df7c, (int)k099e4fb8_0921df7c, (int)k099e4fa0_0921df7c);
                (*(void (**)(char *, int, int, int))(*(char **)m_32 + 128))(m_32, a1, a2, a3);
            } else if (!m_228 && f0921d560_0921df7c((int)this, 1)) {
                trace.info((const char *)(int)k099e5380_0921df7c, (int)k099e4fb8_0921df7c, (int)k099e4fb8_0921df7c, (int)k099e4fa0_0921df7c);
                (*(void (**)(char *))(*(char **)m_32 + 132))(m_32);
            } else if (f0921d560_0921df7c((int)this, 29)) {
                trace.info((const char *)(int)k099e5380_0921df7c, (int)k099e520c_0921df7c, (int)k099e520c_0921df7c, (int)k099e4fa0_0921df7c);
                (*(void (**)(char *))(*(char **)m_32 + 132))(m_32);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c099e5324_0921df7c, names_0921df7c[m_164]);
            m_168 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k099e4fb8_0921faf0[] __asm__("s_099e4fb8");
extern const char k099e4fcc_0921faf0[] __asm__("s_099e4fcc");
extern const char k099e4ff0_0921faf0[] __asm__("s_099e4ff0");
extern const char k099e5058_0921faf0[] __asm__("s_099e5058");
extern const char k099e5098_0921faf0[] __asm__("s_099e5098");
extern const char k099e5150_0921faf0[] __asm__("s_099e5150");
extern const char k099e5164_0921faf0[] __asm__("s_099e5164");
extern const char k099e5380_0921faf0[] __asm__("s_099e5380");
extern const CHBTraceInfo ti_0921faf0 __asm__("d_09d834e4");
extern const char *const names_0921faf0[] __asm__("d_099e5928");
extern const char c099e5248_0921faf0[] __asm__("s_099e5248");
extern const char c099e5248_0921faf0[] __asm__("s_099e5248");
extern const char c099e5324_0921faf0[] __asm__("s_099e5324");
extern const char c099e528c_0921faf0[] __asm__("s_099e528c");
extern const char c099e56bc_0921faf0[] __asm__("s_099e56bc");
extern const char c099e52d4_0921faf0[] __asm__("s_099e52d4");
extern const char c099e5308_0921faf0[] __asm__("s_099e5308");
extern const char c099e56c8_0921faf0[] __asm__("s_099e56c8");
int f0921d560_0921faf0(int, int) __asm__("FUN_0921d560");
void v0921d5b8_0921faf0(int, int) __asm__("FUN_0921d5b8");
void v0921e39c_0921faf0(int, int) __asm__("FUN_0921e39c");
void v0921e6ac_0921faf0(int, int, int, int) __asm__("FUN_0921e6ac");
class F0921faf0 {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[4];
    int m_40;
    char m_p44[120];
    int m_164;
    int m_168;
    char m_p172[36];
    int m_208;
    void trigger() __asm__("FUN_0921faf0");
};
void F0921faf0::trigger()
{
    CHBTrace trace(&ti_0921faf0);
    trace.info(c099e528c_0921faf0, c099e56bc_0921faf0);
    if (m_164 == 31) {
        hbAssertFailed(2194, c099e5248_0921faf0);
    } else if (m_168) {
        CHBFormatString msg(c099e52d4_0921faf0, c099e5308_0921faf0, c099e56c8_0921faf0);
        hbErrorMsg(2197, c099e5248_0921faf0, msg.c_str());
    } else {
        bool done = false;
        do {
            m_168 = 1;
            bool processed = true;
            if (f0921d560_0921faf0((int)this, 18)) {
                v0921e6ac_0921faf0((int)this, 1, 18, 4);
            } else if (!m_208 && f0921d560_0921faf0((int)this, 21)) {
                trace.info((const char *)(int)k099e5380_0921faf0, (int)k099e5150_0921faf0, (int)k099e4ff0_0921faf0, (int)k099e4fb8_0921faf0);
                v0921d5b8_0921faf0((int)this, 21);
                (*(void (**)(char *, const int &))(*(char **)m_32 + 112))(m_32, 0);
                v0921e39c_0921faf0((int)this, 4);
                m_40 = 4;
            } else if (m_208 == 1 && f0921d560_0921faf0((int)this, 21)) {
                trace.info((const char *)(int)k099e5380_0921faf0, (int)k099e5150_0921faf0, (int)k099e5098_0921faf0, (int)k099e4fb8_0921faf0);
                v0921d5b8_0921faf0((int)this, 21);
                (*(void (**)(char *, const int &))(*(char **)m_32 + 120))(m_32, 0);
                v0921e39c_0921faf0((int)this, 12);
                m_40 = 12;
            } else if (!m_208 && f0921d560_0921faf0((int)this, 2)) {
                trace.info((const char *)(int)k099e5380_0921faf0, (int)k099e4fcc_0921faf0, (int)k099e4fcc_0921faf0, (int)k099e4fb8_0921faf0);
            } else if (m_208 == 1 && f0921d560_0921faf0((int)this, 2)) {
                trace.info((const char *)(int)k099e5380_0921faf0, (int)k099e4fcc_0921faf0, (int)k099e5058_0921faf0, (int)k099e4fb8_0921faf0);
                v0921d5b8_0921faf0((int)this, 2);
                (*(void (**)(char *, int))(*(char **)m_32 + 72))(m_32, (int)((char *)this + 212));
                v0921e39c_0921faf0((int)this, 9);
                m_40 = 9;
            } else if (f0921d560_0921faf0((int)this, 22)) {
                trace.info((const char *)(int)k099e5380_0921faf0, (int)k099e5164_0921faf0, (int)k099e5098_0921faf0, (int)k099e4fb8_0921faf0);
                v0921d5b8_0921faf0((int)this, 22);
                (*(void (**)(char *, const int &))(*(char **)m_32 + 120))(m_32, 0);
                v0921e39c_0921faf0((int)this, 12);
                m_40 = 12;
            } else if (f0921d560_0921faf0((int)this, 26)) {
                v0921e6ac_0921faf0((int)this, 1, 26, 20);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c099e5324_0921faf0, names_0921faf0[m_164]);
            m_168 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k099e4fb8_092201fc[] __asm__("s_099e4fb8");
extern const char k099e4fcc_092201fc[] __asm__("s_099e4fcc");
extern const char k099e5004_092201fc[] __asm__("s_099e5004");
extern const char k099e5044_092201fc[] __asm__("s_099e5044");
extern const char k099e5380_092201fc[] __asm__("s_099e5380");
extern const CHBTraceInfo ti_092201fc __asm__("d_09d834e4");
extern const char *const names_092201fc[] __asm__("d_099e5928");
extern const char c099e5248_092201fc[] __asm__("s_099e5248");
extern const char c099e5248_092201fc[] __asm__("s_099e5248");
extern const char c099e5324_092201fc[] __asm__("s_099e5324");
extern const char c099e5400_092201fc[] __asm__("s_099e5400");
extern const char c099e5798_092201fc[] __asm__("s_099e5798");
extern const char c099e52d4_092201fc[] __asm__("s_099e52d4");
extern const char c099e5308_092201fc[] __asm__("s_099e5308");
extern const char c099e5798_092201fc[] __asm__("s_099e5798");
int f0921d560_092201fc(int, int) __asm__("FUN_0921d560");
void v0921d5b8_092201fc(int, int) __asm__("FUN_0921d5b8");
void v0921e39c_092201fc(int, int) __asm__("FUN_0921e39c");
class F092201fc {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[4];
    int m_40;
    char m_p44[120];
    int m_164;
    int m_168;
    char m_p172[24];
    int m_196;
    void trigger() __asm__("FUN_092201fc");
};
void F092201fc::trigger()
{
    CHBTrace trace(&ti_092201fc);
    trace.info(c099e5400_092201fc, c099e5798_092201fc);
    if (m_164 == 31) {
        hbAssertFailed(1317, c099e5248_092201fc);
    } else if (m_168) {
        CHBFormatString msg(c099e52d4_092201fc, c099e5308_092201fc, c099e5798_092201fc);
        hbErrorMsg(1320, c099e5248_092201fc, msg.c_str());
    } else {
        bool done = false;
        do {
            m_168 = 1;
            bool processed = true;
            if (!m_196 && f0921d560_092201fc((int)this, 5)) {
                trace.info((const char *)(int)k099e5380_092201fc, (int)k099e5004_092201fc, (int)k099e4fcc_092201fc, (int)k099e4fb8_092201fc);
                v0921d5b8_092201fc((int)this, 5);
                (*(void (**)(char *, const int &))(*(char **)m_32 + 108))(m_32, 0);
                v0921e39c_092201fc((int)this, 2);
                m_40 = 2;
            } else if (m_196 == 1 && f0921d560_092201fc((int)this, 5)) {
                trace.info((const char *)(int)k099e5380_092201fc, (int)k099e5004_092201fc, (int)k099e5044_092201fc, (int)k099e4fb8_092201fc);
                v0921d5b8_092201fc((int)this, 5);
                (*(void (**)(char *, const int &))(*(char **)m_32 + 68))(m_32, 0);
                v0921e39c_092201fc((int)this, 8);
                m_40 = 8;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c099e5324_092201fc, names_092201fc[m_164]);
            m_168 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k099e4fb8_092203cc[] __asm__("s_099e4fb8");
extern const char k099e5028_092203cc[] __asm__("s_099e5028");
extern const char k099e5120_092203cc[] __asm__("s_099e5120");
extern const char k099e517c_092203cc[] __asm__("s_099e517c");
extern const char k099e5198_092203cc[] __asm__("s_099e5198");
extern const char k099e5380_092203cc[] __asm__("s_099e5380");
extern const CHBTraceInfo ti_092203cc __asm__("d_09d834e4");
extern const char *const names_092203cc[] __asm__("d_099e5928");
extern const char c099e5248_092203cc[] __asm__("s_099e5248");
extern const char c099e5248_092203cc[] __asm__("s_099e5248");
extern const char c099e5324_092203cc[] __asm__("s_099e5324");
extern const char c099e5400_092203cc[] __asm__("s_099e5400");
extern const char c099e57b4_092203cc[] __asm__("s_099e57b4");
extern const char c099e52d4_092203cc[] __asm__("s_099e52d4");
extern const char c099e5308_092203cc[] __asm__("s_099e5308");
extern const char c099e57b4_092203cc[] __asm__("s_099e57b4");
int f0921d560_092203cc(int, int) __asm__("FUN_0921d560");
void v0921d5b8_092203cc(int, int) __asm__("FUN_0921d5b8");
void v0921e39c_092203cc(int, int) __asm__("FUN_0921e39c");
class F092203cc {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[4];
    int m_40;
    char m_p44[120];
    int m_164;
    int m_168;
    void trigger() __asm__("FUN_092203cc");
};
void F092203cc::trigger()
{
    CHBTrace trace(&ti_092203cc);
    trace.info(c099e5400_092203cc, c099e57b4_092203cc);
    if (m_164 == 31) {
        hbAssertFailed(1203, c099e5248_092203cc);
    } else if (m_168) {
        CHBFormatString msg(c099e52d4_092203cc, c099e5308_092203cc, c099e57b4_092203cc);
        hbErrorMsg(1206, c099e5248_092203cc, msg.c_str());
    } else {
        bool done = false;
        do {
            m_168 = 1;
            bool processed = true;
            if (f0921d560_092203cc((int)this, 7)) {
                trace.info((const char *)(int)k099e5380_092203cc, (int)k099e5028_092203cc, (int)k099e5120_092203cc, (int)k099e4fb8_092203cc);
                v0921d5b8_092203cc((int)this, 7);
                (*(void (**)(char *, const int &))(*(char **)m_32 + 112))(m_32, 0);
                v0921e39c_092203cc((int)this, 19);
                m_40 = 19;
            } else if (f0921d560_092203cc((int)this, 23)) {
                trace.info((const char *)(int)k099e5380_092203cc, (int)k099e517c_092203cc, (int)k099e5198_092203cc, (int)k099e4fb8_092203cc);
                v0921d5b8_092203cc((int)this, 23);
                (*(void (**)(char *, const int &))(*(char **)m_32 + 112))(m_32, 0);
                v0921e39c_092203cc((int)this, 24);
                m_40 = 24;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c099e5324_092203cc, names_092203cc[m_164]);
            m_168 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k099e4fb8_09221234[] __asm__("s_099e4fb8");
extern const char k099e4fcc_09221234[] __asm__("s_099e4fcc");
extern const char k099e4ff0_09221234[] __asm__("s_099e4ff0");
extern const char k099e5098_09221234[] __asm__("s_099e5098");
extern const char k099e5108_09221234[] __asm__("s_099e5108");
extern const char k099e5164_09221234[] __asm__("s_099e5164");
extern const char k099e5380_09221234[] __asm__("s_099e5380");
extern const CHBTraceInfo ti_09221234 __asm__("d_09d834e4");
extern const char *const names_09221234[] __asm__("d_099e5928");
extern const char c099e5248_09221234[] __asm__("s_099e5248");
extern const char c099e5248_09221234[] __asm__("s_099e5248");
extern const char c099e5324_09221234[] __asm__("s_099e5324");
extern const char c099e5400_09221234[] __asm__("s_099e5400");
extern const char c099e586c_09221234[] __asm__("s_099e586c");
extern const char c099e52d4_09221234[] __asm__("s_099e52d4");
extern const char c099e5308_09221234[] __asm__("s_099e5308");
extern const char c099e586c_09221234[] __asm__("s_099e586c");
int f0921d560_09221234(int, int) __asm__("FUN_0921d560");
void v0921d5b8_09221234(int, int) __asm__("FUN_0921d5b8");
void v0921e364_09221234(int, int) __asm__("FUN_0921e364");
void v0921e39c_09221234(int, int) __asm__("FUN_0921e39c");
void v0921e6ac_09221234(int, int, int, int) __asm__("FUN_0921e6ac");
class F09221234 {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[4];
    int m_40;
    char m_p44[120];
    int m_164;
    int m_168;
    char m_p172[28];
    int m_200;
    int m_204;
    void trigger() __asm__("FUN_09221234");
};
void F09221234::trigger()
{
    CHBTrace trace(&ti_09221234);
    trace.info(c099e5400_09221234, c099e586c_09221234);
    if (m_164 == 31) {
        hbAssertFailed(1625, c099e5248_09221234);
    } else if (m_168) {
        CHBFormatString msg(c099e52d4_09221234, c099e5308_09221234, c099e586c_09221234);
        hbErrorMsg(1628, c099e5248_09221234, msg.c_str());
    } else {
        bool done = false;
        do {
            m_168 = 1;
            bool processed = true;
            if (m_200 < m_204 && f0921d560_09221234((int)this, 4)) {
                trace.info((const char *)(int)k099e5380_09221234, (int)k099e4ff0_09221234, (int)k099e5108_09221234, (int)k099e4fb8_09221234);
                v0921d5b8_09221234((int)this, 4);
                (*(void (**)(char *, const int &))(*(char **)m_32 + 112))(m_32, (m_200 + 1));
                v0921e364_09221234((int)this, 4);
                v0921e39c_09221234((int)this, 18);
                m_40 = 18;
            } else if (m_200 >= m_204 && f0921d560_09221234((int)this, 4)) {
                trace.info((const char *)(int)k099e5380_09221234, (int)k099e4ff0_09221234, (int)k099e4fcc_09221234, (int)k099e4fb8_09221234);
                v0921d5b8_09221234((int)this, 4);
                (*(void (**)(char *))(*(char **)m_32 + 56))(m_32);
                v0921e39c_09221234((int)this, 2);
                m_40 = 2;
            } else if (m_200 >= m_204 && f0921d560_09221234((int)this, 4)) {
                v0921e6ac_09221234((int)this, 1, 4, 6);
            } else if (m_200 < m_204 && f0921d560_09221234((int)this, 12)) {
                trace.info((const char *)(int)k099e5380_09221234, (int)k099e5098_09221234, (int)k099e5164_09221234, (int)k099e4fb8_09221234);
                v0921d5b8_09221234((int)this, 12);
                (*(void (**)(char *, const int &))(*(char **)m_32 + 112))(m_32, (m_200 + 1));
                v0921e364_09221234((int)this, 4);
                v0921e39c_09221234((int)this, 22);
                m_40 = 22;
            } else if (m_200 >= m_204 && f0921d560_09221234((int)this, 12)) {
                v0921e6ac_09221234((int)this, 1, 12, 17);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c099e5324_09221234, names_09221234[m_164]);
            m_168 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k099e4fb8_092214dc[] __asm__("s_099e4fb8");
extern const char k099e5044_092214dc[] __asm__("s_099e5044");
extern const char k099e506c_092214dc[] __asm__("s_099e506c");
extern const char k099e50f4_092214dc[] __asm__("s_099e50f4");
extern const char k099e5150_092214dc[] __asm__("s_099e5150");
extern const char k099e5380_092214dc[] __asm__("s_099e5380");
extern const CHBTraceInfo ti_092214dc __asm__("d_09d834e4");
extern const char *const names_092214dc[] __asm__("d_099e5928");
extern const char c099e5248_092214dc[] __asm__("s_099e5248");
extern const char c099e5248_092214dc[] __asm__("s_099e5248");
extern const char c099e5324_092214dc[] __asm__("s_099e5324");
extern const char c099e5400_092214dc[] __asm__("s_099e5400");
extern const char c099e587c_092214dc[] __asm__("s_099e587c");
extern const char c099e52d4_092214dc[] __asm__("s_099e52d4");
extern const char c099e5308_092214dc[] __asm__("s_099e5308");
extern const char c099e587c_092214dc[] __asm__("s_099e587c");
int f0921d560_092214dc(int, int) __asm__("FUN_0921d560");
void v0921d5b8_092214dc(int, int) __asm__("FUN_0921d5b8");
void v0921e364_092214dc(int, int) __asm__("FUN_0921e364");
void v0921e39c_092214dc(int, int) __asm__("FUN_0921e39c");
void v0921e6ac_092214dc(int, int, int, int) __asm__("FUN_0921e6ac");
class F092214dc {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[4];
    int m_40;
    char m_p44[120];
    int m_164;
    int m_168;
    char m_p172[24];
    int m_196;
    void trigger() __asm__("FUN_092214dc");
};
void F092214dc::trigger()
{
    CHBTrace trace(&ti_092214dc);
    trace.info(c099e5400_092214dc, c099e587c_092214dc);
    if (m_164 == 31) {
        hbAssertFailed(995, c099e5248_092214dc);
    } else if (m_168) {
        CHBFormatString msg(c099e52d4_092214dc, c099e5308_092214dc, c099e587c_092214dc);
        hbErrorMsg(998, c099e5248_092214dc, msg.c_str());
    } else {
        bool done = false;
        do {
            m_168 = 1;
            bool processed = true;
            if (!m_196 && f0921d560_092214dc((int)this, 10)) {
                v0921e6ac_092214dc((int)this, 1, 10, 2);
            } else if (m_196 == 1 && f0921d560_092214dc((int)this, 10)) {
                trace.info((const char *)(int)k099e5380_092214dc, (int)k099e506c_092214dc, (int)k099e5044_092214dc, (int)k099e4fb8_092214dc);
                v0921d5b8_092214dc((int)this, 10);
                (*(void (**)(char *, const int &))(*(char **)m_32 + 68))(m_32, 0);
                v0921e39c_092214dc((int)this, 8);
                m_40 = 8;
            } else if (f0921d560_092214dc((int)this, 11)) {
                v0921e6ac_092214dc((int)this, 1, 11, 5);
            } else if (!m_196 && f0921d560_092214dc((int)this, 17)) {
                trace.info((const char *)(int)k099e5380_092214dc, (int)k099e50f4_092214dc, (int)k099e5150_092214dc, (int)k099e4fb8_092214dc);
                v0921d5b8_092214dc((int)this, 17);
                v0921e364_092214dc((int)this, 4);
                v0921e39c_092214dc((int)this, 21);
                m_40 = 21;
            } else if (m_196 == 1 && f0921d560_092214dc((int)this, 17)) {
                trace.info((const char *)(int)k099e5380_092214dc, (int)k099e50f4_092214dc, (int)k099e5044_092214dc, (int)k099e4fb8_092214dc);
                v0921d5b8_092214dc((int)this, 17);
                (*(void (**)(char *, const int &))(*(char **)m_32 + 68))(m_32, 0);
                v0921e39c_092214dc((int)this, 8);
                m_40 = 8;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c099e5324_092214dc, names_092214dc[m_164]);
            m_168 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k099e5cbc_09223220[] __asm__("s_099e5cbc");
extern const char k099e5cd4_09223220[] __asm__("s_099e5cd4");
extern const char k099e6250_09223220[] __asm__("s_099e6250");
extern const CHBTraceInfo ti_09223220 __asm__("d_09d83500");
extern const char *const names_09223220[] __asm__("d_099e7044");
extern const char c099e6124_09223220[] __asm__("s_099e6124");
extern const char c099e6124_09223220[] __asm__("s_099e6124");
extern const char c099e61e8_09223220[] __asm__("s_099e61e8");
extern const char c099e6480_09223220[] __asm__("s_099e6480");
extern const char c099e64d8_09223220[] __asm__("s_099e64d8");
extern const char c099e61a4_09223220[] __asm__("s_099e61a4");
extern const char c099e61d8_09223220[] __asm__("s_099e61d8");
extern const char c099e64ec_09223220[] __asm__("s_099e64ec");
int f09221acc_09223220(int, int) __asm__("FUN_09221acc");
class F09223220 {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[240];
    int m_276;
    int m_280;
    char m_p284[272];
    int m_556;
    void trigger() __asm__("FUN_09223220");
};
void F09223220::trigger()
{
    CHBTrace trace(&ti_09223220);
    trace.info(c099e6480_09223220, c099e64d8_09223220);
    if (m_276 == 59) {
        hbAssertFailed(2854, c099e6124_09223220);
    } else if (m_280) {
        CHBFormatString msg(c099e61a4_09223220, c099e61d8_09223220, c099e64ec_09223220);
        hbErrorMsg(2857, c099e6124_09223220, msg.c_str());
    } else {
        bool done = false;
        do {
            m_280 = 1;
            bool processed = true;
            if (m_556 != 1 && f09221acc_09223220((int)this, 14)) {
                trace.info((const char *)(int)k099e6250_09223220, (int)k099e5cd4_09223220, (int)k099e5cd4_09223220, (int)k099e5cbc_09223220);
                (*(void (**)(char *))(*(char **)m_32 + 156))(m_32);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c099e61e8_09223220, names_09223220[m_276]);
            m_280 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k099e5cbc_09223610[] __asm__("s_099e5cbc");
extern const char k099e5d08_09223610[] __asm__("s_099e5d08");
extern const char k099e6250_09223610[] __asm__("s_099e6250");
extern const CHBTraceInfo ti_09223610 __asm__("d_09d83500");
extern const char *const names_09223610[] __asm__("d_099e7044");
extern const char c099e6124_09223610[] __asm__("s_099e6124");
extern const char c099e6124_09223610[] __asm__("s_099e6124");
extern const char c099e61e8_09223610[] __asm__("s_099e61e8");
extern const char c099e6550_09223610[] __asm__("s_099e6550");
extern const char c099e6598_09223610[] __asm__("s_099e6598");
extern const char c099e61a4_09223610[] __asm__("s_099e61a4");
extern const char c099e61d8_09223610[] __asm__("s_099e61d8");
extern const char c099e6598_09223610[] __asm__("s_099e6598");
int f09221acc_09223610(int, int) __asm__("FUN_09221acc");
class F09223610 {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[240];
    int m_276;
    int m_280;
    char m_p284[304];
    int m_588;
    void trigger() __asm__("FUN_09223610");
};
void F09223610::trigger()
{
    CHBTrace trace(&ti_09223610);
    trace.info(c099e6550_09223610, c099e6598_09223610);
    if (m_276 == 59) {
        hbAssertFailed(2505, c099e6124_09223610);
    } else if (m_280) {
        CHBFormatString msg(c099e61a4_09223610, c099e61d8_09223610, c099e6598_09223610);
        hbErrorMsg(2508, c099e6124_09223610, msg.c_str());
    } else {
        bool done = false;
        do {
            m_280 = 1;
            bool processed = true;
            if (m_588 == 1 && f09221acc_09223610((int)this, 16)) {
                trace.info((const char *)(int)k099e6250_09223610, (int)k099e5d08_09223610, (int)k099e5d08_09223610, (int)k099e5cbc_09223610);
                (*(void (**)(char *))(*(char **)m_32 + 172))(m_32);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c099e61e8_09223610, names_09223610[m_276]);
            m_280 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k099e5b8c_092267b0[] __asm__("d_099e5b8c");
extern const char k099e5b98_092267b0[] __asm__("s_099e5b98");
extern const char k099e6250_092267b0[] __asm__("s_099e6250");
extern const CHBTraceInfo ti_092267b0 __asm__("d_09d83500");
extern const char *const names_092267b0[] __asm__("d_099e7044");
extern const char c099e6124_092267b0[] __asm__("s_099e6124");
extern const char c099e6124_092267b0[] __asm__("s_099e6124");
extern const char c099e61e8_092267b0[] __asm__("s_099e61e8");
extern const char c099e6550_092267b0[] __asm__("s_099e6550");
extern const char c099e6bec_092267b0[] __asm__("s_099e6bec");
extern const char c099e61a4_092267b0[] __asm__("s_099e61a4");
extern const char c099e61d8_092267b0[] __asm__("s_099e61d8");
extern const char c099e6bec_092267b0[] __asm__("s_099e6bec");
int f09221acc_092267b0(int, int) __asm__("FUN_09221acc");
void v09223cf0_092267b0(int, int, int, int) __asm__("FUN_09223cf0");
class F092267b0 {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[240];
    int m_276;
    int m_280;
    char m_p284[308];
    int m_592;
    void trigger() __asm__("FUN_092267b0");
};
void F092267b0::trigger()
{
    CHBTrace trace(&ti_092267b0);
    trace.info(c099e6550_092267b0, c099e6bec_092267b0);
    if (m_276 == 59) {
        hbAssertFailed(1326, c099e6124_092267b0);
    } else if (m_280) {
        CHBFormatString msg(c099e61a4_092267b0, c099e61d8_092267b0, c099e6bec_092267b0);
        hbErrorMsg(1329, c099e6124_092267b0, msg.c_str());
    } else {
        bool done = false;
        do {
            m_280 = 1;
            bool processed = true;
            if (f09221acc_092267b0((int)this, 33)) {
                v09223cf0_092267b0((int)this, 31, 33, 34);
            } else if (f09221acc_092267b0((int)this, 25)) {
                v09223cf0_092267b0((int)this, 3, 25, 27);
            } else if (f09221acc_092267b0((int)this, 28)) {
                v09223cf0_092267b0((int)this, 3, 28, 27);
            } else if (f09221acc_092267b0((int)this, 30)) {
                v09223cf0_092267b0((int)this, 3, 30, 27);
            } else if (f09221acc_092267b0((int)this, 38)) {
                v09223cf0_092267b0((int)this, 3, 38, 27);
            } else if (m_592 != 4 && f09221acc_092267b0((int)this, 1)) {
                trace.info((const char *)(int)k099e6250_092267b0, (int)k099e5b98_092267b0, (int)k099e5b98_092267b0, (int)k099e5b8c_092267b0);
                (*(void (**)(char *, const int &, int))(*(char **)m_32 + 140))(m_32, 0, (int)((char *)this + 592));
            } else if (m_592 == 4 && f09221acc_092267b0((int)this, 1)) {
                trace.info((const char *)(int)k099e6250_092267b0, (int)k099e5b98_092267b0, (int)k099e5b98_092267b0, (int)k099e5b8c_092267b0);
                (*(void (**)(char *, const int &, int))(*(char **)m_32 + 140))(m_32, 0, (int)((char *)this + 592));
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c099e61e8_092267b0, names_092267b0[m_276]);
            m_280 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k099e5bc8_092274f4[] __asm__("s_099e5bc8");
extern const char k099e5de8_092274f4[] __asm__("s_099e5de8");
extern const char k099e5dfc_092274f4[] __asm__("s_099e5dfc");
extern const char k099e5e14_092274f4[] __asm__("s_099e5e14");
extern const char k099e5f08_092274f4[] __asm__("s_099e5f08");
extern const char k099e6250_092274f4[] __asm__("s_099e6250");
extern const CHBTraceInfo ti_092274f4 __asm__("d_09d83500");
extern const char *const names_092274f4[] __asm__("d_099e7044");
extern const char c099e6124_092274f4[] __asm__("s_099e6124");
extern const char c099e6124_092274f4[] __asm__("s_099e6124");
extern const char c099e61e8_092274f4[] __asm__("s_099e61e8");
extern const char c099e6550_092274f4[] __asm__("s_099e6550");
extern const char c099e6d38_092274f4[] __asm__("s_099e6d38");
extern const char c099e61a4_092274f4[] __asm__("s_099e61a4");
extern const char c099e61d8_092274f4[] __asm__("s_099e61d8");
extern const char c099e6d38_092274f4[] __asm__("s_099e6d38");
int f09221acc_092274f4(int, int) __asm__("FUN_09221acc");
void v09221b08_092274f4(int, int) __asm__("FUN_09221b08");
void v09223840_092274f4(int, int) __asm__("FUN_09223840");
void v09223cf0_092274f4(int, int, int, int) __asm__("FUN_09223cf0");
class F092274f4 {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[12];
    int m_48;
    char m_p52[224];
    int m_276;
    int m_280;
    char m_p284[280];
    int m_564;
    void trigger() __asm__("FUN_092274f4");
};
void F092274f4::trigger()
{
    CHBTrace trace(&ti_092274f4);
    trace.info(c099e6550_092274f4, c099e6d38_092274f4);
    if (m_276 == 59) {
        hbAssertFailed(1047, c099e6124_092274f4);
    } else if (m_280) {
        CHBFormatString msg(c099e61a4_092274f4, c099e61d8_092274f4, c099e6d38_092274f4);
        hbErrorMsg(1050, c099e6124_092274f4, msg.c_str());
    } else {
        bool done = false;
        do {
            m_280 = 1;
            bool processed = true;
            if (f09221acc_092274f4((int)this, 36)) {
                v09223cf0_092274f4((int)this, 31, 36, 37);
            } else if (f09221acc_092274f4((int)this, 27)) {
                trace.info((const char *)(int)k099e6250_092274f4, (int)k099e5e14_092274f4, (int)k099e5de8_092274f4, (int)k099e5bc8_092274f4);
                v09221b08_092274f4((int)this, 27);
                (*(void (**)(char *, const int &, int))(*(char **)m_32 + 140))(m_32, 8, (int)((char *)this + 592));
                v09223840_092274f4((int)this, 25);
                m_48 = 25;
            } else if (m_564 && f09221acc_092274f4((int)this, 26)) {
                trace.info((const char *)(int)k099e6250_092274f4, (int)k099e5dfc_092274f4, (int)k099e5de8_092274f4, (int)k099e5bc8_092274f4);
                v09221b08_092274f4((int)this, 26);
                (*(void (**)(char *, const int &, int))(*(char **)m_32 + 140))(m_32, 0, (int)((char *)this + 592));
                v09223840_092274f4((int)this, 25);
                m_48 = 25;
            } else if (!m_564 && f09221acc_092274f4((int)this, 26)) {
                trace.info((const char *)(int)k099e6250_092274f4, (int)k099e5dfc_092274f4, (int)k099e5f08_092274f4, (int)k099e5bc8_092274f4);
                v09221b08_092274f4((int)this, 26);
                (*(void (**)(char *, const int &, int))(*(char **)m_32 + 140))(m_32, 0, (int)((char *)this + 592));
                v09223840_092274f4((int)this, 38);
                m_48 = 38;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c099e61e8_092274f4, names_092274f4[m_276]);
            m_280 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k099e5bb4_092278b0[] __asm__("s_099e5bb4");
extern const char k099e5bc8_092278b0[] __asm__("s_099e5bc8");
extern const char k099e5be4_092278b0[] __asm__("s_099e5be4");
extern const char k099e5dfc_092278b0[] __asm__("s_099e5dfc");
extern const char k099e5e14_092278b0[] __asm__("s_099e5e14");
extern const char k099e5f3c_092278b0[] __asm__("s_099e5f3c");
extern const char k099e5fb8_092278b0[] __asm__("s_099e5fb8");
extern const char k099e6250_092278b0[] __asm__("s_099e6250");
extern const CHBTraceInfo ti_092278b0 __asm__("d_09d83500");
extern const char *const names_092278b0[] __asm__("d_099e7044");
extern const char c099e6124_092278b0[] __asm__("s_099e6124");
extern const char c099e6124_092278b0[] __asm__("s_099e6124");
extern const char c099e61e8_092278b0[] __asm__("s_099e61e8");
extern const char c099e6550_092278b0[] __asm__("s_099e6550");
extern const char c099e6d78_092278b0[] __asm__("s_099e6d78");
extern const char c099e61a4_092278b0[] __asm__("s_099e61a4");
extern const char c099e61d8_092278b0[] __asm__("s_099e61d8");
extern const char c099e6d78_092278b0[] __asm__("s_099e6d78");
int f09221acc_092278b0(int, int) __asm__("FUN_09221acc");
void v09221b08_092278b0(int, int) __asm__("FUN_09221b08");
void v09223840_092278b0(int, int) __asm__("FUN_09223840");
void v09223cf0_092278b0(int, int, int, int) __asm__("FUN_09223cf0");
class F092278b0 {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[8];
    int m_44;
    int m_48;
    char m_p52[224];
    int m_276;
    int m_280;
    void trigger() __asm__("FUN_092278b0");
};
void F092278b0::trigger()
{
    CHBTrace trace(&ti_092278b0);
    trace.info(c099e6550_092278b0, c099e6d78_092278b0);
    if (m_276 == 59) {
        hbAssertFailed(575, c099e6124_092278b0);
    } else if (m_280) {
        CHBFormatString msg(c099e61a4_092278b0, c099e61d8_092278b0, c099e6d78_092278b0);
        hbErrorMsg(578, c099e6124_092278b0, msg.c_str());
    } else {
        bool done = false;
        do {
            m_280 = 1;
            bool processed = true;
            if (f09221acc_092278b0((int)this, 48)) {
                v09223cf0_092278b0((int)this, 45, 48, 47);
            } else if (f09221acc_092278b0((int)this, 34)) {
                v09223cf0_092278b0((int)this, 31, 34, 35);
            } else if (f09221acc_092278b0((int)this, 27)) {
                trace.info((const char *)(int)k099e6250_092278b0, (int)k099e5e14_092278b0, (int)k099e5be4_092278b0, (int)k099e5bc8_092278b0);
                v09221b08_092278b0((int)this, 27);
                (*(void (**)(char *, const int &, int))(*(char **)m_32 + 140))(m_32, 0, (int)((char *)this + 592));
                v09223840_092278b0((int)this, 4);
                m_48 = 4;
            } else if (f09221acc_092278b0((int)this, 26)) {
                trace.info((const char *)(int)k099e6250_092278b0, (int)k099e5dfc_092278b0, (int)k099e5be4_092278b0, (int)k099e5bc8_092278b0);
                v09221b08_092278b0((int)this, 26);
                (*(void (**)(char *, const int &, int))(*(char **)m_32 + 140))(m_32, 8, (int)((char *)this + 592));
                v09223840_092278b0((int)this, 4);
                m_48 = 4;
            } else if (f09221acc_092278b0((int)this, 45)) {
                trace.info((const char *)(int)k099e6250_092278b0, (int)k099e5fb8_092278b0, (int)k099e5bc8_092278b0, (int)k099e5bb4_092278b0);
                v09221b08_092278b0((int)this, 45);
                (*(void (**)(char *))(*(char **)m_32 + 116))(m_32);
                v09223840_092278b0((int)this, 3);
                m_44 = 3;
            } else if (f09221acc_092278b0((int)this, 40)) {
                trace.info((const char *)(int)k099e6250_092278b0, (int)k099e5f3c_092278b0, (int)k099e5bc8_092278b0, (int)k099e5bb4_092278b0);
                v09221b08_092278b0((int)this, 40);
                (*(void (**)(char *, const int &, int))(*(char **)m_32 + 140))(m_32, 0, (int)((char *)this + 592));
                v09223840_092278b0((int)this, 3);
                m_44 = 3;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c099e61e8_092278b0, names_092278b0[m_276]);
            m_280 = 0;
            done = true;
        } while (!done);
    }
}

extern const char k099e5b8c_09228ba8[] __asm__("d_099e5b8c");
extern const char k099e5b98_09228ba8[] __asm__("s_099e5b98");
extern const char k099e5bc8_09228ba8[] __asm__("s_099e5bc8");
extern const char k099e5be4_09228ba8[] __asm__("s_099e5be4");
extern const char k099e5dfc_09228ba8[] __asm__("s_099e5dfc");
extern const char k099e6250_09228ba8[] __asm__("s_099e6250");
extern const CHBTraceInfo ti_09228ba8 __asm__("d_09d83500");
extern const char *const names_09228ba8[] __asm__("d_099e7044");
extern const char c099e6124_09228ba8[] __asm__("s_099e6124");
extern const char c099e6124_09228ba8[] __asm__("s_099e6124");
extern const char c099e61e8_09228ba8[] __asm__("s_099e61e8");
extern const char c099e6550_09228ba8[] __asm__("s_099e6550");
extern const char c099e6f88_09228ba8[] __asm__("s_099e6f88");
extern const char c099e61a4_09228ba8[] __asm__("s_099e61a4");
extern const char c099e61d8_09228ba8[] __asm__("s_099e61d8");
extern const char c099e6f88_09228ba8[] __asm__("s_099e6f88");
int f09221acc_09228ba8(int, int) __asm__("FUN_09221acc");
void v09221b08_09228ba8(int, int) __asm__("FUN_09221b08");
void v09223808_09228ba8(int, int) __asm__("FUN_09223808");
void v09223840_09228ba8(int, int) __asm__("FUN_09223840");
void v09223cf0_09228ba8(int, int, int, int) __asm__("FUN_09223cf0");
class F09228ba8 {
public:
    char m_p0[32];
    char * m_32;
    char m_p36[12];
    int m_48;
    char m_p52[224];
    int m_276;
    int m_280;
    char m_p284[308];
    int m_592;
    void trigger() __asm__("FUN_09228ba8");
};
void F09228ba8::trigger()
{
    CHBTrace trace(&ti_09228ba8);
    trace.info(c099e6550_09228ba8, c099e6f88_09228ba8);
    if (m_276 == 59) {
        hbAssertFailed(1215, c099e6124_09228ba8);
    } else if (m_280) {
        CHBFormatString msg(c099e61a4_09228ba8, c099e61d8_09228ba8, c099e6f88_09228ba8);
        hbErrorMsg(1218, c099e6124_09228ba8, msg.c_str());
    } else {
        bool done = false;
        do {
            m_280 = 1;
            bool processed = true;
            if (f09221acc_09228ba8((int)this, 35)) {
                v09223cf0_09228ba8((int)this, 31, 35, 36);
            } else if (f09221acc_09228ba8((int)this, 33)) {
                v09223cf0_09228ba8((int)this, 31, 33, 36);
            } else if (f09221acc_09228ba8((int)this, 4)) {
                trace.info((const char *)(int)k099e6250_09228ba8, (int)k099e5be4_09228ba8, (int)k099e5dfc_09228ba8, (int)k099e5bc8_09228ba8);
                v09221b08_09228ba8((int)this, 4);
                v09223808_09228ba8((int)this, 27);
                v09223840_09228ba8((int)this, 26);
                m_48 = 26;
            } else if (m_592 != 1 && f09221acc_09228ba8((int)this, 1)) {
                trace.info((const char *)(int)k099e6250_09228ba8, (int)k099e5b98_09228ba8, (int)k099e5b98_09228ba8, (int)k099e5b8c_09228ba8);
                (*(void (**)(char *, const int &, int))(*(char **)m_32 + 140))(m_32, 0, (int)((char *)this + 592));
            } else if (m_592 == 1 && f09221acc_09228ba8((int)this, 1)) {
                trace.info((const char *)(int)k099e6250_09228ba8, (int)k099e5b98_09228ba8, (int)k099e5b98_09228ba8, (int)k099e5b8c_09228ba8);
                (*(void (**)(char *, const int &, int))(*(char **)m_32 + 140))(m_32, 0, (int)((char *)this + 592));
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(c099e61e8_09228ba8, names_09228ba8[m_276]);
            m_280 = 0;
            done = true;
        } while (!done);
    }
}

