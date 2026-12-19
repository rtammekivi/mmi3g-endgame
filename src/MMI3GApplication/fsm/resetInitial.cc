/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 */
#include "CHBTrace.h"
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbErrorMsg(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");

extern const CHBTraceInfo ti_080e591c __asm__("d_09a6c968");
extern const char *const names_080e591c[] __asm__("d_093e5a0c");
extern const char c093e527c_080e591c[] __asm__("s_093e527c");
extern const char c093e5230_080e591c[] __asm__("s_093e5230");
extern const char c093e5254_080e591c[] __asm__("s_093e5254");
class F080e591c {
public:
    char m_p0[20];
    int m_20[13];
    void resetInitial(int a1) __asm__("FUN_080e591c");
};
void F080e591c::resetInitial(int a1)
{
    CHBTrace trace(&ti_080e591c);
    if (m_20[a1] != 12)
        resetInitial(m_20[a1]);
    trace.info(c093e527c_080e591c, names_080e591c[a1]);
    switch (a1) {
    case 0:
        m_20[a1] = 10;
        break;
    case 1:
        m_20[a1] = 2;
        break;
    case 3:
        m_20[a1] = 4;
        break;
    case 7:
        m_20[a1] = 8;
        break;
    case 12:
        hbErrorMsg(2124, c093e5230_080e591c, c093e5254_080e591c);
        break;
    }
    __asm__ volatile ("" : : "r"(a1));
}

extern const CHBTraceInfo ti_083168f4 __asm__("d_09cd8b80");
extern const char *const names_083168f4[] __asm__("d_09487914");
extern const char c09487768_083168f4[] __asm__("s_09487768");
extern const char c09487728_083168f4[] __asm__("s_09487728");
extern const char c0948773c_083168f4[] __asm__("s_0948773c");
class F083168f4 {
public:
    char m_p0[8];
    int m_8[12];
    void resetInitial(int a1) __asm__("FUN_083168f4");
};
void F083168f4::resetInitial(int a1)
{
    CHBTrace trace(&ti_083168f4);
    if (m_8[a1] != 11)
        resetInitial(m_8[a1]);
    trace.info(c09487768_083168f4, names_083168f4[a1]);
    switch (a1) {
    case 0:
        m_8[a1] = 1;
        break;
    case 11:
        hbErrorMsg(1057, c09487728_083168f4, c0948773c_083168f4);
        break;
    }
    __asm__ volatile ("" : : "r"(a1));
}

extern const CHBTraceInfo ti_0834ca78 __asm__("d_09cd8e64");
extern const char *const names_0834ca78[] __asm__("d_09490c04");
extern const char c094909e4_0834ca78[] __asm__("s_094909e4");
extern const char c094909a4_0834ca78[] __asm__("s_094909a4");
extern const char c094909b8_0834ca78[] __asm__("s_094909b8");
void v08094a38_0834ca78(int) __asm__("FUN_08094a38");
class F0834ca78 {
public:
    char m_p0[20];
    int m_20[6];
    void resetInitial(int a1) __asm__("FUN_0834ca78");
};
void F0834ca78::resetInitial(int a1)
{
    CHBTrace trace(&ti_0834ca78);
    if (m_20[a1] != 5)
        resetInitial(m_20[a1]);
    trace.info(c094909e4_0834ca78, names_0834ca78[a1]);
    switch (a1) {
    case 0:
        m_20[a1] = 1;
        break;
    case 1:
        v08094a38_0834ca78((int)((char *)this + 52));
        break;
    case 5:
        hbErrorMsg(845, c094909a4_0834ca78, c094909b8_0834ca78);
        break;
    }
    __asm__ volatile ("" : : "r"(a1));
}

extern const CHBTraceInfo ti_08351b98 __asm__("d_09cd8e98");
extern const char *const names_08351b98[] __asm__("d_09491bcc");
extern const char c0949168c_08351b98[] __asm__("s_0949168c");
extern const char c09491678_08351b98[] __asm__("s_09491678");
extern const char c094916a0_08351b98[] __asm__("s_094916a0");
void v08094a38_08351b98(int) __asm__("FUN_08094a38");
class F08351b98 {
public:
    char m_p0[36];
    int m_36[18];
    void resetInitial(int a1) __asm__("FUN_08351b98");
};
void F08351b98::resetInitial(int a1)
{
    CHBTrace trace(&ti_08351b98);
    if (m_36[a1] != 17)
        resetInitial(m_36[a1]);
    trace.info(c0949168c_08351b98, names_08351b98[a1]);
    switch (a1) {
    case 0:
        m_36[a1] = 1;
        break;
    case 2:
        m_36[a1] = 3;
        break;
    case 3:
        m_36[a1] = 4;
        break;
    case 8:
        v08094a38_08351b98((int)((char *)this + 116));
        break;
    case 17:
        hbErrorMsg(2149, c09491678_08351b98, c094916a0_08351b98);
        break;
    }
    __asm__ volatile ("" : : "r"(a1));
}

extern const CHBTraceInfo ti_083bd908 __asm__("d_09cd9a38");
extern const char *const names_083bd908[] __asm__("d_094f1650");
extern const char c094f144c_083bd908[] __asm__("s_094f144c");
extern const char c094f13fc_083bd908[] __asm__("s_094f13fc");
extern const char c094f1418_083bd908[] __asm__("s_094f1418");
class F083bd908 {
public:
    char m_p0[8];
    int m_8[6];
    void resetInitial(int a1) __asm__("FUN_083bd908");
};
void F083bd908::resetInitial(int a1)
{
    CHBTrace trace(&ti_083bd908);
    if (m_8[a1] != 5)
        resetInitial(m_8[a1]);
    trace.info(c094f144c_083bd908, names_083bd908[a1]);
    switch (a1) {
    case 0:
        m_8[a1] = 1;
        break;
    case 1:
        m_8[a1] = 2;
        break;
    case 2:
        m_8[a1] = 3;
        break;
    case 5:
        hbErrorMsg(544, c094f13fc_083bd908, c094f1418_083bd908);
        break;
    }
    __asm__ volatile ("" : : "r"(a1));
}

extern const CHBTraceInfo ti_083cb684 __asm__("d_09cd9e90");
extern const char *const names_083cb684[] __asm__("d_094f6600");
extern const char c094f63f8_083cb684[] __asm__("s_094f63f8");
extern const char c094f63b8_083cb684[] __asm__("s_094f63b8");
extern const char c094f63cc_083cb684[] __asm__("s_094f63cc");
class F083cb684 {
public:
    char m_p0[4];
    char * m_4;
    int m_8[11];
    void resetInitial(int a1) __asm__("FUN_083cb684");
};
void F083cb684::resetInitial(int a1)
{
    CHBTrace trace(&ti_083cb684);
    if (m_8[a1] != 10)
        resetInitial(m_8[a1]);
    trace.info(c094f63f8_083cb684, names_083cb684[a1]);
    switch (a1) {
    case 0:
        m_8[a1] = 9;
        break;
    case 1:
        m_8[a1] = 4;
        break;
    case 5:
        m_8[a1] = 6;
        break;
    case 7:
        (*(void (**)(char *))(*(char **)m_4 + 36))(m_4);
        break;
    case 10:
        hbErrorMsg(856, c094f63b8_083cb684, c094f63cc_083cb684);
        break;
    }
    __asm__ volatile ("" : : "r"(a1));
}

extern const CHBTraceInfo ti_083d4a28 __asm__("d_09cda0e4");
extern const char *const names_083d4a28[] __asm__("d_094f927c");
extern const char c094f8fe4_083d4a28[] __asm__("s_094f8fe4");
extern const char c094f8f88_083d4a28[] __asm__("s_094f8f88");
extern const char c094f8fb4_083d4a28[] __asm__("s_094f8fb4");
class F083d4a28 {
public:
    char m_p0[20];
    int m_20[11];
    void resetInitial(int a1) __asm__("FUN_083d4a28");
};
void F083d4a28::resetInitial(int a1)
{
    CHBTrace trace(&ti_083d4a28);
    if (m_20[a1] != 10)
        resetInitial(m_20[a1]);
    trace.info(c094f8fe4_083d4a28, names_083d4a28[a1]);
    switch (a1) {
    case 0:
        m_20[a1] = 1;
        break;
    case 10:
        hbErrorMsg(931, c094f8f88_083d4a28, c094f8fb4_083d4a28);
        break;
    }
    __asm__ volatile ("" : : "r"(a1));
}

extern const CHBTraceInfo ti_0841a27c __asm__("d_09cdb528");
extern const char *const names_0841a27c[] __asm__("d_0950d61c");
extern const char c0950ca18_0841a27c[] __asm__("s_0950ca18");
extern const char c0950c9d0_0841a27c[] __asm__("s_0950c9d0");
extern const char c0950c9e8_0841a27c[] __asm__("s_0950c9e8");
class F0841a27c {
public:
    char m_p0[4];
    char * m_4;
    int m_8[17];
    void resetInitial(int a1) __asm__("FUN_0841a27c");
};
void F0841a27c::resetInitial(int a1)
{
    CHBTrace trace(&ti_0841a27c);
    if (m_8[a1] != 16)
        resetInitial(m_8[a1]);
    trace.info(c0950ca18_0841a27c, names_0841a27c[a1]);
    switch (a1) {
    case 0:
        m_8[a1] = 1;
        break;
    case 1:
        m_8[a1] = 2;
        break;
    case 2:
        (*(void (**)(char *))(*(char **)m_4 + 356))(m_4);
        break;
    case 3:
        (*(void (**)(char *))(*(char **)m_4 + 360))(m_4);
        break;
    case 4:
        m_8[a1] = 5;
        break;
    case 5:
        (*(void (**)(char *))(*(char **)m_4 + 364))(m_4);
        break;
    case 6:
        m_8[a1] = 7;
        break;
    case 7:
        (*(void (**)(char *))(*(char **)m_4 + 376))(m_4);
        break;
    case 8:
        m_8[a1] = 9;
        break;
    case 9:
        (*(void (**)(char *))(*(char **)m_4 + 384))(m_4);
        break;
    case 10:
        m_8[a1] = 11;
        break;
    case 11:
        (*(void (**)(char *))(*(char **)m_4 + 392))(m_4);
        break;
    case 12:
        (*(void (**)(char *))(*(char **)m_4 + 388))(m_4);
        break;
    case 13:
        (*(void (**)(char *))(*(char **)m_4 + 380))(m_4);
        break;
    case 14:
        (*(void (**)(char *))(*(char **)m_4 + 368))(m_4);
        break;
    case 15:
        (*(void (**)(char *))(*(char **)m_4 + 372))(m_4);
        break;
    case 16:
        hbErrorMsg(5919, c0950c9d0_0841a27c, c0950c9e8_0841a27c);
        break;
    }
    __asm__ volatile ("" : : "r"(a1));
}

extern const CHBTraceInfo ti_085a1e0c __asm__("d_09ce1468");
extern const char *const names_085a1e0c[] __asm__("d_0957890c");
extern const char c0957860c_085a1e0c[] __asm__("s_0957860c");
extern const char c095785f4_085a1e0c[] __asm__("s_095785f4");
extern const char c09578620_085a1e0c[] __asm__("s_09578620");
void v08094a38_085a1e0c(int) __asm__("FUN_08094a38");
class F085a1e0c {
public:
    char m_p0[36];
    int m_36[15];
    void resetInitial(int a1) __asm__("FUN_085a1e0c");
};
void F085a1e0c::resetInitial(int a1)
{
    CHBTrace trace(&ti_085a1e0c);
    if (m_36[a1] != 14)
        resetInitial(m_36[a1]);
    trace.info(c0957860c_085a1e0c, names_085a1e0c[a1]);
    switch (a1) {
    case 0:
        m_36[a1] = 1;
        break;
    case 2:
        v08094a38_085a1e0c((int)((char *)this + 104));
        m_36[a1] = 3;
        break;
    case 8:
        v08094a38_085a1e0c((int)((char *)this + 104));
        m_36[a1] = 13;
        break;
    case 14:
        hbErrorMsg(888, c095785f4_085a1e0c, c09578620_085a1e0c);
        break;
    }
    __asm__ volatile ("" : : "r"(a1));
}

extern const CHBTraceInfo ti_085a3404 __asm__("d_09ce1484");
extern const char *const names_085a3404[] __asm__("d_09578db4");
extern const char c09578b64_085a3404[] __asm__("s_09578b64");
extern const char c09578b1c_085a3404[] __asm__("s_09578b1c");
extern const char c09578b34_085a3404[] __asm__("s_09578b34");
class F085a3404 {
public:
    char m_p0[8];
    int m_8[8];
    void resetInitial(int a1) __asm__("FUN_085a3404");
};
void F085a3404::resetInitial(int a1)
{
    CHBTrace trace(&ti_085a3404);
    if (m_8[a1] != 7)
        resetInitial(m_8[a1]);
    trace.info(c09578b64_085a3404, names_085a3404[a1]);
    switch (a1) {
    case 0:
        m_8[a1] = 1;
        break;
    case 7:
        hbErrorMsg(664, c09578b1c_085a3404, c09578b34_085a3404);
        break;
    }
    __asm__ volatile ("" : : "r"(a1));
}

extern const CHBTraceInfo ti_085a40b4 __asm__("d_09ce149c");
extern const char *const names_085a40b4[] __asm__("d_095799ec");
extern const char c095794c8_085a40b4[] __asm__("s_095794c8");
extern const char c095794dc_085a40b4[] __asm__("s_095794dc");
extern const char c095794ec_085a40b4[] __asm__("s_095794ec");
class F085a40b4 {
public:
    char m_p0[8];
    int m_8[55];
    void resetInitial(int a1) __asm__("FUN_085a40b4");
};
void F085a40b4::resetInitial(int a1)
{
    CHBTrace trace(&ti_085a40b4);
    if (m_8[a1] != 54)
        resetInitial(m_8[a1]);
    trace.info(c095794c8_085a40b4, names_085a40b4[a1]);
    switch (a1) {
    case 0:
        m_8[a1] = 1;
        break;
    case 1:
        m_8[a1] = 2;
        break;
    case 25:
        m_8[a1] = 27;
        break;
    case 54:
        hbErrorMsg(3448, c095794dc_085a40b4, c095794ec_085a40b4);
        break;
    }
    __asm__ volatile ("" : : "r"(a1));
}

extern const CHBTraceInfo ti_085a8abc __asm__("d_09ce14b4");
extern const char *const names_085a8abc[] __asm__("d_09579f14");
extern const char c09579cf4_085a8abc[] __asm__("s_09579cf4");
extern const char c09579cb4_085a8abc[] __asm__("s_09579cb4");
extern const char c09579cc8_085a8abc[] __asm__("s_09579cc8");
class F085a8abc {
public:
    char m_p0[8];
    int m_8[9];
    void resetInitial(int a1) __asm__("FUN_085a8abc");
};
void F085a8abc::resetInitial(int a1)
{
    CHBTrace trace(&ti_085a8abc);
    if (m_8[a1] != 8)
        resetInitial(m_8[a1]);
    trace.info(c09579cf4_085a8abc, names_085a8abc[a1]);
    switch (a1) {
    case 0:
        m_8[a1] = 1;
        break;
    case 1:
        m_8[a1] = 2;
        break;
    case 8:
        hbErrorMsg(685, c09579cb4_085a8abc, c09579cc8_085a8abc);
        break;
    }
    __asm__ volatile ("" : : "r"(a1));
}

extern const CHBTraceInfo ti_085a97c0 __asm__("d_09ce14cc");
extern const char *const names_085a97c0[] __asm__("d_0957a29c");
extern const char c0957a08c_085a97c0[] __asm__("s_0957a08c");
extern const char c0957a05c_085a97c0[] __asm__("s_0957a05c");
extern const char c0957a068_085a97c0[] __asm__("s_0957a068");
class F085a97c0 {
public:
    char m_p0[8];
    int m_8[8];
    void resetInitial(int a1) __asm__("FUN_085a97c0");
};
void F085a97c0::resetInitial(int a1)
{
    CHBTrace trace(&ti_085a97c0);
    if (m_8[a1] != 7)
        resetInitial(m_8[a1]);
    trace.info(c0957a08c_085a97c0, names_085a97c0[a1]);
    switch (a1) {
    case 0:
        m_8[a1] = 1;
        break;
    case 2:
        m_8[a1] = 3;
        break;
    case 7:
        hbErrorMsg(585, c0957a05c_085a97c0, c0957a068_085a97c0);
        break;
    }
    __asm__ volatile ("" : : "r"(a1));
}

extern const CHBTraceInfo ti_085aa58c __asm__("d_09ce14e4");
extern const char *const names_085aa58c[] __asm__("d_0957a7a8");
extern const char c0957a4c4_085aa58c[] __asm__("s_0957a4c4");
extern const char c0957a48c_085aa58c[] __asm__("s_0957a48c");
extern const char c0957a49c_085aa58c[] __asm__("s_0957a49c");
class F085aa58c {
public:
    char m_p0[8];
    int m_8[12];
    void resetInitial(int a1) __asm__("FUN_085aa58c");
};
void F085aa58c::resetInitial(int a1)
{
    CHBTrace trace(&ti_085aa58c);
    if (m_8[a1] != 11)
        resetInitial(m_8[a1]);
    trace.info(c0957a4c4_085aa58c, names_085aa58c[a1]);
    switch (a1) {
    case 0:
        m_8[a1] = 1;
        break;
    case 1:
        m_8[a1] = 2;
        break;
    case 11:
        hbErrorMsg(1000, c0957a48c_085aa58c, c0957a49c_085aa58c);
        break;
    }
    __asm__ volatile ("" : : "r"(a1));
}

extern const CHBTraceInfo ti_088ebd1c __asm__("d_09d026c4");
extern const char *const names_088ebd1c[] __asm__("d_096b0ee8");
extern const char c096b0b1c_088ebd1c[] __asm__("s_096b0b1c");
extern const char c096b0b0c_088ebd1c[] __asm__("s_096b0b0c");
extern const char c096b0b30_088ebd1c[] __asm__("s_096b0b30");
class F088ebd1c {
public:
    char m_p0[32];
    char * m_32;
    int m_36[34];
    void resetInitial(int a1) __asm__("FUN_088ebd1c");
};
void F088ebd1c::resetInitial(int a1)
{
    CHBTrace trace(&ti_088ebd1c);
    if (m_36[a1] != 33)
        resetInitial(m_36[a1]);
    trace.info(c096b0b1c_088ebd1c, names_088ebd1c[a1]);
    switch (a1) {
    case 0:
        m_36[a1] = 1;
        break;
    case 1:
        m_36[a1] = 2;
        break;
    case 3:
        m_36[a1] = 4;
        break;
    case 8:
        m_36[a1] = 9;
        break;
    case 20:
        m_36[a1] = 24;
        break;
    case 25:
        (*(void (**)(char *))(*(char **)m_32 + 156))(m_32);
        break;
    case 26:
        m_36[a1] = 27;
        break;
    case 33:
        hbErrorMsg(4641, c096b0b0c_088ebd1c, c096b0b30_088ebd1c);
        break;
    }
}

extern const CHBTraceInfo ti_08976534 __asm__("d_09d05fcc");
extern const char *const names_08976534[] __asm__("d_096f2fec");
extern const char c096f2944_08976534[] __asm__("s_096f2944");
extern const char c096f2930_08976534[] __asm__("s_096f2930");
extern const char c096f2958_08976534[] __asm__("s_096f2958");
void v08094a38_08976534(int) __asm__("FUN_08094a38");
class F08976534 {
public:
    char m_p0[36];
    int m_36[54];
    void resetInitial(int a1) __asm__("FUN_08976534");
};
void F08976534::resetInitial(int a1)
{
    CHBTrace trace(&ti_08976534);
    if (m_36[a1] != 53)
        resetInitial(m_36[a1]);
    trace.info(c096f2944_08976534, names_08976534[a1]);
    switch (a1) {
    case 0:
        m_36[a1] = 50;
        break;
    case 1:
        m_36[a1] = 2;
        break;
    case 3:
        m_36[a1] = 4;
        break;
    case 4:
        m_36[a1] = 5;
        break;
    case 8:
        v08094a38_08976534((int)((char *)this + 260));
        m_36[a1] = 9;
        break;
    case 10:
        m_36[a1] = 16;
        break;
    case 19:
        m_36[a1] = 20;
        break;
    case 23:
        m_36[a1] = 24;
        break;
    case 28:
        m_36[a1] = 29;
        break;
    case 35:
        m_36[a1] = 36;
        break;
    case 39:
        m_36[a1] = 43;
        break;
    case 45:
        m_36[a1] = 46;
        break;
    case 50:
        m_36[a1] = 51;
        break;
    case 53:
        hbErrorMsg(3183, c096f2930_08976534, c096f2958_08976534);
        break;
    }
    __asm__ volatile ("" : : "r"(a1));
}

extern const CHBTraceInfo ti_0921852c __asm__("d_09d834b8");
extern const char *const names_0921852c[] __asm__("d_099e4328");
extern const char c099e3df4_0921852c[] __asm__("s_099e3df4");
extern const char c099e3d98_0921852c[] __asm__("s_099e3d98");
extern const char c099e3dc4_0921852c[] __asm__("s_099e3dc4");
class F0921852c {
public:
    char m_p0[16];
    char * m_16;
    int m_20[16];
    void resetInitial(int a1) __asm__("FUN_0921852c");
};
void F0921852c::resetInitial(int a1)
{
    CHBTrace trace(&ti_0921852c);
    if (m_20[a1] != 15)
        resetInitial(m_20[a1]);
    trace.info(c099e3df4_0921852c, names_0921852c[a1]);
    switch (a1) {
    case 0:
        m_20[a1] = 1;
        break;
    case 1:
        (*(void (**)(char *, const int &))(*(char **)m_16 + 20))(m_16, 1);
        break;
    case 2:
        m_20[a1] = 3;
        break;
    case 4:
        (*(void (**)(char *))(*(char **)m_16 + 32))(m_16);
        break;
    case 5:
        (*(void (**)(char *))(*(char **)m_16 + 40))(m_16);
        break;
    case 6:
        (*(void (**)(char *))(*(char **)m_16 + 64))(m_16);
        break;
    case 8:
        (*(void (**)(char *))(*(char **)m_16 + 56))(m_16);
        m_20[a1] = 9;
        break;
    case 12:
        (*(void (**)(char *))(*(char **)m_16 + 72))(m_16);
        break;
    case 13:
        (*(void (**)(char *))(*(char **)m_16 + 48))(m_16);
        break;
    case 14:
        (*(void (**)(char *))(*(char **)m_16 + 80))(m_16);
        break;
    case 15:
        hbErrorMsg(1471, c099e3d98_0921852c, c099e3dc4_0921852c);
        break;
    }
    __asm__ volatile ("" : : "r"(a1));
}

extern const CHBTraceInfo ti_0921aab4 __asm__("d_09d834d4");
extern const char *const names_0921aab4[] __asm__("d_099e4dd4");
extern const char c099e4704_0921aab4[] __asm__("s_099e4704");
extern const char c099e46b0_0921aab4[] __asm__("s_099e46b0");
extern const char c099e46d8_0921aab4[] __asm__("s_099e46d8");
void v08094a38_0921aab4(int) __asm__("FUN_08094a38");
class F0921aab4 {
public:
    char m_p0[32];
    char * m_32;
    int m_36[18];
    void resetInitial(int a1) __asm__("FUN_0921aab4");
};
void F0921aab4::resetInitial(int a1)
{
    CHBTrace trace(&ti_0921aab4);
    if (m_36[a1] != 17)
        resetInitial(m_36[a1]);
    trace.info(c099e4704_0921aab4, names_0921aab4[a1]);
    switch (a1) {
    case 0:
        m_36[a1] = 1;
        break;
    case 1:
        m_36[a1] = 2;
        break;
    case 2:
        (*(void (**)(char *, const int &))(*(char **)m_32 + 40))(m_32, 1);
        break;
    case 3:
        (*(void (**)(char *))(*(char **)m_32 + 92))(m_32);
        m_36[a1] = 4;
        break;
    case 5:
        (*(void (**)(char *))(*(char **)m_32 + 32))(m_32);
        m_36[a1] = 6;
        break;
    case 6:
        (*(void (**)(char *))(*(char **)m_32 + 64))(m_32);
        break;
    case 9:
        (*(void (**)(char *))(*(char **)m_32 + 52))(m_32);
        break;
    case 10:
        v08094a38_0921aab4((int)((char *)this + 136));
        break;
    case 11:
        (*(void (**)(char *))(*(char **)m_32 + 108))(m_32);
        break;
    case 12:
        v08094a38_0921aab4((int)((char *)this + 156));
        break;
    case 13:
        v08094a38_0921aab4((int)((char *)this + 116));
        break;
    case 14:
        (*(void (**)(char *))(*(char **)m_32 + 88))(m_32);
        break;
    case 16:
        (*(void (**)(char *))(*(char **)m_32 + 104))(m_32);
        break;
    case 17:
        hbErrorMsg(1935, c099e46b0_0921aab4, c099e46d8_0921aab4);
        break;
    }
    __asm__ volatile ("" : : "r"(a1));
}

extern const CHBTraceInfo ti_0921d5b8 __asm__("d_09d834f0");
extern const char *const names_0921d5b8[] __asm__("d_099e5928");
extern const char c099e5268_0921d5b8[] __asm__("s_099e5268");
extern const char c099e5248_0921d5b8[] __asm__("s_099e5248");
extern const char c099e527c_0921d5b8[] __asm__("s_099e527c");
void v08094a38_0921d5b8(int) __asm__("FUN_08094a38");
class F0921d5b8 {
public:
    char m_p0[32];
    char * m_32;
    int m_36[32];
    void resetInitial(int a1) __asm__("FUN_0921d5b8");
};
void F0921d5b8::resetInitial(int a1)
{
    CHBTrace trace(&ti_0921d5b8);
    if (m_36[a1] != 31)
        resetInitial(m_36[a1]);
    trace.info(c099e5268_0921d5b8, names_0921d5b8[a1]);
    switch (a1) {
    case 0:
        m_36[a1] = 29;
        break;
    case 1:
        m_36[a1] = 28;
        break;
    case 3:
        v08094a38_0921d5b8((int)((char *)this + 172));
        break;
    case 5:
        (*(void (**)(char *))(*(char **)m_32 + 52))(m_32);
        v08094a38_0921d5b8((int)((char *)this + 172));
        break;
    case 6:
        v08094a38_0921d5b8((int)((char *)this + 172));
        break;
    case 7:
        v08094a38_0921d5b8((int)((char *)this + 172));
        break;
    case 10:
        (*(void (**)(char *))(*(char **)m_32 + 76))(m_32);
        v08094a38_0921d5b8((int)((char *)this + 172));
        break;
    case 11:
        v08094a38_0921d5b8((int)((char *)this + 172));
        break;
    case 12:
        m_36[a1] = 13;
        break;
    case 17:
        (*(void (**)(char *))(*(char **)m_32 + 76))(m_32);
        v08094a38_0921d5b8((int)((char *)this + 172));
        break;
    case 20:
        v08094a38_0921d5b8((int)((char *)this + 172));
        break;
    case 23:
        v08094a38_0921d5b8((int)((char *)this + 172));
        break;
    case 25:
        v08094a38_0921d5b8((int)((char *)this + 172));
        break;
    case 31:
        hbErrorMsg(3251, c099e5248_0921d5b8, c099e527c_0921d5b8);
        break;
    }
    __asm__ volatile ("" : : "r"(a1));
}

