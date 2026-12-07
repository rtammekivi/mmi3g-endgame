/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 */
#include "CHBTrace.h"
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbErrorMsg(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");

extern const CHBTraceInfo trace08354f40 __asm__("d_09cd8ea8");
extern const char name08354f40[] __asm__("s_09491d98");
extern const char sA08354f40[] __asm__("s_09491ce0");
extern const char sB08354f40[] __asm__("s_09491ccc");
extern const char file08354f40[] __asm__("s_09491d0c");
extern const char msgIllegal08354f40[] __asm__("s_09491db4");
extern const char class08354f40[] __asm__("s_09491de8");
extern const char msgNotProc08354f40[] __asm__("s_09491df4");
extern const char msgAct08354f40[] __asm__("s_09491d58");
extern const char msgFmt08354f40[] __asm__("s_09491d80");
extern const char *const stateNames08354f40[] __asm__("d_09491fe4");

class T08354f40 {
public:
    char m_0[4];
    char *m_owner;
    char m_pad[16];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_08354dd4");
    void trigger() __asm__("FUN_08354f40");
};

void T08354f40::trigger()
{
    CHBTrace trace(&trace08354f40);
    trace.info(msgFmt08354f40, name08354f40);
    if (m_state == 3) {
        hbAssertFailed(845, file08354f40);
    } else if (m_busy) {
        CHBFormatString msg(msgIllegal08354f40, class08354f40, name08354f40);
        hbErrorMsg(848, file08354f40, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(2)) {
                trace.info(msgAct08354f40, sA08354f40, sA08354f40, sB08354f40);
                (*(void (**)(char *))(*(char **)m_owner + 56))(m_owner);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08354f40, stateNames08354f40[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace08355074 __asm__("d_09cd8ea8");
extern const char name08355074[] __asm__("s_09491e10");
extern const char sA08355074[] __asm__("s_09491ce0");
extern const char sB08355074[] __asm__("s_09491ccc");
extern const char file08355074[] __asm__("s_09491d0c");
extern const char msgIllegal08355074[] __asm__("s_09491db4");
extern const char class08355074[] __asm__("s_09491de8");
extern const char msgNotProc08355074[] __asm__("s_09491df4");
extern const char msgAct08355074[] __asm__("s_09491d58");
extern const char msgFmt08355074[] __asm__("s_09491d80");
extern const char *const stateNames08355074[] __asm__("d_09491fe4");

class T08355074 {
public:
    char m_0[4];
    char *m_owner;
    char m_pad[16];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_08354dd4");
    void trigger() __asm__("FUN_08355074");
};

void T08355074::trigger()
{
    CHBTrace trace(&trace08355074);
    trace.info(msgFmt08355074, name08355074);
    if (m_state == 3) {
        hbAssertFailed(793, file08355074);
    } else if (m_busy) {
        CHBFormatString msg(msgIllegal08355074, class08355074, name08355074);
        hbErrorMsg(796, file08355074, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(2)) {
                trace.info(msgAct08355074, sA08355074, sA08355074, sB08355074);
                (*(void (**)(char *))(*(char **)m_owner + 52))(m_owner);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08355074, stateNames08355074[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace083551a8 __asm__("d_09cd8ea8");
extern const char name083551a8[] __asm__("s_09491e24");
extern const char sA083551a8[] __asm__("s_09491ce0");
extern const char sB083551a8[] __asm__("s_09491ccc");
extern const char file083551a8[] __asm__("s_09491d0c");
extern const char msgIllegal083551a8[] __asm__("s_09491db4");
extern const char class083551a8[] __asm__("s_09491de8");
extern const char msgNotProc083551a8[] __asm__("s_09491df4");
extern const char msgAct083551a8[] __asm__("s_09491d58");
extern const char msgFmt083551a8[] __asm__("s_09491d80");
extern const char *const stateNames083551a8[] __asm__("d_09491fe4");

class T083551a8 {
public:
    char m_0[4];
    char *m_owner;
    char m_pad[16];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_08354dd4");
    void trigger() __asm__("FUN_083551a8");
};

void T083551a8::trigger()
{
    CHBTrace trace(&trace083551a8);
    trace.info(msgFmt083551a8, name083551a8);
    if (m_state == 3) {
        hbAssertFailed(741, file083551a8);
    } else if (m_busy) {
        CHBFormatString msg(msgIllegal083551a8, class083551a8, name083551a8);
        hbErrorMsg(744, file083551a8, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(2)) {
                trace.info(msgAct083551a8, sA083551a8, sA083551a8, sB083551a8);
                (*(void (**)(char *))(*(char **)m_owner + 48))(m_owner);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc083551a8, stateNames083551a8[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace083552dc __asm__("d_09cd8ea8");
extern const char name083552dc[] __asm__("s_09491e3c");
extern const char sA083552dc[] __asm__("s_09491ce0");
extern const char sB083552dc[] __asm__("s_09491ccc");
extern const char file083552dc[] __asm__("s_09491d0c");
extern const char msgIllegal083552dc[] __asm__("s_09491db4");
extern const char class083552dc[] __asm__("s_09491de8");
extern const char msgNotProc083552dc[] __asm__("s_09491df4");
extern const char msgAct083552dc[] __asm__("s_09491d58");
extern const char msgFmt083552dc[] __asm__("s_09491d80");
extern const char *const stateNames083552dc[] __asm__("d_09491fe4");

class T083552dc {
public:
    char m_0[4];
    char *m_owner;
    char m_pad[16];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_08354dd4");
    void trigger() __asm__("FUN_083552dc");
};

void T083552dc::trigger()
{
    CHBTrace trace(&trace083552dc);
    trace.info(msgFmt083552dc, name083552dc);
    if (m_state == 3) {
        hbAssertFailed(689, file083552dc);
    } else if (m_busy) {
        CHBFormatString msg(msgIllegal083552dc, class083552dc, name083552dc);
        hbErrorMsg(692, file083552dc, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(2)) {
                trace.info(msgAct083552dc, sA083552dc, sA083552dc, sB083552dc);
                (*(void (**)(char *))(*(char **)m_owner + 44))(m_owner);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc083552dc, stateNames083552dc[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace08355410 __asm__("d_09cd8ea8");
extern const char name08355410[] __asm__("s_09491e54");
extern const char sA08355410[] __asm__("s_09491ce0");
extern const char sB08355410[] __asm__("s_09491ccc");
extern const char file08355410[] __asm__("s_09491d0c");
extern const char msgIllegal08355410[] __asm__("s_09491db4");
extern const char class08355410[] __asm__("s_09491de8");
extern const char msgNotProc08355410[] __asm__("s_09491df4");
extern const char msgAct08355410[] __asm__("s_09491d58");
extern const char msgFmt08355410[] __asm__("s_09491d80");
extern const char *const stateNames08355410[] __asm__("d_09491fe4");

class T08355410 {
public:
    char m_0[4];
    char *m_owner;
    char m_pad[16];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_08354dd4");
    void trigger() __asm__("FUN_08355410");
};

void T08355410::trigger()
{
    CHBTrace trace(&trace08355410);
    trace.info(msgFmt08355410, name08355410);
    if (m_state == 3) {
        hbAssertFailed(637, file08355410);
    } else if (m_busy) {
        CHBFormatString msg(msgIllegal08355410, class08355410, name08355410);
        hbErrorMsg(640, file08355410, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(2)) {
                trace.info(msgAct08355410, sA08355410, sA08355410, sB08355410);
                (*(void (**)(char *))(*(char **)m_owner + 40))(m_owner);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08355410, stateNames08355410[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace08355544 __asm__("d_09cd8ea8");
extern const char name08355544[] __asm__("s_09491e64");
extern const char sA08355544[] __asm__("s_09491ce0");
extern const char sB08355544[] __asm__("s_09491ccc");
extern const char file08355544[] __asm__("s_09491d0c");
extern const char msgIllegal08355544[] __asm__("s_09491db4");
extern const char class08355544[] __asm__("s_09491de8");
extern const char msgNotProc08355544[] __asm__("s_09491df4");
extern const char msgAct08355544[] __asm__("s_09491d58");
extern const char msgFmt08355544[] __asm__("s_09491d80");
extern const char *const stateNames08355544[] __asm__("d_09491fe4");

class T08355544 {
public:
    char m_0[4];
    char *m_owner;
    char m_pad[16];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_08354dd4");
    void trigger() __asm__("FUN_08355544");
};

void T08355544::trigger()
{
    CHBTrace trace(&trace08355544);
    trace.info(msgFmt08355544, name08355544);
    if (m_state == 3) {
        hbAssertFailed(585, file08355544);
    } else if (m_busy) {
        CHBFormatString msg(msgIllegal08355544, class08355544, name08355544);
        hbErrorMsg(588, file08355544, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(2)) {
                trace.info(msgAct08355544, sA08355544, sA08355544, sB08355544);
                (*(void (**)(char *))(*(char **)m_owner + 36))(m_owner);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08355544, stateNames08355544[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace08356854 __asm__("d_09cd8ec0");
extern const char name08356854[] __asm__("s_094921c4");
extern const char sA08356854[] __asm__("s_0949202c");
extern const char sB08356854[] __asm__("s_09492014");
extern const char file08356854[] __asm__("s_09492078");
extern const char msgIllegal08356854[] __asm__("s_09492140");
extern const char class08356854[] __asm__("s_09492174");
extern const char msgNotProc08356854[] __asm__("s_09492188");
extern const char msgAct08356854[] __asm__("s_094920d4");
extern const char msgFmt08356854[] __asm__("s_094920fc");
extern const char *const stateNames08356854[] __asm__("d_094922b8");

class T08356854 {
public:
    char m_0[4];
    char *m_owner;
    char m_pad[24];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_08356380");
    void trigger() __asm__("FUN_08356854");
};

void T08356854::trigger()
{
    CHBTrace trace(&trace08356854);
    trace.info(msgFmt08356854, name08356854);
    if (m_state == 5) {
        hbAssertFailed(349, file08356854);
    } else if (m_busy) {
        CHBFormatString msg(msgIllegal08356854, class08356854, name08356854);
        hbErrorMsg(352, file08356854, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(2)) {
                trace.info(msgAct08356854, sA08356854, sA08356854, sB08356854);
                (*(void (**)(char *))(*(char **)m_owner + 12))(m_owner);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08356854, stateNames08356854[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace08357204 __asm__("d_09cd8ed8");
extern const char name08357204[] __asm__("s_094923d8");
extern const char sA08357204[] __asm__("s_09492310");
extern const char sB08357204[] __asm__("s_094922f8");
extern const char file08357204[] __asm__("s_0949233c");
extern const char msgIllegal08357204[] __asm__("s_094923ec");
extern const char class08357204[] __asm__("s_09492420");
extern const char msgNotProc08357204[] __asm__("s_09492434");
extern const char msgAct08357204[] __asm__("s_09492398");
extern const char msgFmt08357204[] __asm__("s_094923c0");
extern const char *const stateNames08357204[] __asm__("d_09492584");

class T08357204 {
public:
    char m_0[4];
    char *m_owner;
    char m_pad[16];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_08357098");
    void trigger() __asm__("FUN_08357204");
};

void T08357204::trigger()
{
    CHBTrace trace(&trace08357204);
    trace.info(msgFmt08357204, name08357204);
    if (m_state == 3) {
        hbAssertFailed(586, file08357204);
    } else if (m_busy) {
        CHBFormatString msg(msgIllegal08357204, class08357204, name08357204);
        hbErrorMsg(589, file08357204, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(2)) {
                trace.info(msgAct08357204, sA08357204, sA08357204, sB08357204);
                (*(void (**)(char *))(*(char **)m_owner + 36))(m_owner);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08357204, stateNames08357204[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace08357338 __asm__("d_09cd8ed8");
extern const char name08357338[] __asm__("s_09492450");
extern const char sA08357338[] __asm__("s_09492310");
extern const char sB08357338[] __asm__("s_094922f8");
extern const char file08357338[] __asm__("s_0949233c");
extern const char msgIllegal08357338[] __asm__("s_094923ec");
extern const char class08357338[] __asm__("s_09492420");
extern const char msgNotProc08357338[] __asm__("s_09492434");
extern const char msgAct08357338[] __asm__("s_09492398");
extern const char msgFmt08357338[] __asm__("s_094923c0");
extern const char *const stateNames08357338[] __asm__("d_09492584");

class T08357338 {
public:
    char m_0[4];
    char *m_owner;
    char m_pad[16];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_08357098");
    void trigger() __asm__("FUN_08357338");
};

void T08357338::trigger()
{
    CHBTrace trace(&trace08357338);
    trace.info(msgFmt08357338, name08357338);
    if (m_state == 3) {
        hbAssertFailed(534, file08357338);
    } else if (m_busy) {
        CHBFormatString msg(msgIllegal08357338, class08357338, name08357338);
        hbErrorMsg(537, file08357338, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(2)) {
                trace.info(msgAct08357338, sA08357338, sA08357338, sB08357338);
                (*(void (**)(char *))(*(char **)m_owner + 32))(m_owner);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08357338, stateNames08357338[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace0835746c __asm__("d_09cd8ed8");
extern const char name0835746c[] __asm__("s_09492468");
extern const char sA0835746c[] __asm__("s_09492310");
extern const char sB0835746c[] __asm__("s_094922f8");
extern const char file0835746c[] __asm__("s_0949233c");
extern const char msgIllegal0835746c[] __asm__("s_094923ec");
extern const char class0835746c[] __asm__("s_09492420");
extern const char msgNotProc0835746c[] __asm__("s_09492434");
extern const char msgAct0835746c[] __asm__("s_09492398");
extern const char msgFmt0835746c[] __asm__("s_094923c0");
extern const char *const stateNames0835746c[] __asm__("d_09492584");

class T0835746c {
public:
    char m_0[4];
    char *m_owner;
    char m_pad[16];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_08357098");
    void trigger() __asm__("FUN_0835746c");
};

void T0835746c::trigger()
{
    CHBTrace trace(&trace0835746c);
    trace.info(msgFmt0835746c, name0835746c);
    if (m_state == 3) {
        hbAssertFailed(482, file0835746c);
    } else if (m_busy) {
        CHBFormatString msg(msgIllegal0835746c, class0835746c, name0835746c);
        hbErrorMsg(485, file0835746c, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(2)) {
                trace.info(msgAct0835746c, sA0835746c, sA0835746c, sB0835746c);
                (*(void (**)(char *))(*(char **)m_owner + 28))(m_owner);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc0835746c, stateNames0835746c[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace083575a0 __asm__("d_09cd8ed8");
extern const char name083575a0[] __asm__("s_0949247c");
extern const char sA083575a0[] __asm__("s_09492310");
extern const char sB083575a0[] __asm__("s_094922f8");
extern const char file083575a0[] __asm__("s_0949233c");
extern const char msgIllegal083575a0[] __asm__("s_094923ec");
extern const char class083575a0[] __asm__("s_09492420");
extern const char msgNotProc083575a0[] __asm__("s_09492434");
extern const char msgAct083575a0[] __asm__("s_09492398");
extern const char msgFmt083575a0[] __asm__("s_094923c0");
extern const char *const stateNames083575a0[] __asm__("d_09492584");

class T083575a0 {
public:
    char m_0[4];
    char *m_owner;
    char m_pad[16];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_08357098");
    void trigger() __asm__("FUN_083575a0");
};

void T083575a0::trigger()
{
    CHBTrace trace(&trace083575a0);
    trace.info(msgFmt083575a0, name083575a0);
    if (m_state == 3) {
        hbAssertFailed(430, file083575a0);
    } else if (m_busy) {
        CHBFormatString msg(msgIllegal083575a0, class083575a0, name083575a0);
        hbErrorMsg(433, file083575a0, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(2)) {
                trace.info(msgAct083575a0, sA083575a0, sA083575a0, sB083575a0);
                (*(void (**)(char *))(*(char **)m_owner + 24))(m_owner);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc083575a0, stateNames083575a0[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace083576d4 __asm__("d_09cd8ed8");
extern const char name083576d4[] __asm__("s_0949248c");
extern const char sA083576d4[] __asm__("s_09492310");
extern const char sB083576d4[] __asm__("s_094922f8");
extern const char file083576d4[] __asm__("s_0949233c");
extern const char msgIllegal083576d4[] __asm__("s_094923ec");
extern const char class083576d4[] __asm__("s_09492420");
extern const char msgNotProc083576d4[] __asm__("s_09492434");
extern const char msgAct083576d4[] __asm__("s_09492398");
extern const char msgFmt083576d4[] __asm__("s_094923c0");
extern const char *const stateNames083576d4[] __asm__("d_09492584");

class T083576d4 {
public:
    char m_0[4];
    char *m_owner;
    char m_pad[16];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_08357098");
    void trigger() __asm__("FUN_083576d4");
};

void T083576d4::trigger()
{
    CHBTrace trace(&trace083576d4);
    trace.info(msgFmt083576d4, name083576d4);
    if (m_state == 3) {
        hbAssertFailed(378, file083576d4);
    } else if (m_busy) {
        CHBFormatString msg(msgIllegal083576d4, class083576d4, name083576d4);
        hbErrorMsg(381, file083576d4, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(2)) {
                trace.info(msgAct083576d4, sA083576d4, sA083576d4, sB083576d4);
                (*(void (**)(char *))(*(char **)m_owner + 20))(m_owner);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc083576d4, stateNames083576d4[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace08357808 __asm__("d_09cd8ed8");
extern const char name08357808[] __asm__("s_094924a0");
extern const char sA08357808[] __asm__("s_09492310");
extern const char sB08357808[] __asm__("s_094922f8");
extern const char file08357808[] __asm__("s_0949233c");
extern const char msgIllegal08357808[] __asm__("s_094923ec");
extern const char class08357808[] __asm__("s_09492420");
extern const char msgNotProc08357808[] __asm__("s_09492434");
extern const char msgAct08357808[] __asm__("s_09492398");
extern const char msgFmt08357808[] __asm__("s_094923c0");
extern const char *const stateNames08357808[] __asm__("d_09492584");

class T08357808 {
public:
    char m_0[4];
    char *m_owner;
    char m_pad[16];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_08357098");
    void trigger() __asm__("FUN_08357808");
};

void T08357808::trigger()
{
    CHBTrace trace(&trace08357808);
    trace.info(msgFmt08357808, name08357808);
    if (m_state == 3) {
        hbAssertFailed(326, file08357808);
    } else if (m_busy) {
        CHBFormatString msg(msgIllegal08357808, class08357808, name08357808);
        hbErrorMsg(329, file08357808, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(2)) {
                trace.info(msgAct08357808, sA08357808, sA08357808, sB08357808);
                (*(void (**)(char *))(*(char **)m_owner + 16))(m_owner);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08357808, stateNames08357808[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace0835793c __asm__("d_09cd8ed8");
extern const char name0835793c[] __asm__("s_094924b8");
extern const char sA0835793c[] __asm__("s_09492310");
extern const char sB0835793c[] __asm__("s_094922f8");
extern const char file0835793c[] __asm__("s_0949233c");
extern const char msgIllegal0835793c[] __asm__("s_094923ec");
extern const char class0835793c[] __asm__("s_09492420");
extern const char msgNotProc0835793c[] __asm__("s_09492434");
extern const char msgAct0835793c[] __asm__("s_09492398");
extern const char msgFmt0835793c[] __asm__("s_094923c0");
extern const char *const stateNames0835793c[] __asm__("d_09492584");

class T0835793c {
public:
    char m_0[4];
    char *m_owner;
    char m_pad[16];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_08357098");
    void trigger() __asm__("FUN_0835793c");
};

void T0835793c::trigger()
{
    CHBTrace trace(&trace0835793c);
    trace.info(msgFmt0835793c, name0835793c);
    if (m_state == 3) {
        hbAssertFailed(274, file0835793c);
    } else if (m_busy) {
        CHBFormatString msg(msgIllegal0835793c, class0835793c, name0835793c);
        hbErrorMsg(277, file0835793c, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(2)) {
                trace.info(msgAct0835793c, sA0835793c, sA0835793c, sB0835793c);
                (*(void (**)(char *))(*(char **)m_owner + 12))(m_owner);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc0835793c, stateNames0835793c[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace08356038 __asm__("d_09cd8ea8");
extern const char name08356038[] __asm__("s_09491f68");
extern const char file08356038[] __asm__("s_09491d0c");
extern const char msgIllegal08356038[] __asm__("s_09491db4");
extern const char class08356038[] __asm__("s_09491de8");
extern const char msgNotProc08356038[] __asm__("s_09491df4");
extern const char msgFmt08356038[] __asm__("s_09491d80");
extern const char *const stateNames08356038[] __asm__("d_09491fe4");

class T08356038 {
public:
    char m_pad[24];
    int m_state;
    int m_busy;
    void trans(int a, int b, int c) __asm__("FUN_08354eac");
    int check(int s) __asm__("FUN_08354dd4");
    void trigger() __asm__("FUN_08356038");
};

void T08356038::trigger()
{
    CHBTrace trace(&trace08356038);
    trace.info(msgFmt08356038, name08356038);
    if (m_state == 3) {
        hbAssertFailed(125, file08356038);
    } else if (m_busy) {
        CHBFormatString msg(msgIllegal08356038, class08356038, name08356038);
        hbErrorMsg(128, file08356038, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(1)) {
                trans(0, 1, 2);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08356038, stateNames08356038[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace08357ccc __asm__("d_09cd8ed8");
extern const char name08357ccc[] __asm__("s_094924fc");
extern const char file08357ccc[] __asm__("s_0949233c");
extern const char msgIllegal08357ccc[] __asm__("s_094923ec");
extern const char class08357ccc[] __asm__("s_09492420");
extern const char msgNotProc08357ccc[] __asm__("s_09492434");
extern const char msgFmt08357ccc[] __asm__("s_094923c0");
extern const char *const stateNames08357ccc[] __asm__("d_09492584");

class T08357ccc {
public:
    char m_pad[24];
    int m_state;
    int m_busy;
    void trans(int a, int b, int c) __asm__("FUN_08357170");
    int check(int s) __asm__("FUN_08357098");
    void trigger() __asm__("FUN_08357ccc");
};

void T08357ccc::trigger()
{
    CHBTrace trace(&trace08357ccc);
    trace.info(msgFmt08357ccc, name08357ccc);
    if (m_state == 3) {
        hbAssertFailed(125, file08357ccc);
    } else if (m_busy) {
        CHBFormatString msg(msgIllegal08357ccc, class08357ccc, name08357ccc);
        hbErrorMsg(128, file08357ccc, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(1)) {
                trans(0, 1, 2);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08357ccc, stateNames08357ccc[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace08355f1c __asm__("d_09cd8ea8");
extern const char name08355f1c[] __asm__("s_09491f5c");
extern const char file08355f1c[] __asm__("s_09491d0c");
extern const char msgIllegal08355f1c[] __asm__("s_09491db4");
extern const char class08355f1c[] __asm__("s_09491de8");
extern const char msgNotProc08355f1c[] __asm__("s_09491df4");
extern const char msgFmt08355f1c[] __asm__("s_09491d80");
extern const char *const stateNames08355f1c[] __asm__("d_09491fe4");

class T08355f1c {
public:
    char m_pad[24];
    int m_state;
    int m_busy;
    void trans(int a, int b, int c) __asm__("FUN_08354eac");
    int check(int s) __asm__("FUN_08354dd4");
    void trigger() __asm__("FUN_08355f1c");
};

void T08355f1c::trigger()
{
    CHBTrace trace(&trace08355f1c);
    trace.info(msgFmt08355f1c, name08355f1c);
    if (m_state == 3) {
        hbAssertFailed(173, file08355f1c);
    } else if (m_busy) {
        CHBFormatString msg(msgIllegal08355f1c, class08355f1c, name08355f1c);
        hbErrorMsg(176, file08355f1c, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(2)) {
                trans(0, 2, 1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08355f1c, stateNames08355f1c[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace08356c34 __asm__("d_09cd8ec0");
extern const char name08356c34[] __asm__("s_09492224");
extern const char file08356c34[] __asm__("s_09492078");
extern const char msgIllegal08356c34[] __asm__("s_09492140");
extern const char class08356c34[] __asm__("s_09492174");
extern const char msgNotProc08356c34[] __asm__("s_09492188");
extern const char msgFmt08356c34[] __asm__("s_094920fc");
extern const char *const stateNames08356c34[] __asm__("d_094922b8");

class T08356c34 {
public:
    char m_pad[32];
    int m_state;
    int m_busy;
    void trans(int a, int b, int c) __asm__("FUN_0835646c");
    int check(int s) __asm__("FUN_08356380");
    void trigger() __asm__("FUN_08356c34");
};

void T08356c34::trigger()
{
    CHBTrace trace(&trace08356c34);
    trace.info(msgFmt08356c34, name08356c34);
    if (m_state == 5) {
        hbAssertFailed(181, file08356c34);
    } else if (m_busy) {
        CHBFormatString msg(msgIllegal08356c34, class08356c34, name08356c34);
        hbErrorMsg(184, file08356c34, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(2)) {
                trans(0, 2, 1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08356c34, stateNames08356c34[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace08356d50 __asm__("d_09cd8ec0");
extern const char name08356d50[] __asm__("s_09492230");
extern const char file08356d50[] __asm__("s_09492078");
extern const char msgIllegal08356d50[] __asm__("s_09492140");
extern const char class08356d50[] __asm__("s_09492174");
extern const char msgNotProc08356d50[] __asm__("s_09492188");
extern const char msgFmt08356d50[] __asm__("s_094920fc");
extern const char *const stateNames08356d50[] __asm__("d_094922b8");

class T08356d50 {
public:
    char m_pad[32];
    int m_state;
    int m_busy;
    void trans(int a, int b, int c) __asm__("FUN_0835646c");
    int check(int s) __asm__("FUN_08356380");
    void trigger() __asm__("FUN_08356d50");
};

void T08356d50::trigger()
{
    CHBTrace trace(&trace08356d50);
    trace.info(msgFmt08356d50, name08356d50);
    if (m_state == 5) {
        hbAssertFailed(133, file08356d50);
    } else if (m_busy) {
        CHBFormatString msg(msgIllegal08356d50, class08356d50, name08356d50);
        hbErrorMsg(136, file08356d50, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(1)) {
                trans(0, 1, 2);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08356d50, stateNames08356d50[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace08357bb0 __asm__("d_09cd8ed8");
extern const char name08357bb0[] __asm__("s_094924f0");
extern const char file08357bb0[] __asm__("s_0949233c");
extern const char msgIllegal08357bb0[] __asm__("s_094923ec");
extern const char class08357bb0[] __asm__("s_09492420");
extern const char msgNotProc08357bb0[] __asm__("s_09492434");
extern const char msgFmt08357bb0[] __asm__("s_094923c0");
extern const char *const stateNames08357bb0[] __asm__("d_09492584");

class T08357bb0 {
public:
    char m_pad[24];
    int m_state;
    int m_busy;
    void trans(int a, int b, int c) __asm__("FUN_08357170");
    int check(int s) __asm__("FUN_08357098");
    void trigger() __asm__("FUN_08357bb0");
};

void T08357bb0::trigger()
{
    CHBTrace trace(&trace08357bb0);
    trace.info(msgFmt08357bb0, name08357bb0);
    if (m_state == 3) {
        hbAssertFailed(173, file08357bb0);
    } else if (m_busy) {
        CHBFormatString msg(msgIllegal08357bb0, class08357bb0, name08357bb0);
        hbErrorMsg(176, file08357bb0, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(2)) {
                trans(0, 2, 1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08357bb0, stateNames08357bb0[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace08359114 __asm__("d_09cd8ef0");
extern const char name08359114[] __asm__("s_09492898");
extern const char file08359114[] __asm__("s_09492648");
extern const char msgIllegal08359114[] __asm__("s_094926f0");
extern const char class08359114[] __asm__("s_09492724");
extern const char msgNotProc08359114[] __asm__("s_09492730");
extern const char msgFmt08359114[] __asm__("s_094926bc");
extern const char *const stateNames08359114[] __asm__("d_09492914");

class T08359114 {
public:
    char m_pad[48];
    int m_state;
    int m_busy;
    void trans(int a, int b, int c) __asm__("FUN_08358108");
    int check(int s) __asm__("FUN_0835801c");
    void trigger() __asm__("FUN_08359114");
};

void T08359114::trigger()
{
    CHBTrace trace(&trace08359114);
    trace.info(msgFmt08359114, name08359114);
    if (m_state == 9) {
        hbAssertFailed(149, file08359114);
    } else if (m_busy) {
        CHBFormatString msg(msgIllegal08359114, class08359114, name08359114);
        hbErrorMsg(152, file08359114, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(8)) {
                trans(0, 8, 1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08359114, stateNames08359114[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace08355678 __asm__("d_09cd8ea8");
extern const char name08355678[] __asm__("s_09491e78");
extern const char sA08355678[] __asm__("s_09491ce0");
extern const char sB08355678[] __asm__("s_09491ccc");
extern const char file08355678[] __asm__("s_09491d0c");
extern const char msgIllegal08355678[] __asm__("s_09491db4");
extern const char class08355678[] __asm__("s_09491de8");
extern const char msgNotProc08355678[] __asm__("s_09491df4");
extern const char msgAct08355678[] __asm__("s_09491d58");
extern const char msgFmt08355678[] __asm__("s_09491d80");
extern const char *const stateNames08355678[] __asm__("d_09491fe4");

class T08355678 {
public:
    char m_0[4];
    char *m_owner;
    char m_pad[16];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_08354dd4");
    void trigger(int p) __asm__("FUN_08355678");
};

void T08355678::trigger(int p)
{
    CHBTrace trace(&trace08355678);
    trace.info(msgFmt08355678, name08355678);
    if (m_state == 3) {
        hbAssertFailed(533, file08355678);
    } else if (m_busy) {
        CHBFormatString msg(msgIllegal08355678, class08355678, name08355678);
        hbErrorMsg(536, file08355678, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(2)) {
                trace.info(msgAct08355678, sA08355678, sA08355678, sB08355678);
                (*(void (**)(char *, int))(*(char **)m_owner + 32))(m_owner, p);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08355678, stateNames08355678[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace083558f0 __asm__("d_09cd8ea8");
extern const char name083558f0[] __asm__("s_09491ebc");
extern const char sA083558f0[] __asm__("s_09491ce0");
extern const char sB083558f0[] __asm__("s_09491ccc");
extern const char file083558f0[] __asm__("s_09491d0c");
extern const char msgIllegal083558f0[] __asm__("s_09491db4");
extern const char class083558f0[] __asm__("s_09491de8");
extern const char msgNotProc083558f0[] __asm__("s_09491df4");
extern const char msgAct083558f0[] __asm__("s_09491d58");
extern const char msgFmt083558f0[] __asm__("s_09491d80");
extern const char *const stateNames083558f0[] __asm__("d_09491fe4");

class T083558f0 {
public:
    char m_0[4];
    char *m_owner;
    char m_pad[16];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_08354dd4");
    void trigger(int p) __asm__("FUN_083558f0");
};

void T083558f0::trigger(int p)
{
    CHBTrace trace(&trace083558f0);
    trace.info(msgFmt083558f0, name083558f0);
    if (m_state == 3) {
        hbAssertFailed(429, file083558f0);
    } else if (m_busy) {
        CHBFormatString msg(msgIllegal083558f0, class083558f0, name083558f0);
        hbErrorMsg(432, file083558f0, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(2)) {
                trace.info(msgAct083558f0, sA083558f0, sA083558f0, sB083558f0);
                (*(void (**)(char *, int))(*(char **)m_owner + 24))(m_owner, p);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc083558f0, stateNames083558f0[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace08355a2c __asm__("d_09cd8ea8");
extern const char name08355a2c[] __asm__("s_09491ed4");
extern const char sA08355a2c[] __asm__("s_09491ce0");
extern const char sB08355a2c[] __asm__("s_09491ccc");
extern const char file08355a2c[] __asm__("s_09491d0c");
extern const char msgIllegal08355a2c[] __asm__("s_09491db4");
extern const char class08355a2c[] __asm__("s_09491de8");
extern const char msgNotProc08355a2c[] __asm__("s_09491df4");
extern const char msgAct08355a2c[] __asm__("s_09491d58");
extern const char msgFmt08355a2c[] __asm__("s_09491d80");
extern const char *const stateNames08355a2c[] __asm__("d_09491fe4");

class T08355a2c {
public:
    char m_0[4];
    char *m_owner;
    char m_pad[16];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_08354dd4");
    void trigger(int p) __asm__("FUN_08355a2c");
};

void T08355a2c::trigger(int p)
{
    CHBTrace trace(&trace08355a2c);
    trace.info(msgFmt08355a2c, name08355a2c);
    if (m_state == 3) {
        hbAssertFailed(377, file08355a2c);
    } else if (m_busy) {
        CHBFormatString msg(msgIllegal08355a2c, class08355a2c, name08355a2c);
        hbErrorMsg(380, file08355a2c, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(2)) {
                trace.info(msgAct08355a2c, sA08355a2c, sA08355a2c, sB08355a2c);
                (*(void (**)(char *, int))(*(char **)m_owner + 20))(m_owner, p);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08355a2c, stateNames08355a2c[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

extern const CHBTraceInfo trace08355b68 __asm__("d_09cd8ea8");
extern const char name08355b68[] __asm__("s_09491ef4");
extern const char sA08355b68[] __asm__("s_09491ce0");
extern const char sB08355b68[] __asm__("s_09491ccc");
extern const char file08355b68[] __asm__("s_09491d0c");
extern const char msgIllegal08355b68[] __asm__("s_09491db4");
extern const char class08355b68[] __asm__("s_09491de8");
extern const char msgNotProc08355b68[] __asm__("s_09491df4");
extern const char msgAct08355b68[] __asm__("s_09491d58");
extern const char msgFmt08355b68[] __asm__("s_09491d80");
extern const char *const stateNames08355b68[] __asm__("d_09491fe4");

class T08355b68 {
public:
    char m_0[4];
    char *m_owner;
    char m_pad[16];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_08354dd4");
    void trigger(int p) __asm__("FUN_08355b68");
};

void T08355b68::trigger(int p)
{
    CHBTrace trace(&trace08355b68);
    trace.info(msgFmt08355b68, name08355b68);
    if (m_state == 3) {
        hbAssertFailed(325, file08355b68);
    } else if (m_busy) {
        CHBFormatString msg(msgIllegal08355b68, class08355b68, name08355b68);
        hbErrorMsg(328, file08355b68, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(2)) {
                trace.info(msgAct08355b68, sA08355b68, sA08355b68, sB08355b68);
                (*(void (**)(char *, int))(*(char **)m_owner + 16))(m_owner, p);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc08355b68, stateNames08355b68[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

