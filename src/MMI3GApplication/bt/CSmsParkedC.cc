/* cflags: -gcc=3.4 -fno-optimize-sibling-calls -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN10CBaseA67ccC2Ev=0x0808581c _ZN10CBaseB67ccC2Ev=0x089767a8 _ZN10CMem104_67C1EPv=0x08094968 _ZN9C089767ccC1EPv=0x089767cc _ZTV9C089767cc=0x096f2518 */
#include "CHBTrace.h"

extern const CHBTraceInfo trace_75c8 __asm__("d_09d0699c");
extern const char msg_75c8_1[] __asm__("s_096fbde4");
extern const char msg_75c8_2[] __asm__("s_096fbe08");
extern const char msg_75c8_3[] __asm__("s_096fbb94");
extern "C" void F09226c74(void *) __asm__("FUN_09226c74");
extern "C" void F08589018(void *, int, unsigned long long) __asm__("FUN_08589018");

struct Sub75c8 {
    char m_0[0x4f4];
    void *m_4f4;
};

class C089875c8 {
public:
    void f089875c8(int a, unsigned long long key, const int *err) __asm__("FUN_089875c8");

private:
    char m_0[28];
    Sub75c8 *m_1c;
};

void C089875c8::f089875c8(int a, unsigned long long key, const int *err)
{
    CHBTrace trace(&trace_75c8);
    if (a == 0) {
        if (*err == 0) {
            if (key == 0x2044bULL)
                trace.info(msg_75c8_1);
            if (key == 0x20640ULL) {
                trace.info(msg_75c8_2);
                F09226c74(m_1c->m_4f4);
            }
        } else {
            trace.info(msg_75c8_3, *err);
        }
    } else if (a == 4) {
        if (*err == 0) {
            switch (key) {
            case 0x5000ULL:
                F08589018(this, 4, key);
                break;
            case 0x5001ULL:
                F08589018(this, 4, key);
                break;
            default:
                break;
            }
        }
    }
}

class CBaseA67cc {
public:
    CBaseA67cc();
    virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3();
    char m_a[12];
};

class CBaseB67cc {
public:
    CBaseB67cc();
    virtual void b0();
    void init() __asm__("FUN_089764a0");
    char m_b[12];
};

struct CMem104_67 {
    int m[4];
    CMem104_67(void *p);
};

class C089767cc : public CBaseA67cc, public CBaseB67cc {
public:
    virtual void a0();
    C089767cc(void *arg);
    void *m_20;
    int m_t[54];
    int m_fc;
    int m_100;
    CMem104_67 m_104;
    int m_114;
};

C089767cc::C089767cc(void *arg)
    : CBaseA67cc(), CBaseB67cc(), m_20(arg), m_fc(53), m_100(0), m_104(this)
{
    m_114 = 0x493e0;
    m_t[0] = 50; m_t[1] = 2; m_t[2] = 53; m_t[3] = 4; m_t[4] = 5;
    m_t[5] = 53; m_t[6] = 53; m_t[7] = 53; m_t[8] = 9; m_t[9] = 53;
    m_t[10] = 16; m_t[11] = 53; m_t[12] = 53; m_t[13] = 53; m_t[14] = 53;
    m_t[15] = 53; m_t[16] = 53; m_t[17] = 53; m_t[18] = 53; m_t[19] = 20;
    m_t[20] = 53; m_t[21] = 53; m_t[22] = 53; m_t[23] = 24; m_t[24] = 53;
    m_t[25] = 53; m_t[26] = 53; m_t[27] = 53; m_t[28] = 29; m_t[29] = 53;
    m_t[30] = 53; m_t[31] = 53; m_t[32] = 53; m_t[33] = 53; m_t[34] = 53;
    m_t[35] = 36; m_t[36] = 53; m_t[37] = 53; m_t[38] = 53; m_t[39] = 43;
    m_t[40] = 53; m_t[41] = 53; m_t[42] = 53; m_t[43] = 53; m_t[44] = 53;
    m_t[45] = 46; m_t[46] = 53; m_t[47] = 53; m_t[48] = 53; m_t[49] = 53;
    m_t[50] = 51; m_t[51] = 53; m_t[52] = 53; m_t[53] = 53;
    init();
}
