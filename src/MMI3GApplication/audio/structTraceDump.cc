/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo t0907410c __asm__("d_09d7e2d4");
extern const char m0907410c_0[] __asm__("d_0998c898");
extern const char m0907410c_1[] __asm__("d_0998c8e0");

struct S0907410c {
    int m_0;
    int m_4;
    unsigned char m_8;
    unsigned char m_9;
    unsigned char m_10;
    unsigned char m_11;
    void dump() const __asm__("FUN_0907410c");
};

void S0907410c::dump() const
{
    CHBTrace trace(&t0907410c);
    trace.info(m0907410c_0, m_0, m_8, m_9);
    trace.info(m0907410c_1, m_4, m_10, m_11);
}

extern const CHBTraceInfo t09077168 __asm__("d_09d7e2ec");
extern const char m09077168_0[] __asm__("d_0998d314");
extern const char m09077168_1[] __asm__("d_0998d37c");

struct S09077168 {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    int m_24;
    int m_28;
    int m_32;
    int m_36;
    int m_40;
    int m_44;
    void dump() const __asm__("FUN_09077168");
};

void S09077168::dump() const
{
    CHBTrace trace(&t09077168);
    trace.info(m09077168_0, m_0, m_4, m_8, m_12, m_16, m_20);
    trace.info(m09077168_1, m_24, m_28, m_32, m_36, m_40, m_44);
}

extern const CHBTraceInfo t09074424 __asm__("d_09d7e2bc");
extern const char m09074424_0[] __asm__("d_0998ca1c");
extern const char m09074424_1[] __asm__("d_0998ca64");

struct S09074424 {
    int m_0;
    unsigned char m_4;
    unsigned char m_5;
    unsigned char m_6;
    unsigned char m_7;
    unsigned char m_8;
    unsigned char m_9;
    unsigned char m_10;
    void dump() const __asm__("FUN_09074424");
};

void S09074424::dump() const
{
    CHBTrace trace(&t09074424);
    trace.info(m09074424_0, m_7, m_8, m_9, m_10);
    trace.info(m09074424_1, m_0, m_4, m_5, m_6);
}

extern const CHBTraceInfo t090745c4 __asm__("d_09d7e2b0");
extern const char m090745c4_0[] __asm__("d_0998caa8");
extern const char m090745c4_1[] __asm__("d_0998caec");
extern const char m090745c4_2[] __asm__("d_0998cb30");

struct S090745c4 {
    unsigned short m_0;
    unsigned short m_2;
    int m_4;
    unsigned short m_8;
    unsigned short m_10;
    int m_12;
    unsigned short m_16;
    unsigned short m_18;
    unsigned short m_20;
    unsigned short m_22;
    int m_24;
    void dump() const __asm__("FUN_090745c4");
};

void S090745c4::dump() const
{
    CHBTrace trace(&t090745c4);
    trace.info(m090745c4_0, m_0, m_2, m_4);
    trace.info(m090745c4_1, m_8, m_10, m_12);
    trace.info(m090745c4_2, m_16, m_18, m_20, m_22, m_24);
}

extern const char strFalse[] __asm__("d_0998c930");
extern const char strTrue[] __asm__("d_0998c938");

extern const CHBTraceInfo t0907428c __asm__("d_09d7e2c8");
extern const char m0907428c_0[] __asm__("d_0998c940");
extern const char m0907428c_1[] __asm__("d_0998c994");
extern const char m0907428c_2[] __asm__("d_0998c9cc");

struct S0907428c {
    int m_0;
    unsigned short m_4;
    unsigned char m_6;
    unsigned char m_7;
    unsigned char m_8;
    unsigned char m_9;
    unsigned char m_10;
    unsigned char m_11;
    unsigned char m_12;
    int m_16;
    int m_20;
    int m_24;
    int m_28;
    int m_32;
    int m_36;
    int m_40;
    void dump() const __asm__("FUN_0907428c");
};

void S0907428c::dump() const
{
    CHBTrace trace(&t0907428c);
    trace.info(m0907428c_0, m_16 == 0 ? strFalse : strTrue, m_20 == 0 ? strFalse : strTrue, m_24 == 0 ? strFalse : strTrue,
               m_28 == 0 ? strFalse : strTrue, m_32 == 0 ? strFalse : strTrue, m_36 == 0 ? strFalse : strTrue,
               m_40 == 0 ? strFalse : strTrue);
    trace.info(m0907428c_1, m_0, m_7, m_8);
    trace.info(m0907428c_2, m_9, m_10, m_11, m_4, m_12);
}

extern const CHBTraceInfo t0907478c __asm__("d_09d7e2a4");
extern const char m0907478c_0[] __asm__("d_0998cb98");
extern const char m0907478c_1[] __asm__("d_0998cbd8");
extern const char m0907478c_2[] __asm__("d_0998cc24");

struct S0907478c {
    unsigned short m_0;
    unsigned short m_2;
    unsigned short m_4;
    unsigned char m_6;
    unsigned char m_7;
    unsigned char m_8;
    unsigned char m_9;
    unsigned char m_10;
    unsigned char m_11;
    unsigned char m_12;
    unsigned char m_13;
    unsigned char m_14;
    unsigned char m_15;
    unsigned char m_16;
    int m_20;
    int m_24;
    int m_28;
    int m_32;
    int m_36;
    void dump() const __asm__("FUN_0907478c");
};

void S0907478c::dump() const
{
    CHBTrace trace(&t0907478c);
    trace.info(m0907478c_0, m_20 == 0 ? strFalse : strTrue, m_24 == 0 ? strFalse : strTrue, m_28 == 0 ? strFalse : strTrue,
               m_32 == 0 ? strFalse : strTrue, m_36 == 0 ? strFalse : strTrue);
    trace.info(m0907478c_1, m_7, m_8, m_9, m_10, m_11, m_0);
    trace.info(m0907478c_2, m_2, m_4, m_12, m_13, m_14, m_15, m_16);
}

extern const CHBTraceInfo t0907721c __asm__("d_09d7e2e0");
extern const char m0907721c[] __asm__("d_0998d3f4");
extern const char n0907721c_1[] __asm__("d_0998d3d8");
extern const char n0907721c_2[] __asm__("d_0998d3e0");
extern const char n0907721c_3[] __asm__("d_0998d3e4");
extern const char n0907721c_d[] __asm__("d_0998d3e8");

struct S0907721c {
    int m_0;
    unsigned char m_4;
    unsigned char m_5;
    unsigned char m_6;
    unsigned char m_7;
    void dump() const __asm__("FUN_0907721c");
};

void S0907721c::dump() const
{
    CHBTrace trace(&t0907721c);
    trace.info(m0907721c, m_0 == 1 ? n0907721c_1 : m_0 == 2 ? n0907721c_2 : m_0 == 3 ? n0907721c_3 : n0907721c_d,
               m_4, m_5, m_6, m_7);
}

extern const CHBTraceInfo t09076d6c __asm__("d_09d7e334");
extern const char m09076d6c[] __asm__("d_0998d07c");

struct S09076d6c {
    int m_0;
    unsigned char m_4;
    unsigned char m_5;
    unsigned char m_6;
    unsigned char m_7;
    unsigned char m_8;
    char m_9;
    void dump() const __asm__("FUN_09076d6c");
};

void S09076d6c::dump() const
{
    CHBTrace trace(&t09076d6c);
    trace.info(m09076d6c, m_0, m_4 / 10, m_4 % 10, m_5, m_6, m_7, m_8, m_9);
}
