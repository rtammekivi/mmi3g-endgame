/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 */
#include "CHBTrace.h"
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbErrorMsg(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");

extern const CHBTraceInfo ti_080e5780 __asm__("d_09a6c968");
extern const char *const names_080e5780[] __asm__("d_093e5a0c");
extern const char c093e5240_080e5780[] __asm__("d_093e5240");
extern const char c093e5230_080e5780[] __asm__("s_093e5230");
extern const char c093e5254_080e5780[] __asm__("s_093e5254");
class F080e5780 {
public:
    char m_p0[16];
    char * m_16;
    int m_20[13];
    int m_72;
    void enter(int a1) __asm__("FUN_080e5780");
};
void F080e5780::enter(int a1)
{
    CHBTrace trace(&ti_080e5780);
    trace.info(c093e5240_080e5780, names_080e5780[a1]);
    switch (a1) {
    case 2:
        (*(void (**)(char *))(*(char **)m_16 + 28))(m_16);
        break;
    case 4:
        (*(void (**)(char *))(*(char **)m_16 + 32))(m_16);
        break;
    case 8:
        (*(void (**)(char *))(*(char **)m_16 + 32))(m_16);
        break;
    case 12:
        hbErrorMsg(2041, c093e5230_080e5780, c093e5254_080e5780);
        break;
    }
    if (m_20[a1] == 12)
        m_72 = a1;
    else
        enter(m_20[a1]);
}

extern const CHBTraceInfo ti_08316744 __asm__("d_09cd8b80");
extern const char *const names_08316744[] __asm__("d_09487914");
extern const char c09487714_08316744[] __asm__("s_09487714");
extern const char c09487728_08316744[] __asm__("s_09487728");
extern const char c0948773c_08316744[] __asm__("s_0948773c");
class F08316744 {
public:
    char m_p0[4];
    char * m_4;
    int m_8[12];
    int m_56;
    void enter(int a1) __asm__("FUN_08316744");
};
void F08316744::enter(int a1)
{
    CHBTrace trace(&ti_08316744);
    trace.info(c09487714_08316744, names_08316744[a1]);
    switch (a1) {
    case 1:
        (*(void (**)(char *))(*(char **)m_4 + 44))(m_4);
        break;
    case 2:
        (*(void (**)(char *))(*(char **)m_4 + 20))(m_4);
        break;
    case 3:
        (*(void (**)(char *))(*(char **)m_4 + 40))(m_4);
        break;
    case 4:
        (*(void (**)(char *))(*(char **)m_4 + 48))(m_4);
        break;
    case 5:
        (*(void (**)(char *))(*(char **)m_4 + 8))(m_4);
        break;
    case 7:
        (*(void (**)(char *))(*(char **)m_4 + 12))(m_4);
        break;
    case 11:
        hbErrorMsg(983, c09487728_08316744, c0948773c_08316744);
        break;
    }
    if (m_8[a1] == 11)
        m_56 = a1;
    else
        enter(m_8[a1]);
}

extern const CHBTraceInfo ti_0834c91c __asm__("d_09cd8e64");
extern const char *const names_0834c91c[] __asm__("d_09490c04");
extern const char c09490990_0834c91c[] __asm__("s_09490990");
extern const char c094909a4_0834c91c[] __asm__("s_094909a4");
extern const char c094909b8_0834c91c[] __asm__("s_094909b8");
void v08094afc_0834c91c(int, int, int) __asm__("FUN_08094afc");
class F0834c91c {
public:
    char m_p0[20];
    int m_20[6];
    int m_44;
    char m_p48[20];
    int m_68;
    void enter(int a1) __asm__("FUN_0834c91c");
};
void F0834c91c::enter(int a1)
{
    CHBTrace trace(&ti_0834c91c);
    trace.info(c09490990_0834c91c, names_0834c91c[a1]);
    switch (a1) {
    case 1:
        v08094afc_0834c91c((int)((char *)this + 52), m_68, 1);
        break;
    case 5:
        hbErrorMsg(786, c094909a4_0834c91c, c094909b8_0834c91c);
        break;
    }
    if (m_20[a1] == 5)
        m_44 = a1;
    else
        enter(m_20[a1]);
}

extern const CHBTraceInfo ti_08350d7c __asm__("d_09cd8e7c");
extern const char *const names_08350d7c[] __asm__("d_094914a8");
extern const char c094912d0_08350d7c[] __asm__("s_094912d0");
extern const char c09490d08_08350d7c[] __asm__("s_09490d08");
extern const char c09490d34_08350d7c[] __asm__("s_09490d34");
void v08350d44_08350d7c(int, int) __asm__("FUN_08350d44");
class F08350d7c {
public:
    char m_p0[32];
    char * m_32;
    int m_36[9];
    int m_72;
    void enter(int a1) __asm__("FUN_08350d7c");
};
void F08350d7c::enter(int a1)
{
    CHBTrace trace(&ti_08350d7c);
    trace.info(c094912d0_08350d7c, names_08350d7c[a1]);
    switch (a1) {
    case 4:
        v08350d44_08350d7c((int)this, 0);
        break;
    case 5:
        (*(void (**)(char *, int))(*(char **)m_32 + 8))(m_32, (int)((char *)this + 100));
        v08350d44_08350d7c((int)this, 0);
        break;
    case 8:
        hbErrorMsg(2618, c09490d08_08350d7c, c09490d34_08350d7c);
        break;
    }
    if (m_36[a1] == 8)
        m_72 = a1;
    else
        enter(m_36[a1]);
}

extern const CHBTraceInfo ti_083526d4 __asm__("d_09cd8e98");
extern const char *const names_083526d4[] __asm__("d_09491bcc");
extern const char c09491854_083526d4[] __asm__("s_09491854");
extern const char c09491678_083526d4[] __asm__("s_09491678");
extern const char c094916a0_083526d4[] __asm__("s_094916a0");
void v08094afc_083526d4(int, int, int) __asm__("FUN_08094afc");
void v0835269c_083526d4(int, int) __asm__("FUN_0835269c");
class F083526d4 {
public:
    char m_p0[36];
    int m_36[18];
    int m_108;
    char m_p112[20];
    int m_132;
    void enter(int a1) __asm__("FUN_083526d4");
};
void F083526d4::enter(int a1)
{
    CHBTrace trace(&ti_083526d4);
    trace.info(c09491854_083526d4, names_083526d4[a1]);
    switch (a1) {
    case 3:
        v0835269c_083526d4((int)this, 1);
        break;
    case 8:
        v08094afc_083526d4((int)((char *)this + 116), m_132, 1);
        break;
    case 17:
        hbErrorMsg(2050, c09491678_083526d4, c094916a0_083526d4);
        break;
    }
    if (m_36[a1] == 17)
        m_108 = a1;
    else
        enter(m_36[a1]);
}

extern const CHBTraceInfo ti_083bd7c8 __asm__("d_09cd9a38");
extern const char *const names_083bd7c8[] __asm__("d_094f1650");
extern const char c094f13e8_083bd7c8[] __asm__("s_094f13e8");
extern const char c094f13fc_083bd7c8[] __asm__("s_094f13fc");
extern const char c094f1418_083bd7c8[] __asm__("s_094f1418");
class F083bd7c8 {
public:
    char m_p0[8];
    int m_8[6];
    int m_32;
    void enter(int a1) __asm__("FUN_083bd7c8");
};
void F083bd7c8::enter(int a1)
{
    CHBTrace trace(&ti_083bd7c8);
    trace.info(c094f13e8_083bd7c8, names_083bd7c8[a1]);
    if (a1 == 5)
        hbErrorMsg(484, c094f13fc_083bd7c8, c094f1418_083bd7c8);
    if (m_8[a1] == 5)
        m_32 = a1;
    else
        enter(m_8[a1]);
}

extern const CHBTraceInfo ti_083cb4c8 __asm__("d_09cd9e90");
extern const char *const names_083cb4c8[] __asm__("d_094f6600");
extern const char c094f63a4_083cb4c8[] __asm__("s_094f63a4");
extern const char c094f63b8_083cb4c8[] __asm__("s_094f63b8");
extern const char c094f63cc_083cb4c8[] __asm__("s_094f63cc");
class F083cb4c8 {
public:
    char m_p0[4];
    char * m_4;
    int m_8[11];
    int m_52;
    void enter(int a1) __asm__("FUN_083cb4c8");
};
void F083cb4c8::enter(int a1)
{
    CHBTrace trace(&ti_083cb4c8);
    trace.info(c094f63a4_083cb4c8, names_083cb4c8[a1]);
    switch (a1) {
    case 2:
        (*(void (**)(char *))(*(char **)m_4 + 16))(m_4);
        break;
    case 4:
        (*(void (**)(char *))(*(char **)m_4 + 12))(m_4);
        break;
    case 5:
        (*(void (**)(char *))(*(char **)m_4 + 20))(m_4);
        break;
    case 6:
        (*(void (**)(char *))(*(char **)m_4 + 24))(m_4);
        break;
    case 7:
        (*(void (**)(char *))(*(char **)m_4 + 40))(m_4);
        break;
    case 8:
        (*(void (**)(char *))(*(char **)m_4 + 32))(m_4);
        break;
    case 9:
        (*(void (**)(char *))(*(char **)m_4 + 8))(m_4);
        break;
    case 10:
        hbErrorMsg(778, c094f63b8_083cb4c8, c094f63cc_083cb4c8);
        break;
    }
    if (m_8[a1] == 10)
        m_52 = a1;
    else
        enter(m_8[a1]);
}

extern const CHBTraceInfo ti_083d4834 __asm__("d_09cda0e4");
extern const char *const names_083d4834[] __asm__("d_094f927c");
extern const char c094f8fa0_083d4834[] __asm__("s_094f8fa0");
extern const char c094f8f88_083d4834[] __asm__("s_094f8f88");
extern const char c094f8fb4_083d4834[] __asm__("s_094f8fb4");
class F083d4834 {
public:
    char m_p0[16];
    char * m_16;
    int m_20[11];
    int m_64;
    void enter(int a1) __asm__("FUN_083d4834");
};
void F083d4834::enter(int a1)
{
    CHBTrace trace(&ti_083d4834);
    trace.info(c094f8fa0_083d4834, names_083d4834[a1]);
    switch (a1) {
    case 1:
        (*(void (**)(char *))(*(char **)m_16 + 24))(m_16);
        break;
    case 2:
        (*(void (**)(char *))(*(char **)m_16 + 28))(m_16);
        break;
    case 3:
        (*(void (**)(char *))(*(char **)m_16 + 32))(m_16);
        break;
    case 4:
        (*(void (**)(char *))(*(char **)m_16 + 36))(m_16);
        break;
    case 5:
        (*(void (**)(char *))(*(char **)m_16 + 52))(m_16);
        break;
    case 6:
        (*(void (**)(char *))(*(char **)m_16 + 40))(m_16);
        break;
    case 7:
        (*(void (**)(char *))(*(char **)m_16 + 48))(m_16);
        break;
    case 8:
        (*(void (**)(char *))(*(char **)m_16 + 44))(m_16);
        break;
    case 9:
        (*(void (**)(char *))(*(char **)m_16 + 56))(m_16);
        break;
    case 10:
        hbErrorMsg(860, c094f8f88_083d4834, c094f8fb4_083d4834);
        break;
    }
    if (m_20[a1] == 10)
        m_64 = a1;
    else
        enter(m_20[a1]);
}

extern const CHBTraceInfo ti_0841a058 __asm__("d_09cdb528");
extern const char *const names_0841a058[] __asm__("d_0950d61c");
extern const char c0950c9bc_0841a058[] __asm__("s_0950c9bc");
extern const char c0950c9d0_0841a058[] __asm__("s_0950c9d0");
extern const char c0950c9e8_0841a058[] __asm__("s_0950c9e8");
class F0841a058 {
public:
    char m_p0[4];
    char * m_4;
    int m_8[17];
    int m_76;
    void enter(int a1) __asm__("FUN_0841a058");
};
void F0841a058::enter(int a1)
{
    CHBTrace trace(&ti_0841a058);
    trace.info(c0950c9bc_0841a058, names_0841a058[a1]);
    switch (a1) {
    case 2:
        (*(void (**)(char *))(*(char **)m_4 + 316))(m_4);
        break;
    case 3:
        (*(void (**)(char *))(*(char **)m_4 + 320))(m_4);
        break;
    case 5:
        (*(void (**)(char *))(*(char **)m_4 + 324))(m_4);
        break;
    case 7:
        (*(void (**)(char *))(*(char **)m_4 + 336))(m_4);
        break;
    case 9:
        (*(void (**)(char *))(*(char **)m_4 + 344))(m_4);
        break;
    case 11:
        (*(void (**)(char *))(*(char **)m_4 + 352))(m_4);
        break;
    case 12:
        (*(void (**)(char *))(*(char **)m_4 + 348))(m_4);
        break;
    case 13:
        (*(void (**)(char *))(*(char **)m_4 + 340))(m_4);
        break;
    case 14:
        (*(void (**)(char *))(*(char **)m_4 + 328))(m_4);
        break;
    case 15:
        (*(void (**)(char *))(*(char **)m_4 + 332))(m_4);
        break;
    case 16:
        hbErrorMsg(5790, c0950c9d0_0841a058, c0950c9e8_0841a058);
        break;
    }
    if (m_8[a1] == 16)
        m_76 = a1;
    else
        enter(m_8[a1]);
}

extern const CHBTraceInfo ti_085a2054 __asm__("d_09ce1468");
extern const char *const names_085a2054[] __asm__("d_0957890c");
extern const char c09578630_085a2054[] __asm__("s_09578630");
extern const char c095785f4_085a2054[] __asm__("s_095785f4");
extern const char c09578620_085a2054[] __asm__("s_09578620");
void v08094afc_085a2054(int, int, int) __asm__("FUN_08094afc");
void v085a201c_085a2054(int, int) __asm__("FUN_085a201c");
class F085a2054 {
public:
    char m_p0[32];
    char * m_32;
    int m_36[15];
    int m_96;
    char m_p100[20];
    int m_120;
    void enter(int a1) __asm__("FUN_085a2054");
};
void F085a2054::enter(int a1)
{
    CHBTrace trace(&ti_085a2054);
    trace.info(c09578630_085a2054, names_085a2054[a1]);
    switch (a1) {
    case 2:
        v08094afc_085a2054((int)((char *)this + 104), m_120, 1);
        break;
    case 3:
        (*(void (**)(char *, int))(*(char **)m_32 + 12))(m_32, (int)((char *)this + 132));
        break;
    case 4:
        (*(void (**)(char *, int))(*(char **)m_32 + 16))(m_32, (int)((char *)this + 132));
        break;
    case 5:
        (*(void (**)(char *, int))(*(char **)m_32 + 20))(m_32, (int)((char *)this + 132));
        break;
    case 6:
        (*(void (**)(char *, int, int))(*(char **)m_32 + 28))(m_32, (int)((char *)this + 128), (int)((char *)this + 132));
        break;
    case 7:
        (*(void (**)(char *, int, int, int, int))(*(char **)m_32 + 24))(m_32, (int)((char *)this + 124), (int)((char *)this + 136), (int)((char *)this + 252), (int)((char *)this + 516));
        v085a201c_085a2054((int)this, 0);
        break;
    case 8:
        v08094afc_085a2054((int)((char *)this + 104), m_120, 1);
        break;
    case 9:
        (*(void (**)(char *, int, int))(*(char **)m_32 + 36))(m_32, (int)((char *)this + 136), (int)((char *)this + 132));
        break;
    case 10:
        (*(void (**)(char *, int, int))(*(char **)m_32 + 40))(m_32, (int)((char *)this + 252), (int)((char *)this + 132));
        break;
    case 11:
        (*(void (**)(char *, int, int))(*(char **)m_32 + 44))(m_32, (int)((char *)this + 516), (int)((char *)this + 132));
        break;
    case 12:
        (*(void (**)(char *, int, int))(*(char **)m_32 + 48))(m_32, (int)((char *)this + 128), (int)((char *)this + 132));
        break;
    case 13:
        (*(void (**)(char *, int))(*(char **)m_32 + 32))(m_32, (int)((char *)this + 124));
        v085a201c_085a2054((int)this, 0);
        break;
    case 14:
        hbErrorMsg(799, c095785f4_085a2054, c09578620_085a2054);
        break;
    }
    if (m_36[a1] == 14)
        m_96 = a1;
    else
        enter(m_36[a1]);
}

extern const CHBTraceInfo ti_085a3278 __asm__("d_09ce1484");
extern const char *const names_085a3278[] __asm__("d_09578db4");
extern const char c09578b08_085a3278[] __asm__("s_09578b08");
extern const char c09578b1c_085a3278[] __asm__("s_09578b1c");
extern const char c09578b34_085a3278[] __asm__("s_09578b34");
class F085a3278 {
public:
    char m_p0[4];
    char * m_4;
    int m_8[8];
    int m_40;
    void enter(int a1) __asm__("FUN_085a3278");
};
void F085a3278::enter(int a1)
{
    CHBTrace trace(&ti_085a3278);
    trace.info(c09578b08_085a3278, names_085a3278[a1]);
    switch (a1) {
    case 2:
        (*(void (**)(char *, int))(*(char **)m_4 + 20))(m_4, (int)((char *)this + 216));
        break;
    case 4:
        (*(void (**)(char *, int))(*(char **)m_4 + 20))(m_4, (int)((char *)this + 184));
        break;
    case 6:
        (*(void (**)(char *, int, int))(*(char **)m_4 + 8))(m_4, (int)((char *)this + 48), (int)((char *)this + 256));
        break;
    case 7:
        hbErrorMsg(602, c09578b1c_085a3278, c09578b34_085a3278);
        break;
    }
    if (m_8[a1] == 7)
        m_40 = a1;
    else
        enter(m_8[a1]);
}

extern const CHBTraceInfo ti_085a88e4 __asm__("d_09ce14b4");
extern const char *const names_085a88e4[] __asm__("d_09579f14");
extern const char c09579ca0_085a88e4[] __asm__("s_09579ca0");
extern const char c09579cb4_085a88e4[] __asm__("s_09579cb4");
extern const char c09579cc8_085a88e4[] __asm__("s_09579cc8");
class F085a88e4 {
public:
    char m_p0[4];
    char * m_4;
    int m_8[9];
    int m_44;
    void enter(int a1) __asm__("FUN_085a88e4");
};
void F085a88e4::enter(int a1)
{
    CHBTrace trace(&ti_085a88e4);
    trace.info(c09579ca0_085a88e4, names_085a88e4[a1]);
    switch (a1) {
    case 3:
        (*(void (**)(char *, int, int, int))(*(char **)m_4 + 8))(m_4, (int)((char *)this + 348), (int)((char *)this + 200), (int)((char *)this + 336));
        break;
    case 4:
        (*(void (**)(char *, int, int))(*(char **)m_4 + 16))(m_4, (int)((char *)this + 348), (int)((char *)this + 340));
        break;
    case 5:
        (*(void (**)(char *, int))(*(char **)m_4 + 24))(m_4, (int)((char *)this + 348));
        break;
    case 6:
        (*(void (**)(char *, int, int))(*(char **)m_4 + 32))(m_4, (int)((char *)this + 348), (int)((char *)this + 344));
        break;
    case 7:
        (*(void (**)(char *, int, int, int))(*(char **)m_4 + 40))(m_4, (int)((char *)this + 348), (int)((char *)this + 352), (int)((char *)this + 356));
        break;
    case 8:
        hbErrorMsg(618, c09579cb4_085a88e4, c09579cc8_085a88e4);
        break;
    }
    if (m_8[a1] == 8)
        m_44 = a1;
    else
        enter(m_8[a1]);
}

extern const CHBTraceInfo ti_085a9638 __asm__("d_09ce14cc");
extern const char *const names_085a9638[] __asm__("d_0957a29c");
extern const char c0957a048_085a9638[] __asm__("s_0957a048");
extern const char c0957a05c_085a9638[] __asm__("s_0957a05c");
extern const char c0957a068_085a9638[] __asm__("s_0957a068");
class F085a9638 {
public:
    char m_p0[4];
    char * m_4;
    int m_8[8];
    int m_40;
    void enter(int a1) __asm__("FUN_085a9638");
};
void F085a9638::enter(int a1)
{
    CHBTrace trace(&ti_085a9638);
    trace.info(c0957a048_085a9638, names_085a9638[a1]);
    switch (a1) {
    case 3:
        (*(void (**)(char *))(*(char **)m_4 + 8))(m_4);
        break;
    case 4:
        (*(void (**)(char *))(*(char **)m_4 + 12))(m_4);
        break;
    case 5:
        (*(void (**)(char *))(*(char **)m_4 + 16))(m_4);
        break;
    case 6:
        (*(void (**)(char *, int))(*(char **)m_4 + 20))(m_4, (int)((char *)this + 52));
        break;
    case 7:
        hbErrorMsg(521, c0957a05c_085a9638, c0957a068_085a9638);
        break;
    }
    if (m_8[a1] == 7)
        m_40 = a1;
    else
        enter(m_8[a1]);
}

extern const CHBTraceInfo ti_085aa3b4 __asm__("d_09ce14e4");
extern const char *const names_085aa3b4[] __asm__("d_0957a7a8");
extern const char c0957a478_085aa3b4[] __asm__("s_0957a478");
extern const char c0957a48c_085aa3b4[] __asm__("s_0957a48c");
extern const char c0957a49c_085aa3b4[] __asm__("s_0957a49c");
class F085aa3b4 {
public:
    char m_p0[4];
    char * m_4;
    int m_8[12];
    int m_56;
    void enter(int a1) __asm__("FUN_085aa3b4");
};
void F085aa3b4::enter(int a1)
{
    CHBTrace trace(&ti_085aa3b4);
    trace.info(c0957a478_085aa3b4, names_085aa3b4[a1]);
    switch (a1) {
    case 3:
        (*(void (**)(char *, int))(*(char **)m_4 + 8))(m_4, (int)((char *)this + 76));
        break;
    case 4:
        (*(void (**)(char *))(*(char **)m_4 + 16))(m_4);
        break;
    case 5:
        (*(void (**)(char *, int))(*(char **)m_4 + 24))(m_4, (int)((char *)this + 84));
        break;
    case 6:
        (*(void (**)(char *, int))(*(char **)m_4 + 32))(m_4, (int)((char *)this + 92));
        break;
    case 7:
        (*(void (**)(char *, int, int))(*(char **)m_4 + 40))(m_4, (int)((char *)this + 112), (int)((char *)this + 116));
        break;
    case 8:
        (*(void (**)(char *, int))(*(char **)m_4 + 48))(m_4, (int)((char *)this + 120));
        break;
    case 9:
        (*(void (**)(char *))(*(char **)m_4 + 56))(m_4);
        break;
    case 10:
        (*(void (**)(char *))(*(char **)m_4 + 64))(m_4);
        break;
    case 11:
        hbErrorMsg(924, c0957a48c_085aa3b4, c0957a49c_085aa3b4);
        break;
    }
    if (m_8[a1] == 11)
        m_56 = a1;
    else
        enter(m_8[a1]);
}

extern const CHBTraceInfo ti_0881a4d8 __asm__("d_09cfc728");
extern const char *const names_0881a4d8[] __asm__("d_096570c8");
extern const char c09656810_0881a4d8[] __asm__("d_09656810");
extern const char c09656800_0881a4d8[] __asm__("s_09656800");
extern const char c09656824_0881a4d8[] __asm__("s_09656824");
class F0881a4d8 {
public:
    char m_p0[32];
    char * m_32;
    int m_36[32];
    int m_164;
    void enter(int a1) __asm__("FUN_0881a4d8");
};
void F0881a4d8::enter(int a1)
{
    CHBTrace trace(&ti_0881a4d8);
    trace.info(c09656810_0881a4d8, names_0881a4d8[a1]);
    switch (a1) {
    case 2:
        (*(void (**)(char *))(*(char **)m_32 + 176))(m_32);
        break;
    case 6:
        (*(void (**)(char *))(*(char **)m_32 + 16))(m_32);
        break;
    case 8:
        (*(void (**)(char *))(*(char **)m_32 + 8))(m_32);
        break;
    case 10:
        (*(void (**)(char *))(*(char **)m_32 + 12))(m_32);
        break;
    case 14:
        (*(void (**)(char *))(*(char **)m_32 + 100))(m_32);
        break;
    case 15:
        (*(void (**)(char *))(*(char **)m_32 + 104))(m_32);
        break;
    case 16:
        (*(void (**)(char *))(*(char **)m_32 + 136))(m_32);
        break;
    case 18:
        (*(void (**)(char *))(*(char **)m_32 + 128))(m_32);
        break;
    case 19:
        (*(void (**)(char *))(*(char **)m_32 + 132))(m_32);
        break;
    case 20:
        (*(void (**)(char *))(*(char **)m_32 + 12))(m_32);
        break;
    case 23:
        (*(void (**)(char *))(*(char **)m_32 + 140))(m_32);
        break;
    case 25:
        (*(void (**)(char *))(*(char **)m_32 + 144))(m_32);
        break;
    case 26:
        (*(void (**)(char *))(*(char **)m_32 + 152))(m_32);
        break;
    case 28:
        (*(void (**)(char *))(*(char **)m_32 + 148))(m_32);
        break;
    case 29:
        (*(void (**)(char *))(*(char **)m_32 + 160))(m_32);
        break;
    case 30:
        (*(void (**)(char *))(*(char **)m_32 + 164))(m_32);
        break;
    case 31:
        hbErrorMsg(3480, c09656800_0881a4d8, c09656824_0881a4d8);
        break;
    }
    if (m_36[a1] == 31)
        m_164 = a1;
    else
        enter(m_36[a1]);
}

extern const CHBTraceInfo ti_088ec6b0 __asm__("d_09d026c4");
extern const char *const names_088ec6b0[] __asm__("d_096b0ee8");
extern const char c096b0ca4_088ec6b0[] __asm__("s_096b0ca4");
extern const char c096b0b0c_088ec6b0[] __asm__("s_096b0b0c");
extern const char c096b0b30_088ec6b0[] __asm__("s_096b0b30");
void v08094afc_088ec6b0(int, int, int) __asm__("FUN_08094afc");
void v088ec678_088ec6b0(int, int) __asm__("FUN_088ec678");
class F088ec6b0 {
public:
    char m_p0[32];
    char * m_32;
    int m_36[34];
    int m_172;
    char m_p176[20];
    int m_196;
    char m_p200[16];
    int m_216;
    void enter(int a1) __asm__("FUN_088ec6b0");
};
void F088ec6b0::enter(int a1)
{
    CHBTrace trace(&ti_088ec6b0);
    trace.info(c096b0ca4_088ec6b0, names_088ec6b0[a1]);
    switch (a1) {
    case 2:
        (*(void (**)(char *))(*(char **)m_32 + 20))(m_32);
        break;
    case 4:
        (*(void (**)(char *))(*(char **)m_32 + 204))(m_32);
        break;
    case 5:
        (*(void (**)(char *))(*(char **)m_32 + 36))(m_32);
        break;
    case 6:
        (*(void (**)(char *))(*(char **)m_32 + 76))(m_32);
        break;
    case 7:
        (*(void (**)(char *))(*(char **)m_32 + 44))(m_32);
        break;
    case 9:
        (*(void (**)(char *))(*(char **)m_32 + 196))(m_32);
        break;
    case 10:
        (*(void (**)(char *))(*(char **)m_32 + 8))(m_32);
        break;
    case 11:
        (*(void (**)(char *, const int &))(*(char **)m_32 + 12))(m_32, 1);
        v08094afc_088ec6b0((int)((char *)this + 180), m_196, 1);
        v088ec678_088ec6b0((int)this, 0);
        break;
    case 12:
        (*(void (**)(char *, const int &))(*(char **)m_32 + 12))(m_32, 0);
        v08094afc_088ec6b0((int)((char *)this + 180), m_196, 1);
        v088ec678_088ec6b0((int)this, 0);
        break;
    case 13:
        (*(void (**)(char *))(*(char **)m_32 + 16))(m_32);
        break;
    case 14:
        (*(void (**)(char *))(*(char **)m_32 + 68))(m_32);
        break;
    case 15:
        (*(void (**)(char *))(*(char **)m_32 + 92))(m_32);
        break;
    case 16:
        (*(void (**)(char *, const int &))(*(char **)m_32 + 12))(m_32, 0);
        v08094afc_088ec6b0((int)((char *)this + 180), m_196, 1);
        v088ec678_088ec6b0((int)this, 0);
        break;
    case 17:
        (*(void (**)(char *))(*(char **)m_32 + 160))(m_32);
        v08094afc_088ec6b0((int)((char *)this + 200), m_216, 1);
        break;
    case 18:
        (*(void (**)(char *))(*(char **)m_32 + 80))(m_32);
        break;
    case 19:
        (*(void (**)(char *))(*(char **)m_32 + 92))(m_32);
        break;
    case 21:
        (*(void (**)(char *, const int &))(*(char **)m_32 + 104))(m_32, 0);
        break;
    case 22:
        (*(void (**)(char *))(*(char **)m_32 + 100))(m_32);
        break;
    case 23:
        (*(void (**)(char *))(*(char **)m_32 + 64))(m_32);
        v088ec678_088ec6b0((int)this, 1);
        break;
    case 24:
        (*(void (**)(char *))(*(char **)m_32 + 200))(m_32);
        break;
    case 25:
        (*(void (**)(char *))(*(char **)m_32 + 72))(m_32);
        break;
    case 28:
        (*(void (**)(char *, const int &))(*(char **)m_32 + 12))(m_32, 0);
        v08094afc_088ec6b0((int)((char *)this + 180), m_196, 1);
        v088ec678_088ec6b0((int)this, 0);
        break;
    case 29:
        (*(void (**)(char *))(*(char **)m_32 + 92))(m_32);
        break;
    case 30:
        (*(void (**)(char *))(*(char **)m_32 + 160))(m_32);
        v08094afc_088ec6b0((int)((char *)this + 200), m_216, 1);
        break;
    case 31:
        (*(void (**)(char *))(*(char **)m_32 + 16))(m_32);
        break;
    case 32:
        (*(void (**)(char *, const int &))(*(char **)m_32 + 12))(m_32, 0);
        v08094afc_088ec6b0((int)((char *)this + 180), m_196, 1);
        v088ec678_088ec6b0((int)this, 0);
        break;
    case 33:
        hbErrorMsg(4488, c096b0b0c_088ec6b0, c096b0b30_088ec6b0);
        break;
    }
    if (m_36[a1] == 33)
        m_172 = a1;
    else
        enter(m_36[a1]);
}

extern const CHBTraceInfo ti_089740e8 __asm__("d_09d05fb0");
extern const char *const names_089740e8[] __asm__("d_096f235c");
extern const char c096f1fd0_089740e8[] __asm__("s_096f1fd0");
extern const char c096f1ecc_089740e8[] __asm__("s_096f1ecc");
extern const char c096f1ef4_089740e8[] __asm__("s_096f1ef4");
void v089740b4_089740e8(int, int) __asm__("FUN_089740b4");
class F089740e8 {
public:
    char m_p0[16];
    char * m_16;
    int m_20[24];
    int m_116;
    void enter(int a1) __asm__("FUN_089740e8");
};
void F089740e8::enter(int a1)
{
    CHBTrace trace(&ti_089740e8);
    trace.info(c096f1fd0_089740e8, names_089740e8[a1]);
    switch (a1) {
    case 3:
        (*(void (**)(char *))(*(char **)m_16 + 28))(m_16);
        break;
    case 4:
        (*(void (**)(char *))(*(char **)m_16 + 32))(m_16);
        break;
    case 5:
        (*(void (**)(char *))(*(char **)m_16 + 36))(m_16);
        break;
    case 6:
        (*(void (**)(char *))(*(char **)m_16 + 40))(m_16);
        break;
    case 8:
        (*(void (**)(char *))(*(char **)m_16 + 16))(m_16);
        break;
    case 9:
        (*(void (**)(char *))(*(char **)m_16 + 24))(m_16);
        break;
    case 10:
        v089740b4_089740e8((int)this, 1);
        break;
    case 12:
        (*(void (**)(char *))(*(char **)m_16 + 8))(m_16);
        v089740b4_089740e8((int)this, 6);
        break;
    case 14:
        (*(void (**)(char *))(*(char **)m_16 + 44))(m_16);
        break;
    case 15:
        (*(void (**)(char *))(*(char **)m_16 + 60))(m_16);
        break;
    case 16:
        v089740b4_089740e8((int)this, 0);
        break;
    case 18:
        (*(void (**)(char *))(*(char **)m_16 + 64))(m_16);
        break;
    case 19:
        (*(void (**)(char *))(*(char **)m_16 + 72))(m_16);
        break;
    case 20:
        v089740b4_089740e8((int)this, 0);
        break;
    case 22:
        (*(void (**)(char *))(*(char **)m_16 + 8))(m_16);
        break;
    case 23:
        hbErrorMsg(1765, c096f1ecc_089740e8, c096f1ef4_089740e8);
        break;
    }
    if (m_20[a1] == 23)
        m_116 = a1;
    else
        enter(m_20[a1]);
}

extern const CHBTraceInfo ti_08976c9c __asm__("d_09d05fcc");
extern const char *const names_08976c9c[] __asm__("d_096f2fec");
extern const char c096f2ac0_08976c9c[] __asm__("d_096f2ac0");
extern const char c096f2930_08976c9c[] __asm__("s_096f2930");
extern const char c096f2958_08976c9c[] __asm__("s_096f2958");
void v08094a38_08976c9c(int) __asm__("FUN_08094a38");
void v08094afc_08976c9c(int, int, int) __asm__("FUN_08094afc");
void v08976c64_08976c9c(int, int) __asm__("FUN_08976c64");
class F08976c9c {
public:
    char m_p0[32];
    char * m_32;
    int m_36[54];
    int m_252;
    char m_p256[20];
    int m_276;
    void enter(int a1) __asm__("FUN_08976c9c");
};
void F08976c9c::enter(int a1)
{
    CHBTrace trace(&ti_08976c9c);
    trace.info(c096f2ac0_08976c9c, names_08976c9c[a1]);
    switch (a1) {
    case 5:
        (*(void (**)(char *))(*(char **)m_32 + 120))(m_32);
        break;
    case 6:
        (*(void (**)(char *))(*(char **)m_32 + 8))(m_32);
        break;
    case 7:
        (*(void (**)(char *))(*(char **)m_32 + 28))(m_32);
        break;
    case 8:
        v08094afc_08976c9c((int)((char *)this + 260), m_276, -1);
        break;
    case 9:
        (*(void (**)(char *))(*(char **)m_32 + 32))(m_32);
        break;
    case 10:
        v08094a38_08976c9c((int)((char *)this + 260));
        break;
    case 11:
        (*(void (**)(char *))(*(char **)m_32 + 52))(m_32);
        break;
    case 12:
        (*(void (**)(char *))(*(char **)m_32 + 60))(m_32);
        break;
    case 13:
        (*(void (**)(char *))(*(char **)m_32 + 56))(m_32);
        break;
    case 14:
        v08976c64_08976c9c((int)this, 7);
        break;
    case 15:
        (*(void (**)(char *))(*(char **)m_32 + 48))(m_32);
        break;
    case 16:
        (*(void (**)(char *))(*(char **)m_32 + 44))(m_32);
        break;
    case 17:
        (*(void (**)(char *))(*(char **)m_32 + 36))(m_32);
        break;
    case 18:
        v08976c64_08976c9c((int)this, 9);
        break;
    case 20:
        (*(void (**)(char *))(*(char **)m_32 + 64))(m_32);
        break;
    case 21:
        (*(void (**)(char *))(*(char **)m_32 + 68))(m_32);
        break;
    case 22:
        v08976c64_08976c9c((int)this, 7);
        break;
    case 24:
        (*(void (**)(char *))(*(char **)m_32 + 72))(m_32);
        break;
    case 25:
        (*(void (**)(char *))(*(char **)m_32 + 80))(m_32);
        break;
    case 26:
        (*(void (**)(char *))(*(char **)m_32 + 76))(m_32);
        break;
    case 27:
        v08976c64_08976c9c((int)this, 7);
        break;
    case 29:
        (*(void (**)(char *))(*(char **)m_32 + 84))(m_32);
        break;
    case 30:
        (*(void (**)(char *))(*(char **)m_32 + 88))(m_32);
        break;
    case 31:
        (*(void (**)(char *))(*(char **)m_32 + 92))(m_32);
        break;
    case 32:
        (*(void (**)(char *))(*(char **)m_32 + 96))(m_32);
        break;
    case 33:
        (*(void (**)(char *))(*(char **)m_32 + 100))(m_32);
        break;
    case 34:
        v08976c64_08976c9c((int)this, 7);
        break;
    case 36:
        (*(void (**)(char *))(*(char **)m_32 + 104))(m_32);
        break;
    case 37:
        (*(void (**)(char *))(*(char **)m_32 + 108))(m_32);
        break;
    case 38:
        v08976c64_08976c9c((int)this, 7);
        break;
    case 40:
        (*(void (**)(char *))(*(char **)m_32 + 116))(m_32);
        break;
    case 41:
        (*(void (**)(char *))(*(char **)m_32 + 112))(m_32);
        break;
    case 42:
        v08976c64_08976c9c((int)this, 7);
        break;
    case 43:
        (*(void (**)(char *))(*(char **)m_32 + 112))(m_32);
        break;
    case 44:
        (*(void (**)(char *))(*(char **)m_32 + 116))(m_32);
        break;
    case 46:
        (*(void (**)(char *))(*(char **)m_32 + 132))(m_32);
        break;
    case 47:
        (*(void (**)(char *))(*(char **)m_32 + 120))(m_32);
        break;
    case 48:
        v08976c64_08976c9c((int)this, 7);
        break;
    case 49:
        v08976c64_08976c9c((int)this, 10);
        break;
    case 50:
        (*(void (**)(char *))(*(char **)m_32 + 140))(m_32);
        break;
    case 52:
        (*(void (**)(char *))(*(char **)m_32 + 144))(m_32);
        break;
    case 53:
        hbErrorMsg(2958, c096f2930_08976c9c, c096f2958_08976c9c);
        break;
    }
    if (m_36[a1] == 53)
        m_252 = a1;
    else
        enter(m_36[a1]);
}

extern const CHBTraceInfo ti_09218384 __asm__("d_09d834b8");
extern const char *const names_09218384[] __asm__("d_099e4328");
extern const char c099e3db0_09218384[] __asm__("s_099e3db0");
extern const char c099e3d98_09218384[] __asm__("s_099e3d98");
extern const char c099e3dc4_09218384[] __asm__("s_099e3dc4");
class F09218384 {
public:
    char m_p0[16];
    char * m_16;
    int m_20[16];
    int m_84;
    void enter(int a1) __asm__("FUN_09218384");
};
void F09218384::enter(int a1)
{
    CHBTrace trace(&ti_09218384);
    trace.info(c099e3db0_09218384, names_09218384[a1]);
    switch (a1) {
    case 1:
        (*(void (**)(char *, const int &))(*(char **)m_16 + 20))(m_16, 0);
        break;
    case 3:
        (*(void (**)(char *))(*(char **)m_16 + 8))(m_16);
        break;
    case 10:
        (*(void (**)(char *))(*(char **)m_16 + 76))(m_16);
        break;
    case 15:
        hbErrorMsg(1359, c099e3d98_09218384, c099e3dc4_09218384);
        break;
    }
    if (m_20[a1] == 15)
        m_84 = a1;
    else
        enter(m_20[a1]);
}

extern const CHBTraceInfo ti_0921a838 __asm__("d_09d834d4");
extern const char *const names_0921a838[] __asm__("d_099e4dd4");
extern const char c099e46c4_0921a838[] __asm__("s_099e46c4");
extern const char c099e46b0_0921a838[] __asm__("s_099e46b0");
extern const char c099e46d8_0921a838[] __asm__("s_099e46d8");
void v08094afc_0921a838(int, int, int) __asm__("FUN_08094afc");
class F0921a838 {
public:
    char m_p0[32];
    char * m_32;
    int m_36[18];
    int m_108;
    char m_p112[20];
    int m_132;
    char m_p136[16];
    int m_152;
    char m_p156[16];
    int m_172;
    void enter(int a1) __asm__("FUN_0921a838");
};
void F0921a838::enter(int a1)
{
    CHBTrace trace(&ti_0921a838);
    trace.info(c099e46c4_0921a838, names_0921a838[a1]);
    switch (a1) {
    case 2:
        (*(void (**)(char *, const int &))(*(char **)m_32 + 40))(m_32, 0);
        break;
    case 4:
        (*(void (**)(char *))(*(char **)m_32 + 16))(m_32);
        break;
    case 6:
        (*(void (**)(char *))(*(char **)m_32 + 56))(m_32);
        break;
    case 7:
        (*(void (**)(char *))(*(char **)m_32 + 112))(m_32);
        break;
    case 8:
        (*(void (**)(char *))(*(char **)m_32 + 60))(m_32);
        break;
    case 9:
        (*(void (**)(char *))(*(char **)m_32 + 48))(m_32);
        break;
    case 10:
        (*(void (**)(char *))(*(char **)m_32 + 84))(m_32);
        v08094afc_0921a838((int)((char *)this + 136), m_152, 1);
        break;
    case 11:
        (*(void (**)(char *))(*(char **)m_32 + 12))(m_32);
        break;
    case 12:
        (*(void (**)(char *))(*(char **)m_32 + 44))(m_32);
        v08094afc_0921a838((int)((char *)this + 156), m_172, 1);
        break;
    case 13:
        v08094afc_0921a838((int)((char *)this + 116), m_132, 1);
        break;
    case 14:
        (*(void (**)(char *))(*(char **)m_32 + 8))(m_32);
        break;
    case 15:
        (*(void (**)(char *))(*(char **)m_32 + 20))(m_32);
        break;
    case 16:
        (*(void (**)(char *))(*(char **)m_32 + 100))(m_32);
        break;
    case 17:
        hbErrorMsg(1808, c099e46b0_0921a838, c099e46d8_0921a838);
        break;
    }
    if (m_36[a1] == 17)
        m_108 = a1;
    else
        enter(m_36[a1]);
}

extern const CHBTraceInfo ti_0921e39c __asm__("d_09d834f0");
extern const char *const names_0921e39c[] __asm__("d_099e5928");
extern const char c099e54bc_0921e39c[] __asm__("s_099e54bc");
extern const char c099e5248_0921e39c[] __asm__("s_099e5248");
extern const char c099e527c_0921e39c[] __asm__("s_099e527c");
void v08094afc_0921e39c(int, int, int) __asm__("FUN_08094afc");
void v0921e364_0921e39c(int, int) __asm__("FUN_0921e364");
class F0921e39c {
public:
    char m_p0[32];
    char * m_32;
    int m_36[32];
    int m_164;
    char m_p168[20];
    int m_188;
    void enter(int a1) __asm__("FUN_0921e39c");
};
void F0921e39c::enter(int a1)
{
    CHBTrace trace(&ti_0921e39c);
    trace.info(c099e54bc_0921e39c, names_0921e39c[a1]);
    switch (a1) {
    case 2:
        (*(void (**)(char *))(*(char **)m_32 + 136))(m_32);
        v0921e364_0921e39c((int)this, 4);
        break;
    case 3:
        (*(void (**)(char *))(*(char **)m_32 + 40))(m_32);
        v08094afc_0921e39c((int)((char *)this + 172), m_188, -1);
        break;
    case 4:
        (*(void (**)(char *))(*(char **)m_32 + 16))(m_32);
        break;
    case 5:
        (*(void (**)(char *))(*(char **)m_32 + 80))(m_32);
        v08094afc_0921e39c((int)((char *)this + 172), m_188, -1);
        break;
    case 6:
        (*(void (**)(char *))(*(char **)m_32 + 8))(m_32);
        v08094afc_0921e39c((int)((char *)this + 172), m_188, -1);
        break;
    case 7:
        (*(void (**)(char *))(*(char **)m_32 + 44))(m_32);
        v08094afc_0921e39c((int)((char *)this + 172), m_188, -1);
        break;
    case 8:
        v0921e364_0921e39c((int)this, 2);
        break;
    case 9:
        (*(void (**)(char *, const int &))(*(char **)m_32 + 120))(m_32, 0);
        break;
    case 10:
        (*(void (**)(char *))(*(char **)m_32 + 20))(m_32);
        v08094afc_0921e39c((int)((char *)this + 172), m_188, -1);
        break;
    case 11:
        (*(void (**)(char *))(*(char **)m_32 + 20))(m_32);
        v08094afc_0921e39c((int)((char *)this + 172), m_188, -1);
        break;
    case 13:
        (*(void (**)(char *))(*(char **)m_32 + 104))(m_32);
        break;
    case 14:
        (*(void (**)(char *))(*(char **)m_32 + 152))(m_32);
        break;
    case 15:
        (*(void (**)(char *))(*(char **)m_32 + 156))(m_32);
        break;
    case 16:
        v0921e364_0921e39c((int)this, 9);
        break;
    case 17:
        (*(void (**)(char *))(*(char **)m_32 + 20))(m_32);
        v08094afc_0921e39c((int)((char *)this + 172), m_188, -1);
        break;
    case 19:
        (*(void (**)(char *))(*(char **)m_32 + 116))(m_32);
        break;
    case 20:
        (*(void (**)(char *))(*(char **)m_32 + 96))(m_32);
        v08094afc_0921e39c((int)((char *)this + 172), m_188, -1);
        break;
    case 23:
        (*(void (**)(char *))(*(char **)m_32 + 44))(m_32);
        v08094afc_0921e39c((int)((char *)this + 172), m_188, -1);
        break;
    case 24:
        (*(void (**)(char *))(*(char **)m_32 + 116))(m_32);
        break;
    case 25:
        (*(void (**)(char *))(*(char **)m_32 + 60))(m_32);
        v08094afc_0921e39c((int)((char *)this + 172), m_188, -1);
        break;
    case 26:
        (*(void (**)(char *))(*(char **)m_32 + 140))(m_32);
        v0921e364_0921e39c((int)this, 4);
        break;
    case 27:
        v0921e364_0921e39c((int)this, 13);
        break;
    case 28:
        (*(void (**)(char *))(*(char **)m_32 + 164))(m_32);
        break;
    case 29:
        (*(void (**)(char *))(*(char **)m_32 + 24))(m_32);
        break;
    case 30:
        (*(void (**)(char *))(*(char **)m_32 + 144))(m_32);
        break;
    case 31:
        hbErrorMsg(3080, c099e5248_0921e39c, c099e527c_0921e39c);
        break;
    }
    if (m_36[a1] == 31)
        m_164 = a1;
    else
        enter(m_36[a1]);
}

extern const CHBTraceInfo ti_09223840 __asm__("d_09d8350c");
extern const char *const names_09223840[] __asm__("d_099e7044");
extern const char c099e6610_09223840[] __asm__("s_099e6610");
extern const char c099e6124_09223840[] __asm__("s_099e6124");
extern const char c099e614c_09223840[] __asm__("s_099e614c");
void v08094afc_09223840(int, int, int) __asm__("FUN_08094afc");
void v09223808_09223840(int, int) __asm__("FUN_09223808");
class F09223840 {
public:
    char m_p0[32];
    char * m_32;
    int m_36[60];
    int m_276;
    char m_p280[20];
    int m_300;
    char m_p304[16];
    int m_320;
    char m_p324[16];
    int m_340;
    char m_p344[16];
    int m_360;
    char m_p364[16];
    int m_380;
    char m_p384[16];
    int m_400;
    char m_p404[16];
    int m_420;
    char m_p424[16];
    int m_440;
    char m_p444[16];
    int m_460;
    char m_p464[16];
    int m_480;
    char m_p484[16];
    int m_500;
    void enter(int a1) __asm__("FUN_09223840");
};
void F09223840::enter(int a1)
{
    CHBTrace trace(&ti_09223840);
    trace.info(c099e6610_09223840, names_09223840[a1]);
    switch (a1) {
    case 4:
        (*(void (**)(char *))(*(char **)m_32 + 120))(m_32);
        break;
    case 7:
        (*(void (**)(char *))(*(char **)m_32 + 32))(m_32);
        break;
    case 8:
        (*(void (**)(char *))(*(char **)m_32 + 96))(m_32);
        break;
    case 9:
        (*(void (**)(char *))(*(char **)m_32 + 76))(m_32);
        break;
    case 11:
        (*(void (**)(char *))(*(char **)m_32 + 36))(m_32);
        break;
    case 12:
        (*(void (**)(char *))(*(char **)m_32 + 64))(m_32);
        break;
    case 14:
        (*(void (**)(char *))(*(char **)m_32 + 12))(m_32);
        v08094afc_09223840((int)((char *)this + 284), m_300, -1);
        v08094afc_09223840((int)((char *)this + 364), m_380, 1);
        break;
    case 15:
        (*(void (**)(char *))(*(char **)m_32 + 136))(m_32);
        v08094afc_09223840((int)((char *)this + 324), m_340, 1);
        break;
    case 16:
        (*(void (**)(char *))(*(char **)m_32 + 100))(m_32);
        v08094afc_09223840((int)((char *)this + 444), m_460, 1);
        break;
    case 19:
        (*(void (**)(char *))(*(char **)m_32 + 60))(m_32);
        break;
    case 20:
        (*(void (**)(char *))(*(char **)m_32 + 172))(m_32);
        v09223808_09223840((int)this, 12);
        break;
    case 23:
        (*(void (**)(char *))(*(char **)m_32 + 84))(m_32);
        v08094afc_09223840((int)((char *)this + 404), m_420, 1);
        break;
    case 24:
        (*(void (**)(char *))(*(char **)m_32 + 84))(m_32);
        v08094afc_09223840((int)((char *)this + 404), m_420, 1);
        break;
    case 25:
        (*(void (**)(char *))(*(char **)m_32 + 104))(m_32);
        break;
    case 26:
        (*(void (**)(char *))(*(char **)m_32 + 112))(m_32);
        v08094afc_09223840((int)((char *)this + 424), m_440, 1);
        break;
    case 27:
        (*(void (**)(char *))(*(char **)m_32 + 116))(m_32);
        v08094afc_09223840((int)((char *)this + 424), m_440, 1);
        break;
    case 28:
        (*(void (**)(char *))(*(char **)m_32 + 108))(m_32);
        v08094afc_09223840((int)((char *)this + 344), m_360, -1);
        break;
    case 29:
        (*(void (**)(char *))(*(char **)m_32 + 28))(m_32);
        break;
    case 30:
        v08094afc_09223840((int)((char *)this + 384), m_400, 1);
        break;
    case 31:
        v08094afc_09223840((int)((char *)this + 424), m_440, 1);
        break;
    case 32:
        (*(void (**)(char *))(*(char **)m_32 + 192))(m_32);
        break;
    case 35:
        (*(void (**)(char *, const int &))(*(char **)m_32 + 148))(m_32, 0);
        break;
    case 37:
        v09223808_09223840((int)this, 8);
        break;
    case 39:
        (*(void (**)(char *))(*(char **)m_32 + 124))(m_32);
        v08094afc_09223840((int)((char *)this + 304), m_320, 1);
        break;
    case 40:
        (*(void (**)(char *))(*(char **)m_32 + 92))(m_32);
        break;
    case 41:
        (*(void (**)(char *))(*(char **)m_32 + 20))(m_32);
        v08094afc_09223840((int)((char *)this + 484), m_500, 1);
        break;
    case 42:
        (*(void (**)(char *))(*(char **)m_32 + 68))(m_32);
        v08094afc_09223840((int)((char *)this + 484), m_500, 1);
        break;
    case 43:
        (*(void (**)(char *))(*(char **)m_32 + 8))(m_32);
        break;
    case 44:
        (*(void (**)(char *))(*(char **)m_32 + 24))(m_32);
        v08094afc_09223840((int)((char *)this + 484), m_500, 1);
        break;
    case 45:
        v08094afc_09223840((int)((char *)this + 384), m_400, 1);
        break;
    case 46:
        (*(void (**)(char *))(*(char **)m_32 + 160))(m_32);
        break;
    case 47:
        (*(void (**)(char *))(*(char **)m_32 + 164))(m_32);
        break;
    case 52:
        (*(void (**)(char *))(*(char **)m_32 + 188))(m_32);
        v08094afc_09223840((int)((char *)this + 484), m_500, 1);
        break;
    case 54:
        (*(void (**)(char *))(*(char **)m_32 + 88))(m_32);
        v08094afc_09223840((int)((char *)this + 464), m_480, 1);
        break;
    case 55:
        (*(void (**)(char *))(*(char **)m_32 + 40))(m_32);
        break;
    case 56:
        (*(void (**)(char *))(*(char **)m_32 + 80))(m_32);
        break;
    case 57:
        (*(void (**)(char *))(*(char **)m_32 + 88))(m_32);
        v09223808_09223840((int)this, 22);
        break;
    case 58:
        (*(void (**)(char *))(*(char **)m_32 + 52))(m_32);
        break;
    case 59:
        hbErrorMsg(5473, c099e6124_09223840, c099e614c_09223840);
        break;
    }
    if (m_36[a1] == 59)
        m_276 = a1;
    else
        enter(m_36[a1]);
}

