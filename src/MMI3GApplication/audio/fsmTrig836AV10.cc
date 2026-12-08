/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 */
#include "CHBTrace.h"
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbErrorMsg(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");

extern const CHBTraceInfo trace08350ee8 __asm__("d_09cd8e70");
extern const char name08350ee8[] __asm__("s_094912e4");
extern const char name208350ee8[] __asm__("s_094912e4");
extern const char file08350ee8[] __asm__("s_09490d08");
extern const char msgIllegal08350ee8[] __asm__("s_09490d84");
extern const char class08350ee8[] __asm__("s_09490db8");
extern const char msgNotProc08350ee8[] __asm__("s_09490df4");
extern const char msgFmt08350ee8[] __asm__("s_09490e60");
extern const char *const stateNames08350ee8[] __asm__("d_094914a8");

struct Sub08350ee8 {
    char m_p[8];
    int m_state;
    int m_busy;
};

class T08350ee8 {
public:
    char m_0[0];
    char *m_owner;
    char m_1[60];
    Sub08350ee8 m_sub;
    int check(int s) __asm__("FUN_0834da80");
    void trans(int a, int b, int c) __asm__("FUN_08350e54");
    void trigger() __asm__("FUN_08350ee8");
};

void T08350ee8::trigger()
{
    CHBTrace trace(&trace08350ee8);
    trace.info(msgFmt08350ee8, name08350ee8);
    if (m_sub.m_state == 8) {
        hbAssertFailed(2202, file08350ee8);
    } else if (m_sub.m_busy) {
        CHBFormatString msg(msgIllegal08350ee8, class08350ee8, name208350ee8);
        hbErrorMsg(2205, file08350ee8, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_busy = 1;
            bool processed = true;
            if (check(7)) {
                trans(5, 7, 6);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08350ee8, stateNames08350ee8[m_sub.m_state]);
            m_sub.m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace08351010 __asm__("d_09cd8e70");
extern const char name08351010[] __asm__("s_09491300");
extern const char name208351010[] __asm__("s_09491300");
extern const char file08351010[] __asm__("s_09490d08");
extern const char msgIllegal08351010[] __asm__("s_09490d84");
extern const char class08351010[] __asm__("s_09490db8");
extern const char msgNotProc08351010[] __asm__("s_09490df4");
extern const char msgFmt08351010[] __asm__("s_09490e60");
extern const char *const stateNames08351010[] __asm__("d_094914a8");

struct Sub08351010 {
    char m_p[8];
    int m_state;
    int m_busy;
};

class T08351010 {
public:
    char m_0[0];
    char *m_owner;
    char m_1[60];
    Sub08351010 m_sub;
    int check(int s) __asm__("FUN_0834da80");
    void trans(int a, int b, int c) __asm__("FUN_08350e54");
    void trigger() __asm__("FUN_08351010");
};

void T08351010::trigger()
{
    CHBTrace trace(&trace08351010);
    trace.info(msgFmt08351010, name08351010);
    if (m_sub.m_state == 8) {
        hbAssertFailed(169, file08351010);
    } else if (m_sub.m_busy) {
        CHBFormatString msg(msgIllegal08351010, class08351010, name208351010);
        hbErrorMsg(172, file08351010, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_busy = 1;
            bool processed = true;
            if (check(2)) {
                trans(1, 2, 3);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08351010, stateNames08351010[m_sub.m_state]);
            m_sub.m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace083529c0 __asm__("d_09cd8e8c");
extern const char name083529c0[] __asm__("s_0949187c");
extern const char name2083529c0[] __asm__("s_0949187c");
extern const char file083529c0[] __asm__("s_09491678");
extern const char msgIllegal083529c0[] __asm__("s_094916e8");
extern const char class083529c0[] __asm__("s_0949171c");
extern const char msgNotProc083529c0[] __asm__("s_09491754");
extern const char msgFmt083529c0[] __asm__("s_09491800");
extern const char *const stateNames083529c0[] __asm__("d_09491bcc");

struct Sub083529c0 {
    char m_p[44];
    int m_state;
    int m_busy;
};

class T083529c0 {
public:
    char m_0[0];
    char *m_owner;
    char m_1[60];
    Sub083529c0 m_sub;
    int check(int s) __asm__("FUN_08351b5c");
    void trans(int a, int b, int c) __asm__("FUN_083527ac");
    void trigger() __asm__("FUN_083529c0");
};

void T083529c0::trigger()
{
    CHBTrace trace(&trace083529c0);
    trace.info(msgFmt083529c0, name083529c0);
    if (m_sub.m_state == 17) {
        hbAssertFailed(255, file083529c0);
    } else if (m_sub.m_busy) {
        CHBFormatString msg(msgIllegal083529c0, class083529c0, name2083529c0);
        hbErrorMsg(258, file083529c0, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_busy = 1;
            bool processed = true;
            if (check(2)) {
                trans(0, 2, 1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc083529c0, stateNames083529c0[m_sub.m_state]);
            m_sub.m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace08352ae8 __asm__("d_09cd8e8c");
extern const char name08352ae8[] __asm__("s_09491888");
extern const char name208352ae8[] __asm__("s_09491888");
extern const char file08352ae8[] __asm__("s_09491678");
extern const char msgIllegal08352ae8[] __asm__("s_094916e8");
extern const char class08352ae8[] __asm__("s_0949171c");
extern const char msgNotProc08352ae8[] __asm__("s_09491754");
extern const char msgFmt08352ae8[] __asm__("s_09491800");
extern const char *const stateNames08352ae8[] __asm__("d_09491bcc");

struct Sub08352ae8 {
    char m_p[44];
    int m_state;
    int m_busy;
};

class T08352ae8 {
public:
    char m_0[0];
    char *m_owner;
    char m_1[60];
    Sub08352ae8 m_sub;
    int check(int s) __asm__("FUN_08351b5c");
    void trans(int a, int b, int c) __asm__("FUN_083527ac");
    void trigger() __asm__("FUN_08352ae8");
};

void T08352ae8::trigger()
{
    CHBTrace trace(&trace08352ae8);
    trace.info(msgFmt08352ae8, name08352ae8);
    if (m_sub.m_state == 17) {
        hbAssertFailed(207, file08352ae8);
    } else if (m_sub.m_busy) {
        CHBFormatString msg(msgIllegal08352ae8, class08352ae8, name208352ae8);
        hbErrorMsg(210, file08352ae8, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_busy = 1;
            bool processed = true;
            if (check(1)) {
                trans(0, 1, 2);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08352ae8, stateNames08352ae8[m_sub.m_state]);
            m_sub.m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace08351ee4 __asm__("d_09cd8e8c");
extern const char name08351ee4[] __asm__("s_094916cc");
extern const char name208351ee4[] __asm__("s_094916d4");
extern const char file08351ee4[] __asm__("s_09491678");
extern const char msgIllegal08351ee4[] __asm__("s_094916e8");
extern const char class08351ee4[] __asm__("s_0949171c");
extern const char msgNotProc08351ee4[] __asm__("s_09491754");
extern const char msgFmt08351ee4[] __asm__("s_094916b0");
extern const char *const stateNames08351ee4[] __asm__("d_09491bcc");
extern const char sA08351ee4[] __asm__("s_09491598");
extern const char sB08351ee4[] __asm__("s_09491580");
extern const char msgAct08351ee4[] __asm__("s_0949172c");

struct Sub08351ee4 {
    char m_p[44];
    int m_state;
    int m_busy;
};

class T08351ee4 {
public:
    char m_0[32];
    char *m_owner;
    char m_1[28];
    Sub08351ee4 m_sub;
    int check(int s) __asm__("FUN_08351b5c");
    void trigger() __asm__("FUN_08351ee4");
};

void T08351ee4::trigger()
{
    CHBTrace trace(&trace08351ee4);
    trace.info(msgFmt08351ee4, name08351ee4);
    if (m_sub.m_state == 17) {
        hbAssertFailed(1874, file08351ee4);
    } else if (m_sub.m_busy) {
        CHBFormatString msg(msgIllegal08351ee4, class08351ee4, name208351ee4);
        hbErrorMsg(1877, file08351ee4, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_busy = 1;
            bool processed = true;
            if (check(2)) {
                trace.info(msgAct08351ee4, sA08351ee4, sA08351ee4, sB08351ee4);
                (*(void (**)(char *))(*(char **)m_owner + 8))(m_owner);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08351ee4, stateNames08351ee4[m_sub.m_state]);
            m_sub.m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace08352028 __asm__("d_09cd8e8c");
extern const char name08352028[] __asm__("s_09491770");
extern const char name208352028[] __asm__("s_0949177c");
extern const char file08352028[] __asm__("s_09491678");
extern const char msgIllegal08352028[] __asm__("s_094916e8");
extern const char class08352028[] __asm__("s_0949171c");
extern const char msgNotProc08352028[] __asm__("s_09491754");
extern const char msgFmt08352028[] __asm__("s_094916b0");
extern const char *const stateNames08352028[] __asm__("d_09491bcc");
extern const char sA08352028[] __asm__("s_09491598");
extern const char sB08352028[] __asm__("s_09491580");
extern const char msgAct08352028[] __asm__("s_0949172c");

struct Sub08352028 {
    char m_p[44];
    int m_state;
    int m_busy;
};

class T08352028 {
public:
    char m_0[32];
    char *m_owner;
    char m_1[28];
    Sub08352028 m_sub;
    int check(int s) __asm__("FUN_08351b5c");
    void trigger() __asm__("FUN_08352028");
};

void T08352028::trigger()
{
    CHBTrace trace(&trace08352028);
    trace.info(msgFmt08352028, name08352028);
    if (m_sub.m_state == 17) {
        hbAssertFailed(1822, file08352028);
    } else if (m_sub.m_busy) {
        CHBFormatString msg(msgIllegal08352028, class08352028, name208352028);
        hbErrorMsg(1825, file08352028, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_busy = 1;
            bool processed = true;
            if (check(2)) {
                trace.info(msgAct08352028, sA08352028, sA08352028, sB08352028);
                (*(void (**)(char *))(*(char **)m_owner + 16))(m_owner);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08352028, stateNames08352028[m_sub.m_state]);
            m_sub.m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace0835216c __asm__("d_09cd8e8c");
extern const char name0835216c[] __asm__("s_09491790");
extern const char name20835216c[] __asm__("s_09491798");
extern const char file0835216c[] __asm__("s_09491678");
extern const char msgIllegal0835216c[] __asm__("s_094916e8");
extern const char class0835216c[] __asm__("s_0949171c");
extern const char msgNotProc0835216c[] __asm__("s_09491754");
extern const char msgFmt0835216c[] __asm__("s_094916b0");
extern const char *const stateNames0835216c[] __asm__("d_09491bcc");
extern const char sA0835216c[] __asm__("s_09491598");
extern const char sB0835216c[] __asm__("s_09491580");
extern const char msgAct0835216c[] __asm__("s_0949172c");

struct Sub0835216c {
    char m_p[44];
    int m_state;
    int m_busy;
};

class T0835216c {
public:
    char m_0[32];
    char *m_owner;
    char m_1[28];
    Sub0835216c m_sub;
    int check(int s) __asm__("FUN_08351b5c");
    void trigger() __asm__("FUN_0835216c");
};

void T0835216c::trigger()
{
    CHBTrace trace(&trace0835216c);
    trace.info(msgFmt0835216c, name0835216c);
    if (m_sub.m_state == 17) {
        hbAssertFailed(1770, file0835216c);
    } else if (m_sub.m_busy) {
        CHBFormatString msg(msgIllegal0835216c, class0835216c, name20835216c);
        hbErrorMsg(1773, file0835216c, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_busy = 1;
            bool processed = true;
            if (check(2)) {
                trace.info(msgAct0835216c, sA0835216c, sA0835216c, sB0835216c);
                (*(void (**)(char *))(*(char **)m_owner + 12))(m_owner);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc0835216c, stateNames0835216c[m_sub.m_state]);
            m_sub.m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace084214ec __asm__("d_09cdb51c");
extern const char name084214ec[] __asm__("s_0950d4e0");
extern const char name2084214ec[] __asm__("s_0950d4e0");
extern const char file084214ec[] __asm__("s_0950c9d0");
extern const char msgIllegal084214ec[] __asm__("s_0950ca7c");
extern const char class084214ec[] __asm__("s_0950cab0");
extern const char msgNotProc084214ec[] __asm__("s_0950cac4");
extern const char msgFmt084214ec[] __asm__("s_0950ca54");
extern const char *const stateNames084214ec[] __asm__("d_0950d61c");
extern const char sA084214ec[] __asm__("s_0950c8a8");
extern const char sB084214ec[] __asm__("s_0950c884");
extern const char msgAct084214ec[] __asm__("s_0950ca2c");

struct Sub084214ec {
    char m_p[12];
    int m_state;
    int m_busy;
};

class T084214ec {
public:
    char m_0[4];
    char *m_owner;
    char m_1[56];
    Sub084214ec m_sub;
    int check(int s) __asm__("FUN_0841a240");
    void trigger() __asm__("FUN_084214ec");
};

void T084214ec::trigger()
{
    CHBTrace trace(&trace084214ec);
    trace.info(msgFmt084214ec, name084214ec);
    if (m_sub.m_state == 16) {
        hbAssertFailed(524, file084214ec);
    } else if (m_sub.m_busy) {
        CHBFormatString msg(msgIllegal084214ec, class084214ec, name2084214ec);
        hbErrorMsg(527, file084214ec, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_busy = 1;
            bool processed = true;
            if (check(3)) {
                trace.info(msgAct084214ec, sA084214ec, sA084214ec, sB084214ec);
                (*(void (**)(char *))(*(char **)m_owner + 32))(m_owner);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc084214ec, stateNames084214ec[m_sub.m_state]);
            m_sub.m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace08421a90 __asm__("d_09cdb51c");
extern const char name08421a90[] __asm__("s_0950d538");
extern const char name208421a90[] __asm__("s_0950d538");
extern const char file08421a90[] __asm__("s_0950c9d0");
extern const char msgIllegal08421a90[] __asm__("s_0950ca7c");
extern const char class08421a90[] __asm__("s_0950cab0");
extern const char msgNotProc08421a90[] __asm__("s_0950cac4");
extern const char msgFmt08421a90[] __asm__("s_0950ca54");
extern const char *const stateNames08421a90[] __asm__("d_0950d61c");
extern const char sA08421a90[] __asm__("s_0950c884");
extern const char sB08421a90[] __asm__("s_0950c874");
extern const char msgAct08421a90[] __asm__("s_0950ca2c");

struct Sub08421a90 {
    char m_p[12];
    int m_state;
    int m_busy;
};

class T08421a90 {
public:
    char m_0[4];
    char *m_owner;
    char m_1[56];
    Sub08421a90 m_sub;
    int check(int s) __asm__("FUN_0841a240");
    void trigger() __asm__("FUN_08421a90");
};

void T08421a90::trigger()
{
    CHBTrace trace(&trace08421a90);
    trace.info(msgFmt08421a90, name08421a90);
    if (m_sub.m_state == 16) {
        hbAssertFailed(281, file08421a90);
    } else if (m_sub.m_busy) {
        CHBFormatString msg(msgIllegal08421a90, class08421a90, name208421a90);
        hbErrorMsg(284, file08421a90, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_busy = 1;
            bool processed = true;
            if (check(1)) {
                trace.info(msgAct08421a90, sA08421a90, sA08421a90, sB08421a90);
                (*(void (**)(char *))(*(char **)m_owner + 16))(m_owner);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08421a90, stateNames08421a90[m_sub.m_state]);
            m_sub.m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace08421d18 __asm__("d_09cdb51c");
extern const char name08421d18[] __asm__("s_0950d57c");
extern const char name208421d18[] __asm__("s_0950d57c");
extern const char file08421d18[] __asm__("s_0950c9d0");
extern const char msgIllegal08421d18[] __asm__("s_0950ca7c");
extern const char class08421d18[] __asm__("s_0950cab0");
extern const char msgNotProc08421d18[] __asm__("s_0950cac4");
extern const char msgFmt08421d18[] __asm__("s_0950ca54");
extern const char *const stateNames08421d18[] __asm__("d_0950d61c");
extern const char sA08421d18[] __asm__("s_0950c884");
extern const char sB08421d18[] __asm__("s_0950c874");
extern const char msgAct08421d18[] __asm__("s_0950ca2c");

struct Sub08421d18 {
    char m_p[12];
    int m_state;
    int m_busy;
};

class T08421d18 {
public:
    char m_0[4];
    char *m_owner;
    char m_1[56];
    Sub08421d18 m_sub;
    int check(int s) __asm__("FUN_0841a240");
    void trigger() __asm__("FUN_08421d18");
};

void T08421d18::trigger()
{
    CHBTrace trace(&trace08421d18);
    trace.info(msgFmt08421d18, name08421d18);
    if (m_sub.m_state == 16) {
        hbAssertFailed(177, file08421d18);
    } else if (m_sub.m_busy) {
        CHBFormatString msg(msgIllegal08421d18, class08421d18, name208421d18);
        hbErrorMsg(180, file08421d18, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_busy = 1;
            bool processed = true;
            if (check(1)) {
                trace.info(msgAct08421d18, sA08421d18, sA08421d18, sB08421d18);
                (*(void (**)(char *))(*(char **)m_owner + 8))(m_owner);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08421d18, stateNames08421d18[m_sub.m_state]);
            m_sub.m_busy = 0;
            done = true;
        } while (!done);
    }
}

