/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CHBTraceInfo t090f61dc __asm__("d_09d7f8b8");
extern const char file090f61dc[] __asm__("d_099be644");
extern const char fmt090f61dc_0[] __asm__("d_099bf030");
extern const char fmt090f61dc_1[] __asm__("d_099bf058");
extern const char fmt090f61dc_2[] __asm__("d_099bf084");
extern const char fmt090f61dc_3[] __asm__("d_099bf0ac");
extern const char fmt090f61dc_4[] __asm__("d_099bf0d4");
extern const char fmt090f61dc_5[] __asm__("d_099bf0f8");
extern const char fmt090f61dc_6[] __asm__("d_099bf120");
extern const char fmt090f61dc_7[] __asm__("d_099bf14c");
extern const char fmt090f61dc_8[] __asm__("d_099bf178");
extern const char fmt090f61dc_9[] __asm__("d_099bf1a4");
extern const char fmt090f61dc_10[] __asm__("d_099bf1d0");
struct V090f61dc { int m_0; };
struct H090f61dc {
    short m_0;
    short m_code;
    char m_pad_4[4];
    int m_8;
    int m_12;
    V090f61dc m_16;
    V090f61dc m_20;
    V090f61dc m_24;
    V090f61dc m_28;
    V090f61dc m_32;
    V090f61dc m_36;
    int m_40;
    V090f61dc m_44;
    V090f61dc m_48;
    V090f61dc m_52;
    unsigned char m_56;
    char m_pad_57[3];
    V090f61dc m_60;
    V090f61dc m_64;
    int m_68;
};
struct R090f61dc { char m_0[20]; H090f61dc m_head; };
struct T090f61dc {
    int c0(const int &, int) __asm__("FUN_091a81f8");
    int c1(const int &, int) __asm__("FUN_091a8248");
    int c2(const int &, const V090f61dc &, const V090f61dc &, const V090f61dc &) __asm__("FUN_091a8298");
    int c3(const int &, const V090f61dc &, const V090f61dc &, const V090f61dc &) __asm__("FUN_091a831c");
    int c4(const int &, int) __asm__("FUN_091a83a0");
    int c5(const int &, const V090f61dc &, const V090f61dc &) __asm__("FUN_091a83f0");
    int c6(const int &, const V090f61dc &) __asm__("FUN_091a8454");
    int c7(const int &, unsigned char) __asm__("FUN_091a84b8");
    int c8(const int &, const V090f61dc &) __asm__("FUN_091a8510");
    int c9(const int &, const V090f61dc &) __asm__("FUN_091a8568");
    int c10(const int &, int) __asm__("FUN_091a85c0");
};
struct C090f61dc {
    int check(const H090f61dc &h) __asm__("FUN_086fd83c");
    const char *name() __asm__("FUN_086fcfd8");
    void f(const R090f61dc &p) __asm__("FUN_090f61dc");
    char m_cpad_0[148];
    int m_c148;
    char m_cpad_152[28];
    T090f61dc *m_stub;
};
void C090f61dc::f(const R090f61dc &p)
{
    CHBTrace trace(&t090f61dc);
    const H090f61dc &h = p.m_head;
    if (check(h))
        return;
    if (p.m_head.m_code == 1000) {
        trace.info(fmt090f61dc_0, name());
        if (!m_stub)
            hbAssertFailed(1223, file090f61dc);
        m_stub->c0(m_c148, h.m_8);
    } else if (p.m_head.m_code == 1001) {
        trace.info(fmt090f61dc_1, name());
        if (!m_stub)
            hbAssertFailed(1231, file090f61dc);
        m_stub->c1(m_c148, h.m_12);
    } else if (p.m_head.m_code == 1002) {
        trace.info(fmt090f61dc_2, name());
        if (!m_stub)
            hbAssertFailed(1239, file090f61dc);
        m_stub->c2(m_c148, p.m_head.m_16, p.m_head.m_20, p.m_head.m_24);
    } else if (p.m_head.m_code == 1003) {
        trace.info(fmt090f61dc_3, name());
        if (!m_stub)
            hbAssertFailed(1247, file090f61dc);
        m_stub->c3(m_c148, p.m_head.m_28, p.m_head.m_32, p.m_head.m_36);
    } else if (p.m_head.m_code == 1004) {
        trace.info(fmt090f61dc_4, name());
        if (!m_stub)
            hbAssertFailed(1255, file090f61dc);
        m_stub->c4(m_c148, h.m_40);
    } else if (p.m_head.m_code == 1005) {
        trace.info(fmt090f61dc_5, name());
        if (!m_stub)
            hbAssertFailed(1263, file090f61dc);
        m_stub->c5(m_c148, p.m_head.m_44, p.m_head.m_48);
    } else if (p.m_head.m_code == 1006) {
        trace.info(fmt090f61dc_6, name());
        if (!m_stub)
            hbAssertFailed(1271, file090f61dc);
        m_stub->c6(m_c148, p.m_head.m_52);
    } else if (p.m_head.m_code == 1007) {
        trace.info(fmt090f61dc_7, name());
        if (!m_stub)
            hbAssertFailed(1279, file090f61dc);
        m_stub->c7(m_c148, h.m_56);
    } else if (p.m_head.m_code == 1008) {
        trace.info(fmt090f61dc_8, name());
        if (!m_stub)
            hbAssertFailed(1287, file090f61dc);
        m_stub->c8(m_c148, h.m_60);
    } else if (h.m_code == 1009) {
        trace.info(fmt090f61dc_9, name());
        if (!m_stub)
            hbAssertFailed(1295, file090f61dc);
        m_stub->c9(m_c148, h.m_64);
    } else if (h.m_code == 1010) {
        trace.info(fmt090f61dc_10, name());
        if (!m_stub)
            hbAssertFailed(1303, file090f61dc);
        m_stub->c10(m_c148, h.m_68);
    }
}

extern const CHBTraceInfo t090f05a8 __asm__("d_09d7f778");
extern const char file090f05a8[] __asm__("d_099bbe34");
extern const char fmt090f05a8_0[] __asm__("d_099bcb54");
extern const char fmt090f05a8_1[] __asm__("d_099bcb80");
extern const char fmt090f05a8_2[] __asm__("d_099bcbac");
extern const char fmt090f05a8_3[] __asm__("d_099bcbdc");
extern const char fmt090f05a8_4[] __asm__("d_099bcc00");
extern const char fmt090f05a8_5[] __asm__("d_099bcc24");
extern const char fmt090f05a8_6[] __asm__("d_099bcc50");
extern const char fmt090f05a8_7[] __asm__("d_099bcc7c");
extern const char fmt090f05a8_8[] __asm__("d_099bcca8");
extern const char fmt090f05a8_9[] __asm__("d_099bccd8");
extern const char fmt090f05a8_10[] __asm__("d_099bcd04");
extern const char fmt090f05a8_11[] __asm__("d_099bcd2c");
struct V090f05a8 { int m_0; };
struct H090f05a8 {
    short m_0;
    short m_code;
    char m_pad_4[4];
    int m_8;
    char m_pad_12[4];
    int m_16;
    V090f05a8 m_20;
    char m_pad_24[4];
    V090f05a8 m_28;
    V090f05a8 m_32;
    char m_pad_36[12];
    int m_48;
    int m_52;
    int m_56;
    int m_60;
    int m_64;
    int m_68;
    int m_72;
};
struct R090f05a8 { char m_0[20]; H090f05a8 m_head; };
struct T090f05a8 {
    int c0(const int &, int) __asm__("FUN_091a02c8");
    int c1(const int &) __asm__("FUN_091a0318");
    int c2(const int &, int) __asm__("FUN_091a0360");
    int c3(const int &, const V090f05a8 &) __asm__("FUN_091a03b0");
    int c4(const int &) __asm__("FUN_091a0414");
    int c5(const int &, const V090f05a8 &) __asm__("FUN_091a045c");
    int c6(const int &, const V090f05a8 &) __asm__("FUN_091a0818");
    void c7(int, int, int) __asm__("FUN_091a04c0");
    void c8(int) __asm__("FUN_091a0508");
    int c9(const int &, int, int, int) __asm__("FUN_091a0540");
    int c10(const int &) __asm__("FUN_091a05a4");
    void c11() __asm__("FUN_091a05ec");
};
struct C090f05a8 {
    int check(const H090f05a8 &h) __asm__("FUN_086fd83c");
    const char *name() __asm__("FUN_086fcfd8");
    void f(const R090f05a8 &p) __asm__("FUN_090f05a8");
    char m_cpad_0[148];
    int m_c148;
    char m_cpad_152[28];
    T090f05a8 *m_stub;
};
void C090f05a8::f(const R090f05a8 &p)
{
    CHBTrace trace(&t090f05a8);
    const H090f05a8 &h = p.m_head;
    if (check(h))
        return;
    if (p.m_head.m_code == 1000) {
        trace.info(fmt090f05a8_0, name());
        if (!m_stub)
            hbAssertFailed(812, file090f05a8);
        m_stub->c0(m_c148, h.m_8);
    } else if (p.m_head.m_code == 1001) {
        trace.info(fmt090f05a8_1, name());
        if (!m_stub)
            hbAssertFailed(820, file090f05a8);
        m_stub->c1(m_c148);
    } else if (p.m_head.m_code == 1002) {
        trace.info(fmt090f05a8_2, name());
        if (!m_stub)
            hbAssertFailed(828, file090f05a8);
        m_stub->c2(m_c148, h.m_16);
    } else if (p.m_head.m_code == 1003) {
        trace.info(fmt090f05a8_3, name());
        if (!m_stub)
            hbAssertFailed(836, file090f05a8);
        m_stub->c3(m_c148, p.m_head.m_20);
    } else if (p.m_head.m_code == 1004) {
        trace.info(fmt090f05a8_4, name());
        if (!m_stub)
            hbAssertFailed(844, file090f05a8);
        m_stub->c4(m_c148);
    } else if (p.m_head.m_code == 1005) {
        trace.info(fmt090f05a8_5, name());
        if (!m_stub)
            hbAssertFailed(852, file090f05a8);
        m_stub->c5(m_c148, p.m_head.m_28);
    } else if (p.m_head.m_code == 1006) {
        trace.info(fmt090f05a8_6, name());
        if (!m_stub)
            hbAssertFailed(860, file090f05a8);
        m_stub->c6(m_c148, p.m_head.m_32);
    } else if (p.m_head.m_code == 1007) {
        trace.info(fmt090f05a8_7, name());
        if (!m_stub)
            hbAssertFailed(868, file090f05a8);
        m_stub->c7(h.m_48, h.m_52, h.m_56);
    } else if (p.m_head.m_code == 1008) {
        trace.info(fmt090f05a8_8, name());
        if (!m_stub)
            hbAssertFailed(876, file090f05a8);
        m_stub->c8(h.m_60);
    } else if (h.m_code == 1009) {
        trace.info(fmt090f05a8_9, name());
        if (!m_stub)
            hbAssertFailed(884, file090f05a8);
        m_stub->c9(m_c148, h.m_64, h.m_68, h.m_72);
    } else if (h.m_code == 1010) {
        trace.info(fmt090f05a8_10, name());
        if (!m_stub)
            hbAssertFailed(892, file090f05a8);
        m_stub->c10(m_c148);
    } else if (h.m_code == 1011) {
        trace.info(fmt090f05a8_11, name());
        if (!m_stub)
            hbAssertFailed(900, file090f05a8);
        m_stub->c11();
    }
}

extern const CHBTraceInfo t0910234c __asm__("d_09d7fb38");
extern const char file0910234c[] __asm__("d_099c3844");
extern const char fmt0910234c_0[] __asm__("d_099c4384");
extern const char fmt0910234c_1[] __asm__("d_099c43ac");
extern const char fmt0910234c_2[] __asm__("d_099c43d4");
extern const char fmt0910234c_3[] __asm__("d_099c43f8");
extern const char fmt0910234c_4[] __asm__("d_099c4420");
extern const char fmt0910234c_5[] __asm__("d_099c4448");
extern const char fmt0910234c_6[] __asm__("d_099c446c");
extern const char fmt0910234c_7[] __asm__("d_099c4490");
extern const char fmt0910234c_8[] __asm__("d_099c44b8");
extern const char fmt0910234c_9[] __asm__("d_099c44ec");
extern const char fmt0910234c_10[] __asm__("d_099c4514");
extern const char fmt0910234c_11[] __asm__("d_099c4540");
extern const char fmt0910234c_12[] __asm__("d_099c456c");
extern const char fmt0910234c_13[] __asm__("d_099c4598");
extern const char fmt0910234c_14[] __asm__("d_099c45c0");
extern const char fmt0910234c_15[] __asm__("d_099c45ec");
struct V0910234c { int m_0; };
struct H0910234c {
    short m_0;
    short m_code;
    char m_pad_4[4];
    V0910234c m_8;
    char m_pad_12[1];
    unsigned char m_13;
    char m_pad_14[3];
    unsigned char m_17;
    char m_pad_18[5];
    unsigned char m_23;
    char m_pad_24[2];
    unsigned short m_26;
};
struct R0910234c { char m_0[20]; H0910234c m_head; };
struct T0910234c {
    void c0(const V0910234c &) __asm__("FUN_08720d4c");
    int c1(const int &) __asm__("FUN_08720d80");
    void c2(unsigned char) __asm__("FUN_08720dc8");
    int c3(const int &) __asm__("FUN_08720e00");
    int c4(const int &) __asm__("FUN_08720e48");
    int c5(const int &) __asm__("FUN_08720e90");
    void c6(unsigned char) __asm__("FUN_08720ed8");
    int c7(const int &) __asm__("FUN_08720f10");
    int c8(const int &) __asm__("FUN_08720f58");
    int c9(const int &) __asm__("FUN_08720fa0");
    int c10(const int &) __asm__("FUN_08720fe8");
    int c11(const int &) __asm__("FUN_08721030");
    int c12(const int &, unsigned char) __asm__("FUN_08721078");
    int c13(const int &) __asm__("FUN_087210d0");
    int c14(const int &, unsigned short) __asm__("FUN_08721118");
    int c15(const int &) __asm__("FUN_08721170");
};
struct C0910234c {
    int check(const H0910234c &h) __asm__("FUN_086fd83c");
    const char *name() __asm__("FUN_086fcfd8");
    void f(const R0910234c &p) __asm__("FUN_0910234c");
    char m_cpad_0[148];
    int m_c148;
    char m_cpad_152[28];
    T0910234c *m_stub;
};
void C0910234c::f(const R0910234c &p)
{
    CHBTrace trace(&t0910234c);
    const H0910234c &h = p.m_head;
    if (check(h))
        return;
    if (p.m_head.m_code == 1000) {
        trace.info(fmt0910234c_0, name());
        if (!m_stub)
            hbAssertFailed(594, file0910234c);
        m_stub->c0(p.m_head.m_8);
    } else if (p.m_head.m_code == 1001) {
        trace.info(fmt0910234c_1, name());
        if (!m_stub)
            hbAssertFailed(602, file0910234c);
        m_stub->c1(m_c148);
    } else if (p.m_head.m_code == 1002) {
        trace.info(fmt0910234c_2, name());
        if (!m_stub)
            hbAssertFailed(610, file0910234c);
        m_stub->c2(p.m_head.m_13);
    } else if (p.m_head.m_code == 1003) {
        trace.info(fmt0910234c_3, name());
        if (!m_stub)
            hbAssertFailed(618, file0910234c);
        m_stub->c3(m_c148);
    } else if (p.m_head.m_code == 1004) {
        trace.info(fmt0910234c_4, name());
        if (!m_stub)
            hbAssertFailed(626, file0910234c);
        m_stub->c4(m_c148);
    } else if (p.m_head.m_code == 1005) {
        trace.info(fmt0910234c_5, name());
        if (!m_stub)
            hbAssertFailed(634, file0910234c);
        m_stub->c5(m_c148);
    } else if (p.m_head.m_code == 1006) {
        trace.info(fmt0910234c_6, name());
        if (!m_stub)
            hbAssertFailed(642, file0910234c);
        m_stub->c6(p.m_head.m_17);
    } else if (p.m_head.m_code == 1007) {
        trace.info(fmt0910234c_7, name());
        if (!m_stub)
            hbAssertFailed(650, file0910234c);
        m_stub->c7(m_c148);
    } else if (p.m_head.m_code == 1008) {
        trace.info(fmt0910234c_8, name());
        if (!m_stub)
            hbAssertFailed(658, file0910234c);
        m_stub->c8(m_c148);
    } else if (h.m_code == 1009) {
        trace.info(fmt0910234c_9, name());
        if (!m_stub)
            hbAssertFailed(666, file0910234c);
        m_stub->c9(m_c148);
    } else if (h.m_code == 1010) {
        trace.info(fmt0910234c_10, name());
        if (!m_stub)
            hbAssertFailed(674, file0910234c);
        m_stub->c10(m_c148);
    } else if (h.m_code == 1011) {
        trace.info(fmt0910234c_11, name());
        if (!m_stub)
            hbAssertFailed(682, file0910234c);
        m_stub->c11(m_c148);
    } else if (h.m_code == 1012) {
        trace.info(fmt0910234c_12, name());
        if (!m_stub)
            hbAssertFailed(690, file0910234c);
        m_stub->c12(m_c148, h.m_23);
    } else if (h.m_code == 1013) {
        trace.info(fmt0910234c_13, name());
        if (!m_stub)
            hbAssertFailed(698, file0910234c);
        m_stub->c13(m_c148);
    } else if (h.m_code == 1014) {
        trace.info(fmt0910234c_14, name());
        if (!m_stub)
            hbAssertFailed(706, file0910234c);
        m_stub->c14(m_c148, h.m_26);
    } else if (h.m_code == 1015) {
        trace.info(fmt0910234c_15, name());
        if (!m_stub)
            hbAssertFailed(714, file0910234c);
        m_stub->c15(m_c148);
    }
}

extern const CHBTraceInfo t09096d70 __asm__("d_09d7e7d8");
extern const char file09096d70[] __asm__("d_09993ca8");
extern const char fmt09096d70_0[] __asm__("d_09994b98");
extern const char fmt09096d70_1[] __asm__("d_09994bc4");
extern const char fmt09096d70_2[] __asm__("d_09994bf0");
extern const char fmt09096d70_3[] __asm__("d_09994c20");
extern const char fmt09096d70_4[] __asm__("d_09994c4c");
extern const char fmt09096d70_5[] __asm__("d_09994c74");
extern const char fmt09096d70_6[] __asm__("d_09994c98");
extern const char fmt09096d70_7[] __asm__("d_09994cc0");
extern const char fmt09096d70_8[] __asm__("d_09994cec");
extern const char fmt09096d70_9[] __asm__("d_09994d1c");
extern const char fmt09096d70_10[] __asm__("d_09994d4c");
extern const char fmt09096d70_11[] __asm__("d_09994d74");
extern const char fmt09096d70_12[] __asm__("d_09994da0");
extern const char fmt09096d70_13[] __asm__("d_09994dcc");
extern const char fmt09096d70_14[] __asm__("d_09994e00");
extern const char fmt09096d70_15[] __asm__("d_09994e38");
struct V09096d70 { int m_0; };
struct H09096d70 {
    short m_0;
    short m_code;
    char m_pad_4[4];
    V09096d70 m_8;
    V09096d70 m_12;
    V09096d70 m_16;
    V09096d70 m_20;
    V09096d70 m_24;
    V09096d70 m_28;
    V09096d70 m_32;
    int m_36;
    int m_40;
    V09096d70 m_44;
    char m_pad_48[4];
    V09096d70 m_52;
    V09096d70 m_56;
    V09096d70 m_60;
    V09096d70 m_64;
    V09096d70 m_68;
    V09096d70 m_72;
    V09096d70 m_76;
    char m_pad_80[4];
    V09096d70 m_84;
    V09096d70 m_88;
    int m_92;
    int m_96;
};
struct R09096d70 { char m_0[20]; H09096d70 m_head; };
struct T09096d70 {
    void c0(const V09096d70 &) __asm__("FUN_09135ec4");
    int c1(const int &, const V09096d70 &, const V09096d70 &) __asm__("FUN_09135ef8");
    int c2(const int &, const V09096d70 &) __asm__("FUN_09135f70");
    int c3(const int &, const V09096d70 &, const V09096d70 &) __asm__("FUN_09135fd4");
    int c4(const int &, const V09096d70 &) __asm__("FUN_0913604c");
    int c5(const int &, int, int, const V09096d70 &) __asm__("FUN_091360b0");
    int c6(const int &) __asm__("FUN_09136114");
    int c7(const int &, const V09096d70 &, const V09096d70 &, const V09096d70 &, const V09096d70 &) __asm__("FUN_0913615c");
    int c8(const int &, const V09096d70 &) __asm__("FUN_091361e8");
    void c9(const V09096d70 &) __asm__("FUN_0913624c");
    int c10(const int &, const V09096d70 &) __asm__("FUN_09136290");
    int c11(const int &) __asm__("FUN_091362e8");
    int c12(const int &) __asm__("FUN_09136330");
    int c13(const int &) __asm__("FUN_09136378");
    int c14(const int &, const V09096d70 &, const V09096d70 &, int) __asm__("FUN_091363c0");
    int c15(const int &, int) __asm__("FUN_0913643c");
};
struct C09096d70 {
    int check(const H09096d70 &h) __asm__("FUN_086fd83c");
    const char *name() __asm__("FUN_086fcfd8");
    void f(const R09096d70 &p) __asm__("FUN_09096d70");
    char m_cpad_0[148];
    int m_c148;
    char m_cpad_152[28];
    T09096d70 *m_stub;
};
void C09096d70::f(const R09096d70 &p)
{
    CHBTrace trace(&t09096d70);
    const H09096d70 &h = p.m_head;
    if (check(h))
        return;
    if (p.m_head.m_code == 1000) {
        trace.info(fmt09096d70_0, name());
        if (!m_stub)
            hbAssertFailed(1271, file09096d70);
        m_stub->c0(p.m_head.m_8);
    } else if (p.m_head.m_code == 1001) {
        trace.info(fmt09096d70_1, name());
        if (!m_stub)
            hbAssertFailed(1279, file09096d70);
        m_stub->c1(m_c148, p.m_head.m_12, p.m_head.m_16);
    } else if (p.m_head.m_code == 1002) {
        trace.info(fmt09096d70_2, name());
        if (!m_stub)
            hbAssertFailed(1287, file09096d70);
        m_stub->c2(m_c148, p.m_head.m_20);
    } else if (p.m_head.m_code == 1003) {
        trace.info(fmt09096d70_3, name());
        if (!m_stub)
            hbAssertFailed(1295, file09096d70);
        m_stub->c3(m_c148, p.m_head.m_24, p.m_head.m_28);
    } else if (p.m_head.m_code == 1004) {
        trace.info(fmt09096d70_4, name());
        if (!m_stub)
            hbAssertFailed(1303, file09096d70);
        m_stub->c4(m_c148, p.m_head.m_32);
    } else if (p.m_head.m_code == 1005) {
        trace.info(fmt09096d70_5, name());
        if (!m_stub)
            hbAssertFailed(1311, file09096d70);
        m_stub->c5(m_c148, h.m_36, h.m_40, p.m_head.m_44);
    } else if (p.m_head.m_code == 1006) {
        trace.info(fmt09096d70_6, name());
        if (!m_stub)
            hbAssertFailed(1319, file09096d70);
        m_stub->c6(m_c148);
    } else if (p.m_head.m_code == 1007) {
        trace.info(fmt09096d70_7, name());
        if (!m_stub)
            hbAssertFailed(1327, file09096d70);
        m_stub->c7(m_c148, h.m_52, h.m_56, h.m_60, h.m_64);
    } else if (p.m_head.m_code == 1008) {
        trace.info(fmt09096d70_8, name());
        if (!m_stub)
            hbAssertFailed(1335, file09096d70);
        m_stub->c8(m_c148, h.m_68);
    } else if (h.m_code == 1009) {
        trace.info(fmt09096d70_9, name());
        if (!m_stub)
            hbAssertFailed(1343, file09096d70);
        m_stub->c9(h.m_72);
    } else if (h.m_code == 1010) {
        trace.info(fmt09096d70_10, name());
        if (!m_stub)
            hbAssertFailed(1351, file09096d70);
        m_stub->c10(m_c148, h.m_76);
    } else if (h.m_code == 1011) {
        trace.info(fmt09096d70_11, name());
        if (!m_stub)
            hbAssertFailed(1359, file09096d70);
        m_stub->c11(m_c148);
    } else if (h.m_code == 1012) {
        trace.info(fmt09096d70_12, name());
        if (!m_stub)
            hbAssertFailed(1367, file09096d70);
        m_stub->c12(m_c148);
    } else if (h.m_code == 1013) {
        trace.info(fmt09096d70_13, name());
        if (!m_stub)
            hbAssertFailed(1375, file09096d70);
        m_stub->c13(m_c148);
    } else if (h.m_code == 1014) {
        trace.info(fmt09096d70_14, name());
        if (!m_stub)
            hbAssertFailed(1383, file09096d70);
        m_stub->c14(m_c148, h.m_84, h.m_88, h.m_92);
    } else if (h.m_code == 1015) {
        trace.info(fmt09096d70_15, name());
        if (!m_stub)
            hbAssertFailed(1391, file09096d70);
        m_stub->c15(m_c148, h.m_96);
    }
}

extern const CHBTraceInfo t090c9ab8 __asm__("d_09d7f138");
extern const char file090c9ab8[] __asm__("d_099ac0d4");
extern const char fmt090c9ab8_0[] __asm__("d_099acb04");
extern const char fmt090c9ab8_1[] __asm__("d_099acb30");
extern const char fmt090c9ab8_2[] __asm__("d_099acb64");
extern const char fmt090c9ab8_3[] __asm__("d_099acb90");
extern const char fmt090c9ab8_4[] __asm__("d_099acbbc");
extern const char fmt090c9ab8_5[] __asm__("d_099acbe8");
extern const char fmt090c9ab8_6[] __asm__("d_099acc20");
extern const char fmt090c9ab8_7[] __asm__("d_099acc60");
extern const char fmt090c9ab8_8[] __asm__("d_099acca4");
extern const char fmt090c9ab8_9[] __asm__("d_099acce0");
extern const char fmt090c9ab8_10[] __asm__("d_099acd1c");
extern const char fmt090c9ab8_11[] __asm__("d_099acd58");
extern const char fmt090c9ab8_12[] __asm__("d_099acd94");
extern const char fmt090c9ab8_13[] __asm__("d_099acdd0");
extern const char fmt090c9ab8_14[] __asm__("d_099acdf8");
extern const char fmt090c9ab8_15[] __asm__("d_099ace20");
extern const char fmt090c9ab8_16[] __asm__("d_099ace44");
struct V090c9ab8 { int m_0; };
struct H090c9ab8 {
    short m_0;
    short m_code;
    char m_pad_4[4];
    V090c9ab8 m_8;
    unsigned char m_12;
    unsigned char m_13;
    unsigned char m_14;
    unsigned char m_15;
    int m_16;
    int m_20;
    int m_24;
    int m_28;
    int m_32;
    int m_36;
    int m_40;
    int m_44;
    int m_48;
    int m_52;
    V090c9ab8 m_56;
    int m_60;
    int m_64;
    unsigned char m_68;
    unsigned char m_69;
    unsigned char m_70;
    unsigned char m_71;
    unsigned char m_72;
    unsigned char m_73;
    unsigned char m_74;
    unsigned char m_75;
    V090c9ab8 m_76;
    int m_80;
    V090c9ab8 m_84;
    unsigned short m_88;
    unsigned short m_90;
};
struct R090c9ab8 { char m_0[20]; H090c9ab8 m_head; };
struct T090c9ab8 {
    void c0(const V090c9ab8 &) __asm__("FUN_0917e438");
    void c1(unsigned char, unsigned char, unsigned char, unsigned char, int) __asm__("FUN_0917e47c");
    void c2(int, int, int) __asm__("FUN_0917e4e8");
    void c3(int, int, int, int, int, int, const V090c9ab8 &) __asm__("FUN_0917e530");
    void c4(int, int) __asm__("FUN_0917e598");
    void c5(unsigned char) __asm__("FUN_0917e5d8");
    void c6(unsigned char) __asm__("FUN_0917e610");
    void c7(unsigned char) __asm__("FUN_0917e648");
    void c8(unsigned char) __asm__("FUN_0917e680");
    void c9(unsigned char) __asm__("FUN_0917e6b8");
    void c10(unsigned char) __asm__("FUN_0917e6f0");
    void c11(unsigned char) __asm__("FUN_0917e728");
    void c12(unsigned char) __asm__("FUN_0917e760");
    void c13(const V090c9ab8 &) __asm__("FUN_0917e798");
    void c14(int, const V090c9ab8 &) __asm__("FUN_0917e7d0");
    void c15(unsigned short) __asm__("FUN_0917e810");
    void c16(unsigned short) __asm__("FUN_0917e84c");
};
struct C090c9ab8 {
    int check(const H090c9ab8 &h) __asm__("FUN_086fd83c");
    const char *name() __asm__("FUN_086fcfd8");
    void f(const R090c9ab8 &p) __asm__("FUN_090c9ab8");
    char m_cpad_0[180];
    T090c9ab8 *m_stub;
};
void C090c9ab8::f(const R090c9ab8 &p)
{
    CHBTrace trace(&t090c9ab8);
    const H090c9ab8 &h = p.m_head;
    if (check(h))
        return;
    if (p.m_head.m_code == 1000) {
        trace.info(fmt090c9ab8_0, name());
        if (!m_stub)
            hbAssertFailed(506, file090c9ab8);
        m_stub->c0(h.m_8);
    } else if (p.m_head.m_code == 1001) {
        trace.info(fmt090c9ab8_1, name());
        if (!m_stub)
            hbAssertFailed(514, file090c9ab8);
        m_stub->c1(h.m_12, h.m_13, h.m_14, h.m_15, h.m_16);
    } else if (p.m_head.m_code == 1002) {
        trace.info(fmt090c9ab8_2, name());
        if (!m_stub)
            hbAssertFailed(522, file090c9ab8);
        m_stub->c2(h.m_20, h.m_24, h.m_28);
    } else if (p.m_head.m_code == 1003) {
        trace.info(fmt090c9ab8_3, name());
        if (!m_stub)
            hbAssertFailed(530, file090c9ab8);
        m_stub->c3(h.m_32, h.m_36, h.m_40, h.m_44, h.m_48, h.m_52, h.m_56);
    } else if (p.m_head.m_code == 1004) {
        trace.info(fmt090c9ab8_4, name());
        if (!m_stub)
            hbAssertFailed(538, file090c9ab8);
        m_stub->c4(h.m_60, h.m_64);
    } else if (p.m_head.m_code == 1005) {
        trace.info(fmt090c9ab8_5, name());
        if (!m_stub)
            hbAssertFailed(546, file090c9ab8);
        m_stub->c5(h.m_68);
    } else if (p.m_head.m_code == 1006) {
        trace.info(fmt090c9ab8_6, name());
        if (!m_stub)
            hbAssertFailed(554, file090c9ab8);
        m_stub->c6(h.m_69);
    } else if (p.m_head.m_code == 1007) {
        trace.info(fmt090c9ab8_7, name());
        if (!m_stub)
            hbAssertFailed(562, file090c9ab8);
        m_stub->c7(h.m_70);
    } else if (p.m_head.m_code == 1008) {
        trace.info(fmt090c9ab8_8, name());
        if (!m_stub)
            hbAssertFailed(570, file090c9ab8);
        m_stub->c8(h.m_71);
    } else if (h.m_code == 1009) {
        trace.info(fmt090c9ab8_9, name());
        if (!m_stub)
            hbAssertFailed(578, file090c9ab8);
        m_stub->c9(h.m_72);
    } else if (h.m_code == 1010) {
        trace.info(fmt090c9ab8_10, name());
        if (!m_stub)
            hbAssertFailed(586, file090c9ab8);
        m_stub->c10(h.m_73);
    } else if (h.m_code == 1011) {
        trace.info(fmt090c9ab8_11, name());
        if (!m_stub)
            hbAssertFailed(594, file090c9ab8);
        m_stub->c11(h.m_74);
    } else if (h.m_code == 1012) {
        trace.info(fmt090c9ab8_12, name());
        if (!m_stub)
            hbAssertFailed(602, file090c9ab8);
        m_stub->c12(h.m_75);
    } else if (h.m_code == 1013) {
        trace.info(fmt090c9ab8_13, name());
        if (!m_stub)
            hbAssertFailed(610, file090c9ab8);
        m_stub->c13(h.m_76);
    } else if (h.m_code == 1014) {
        trace.info(fmt090c9ab8_14, name());
        if (!m_stub)
            hbAssertFailed(618, file090c9ab8);
        m_stub->c14(h.m_80, h.m_84);
    } else if (h.m_code == 1015) {
        trace.info(fmt090c9ab8_15, name());
        if (!m_stub)
            hbAssertFailed(626, file090c9ab8);
        m_stub->c15(h.m_88);
    } else if (h.m_code == 1016) {
        trace.info(fmt090c9ab8_16, name());
        if (!m_stub)
            hbAssertFailed(634, file090c9ab8);
        m_stub->c16(h.m_90);
    }
}

extern const CHBTraceInfo t090b5908 __asm__("d_09d7ecd8");
extern const char file090b5908[] __asm__("d_099a2774");
extern const char fmt090b5908_0[] __asm__("d_099a348c");
extern const char fmt090b5908_1[] __asm__("d_099a34c0");
extern const char fmt090b5908_2[] __asm__("d_099a34e8");
extern const char fmt090b5908_3[] __asm__("d_099a3518");
extern const char fmt090b5908_4[] __asm__("d_099a3548");
extern const char fmt090b5908_5[] __asm__("d_099a3574");
extern const char fmt090b5908_6[] __asm__("d_099a35a0");
extern const char fmt090b5908_7[] __asm__("d_099a35cc");
extern const char fmt090b5908_8[] __asm__("d_099a35fc");
extern const char fmt090b5908_9[] __asm__("d_099a3620");
extern const char fmt090b5908_10[] __asm__("d_099a3648");
extern const char fmt090b5908_11[] __asm__("d_099a3674");
extern const char fmt090b5908_12[] __asm__("d_099a369c");
extern const char fmt090b5908_13[] __asm__("d_099a36c4");
struct V090b5908 { int m_0; };
struct H090b5908 {
    short m_0;
    short m_code;
    char m_pad_4[4];
    V090b5908 m_8;
    int m_12;
    int m_16;
    int m_20;
    int m_24;
    int m_28;
    V090b5908 m_32;
    int m_36;
    V090b5908 m_40;
    V090b5908 m_44;
    V090b5908 m_48;
    int m_52;
    V090b5908 m_56;
    V090b5908 m_60;
    V090b5908 m_64;
    int m_68;
};
struct R090b5908 { char m_0[20]; H090b5908 m_head; };
struct T090b5908 {
    void c0(const V090b5908 &) __asm__("FUN_0915e328");
    void c1(int) __asm__("FUN_0915e35c");
    void c2(int) __asm__("FUN_0915e390");
    void c3(int) __asm__("FUN_0915e3c8");
    void c4(int) __asm__("FUN_0915e400");
    void c5(int) __asm__("FUN_0915e438");
    void c6(const V090b5908 &) __asm__("FUN_0915e470");
    void c7(int) __asm__("FUN_0915e4a8");
    void c8(const V090b5908 &) __asm__("FUN_0915e4e0");
    void c9(const V090b5908 &) __asm__("FUN_0915e518");
    void c10(const V090b5908 &, int) __asm__("FUN_0915e550");
    void c11(const V090b5908 &) __asm__("FUN_0915e590");
    void c12(const V090b5908 &) __asm__("FUN_0915e5c8");
    void c13(const V090b5908 &, int) __asm__("FUN_0915e600");
};
struct C090b5908 {
    int check(const H090b5908 &h) __asm__("FUN_086fd83c");
    const char *name() __asm__("FUN_086fcfd8");
    void f(const R090b5908 &p) __asm__("FUN_090b5908");
    char m_cpad_0[180];
    T090b5908 *m_stub;
};
void C090b5908::f(const R090b5908 &p)
{
    CHBTrace trace(&t090b5908);
    const H090b5908 &h = p.m_head;
    if (check(h))
        return;
    if (p.m_head.m_code == 1000) {
        trace.info(fmt090b5908_0, name());
        if (!m_stub)
            hbAssertFailed(957, file090b5908);
        m_stub->c0(p.m_head.m_8);
    } else if (p.m_head.m_code == 1001) {
        trace.info(fmt090b5908_1, name());
        if (!m_stub)
            hbAssertFailed(965, file090b5908);
        m_stub->c1(h.m_12);
    } else if (p.m_head.m_code == 1002) {
        trace.info(fmt090b5908_2, name());
        if (!m_stub)
            hbAssertFailed(973, file090b5908);
        m_stub->c2(h.m_16);
    } else if (p.m_head.m_code == 1003) {
        trace.info(fmt090b5908_3, name());
        if (!m_stub)
            hbAssertFailed(981, file090b5908);
        m_stub->c3(h.m_20);
    } else if (p.m_head.m_code == 1004) {
        trace.info(fmt090b5908_4, name());
        if (!m_stub)
            hbAssertFailed(989, file090b5908);
        m_stub->c4(h.m_24);
    } else if (p.m_head.m_code == 1005) {
        trace.info(fmt090b5908_5, name());
        if (!m_stub)
            hbAssertFailed(997, file090b5908);
        m_stub->c5(h.m_28);
    } else if (p.m_head.m_code == 1006) {
        trace.info(fmt090b5908_6, name());
        if (!m_stub)
            hbAssertFailed(1005, file090b5908);
        m_stub->c6(p.m_head.m_32);
    } else if (p.m_head.m_code == 1007) {
        trace.info(fmt090b5908_7, name());
        if (!m_stub)
            hbAssertFailed(1013, file090b5908);
        m_stub->c7(h.m_36);
    } else if (p.m_head.m_code == 1008) {
        trace.info(fmt090b5908_8, name());
        if (!m_stub)
            hbAssertFailed(1021, file090b5908);
        m_stub->c8(h.m_40);
    } else if (h.m_code == 1009) {
        trace.info(fmt090b5908_9, name());
        if (!m_stub)
            hbAssertFailed(1029, file090b5908);
        m_stub->c9(h.m_44);
    } else if (h.m_code == 1010) {
        trace.info(fmt090b5908_10, name());
        if (!m_stub)
            hbAssertFailed(1037, file090b5908);
        m_stub->c10(h.m_48, h.m_52);
    } else if (h.m_code == 1011) {
        trace.info(fmt090b5908_11, name());
        if (!m_stub)
            hbAssertFailed(1045, file090b5908);
        m_stub->c11(h.m_56);
    } else if (h.m_code == 1012) {
        trace.info(fmt090b5908_12, name());
        if (!m_stub)
            hbAssertFailed(1053, file090b5908);
        m_stub->c12(h.m_60);
    } else if (h.m_code == 1013) {
        trace.info(fmt090b5908_13, name());
        if (!m_stub)
            hbAssertFailed(1061, file090b5908);
        m_stub->c13(h.m_64, h.m_68);
    }
}

extern const CHBTraceInfo t090c6c64 __asm__("d_09d7f098");
extern const char file090c6c64[] __asm__("d_099aab64");
extern const char fmt090c6c64_0[] __asm__("d_099ab6c0");
extern const char fmt090c6c64_1[] __asm__("d_099ab6ec");
extern const char fmt090c6c64_2[] __asm__("d_099ab714");
extern const char fmt090c6c64_3[] __asm__("d_099ab73c");
extern const char fmt090c6c64_4[] __asm__("d_099ab764");
extern const char fmt090c6c64_5[] __asm__("d_099ab78c");
extern const char fmt090c6c64_6[] __asm__("d_099ab7b4");
extern const char fmt090c6c64_7[] __asm__("d_099ab7e0");
extern const char fmt090c6c64_8[] __asm__("d_099ab808");
extern const char fmt090c6c64_9[] __asm__("d_099ab830");
extern const char fmt090c6c64_10[] __asm__("d_099ab860");
extern const char fmt090c6c64_11[] __asm__("d_099ab88c");
extern const char fmt090c6c64_12[] __asm__("d_099ab8bc");
extern const char fmt090c6c64_13[] __asm__("d_099ab8e4");
extern const char fmt090c6c64_14[] __asm__("d_099ab90c");
extern const char fmt090c6c64_15[] __asm__("d_099ab934");
extern const char fmt090c6c64_16[] __asm__("d_099ab95c");
extern const char fmt090c6c64_17[] __asm__("d_099ab980");
extern const char fmt090c6c64_18[] __asm__("d_099ab9a4");
extern const char fmt090c6c64_19[] __asm__("d_099ab9c8");
struct V090c6c64 { int m_0; };
struct H090c6c64 {
    short m_0;
    short m_code;
    char m_pad_4[4];
    V090c6c64 m_8;
    char m_pad_12[28];
    int m_40;
    int m_44;
    V090c6c64 m_48;
    int m_52;
    int m_56;
    V090c6c64 m_60;
    int m_64;
    int m_68;
    int m_72;
    V090c6c64 m_76;
    int m_80;
    int m_84;
    int m_88;
    V090c6c64 m_92;
    int m_96;
    V090c6c64 m_100;
    int m_104;
    int m_108;
    int m_112;
    V090c6c64 m_116;
    int m_120;
    int m_124;
    int m_128;
    V090c6c64 m_132;
    int m_136;
    V090c6c64 m_140;
    V090c6c64 m_144;
    int m_148;
    V090c6c64 m_152;
    V090c6c64 m_156;
    int m_160;
    V090c6c64 m_164;
    V090c6c64 m_168;
    int m_172;
    V090c6c64 m_176;
};
struct R090c6c64 { char m_0[20]; H090c6c64 m_head; };
struct T090c6c64 {
    void c0(const V090c6c64 &) __asm__("FUN_0917be14");
    void c1(int, int) __asm__("FUN_0917b4dc");
    void c2(const V090c6c64 &, int, int) __asm__("FUN_0917b51c");
    void c3(const V090c6c64 &, int, int, int) __asm__("FUN_0917b564");
    void c4(const V090c6c64 &, int, int, int) __asm__("FUN_0917b5b0");
    int c5(const int &, const V090c6c64 &) __asm__("FUN_0917b5fc");
    void c6(int, const V090c6c64 &) __asm__("FUN_0917b654");
    void c7(int) __asm__("FUN_0917b6a4");
    void c8(int) __asm__("FUN_0917b6dc");
    void c9(int, const V090c6c64 &) __asm__("FUN_0917b714");
    int c10(const int &, int) __asm__("FUN_0917b758");
    void c11(int, int) __asm__("FUN_0917b7ac");
    void c12(const V090c6c64 &, int) __asm__("FUN_0917b7ec");
    int c13(const int &, const V090c6c64 &) __asm__("FUN_0917b830");
    void c14(const V090c6c64 &, int) __asm__("FUN_0917b888");
    int c15(const int &, const V090c6c64 &) __asm__("FUN_0917b8cc");
    void c16(const V090c6c64 &, int) __asm__("FUN_0917b924");
    int c17(const int &, const V090c6c64 &) __asm__("FUN_0917b968");
    void c18(const V090c6c64 &, int) __asm__("FUN_0917b9c0");
    int c19(const int &, const V090c6c64 &) __asm__("FUN_0917ba04");
};
struct C090c6c64 {
    int check(const H090c6c64 &h) __asm__("FUN_086fd83c");
    const char *name() __asm__("FUN_086fcfd8");
    void f(const R090c6c64 &p) __asm__("FUN_090c6c64");
    char m_cpad_0[148];
    int m_c148;
    char m_cpad_152[28];
    T090c6c64 *m_stub;
};
void C090c6c64::f(const R090c6c64 &p)
{
    CHBTrace trace(&t090c6c64);
    const H090c6c64 &h = p.m_head;
    if (check(h))
        return;
    if (p.m_head.m_code == 1000) {
        trace.info(fmt090c6c64_0, name());
        if (!m_stub)
            hbAssertFailed(663, file090c6c64);
        m_stub->c0(h.m_8);
    } else if (h.m_code == 1001) {
        trace.info(fmt090c6c64_1, name());
        if (!m_stub)
            hbAssertFailed(671, file090c6c64);
        m_stub->c1(h.m_40, h.m_44);
    } else if (h.m_code == 1002) {
        trace.info(fmt090c6c64_2, name());
        if (!m_stub)
            hbAssertFailed(679, file090c6c64);
        m_stub->c2(h.m_48, h.m_52, h.m_56);
    } else if (h.m_code == 1003) {
        trace.info(fmt090c6c64_3, name());
        if (!m_stub)
            hbAssertFailed(687, file090c6c64);
        m_stub->c3(h.m_60, h.m_64, h.m_68, h.m_72);
    } else if (h.m_code == 1004) {
        trace.info(fmt090c6c64_4, name());
        if (!m_stub)
            hbAssertFailed(695, file090c6c64);
        m_stub->c4(h.m_76, h.m_80, h.m_84, h.m_88);
    } else if (h.m_code == 1005) {
        trace.info(fmt090c6c64_5, name());
        if (!m_stub)
            hbAssertFailed(703, file090c6c64);
        m_stub->c5(m_c148, h.m_92);
    } else if (h.m_code == 1006) {
        trace.info(fmt090c6c64_6, name());
        if (!m_stub)
            hbAssertFailed(711, file090c6c64);
        m_stub->c6(h.m_96, h.m_100);
    } else if (h.m_code == 1007) {
        trace.info(fmt090c6c64_7, name());
        if (!m_stub)
            hbAssertFailed(719, file090c6c64);
        m_stub->c7(h.m_104);
    } else if (h.m_code == 1008) {
        trace.info(fmt090c6c64_8, name());
        if (!m_stub)
            hbAssertFailed(727, file090c6c64);
        m_stub->c8(h.m_108);
    } else if (h.m_code == 1009) {
        trace.info(fmt090c6c64_9, name());
        if (!m_stub)
            hbAssertFailed(735, file090c6c64);
        m_stub->c9(h.m_112, h.m_116);
    } else if (h.m_code == 1010) {
        trace.info(fmt090c6c64_10, name());
        if (!m_stub)
            hbAssertFailed(743, file090c6c64);
        m_stub->c10(m_c148, h.m_120);
    } else if (h.m_code == 1011) {
        trace.info(fmt090c6c64_11, name());
        if (!m_stub)
            hbAssertFailed(751, file090c6c64);
        m_stub->c11(h.m_124, h.m_128);
    } else if (h.m_code == 1012) {
        trace.info(fmt090c6c64_12, name());
        if (!m_stub)
            hbAssertFailed(759, file090c6c64);
        m_stub->c12(h.m_132, h.m_136);
    } else if (h.m_code == 1013) {
        trace.info(fmt090c6c64_13, name());
        if (!m_stub)
            hbAssertFailed(767, file090c6c64);
        m_stub->c13(m_c148, h.m_140);
    } else if (h.m_code == 1014) {
        trace.info(fmt090c6c64_14, name());
        if (!m_stub)
            hbAssertFailed(775, file090c6c64);
        m_stub->c14(h.m_144, h.m_148);
    } else if (h.m_code == 1015) {
        trace.info(fmt090c6c64_15, name());
        if (!m_stub)
            hbAssertFailed(783, file090c6c64);
        m_stub->c15(m_c148, h.m_152);
    } else if (h.m_code == 1016) {
        trace.info(fmt090c6c64_16, name());
        if (!m_stub)
            hbAssertFailed(791, file090c6c64);
        m_stub->c16(h.m_156, h.m_160);
    } else if (h.m_code == 1017) {
        trace.info(fmt090c6c64_17, name());
        if (!m_stub)
            hbAssertFailed(799, file090c6c64);
        m_stub->c17(m_c148, h.m_164);
    } else if (h.m_code == 1018) {
        trace.info(fmt090c6c64_18, name());
        if (!m_stub)
            hbAssertFailed(807, file090c6c64);
        m_stub->c18(h.m_168, h.m_172);
    } else if (h.m_code == 1019) {
        trace.info(fmt090c6c64_19, name());
        if (!m_stub)
            hbAssertFailed(815, file090c6c64);
        m_stub->c19(m_c148, h.m_176);
    }
}

extern const CHBTraceInfo t0910f350 __asm__("d_09d7fdb8");
extern const char file0910f350[] __asm__("d_099c8f24");
extern const char fmt0910f350_0[] __asm__("d_099ca2e8");
extern const char fmt0910f350_1[] __asm__("d_099ca318");
extern const char fmt0910f350_2[] __asm__("d_099ca34c");
extern const char fmt0910f350_3[] __asm__("d_099ca374");
extern const char fmt0910f350_4[] __asm__("d_099ca3a4");
extern const char fmt0910f350_5[] __asm__("d_099ca3cc");
extern const char fmt0910f350_6[] __asm__("d_099ca3f4");
extern const char fmt0910f350_7[] __asm__("d_099ca41c");
extern const char fmt0910f350_8[] __asm__("d_099ca448");
extern const char fmt0910f350_9[] __asm__("d_099ca474");
extern const char fmt0910f350_10[] __asm__("d_099ca498");
extern const char fmt0910f350_11[] __asm__("d_099ca4bc");
extern const char fmt0910f350_12[] __asm__("d_099ca4e0");
extern const char fmt0910f350_13[] __asm__("d_099ca504");
extern const char fmt0910f350_14[] __asm__("d_099ca52c");
extern const char fmt0910f350_15[] __asm__("d_099ca554");
extern const char fmt0910f350_16[] __asm__("d_099ca580");
extern const char fmt0910f350_17[] __asm__("d_099ca5b4");
extern const char fmt0910f350_18[] __asm__("d_099ca5dc");
extern const char fmt0910f350_19[] __asm__("d_099ca604");
extern const char fmt0910f350_20[] __asm__("d_099ca62c");
extern const char fmt0910f350_21[] __asm__("d_099ca64c");
extern const char fmt0910f350_22[] __asm__("d_099ca670");
extern const char fmt0910f350_23[] __asm__("d_099ca69c");
extern const char fmt0910f350_24[] __asm__("d_099ca6c8");
extern const char fmt0910f350_25[] __asm__("d_099ca6ec");
struct V0910f350 { int m_0; };
struct H0910f350 {
    short m_0;
    short m_code;
    char m_pad_4[4];
    V0910f350 m_8;
    V0910f350 m_12;
    char m_pad_16[4];
    V0910f350 m_20;
    V0910f350 m_24;
    V0910f350 m_28;
    int m_32;
    V0910f350 m_36;
    V0910f350 m_40;
    char m_pad_44[2];
    unsigned char m_46;
    char m_pad_47[1];
    V0910f350 m_48;
    V0910f350 m_52;
    V0910f350 m_56;
    V0910f350 m_60;
    V0910f350 m_64;
    V0910f350 m_68;
    V0910f350 m_72;
    V0910f350 m_76;
    char m_pad_80[4];
    V0910f350 m_84;
    unsigned char m_88;
    char m_pad_89[3];
    V0910f350 m_92;
    char m_pad_96[24];
    V0910f350 m_120;
    char m_pad_124[24];
    V0910f350 m_148;
    V0910f350 m_152;
    char m_pad_156[4];
    V0910f350 m_160;
    int m_164;
};
struct R0910f350 { char m_0[20]; H0910f350 m_head; };
struct T0910f350 {
    int c0(const int &, const V0910f350 &, const V0910f350 &) __asm__("FUN_087319f8");
    int c1(const int &) __asm__("FUN_08731a6c");
    int c2(const int &) __asm__("FUN_08731ab4");
    int c3(const int &) __asm__("FUN_08731afc");
    int c4(const int &, const V0910f350 &, const V0910f350 &) __asm__("FUN_08731b44");
    int c5(const int &, const V0910f350 &) __asm__("FUN_08731bbc");
    int c6(const int &, int) __asm__("FUN_08731c14");
    void c7(const V0910f350 &) __asm__("FUN_08731c68");
    void c8(const V0910f350 &) __asm__("FUN_08731ca0");
    int c9(const int &) __asm__("FUN_08731cd8");
    int c10(const int &) __asm__("FUN_08731d20");
    int c11(const int &, unsigned char) __asm__("FUN_08731d68");
    void c12(const V0910f350 &) __asm__("FUN_08731dc0");
    int c13(const int &, const V0910f350 &, const V0910f350 &, const V0910f350 &) __asm__("FUN_08731e04");
    int c14(const int &, const V0910f350 &, const V0910f350 &, const V0910f350 &) __asm__("FUN_08731e80");
    void c15(const V0910f350 &) __asm__("FUN_08731efc");
    int c16(const int &) __asm__("FUN_08731f34");
    void c17(const V0910f350 &, unsigned char) __asm__("FUN_08731f7c");
    void c18(const V0910f350 &) __asm__("FUN_08732c48");
    void c19(const V0910f350 &) __asm__("FUN_08732ddc");
    void c20(const V0910f350 &) __asm__("FUN_08731fc0");
    int c21(const int &, const V0910f350 &) __asm__("FUN_08731ff8");
    int c22(const int &) __asm__("FUN_08732050");
    int c23(const int &) __asm__("FUN_08732098");
    void c24(const V0910f350 &) __asm__("FUN_087320e0");
    void c25(int) __asm__("FUN_08732128");
};
struct C0910f350 {
    int check(const H0910f350 &h) __asm__("FUN_086fd83c");
    const char *name() __asm__("FUN_086fcfd8");
    void f(const R0910f350 &p) __asm__("FUN_0910f350");
    char m_cpad_0[148];
    int m_c148;
    char m_cpad_152[28];
    T0910f350 *m_stub;
};
void C0910f350::f(const R0910f350 &p)
{
    CHBTrace trace(&t0910f350);
    const H0910f350 &h = p.m_head;
    if (check(h))
        return;
    if (p.m_head.m_code == 1000) {
        trace.info(fmt0910f350_0, name());
        if (!m_stub)
            hbAssertFailed(2148, file0910f350);
        m_stub->c0(m_c148, p.m_head.m_8, p.m_head.m_12);
    } else if (h.m_code == 1001) {
        trace.info(fmt0910f350_1, name());
        if (!m_stub)
            hbAssertFailed(2156, file0910f350);
        m_stub->c1(m_c148);
    } else if (h.m_code == 1002) {
        trace.info(fmt0910f350_2, name());
        if (!m_stub)
            hbAssertFailed(2164, file0910f350);
        m_stub->c2(m_c148);
    } else if (h.m_code == 1003) {
        trace.info(fmt0910f350_3, name());
        if (!m_stub)
            hbAssertFailed(2172, file0910f350);
        m_stub->c3(m_c148);
    } else if (h.m_code == 1004) {
        trace.info(fmt0910f350_4, name());
        if (!m_stub)
            hbAssertFailed(2180, file0910f350);
        m_stub->c4(m_c148, p.m_head.m_20, p.m_head.m_24);
    } else if (h.m_code == 1005) {
        trace.info(fmt0910f350_5, name());
        if (!m_stub)
            hbAssertFailed(2188, file0910f350);
        m_stub->c5(m_c148, p.m_head.m_28);
    } else if (h.m_code == 1006) {
        trace.info(fmt0910f350_6, name());
        if (!m_stub)
            hbAssertFailed(2196, file0910f350);
        m_stub->c6(m_c148, h.m_32);
    } else if (h.m_code == 1007) {
        trace.info(fmt0910f350_7, name());
        if (!m_stub)
            hbAssertFailed(2204, file0910f350);
        m_stub->c7(h.m_36);
    } else if (h.m_code == 1008) {
        trace.info(fmt0910f350_8, name());
        if (!m_stub)
            hbAssertFailed(2212, file0910f350);
        m_stub->c8(h.m_40);
    } else if (h.m_code == 1009) {
        trace.info(fmt0910f350_9, name());
        if (!m_stub)
            hbAssertFailed(2220, file0910f350);
        m_stub->c9(m_c148);
    } else if (h.m_code == 1010) {
        trace.info(fmt0910f350_10, name());
        if (!m_stub)
            hbAssertFailed(2228, file0910f350);
        m_stub->c10(m_c148);
    } else if (h.m_code == 1011) {
        trace.info(fmt0910f350_11, name());
        if (!m_stub)
            hbAssertFailed(2236, file0910f350);
        m_stub->c11(m_c148, h.m_46);
    } else if (h.m_code == 1012) {
        trace.info(fmt0910f350_12, name());
        if (!m_stub)
            hbAssertFailed(2244, file0910f350);
        m_stub->c12(h.m_48);
    } else if (h.m_code == 1013) {
        trace.info(fmt0910f350_13, name());
        if (!m_stub)
            hbAssertFailed(2252, file0910f350);
        m_stub->c13(m_c148, h.m_52, h.m_56, h.m_60);
    } else if (h.m_code == 1014) {
        trace.info(fmt0910f350_14, name());
        if (!m_stub)
            hbAssertFailed(2260, file0910f350);
        m_stub->c14(m_c148, h.m_64, h.m_68, h.m_72);
    } else if (h.m_code == 1015) {
        trace.info(fmt0910f350_15, name());
        if (!m_stub)
            hbAssertFailed(2268, file0910f350);
        m_stub->c15(h.m_76);
    } else if (h.m_code == 1016) {
        trace.info(fmt0910f350_16, name());
        if (!m_stub)
            hbAssertFailed(2276, file0910f350);
        m_stub->c16(m_c148);
    } else if (h.m_code == 1017) {
        trace.info(fmt0910f350_17, name());
        if (!m_stub)
            hbAssertFailed(2284, file0910f350);
        m_stub->c17(h.m_84, h.m_88);
    } else if (h.m_code == 1018) {
        trace.info(fmt0910f350_18, name());
        if (!m_stub)
            hbAssertFailed(2292, file0910f350);
        m_stub->c18(h.m_92);
    } else if (h.m_code == 1019) {
        trace.info(fmt0910f350_19, name());
        if (!m_stub)
            hbAssertFailed(2300, file0910f350);
        m_stub->c19(h.m_120);
    } else if (h.m_code == 1020) {
        trace.info(fmt0910f350_20, name());
        if (!m_stub)
            hbAssertFailed(2308, file0910f350);
        m_stub->c20(h.m_148);
    } else if (h.m_code == 1021) {
        trace.info(fmt0910f350_21, name());
        if (!m_stub)
            hbAssertFailed(2316, file0910f350);
        m_stub->c21(m_c148, h.m_152);
    } else if (h.m_code == 1023) {
        trace.info(fmt0910f350_22, name());
        if (!m_stub)
            hbAssertFailed(2324, file0910f350);
        m_stub->c22(m_c148);
    } else if (h.m_code == 1022) {
        trace.info(fmt0910f350_23, name());
        if (!m_stub)
            hbAssertFailed(2332, file0910f350);
        m_stub->c23(m_c148);
    } else if (h.m_code == 1024) {
        trace.info(fmt0910f350_24, name());
        if (!m_stub)
            hbAssertFailed(2340, file0910f350);
        m_stub->c24(h.m_160);
    } else if (h.m_code == 1025) {
        trace.info(fmt0910f350_25, name());
        if (!m_stub)
            hbAssertFailed(2348, file0910f350);
        m_stub->c25(h.m_164);
    }
}

extern const CHBTraceInfo t0910978c __asm__("d_09d7fd18");
extern const char file0910978c[] __asm__("d_099c68f8");
extern const char fmt0910978c_0[] __asm__("d_099c7dd4");
extern const char fmt0910978c_1[] __asm__("d_099c7dfc");
extern const char fmt0910978c_2[] __asm__("d_099c7e24");
extern const char fmt0910978c_3[] __asm__("d_099c7e48");
extern const char fmt0910978c_4[] __asm__("d_099c7e74");
extern const char fmt0910978c_5[] __asm__("d_099c7e9c");
extern const char fmt0910978c_6[] __asm__("d_099c7ec0");
extern const char fmt0910978c_7[] __asm__("d_099c7ee8");
extern const char fmt0910978c_8[] __asm__("d_099c7f18");
extern const char fmt0910978c_9[] __asm__("d_099c7f48");
extern const char fmt0910978c_10[] __asm__("d_099c7f74");
extern const char fmt0910978c_11[] __asm__("d_099c7fa8");
extern const char fmt0910978c_12[] __asm__("d_099c7fd4");
extern const char fmt0910978c_13[] __asm__("d_099c7ffc");
extern const char fmt0910978c_14[] __asm__("d_099c802c");
extern const char fmt0910978c_15[] __asm__("d_099c805c");
extern const char fmt0910978c_16[] __asm__("d_099c8088");
extern const char fmt0910978c_17[] __asm__("d_099c80b4");
extern const char fmt0910978c_18[] __asm__("d_099c80dc");
extern const char fmt0910978c_19[] __asm__("d_099c8104");
extern const char fmt0910978c_20[] __asm__("d_099c8130");
extern const char fmt0910978c_21[] __asm__("d_099c8158");
extern const char fmt0910978c_22[] __asm__("d_099c818c");
extern const char fmt0910978c_23[] __asm__("d_099c81b4");
extern const char fmt0910978c_24[] __asm__("d_099c81e0");
extern const char fmt0910978c_25[] __asm__("d_099c8208");
extern const char fmt0910978c_26[] __asm__("d_099c8234");
extern const char fmt0910978c_27[] __asm__("d_099c825c");
extern const char fmt0910978c_28[] __asm__("d_099c828c");
extern const char fmt0910978c_29[] __asm__("d_099c82b8");
extern const char fmt0910978c_30[] __asm__("d_099c82e4");
extern const char fmt0910978c_31[] __asm__("d_099c8314");
struct V0910978c { int m_0; };
struct H0910978c {
    short m_0;
    short m_code;
    char m_pad_4[4];
    int m_8;
    int m_12;
    char m_pad_16[4];
    V0910978c m_20;
    V0910978c m_24;
    V0910978c m_28;
    int m_32;
    char m_pad_36[4];
    int m_40;
    unsigned char m_44;
    char m_pad_45[7];
    V0910978c m_52;
    V0910978c m_56;
    V0910978c m_60;
    V0910978c m_64;
    V0910978c m_68;
    char m_pad_72[4];
    V0910978c m_76;
    V0910978c m_80;
    V0910978c m_84;
    char m_pad_88[12];
    V0910978c m_100;
    V0910978c m_104;
    char m_pad_108[12];
    int m_120;
    int m_124;
    char m_pad_128[4];
    int m_132;
    V0910978c m_136;
    V0910978c m_140;
    V0910978c m_144;
    char m_pad_148[16];
    V0910978c m_164;
};
struct R0910978c { char m_0[20]; H0910978c m_head; };
struct T0910978c {
    void c0(int) __asm__("FUN_0872bbf0");
    void c1(int) __asm__("FUN_0872bc24");
    int c2(const int &) __asm__("FUN_0872bc58");
    int c3(const int &, const V0910978c &) __asm__("FUN_0872bca0");
    void c4(const V0910978c &) __asm__("FUN_0872bd04");
    int c5(const int &, const V0910978c &) __asm__("FUN_0872bd48");
    int c6(const int &, int) __asm__("FUN_0872bda0");
    void c7() __asm__("FUN_0872bdf4");
    void c8(int) __asm__("FUN_0872be1c");
    int c9(const int &, unsigned char) __asm__("FUN_0872be54");
    int c10(const int &) __asm__("FUN_0872beac");
    int c11(const int &) __asm__("FUN_0872bef4");
    void c12() __asm__("FUN_0872bf3c");
    void c13() __asm__("FUN_0872bf64");
    void c14() __asm__("FUN_0872bf8c");
    void c15() __asm__("FUN_0872bfb4");
    void c16(const V0910978c &) __asm__("FUN_0872bfdc");
    void c17(const V0910978c &) __asm__("FUN_0872c020");
    void c18(const V0910978c &) __asm__("FUN_0872c064");
    void c19(const V0910978c &) __asm__("FUN_0872c0a8");
    void c20(const V0910978c &) __asm__("FUN_0872c0ec");
    void c21() __asm__("FUN_0872c130");
    int c22(const int &, const V0910978c &, const V0910978c &, const V0910978c &) __asm__("FUN_0872c868");
    int c23(const int &, const V0910978c &, const V0910978c &, int, int) __asm__("FUN_0872c758");
    int c24(const int &) __asm__("FUN_0872c158");
    int c25(const int &, int) __asm__("FUN_0872c1a0");
    int c26(const int &, const V0910978c &, const V0910978c &, const V0910978c &) __asm__("FUN_0872c7e4");
    int c27(const int &) __asm__("FUN_0872c1f4");
    int c28(const int &) __asm__("FUN_0872c23c");
    int c29(const int &) __asm__("FUN_0872c284");
    int c30(const int &) __asm__("FUN_0872c2cc");
    int c31(const int &, const V0910978c &) __asm__("FUN_0872c314");
};
struct C0910978c {
    int check(const H0910978c &h) __asm__("FUN_086fd83c");
    const char *name() __asm__("FUN_086fcfd8");
    void f(const R0910978c &p) __asm__("FUN_0910978c");
    char m_cpad_0[148];
    int m_c148;
    char m_cpad_152[28];
    T0910978c *m_stub;
};
void C0910978c::f(const R0910978c &p)
{
    CHBTrace trace(&t0910978c);
    const H0910978c &h = p.m_head;
    if (check(h))
        return;
    if (p.m_head.m_code == 1000) {
        trace.info(fmt0910978c_0, name());
        if (!m_stub)
            hbAssertFailed(1048, file0910978c);
        m_stub->c0(h.m_8);
    } else if (h.m_code == 1001) {
        trace.info(fmt0910978c_1, name());
        if (!m_stub)
            hbAssertFailed(1056, file0910978c);
        m_stub->c1(h.m_12);
    } else if (h.m_code == 1002) {
        trace.info(fmt0910978c_2, name());
        if (!m_stub)
            hbAssertFailed(1064, file0910978c);
        m_stub->c2(m_c148);
    } else if (h.m_code == 1003) {
        trace.info(fmt0910978c_3, name());
        if (!m_stub)
            hbAssertFailed(1072, file0910978c);
        m_stub->c3(m_c148, p.m_head.m_20);
    } else if (h.m_code == 1004) {
        trace.info(fmt0910978c_4, name());
        if (!m_stub)
            hbAssertFailed(1080, file0910978c);
        m_stub->c4(p.m_head.m_24);
    } else if (h.m_code == 1005) {
        trace.info(fmt0910978c_5, name());
        if (!m_stub)
            hbAssertFailed(1088, file0910978c);
        m_stub->c5(m_c148, p.m_head.m_28);
    } else if (h.m_code == 1006) {
        trace.info(fmt0910978c_6, name());
        if (!m_stub)
            hbAssertFailed(1096, file0910978c);
        m_stub->c6(m_c148, h.m_32);
    } else if (h.m_code == 1007) {
        trace.info(fmt0910978c_7, name());
        if (!m_stub)
            hbAssertFailed(1104, file0910978c);
        m_stub->c7();
    } else if (h.m_code == 1008) {
        trace.info(fmt0910978c_8, name());
        if (!m_stub)
            hbAssertFailed(1112, file0910978c);
        m_stub->c8(h.m_40);
    } else if (h.m_code == 1009) {
        trace.info(fmt0910978c_9, name());
        if (!m_stub)
            hbAssertFailed(1120, file0910978c);
        m_stub->c9(m_c148, h.m_44);
    } else if (h.m_code == 1010) {
        trace.info(fmt0910978c_10, name());
        if (!m_stub)
            hbAssertFailed(1128, file0910978c);
        m_stub->c10(m_c148);
    } else if (h.m_code == 1011) {
        trace.info(fmt0910978c_11, name());
        if (!m_stub)
            hbAssertFailed(1136, file0910978c);
        m_stub->c11(m_c148);
    } else if (h.m_code == 1012) {
        trace.info(fmt0910978c_12, name());
        if (!m_stub)
            hbAssertFailed(1144, file0910978c);
        m_stub->c12();
    } else if (h.m_code == 1013) {
        trace.info(fmt0910978c_13, name());
        if (!m_stub)
            hbAssertFailed(1152, file0910978c);
        m_stub->c13();
    } else if (h.m_code == 1014) {
        trace.info(fmt0910978c_14, name());
        if (!m_stub)
            hbAssertFailed(1160, file0910978c);
        m_stub->c14();
    } else if (h.m_code == 1015) {
        trace.info(fmt0910978c_15, name());
        if (!m_stub)
            hbAssertFailed(1168, file0910978c);
        m_stub->c15();
    } else if (h.m_code == 1016) {
        trace.info(fmt0910978c_16, name());
        if (!m_stub)
            hbAssertFailed(1176, file0910978c);
        m_stub->c16(h.m_52);
    } else if (h.m_code == 1017) {
        trace.info(fmt0910978c_17, name());
        if (!m_stub)
            hbAssertFailed(1184, file0910978c);
        m_stub->c17(h.m_56);
    } else if (h.m_code == 1018) {
        trace.info(fmt0910978c_18, name());
        if (!m_stub)
            hbAssertFailed(1192, file0910978c);
        m_stub->c18(h.m_60);
    } else if (h.m_code == 1019) {
        trace.info(fmt0910978c_19, name());
        if (!m_stub)
            hbAssertFailed(1200, file0910978c);
        m_stub->c19(h.m_64);
    } else if (h.m_code == 1021) {
        trace.info(fmt0910978c_20, name());
        if (!m_stub)
            hbAssertFailed(1208, file0910978c);
        m_stub->c20(h.m_68);
    } else if (h.m_code == 1020) {
        trace.info(fmt0910978c_21, name());
        if (!m_stub)
            hbAssertFailed(1216, file0910978c);
        m_stub->c21();
    } else if (h.m_code == 1022) {
        trace.info(fmt0910978c_22, name());
        if (!m_stub)
            hbAssertFailed(1224, file0910978c);
        m_stub->c22(m_c148, h.m_76, h.m_80, h.m_84);
    } else if (h.m_code == 1023) {
        trace.info(fmt0910978c_23, name());
        if (!m_stub)
            hbAssertFailed(1232, file0910978c);
        m_stub->c23(m_c148, h.m_100, h.m_104, h.m_120, h.m_124);
    } else if (h.m_code == 1024) {
        trace.info(fmt0910978c_24, name());
        if (!m_stub)
            hbAssertFailed(1240, file0910978c);
        m_stub->c24(m_c148);
    } else if (h.m_code == 1025) {
        trace.info(fmt0910978c_25, name());
        if (!m_stub)
            hbAssertFailed(1248, file0910978c);
        m_stub->c25(m_c148, h.m_132);
    } else if (h.m_code == 1027) {
        trace.info(fmt0910978c_26, name());
        if (!m_stub)
            hbAssertFailed(1256, file0910978c);
        m_stub->c26(m_c148, h.m_136, h.m_140, h.m_144);
    } else if (h.m_code == 1026) {
        trace.info(fmt0910978c_27, name());
        if (!m_stub)
            hbAssertFailed(1264, file0910978c);
        m_stub->c27(m_c148);
    } else if (h.m_code == 1028) {
        trace.info(fmt0910978c_28, name());
        if (!m_stub)
            hbAssertFailed(1272, file0910978c);
        m_stub->c28(m_c148);
    } else if (h.m_code == 1029) {
        trace.info(fmt0910978c_29, name());
        if (!m_stub)
            hbAssertFailed(1280, file0910978c);
        m_stub->c29(m_c148);
    } else if (h.m_code == 1030) {
        trace.info(fmt0910978c_30, name());
        if (!m_stub)
            hbAssertFailed(1288, file0910978c);
        m_stub->c30(m_c148);
    } else if (h.m_code == 1031) {
        trace.info(fmt0910978c_31, name());
        if (!m_stub)
            hbAssertFailed(1296, file0910978c);
        m_stub->c31(m_c148, h.m_164);
    }
}

extern const CHBTraceInfo t090bb768 __asm__("d_09d7ee18");
extern const char file090bb768[] __asm__("d_099a5588");
extern const char fmt090bb768_0[] __asm__("d_099a656c");
extern const char fmt090bb768_1[] __asm__("d_099a65a0");
extern const char fmt090bb768_2[] __asm__("d_099a65d0");
extern const char fmt090bb768_3[] __asm__("d_099a6608");
extern const char fmt090bb768_4[] __asm__("d_099a663c");
extern const char fmt090bb768_5[] __asm__("d_099a6670");
extern const char fmt090bb768_6[] __asm__("d_099a66a0");
extern const char fmt090bb768_7[] __asm__("d_099a66d4");
extern const char fmt090bb768_8[] __asm__("d_099a6700");
extern const char fmt090bb768_9[] __asm__("d_099a6738");
extern const char fmt090bb768_10[] __asm__("d_099a6764");
extern const char fmt090bb768_11[] __asm__("d_099a6798");
extern const char fmt090bb768_12[] __asm__("d_099a67cc");
extern const char fmt090bb768_13[] __asm__("d_099a6804");
extern const char fmt090bb768_14[] __asm__("d_099a683c");
struct V090bb768 { int m_0; };
struct H090bb768 {
    short m_0;
    short m_code;
    char m_pad_4[4];
    V090bb768 m_8;
    V090bb768 m_12;
    V090bb768 m_16;
    V090bb768 m_20;
    V090bb768 m_24;
    V090bb768 m_28;
    V090bb768 m_32;
    V090bb768 m_36;
    V090bb768 m_40;
    V090bb768 m_44;
    V090bb768 m_48;
    V090bb768 m_52;
    int m_56;
    int m_60;
    int m_64;
};
struct R090bb768 { char m_0[20]; H090bb768 m_head; };
struct T090bb768 {
    void c0(const V090bb768 &) __asm__("FUN_091650d4");
    void c1(const V090bb768 &) __asm__("FUN_09165108");
    void c2(const V090bb768 &) __asm__("FUN_0916513c");
    void c3(const V090bb768 &) __asm__("FUN_09165170");
    void c4(const V090bb768 &) __asm__("FUN_091651a4");
    void c5(const V090bb768 &) __asm__("FUN_091651d8");
    void c6(const V090bb768 &) __asm__("FUN_0916520c");
    void c7(const V090bb768 &) __asm__("FUN_09165240");
    void c8(const V090bb768 &) __asm__("FUN_09165274");
    void c9(const V090bb768 &) __asm__("FUN_091652a8");
    void c10(const V090bb768 &) __asm__("FUN_091652dc");
    void c11(const V090bb768 &) __asm__("FUN_09165310");
    void c12(int) __asm__("FUN_09165344");
    void c13(int) __asm__("FUN_0916537c");
    void c14(int) __asm__("FUN_091653b4");
};
struct C090bb768 {
    int check(const H090bb768 &h) __asm__("FUN_086fd83c");
    const char *name() __asm__("FUN_086fcfd8");
    void f(const R090bb768 &p) __asm__("FUN_090bb768");
    char m_cpad_0[180];
    T090bb768 *m_stub;
};
void C090bb768::f(const R090bb768 &p)
{
    CHBTrace trace(&t090bb768);
    const H090bb768 &h = p.m_head;
    if (check(h))
        return;
    if (p.m_head.m_code == 1000) {
        trace.info(fmt090bb768_0, name());
        if (!m_stub)
            hbAssertFailed(923, file090bb768);
        m_stub->c0(p.m_head.m_8);
    } else if (p.m_head.m_code == 1001) {
        trace.info(fmt090bb768_1, name());
        if (!m_stub)
            hbAssertFailed(931, file090bb768);
        m_stub->c1(p.m_head.m_12);
    } else if (p.m_head.m_code == 1002) {
        trace.info(fmt090bb768_2, name());
        if (!m_stub)
            hbAssertFailed(939, file090bb768);
        m_stub->c2(p.m_head.m_16);
    } else if (p.m_head.m_code == 1003) {
        trace.info(fmt090bb768_3, name());
        if (!m_stub)
            hbAssertFailed(947, file090bb768);
        m_stub->c3(p.m_head.m_20);
    } else if (p.m_head.m_code == 1004) {
        trace.info(fmt090bb768_4, name());
        if (!m_stub)
            hbAssertFailed(955, file090bb768);
        m_stub->c4(p.m_head.m_24);
    } else if (p.m_head.m_code == 1005) {
        trace.info(fmt090bb768_5, name());
        if (!m_stub)
            hbAssertFailed(963, file090bb768);
        m_stub->c5(p.m_head.m_28);
    } else if (p.m_head.m_code == 1006) {
        trace.info(fmt090bb768_6, name());
        if (!m_stub)
            hbAssertFailed(971, file090bb768);
        m_stub->c6(p.m_head.m_32);
    } else if (p.m_head.m_code == 1007) {
        trace.info(fmt090bb768_7, name());
        if (!m_stub)
            hbAssertFailed(979, file090bb768);
        m_stub->c7(h.m_36);
    } else if (p.m_head.m_code == 1008) {
        trace.info(fmt090bb768_8, name());
        if (!m_stub)
            hbAssertFailed(987, file090bb768);
        m_stub->c8(h.m_40);
    } else if (h.m_code == 1009) {
        trace.info(fmt090bb768_9, name());
        if (!m_stub)
            hbAssertFailed(995, file090bb768);
        m_stub->c9(h.m_44);
    } else if (h.m_code == 1010) {
        trace.info(fmt090bb768_10, name());
        if (!m_stub)
            hbAssertFailed(1003, file090bb768);
        m_stub->c10(h.m_48);
    } else if (h.m_code == 1011) {
        trace.info(fmt090bb768_11, name());
        if (!m_stub)
            hbAssertFailed(1011, file090bb768);
        m_stub->c11(h.m_52);
    } else if (h.m_code == 1012) {
        trace.info(fmt090bb768_12, name());
        if (!m_stub)
            hbAssertFailed(1019, file090bb768);
        m_stub->c12(h.m_56);
    } else if (h.m_code == 1013) {
        trace.info(fmt090bb768_13, name());
        if (!m_stub)
            hbAssertFailed(1027, file090bb768);
        m_stub->c13(h.m_60);
    } else if (h.m_code == 1014) {
        trace.info(fmt090bb768_14, name());
        if (!m_stub)
            hbAssertFailed(1035, file090bb768);
        m_stub->c14(h.m_64);
    }
}

extern const CHBTraceInfo t090eb6f4 __asm__("d_09d7f638");
extern const char file090eb6f4[] __asm__("d_099b9dd0");
extern const char fmt090eb6f4_0[] __asm__("d_099ba990");
extern const char fmt090eb6f4_1[] __asm__("d_099ba9b4");
extern const char fmt090eb6f4_2[] __asm__("d_099ba9d8");
extern const char fmt090eb6f4_3[] __asm__("d_099baa00");
extern const char fmt090eb6f4_4[] __asm__("d_099baa28");
extern const char fmt090eb6f4_5[] __asm__("d_099baa50");
extern const char fmt090eb6f4_6[] __asm__("d_099baa78");
extern const char fmt090eb6f4_7[] __asm__("d_099baaa0");
extern const char fmt090eb6f4_8[] __asm__("d_099baac4");
extern const char fmt090eb6f4_9[] __asm__("d_099baaec");
extern const char fmt090eb6f4_10[] __asm__("d_099bab14");
extern const char fmt090eb6f4_11[] __asm__("d_099bab40");
extern const char fmt090eb6f4_12[] __asm__("d_099bab68");
extern const char fmt090eb6f4_13[] __asm__("d_099bab9c");
extern const char fmt090eb6f4_14[] __asm__("d_099babd0");
extern const char fmt090eb6f4_15[] __asm__("d_099bac04");
extern const char fmt090eb6f4_16[] __asm__("d_099bac30");
struct V090eb6f4 { int m_0; };
struct H090eb6f4 {
    short m_0;
    short m_code;
    char m_pad_4[4];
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
    V090eb6f4 m_48;
    char m_pad_52[12];
    int m_64;
    int m_68;
    int m_72;
    int m_76;
    int m_80;
    int m_84;
    V090eb6f4 m_88;
    int m_92;
    int m_96;
    int m_100;
    int m_104;
    int m_108;
    int m_112;
    V090eb6f4 m_116;
    char m_pad_120[12];
    int m_132;
    int m_136;
    int m_140;
    int m_144;
    int m_148;
    int m_152;
    int m_156;
    V090eb6f4 m_160;
    char m_pad_164[12];
    int m_176;
    int m_180;
    int m_184;
    int m_188;
    int m_192;
    int m_196;
    int m_200;
    int m_204;
    V090eb6f4 m_208;
    char m_pad_212[12];
    int m_224;
    int m_228;
    int m_232;
    int m_236;
    V090eb6f4 m_240;
    V090eb6f4 m_244;
    char m_pad_248[4];
    V090eb6f4 m_252;
};
struct R090eb6f4 { char m_0[20]; H090eb6f4 m_head; };
struct T090eb6f4 {
    void c0(int, int, int, int) __asm__("FUN_08719684");
    void c1(int, int, int) __asm__("FUN_087196d0");
    void c2(int, int, int, const V090eb6f4 &) __asm__("FUN_08719c9c");
    void c3(int, int, int) __asm__("FUN_08719718");
    void c4(int, int, int, const V090eb6f4 &) __asm__("FUN_08719760");
    void c5(int, int, int) __asm__("FUN_087197bc");
    void c6(int, int, int, const V090eb6f4 &) __asm__("FUN_08719d58");
    void c7(int, int, int) __asm__("FUN_08719804");
    void c8(int, int, int, int, const V090eb6f4 &) __asm__("FUN_08719cf8");
    void c9(int, int, int, int) __asm__("FUN_0871984c");
    void c10(int, int, int, int, const V090eb6f4 &) __asm__("FUN_0871a164");
    void c11(int, int, int, int) __asm__("FUN_08719898");
    void c12(const V090eb6f4 &) __asm__("FUN_087198e4");
    void c13(const V090eb6f4 &) __asm__("FUN_0871991c");
    void c14() __asm__("FUN_08719954");
    void c15() __asm__("FUN_0871997c");
    void c16(const V090eb6f4 &) __asm__("FUN_087199a4");
};
struct C090eb6f4 {
    int check(const H090eb6f4 &h) __asm__("FUN_086fd83c");
    const char *name() __asm__("FUN_086fcfd8");
    void f(const R090eb6f4 &p) __asm__("FUN_090eb6f4");
    char m_cpad_0[180];
    T090eb6f4 *m_stub;
};
void C090eb6f4::f(const R090eb6f4 &p)
{
    CHBTrace trace(&t090eb6f4);
    const H090eb6f4 &h = p.m_head;
    if (check(h))
        return;
    if (p.m_head.m_code == 1000) {
        trace.info(fmt090eb6f4_0, name());
        if (!m_stub)
            hbAssertFailed(614, file090eb6f4);
        m_stub->c0(h.m_8, h.m_12, h.m_16, h.m_20);
    } else if (p.m_head.m_code == 1001) {
        trace.info(fmt090eb6f4_1, name());
        if (!m_stub)
            hbAssertFailed(622, file090eb6f4);
        m_stub->c1(h.m_24, h.m_28, h.m_32);
    } else if (p.m_head.m_code == 1002) {
        trace.info(fmt090eb6f4_2, name());
        if (!m_stub)
            hbAssertFailed(630, file090eb6f4);
        m_stub->c2(h.m_36, h.m_40, h.m_44, h.m_48);
    } else if (p.m_head.m_code == 1003) {
        trace.info(fmt090eb6f4_3, name());
        if (!m_stub)
            hbAssertFailed(638, file090eb6f4);
        m_stub->c3(h.m_64, h.m_68, h.m_72);
    } else if (p.m_head.m_code == 1004) {
        trace.info(fmt090eb6f4_4, name());
        if (!m_stub)
            hbAssertFailed(646, file090eb6f4);
        m_stub->c4(h.m_76, h.m_80, h.m_84, h.m_88);
    } else if (p.m_head.m_code == 1005) {
        trace.info(fmt090eb6f4_5, name());
        if (!m_stub)
            hbAssertFailed(654, file090eb6f4);
        m_stub->c5(h.m_92, h.m_96, h.m_100);
    } else if (p.m_head.m_code == 1006) {
        trace.info(fmt090eb6f4_6, name());
        if (!m_stub)
            hbAssertFailed(662, file090eb6f4);
        m_stub->c6(h.m_104, h.m_108, h.m_112, h.m_116);
    } else if (p.m_head.m_code == 1007) {
        trace.info(fmt090eb6f4_7, name());
        if (!m_stub)
            hbAssertFailed(670, file090eb6f4);
        m_stub->c7(h.m_132, h.m_136, h.m_140);
    } else if (p.m_head.m_code == 1008) {
        trace.info(fmt090eb6f4_8, name());
        if (!m_stub)
            hbAssertFailed(678, file090eb6f4);
        m_stub->c8(h.m_144, h.m_148, h.m_152, h.m_156, h.m_160);
    } else if (h.m_code == 1009) {
        trace.info(fmt090eb6f4_9, name());
        if (!m_stub)
            hbAssertFailed(686, file090eb6f4);
        m_stub->c9(h.m_176, h.m_180, h.m_184, h.m_188);
    } else if (h.m_code == 1010) {
        trace.info(fmt090eb6f4_10, name());
        if (!m_stub)
            hbAssertFailed(694, file090eb6f4);
        m_stub->c10(h.m_192, h.m_196, h.m_200, h.m_204, h.m_208);
    } else if (h.m_code == 1011) {
        trace.info(fmt090eb6f4_11, name());
        if (!m_stub)
            hbAssertFailed(702, file090eb6f4);
        m_stub->c11(h.m_224, h.m_228, h.m_232, h.m_236);
    } else if (h.m_code == 1012) {
        trace.info(fmt090eb6f4_12, name());
        if (!m_stub)
            hbAssertFailed(710, file090eb6f4);
        m_stub->c12(h.m_240);
    } else if (h.m_code == 1013) {
        trace.info(fmt090eb6f4_13, name());
        if (!m_stub)
            hbAssertFailed(718, file090eb6f4);
        m_stub->c13(h.m_244);
    } else if (h.m_code == 1014) {
        trace.info(fmt090eb6f4_14, name());
        if (!m_stub)
            hbAssertFailed(726, file090eb6f4);
        m_stub->c14();
    } else if (h.m_code == 1015) {
        trace.info(fmt090eb6f4_15, name());
        if (!m_stub)
            hbAssertFailed(734, file090eb6f4);
        m_stub->c15();
    } else if (h.m_code == 1016) {
        trace.info(fmt090eb6f4_16, name());
        if (!m_stub)
            hbAssertFailed(742, file090eb6f4);
        m_stub->c16(h.m_252);
    }
}

extern const CHBTraceInfo t090d3ba4 __asm__("d_09d7f318");
extern const char file090d3ba4[] __asm__("d_099afe88");
extern const char fmt090d3ba4_0[] __asm__("d_099b0b38");
extern const char fmt090d3ba4_1[] __asm__("d_099b0b64");
extern const char fmt090d3ba4_2[] __asm__("d_099b0b94");
extern const char fmt090d3ba4_3[] __asm__("d_099b0bb4");
extern const char fmt090d3ba4_4[] __asm__("d_099b0bdc");
extern const char fmt090d3ba4_5[] __asm__("d_099b0c14");
extern const char fmt090d3ba4_6[] __asm__("d_099b0c3c");
extern const char fmt090d3ba4_7[] __asm__("d_099b0c68");
extern const char fmt090d3ba4_8[] __asm__("d_099b0c94");
extern const char fmt090d3ba4_9[] __asm__("d_099b0cbc");
extern const char fmt090d3ba4_10[] __asm__("d_099b0ce4");
extern const char fmt090d3ba4_11[] __asm__("d_099b0d0c");
extern const char fmt090d3ba4_12[] __asm__("d_099b0d34");
extern const char fmt090d3ba4_13[] __asm__("d_099b0d58");
extern const char fmt090d3ba4_14[] __asm__("d_099b0d84");
extern const char fmt090d3ba4_15[] __asm__("d_099b0db0");
extern const char fmt090d3ba4_16[] __asm__("d_099b0dd8");
struct V090d3ba4 { int m_0; };
struct H090d3ba4 {
    short m_0;
    short m_code;
    char m_pad_4[4];
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    int m_24;
    int m_28;
    V090d3ba4 m_32;
    int m_36;
    int m_40;
    V090d3ba4 m_44;
    char m_pad_48[16];
    struct Sub {
        char m_pad[20];
        int m_20;
        int m_24;
        V090d3ba4 m_28;
        V090d3ba4 m_32;
        long long m_36;
    } m_sub;
    V090d3ba4 m_108;
    char m_pad_112[8];
    int m_120;
    int m_124;
    int m_128;
    V090d3ba4 m_132;
    int m_136;
    int m_140;
    int m_144;
    char m_pad_148[4];
    V090d3ba4 m_152;
};
struct R090d3ba4 { char m_0[20]; H090d3ba4 m_head; };
struct T090d3ba4 {
    void c0(int, int, int) __asm__("FUN_09191090");
    void c1(int) __asm__("FUN_091910d8");
    int c2(const int &, int, int, const V090d3ba4 &, int, int) __asm__("FUN_09191110");
    void c3(const V090d3ba4 &) __asm__("FUN_0919181c");
    void c4(int) __asm__("FUN_0919117c");
    void c5(int, const V090d3ba4 &, const V090d3ba4 &, long long, const V090d3ba4 &) __asm__("FUN_091911b4");
    void c6() __asm__("FUN_09191210");
    void c7() __asm__("FUN_09191238");
    void c8() __asm__("FUN_09191260");
    void c9() __asm__("FUN_09191288");
    void c10() __asm__("FUN_091912b0");
    void c11() __asm__("FUN_091912d8");
    void c12(int, int, int, const V090d3ba4 &) __asm__("FUN_09191300");
    void c13(int, int, int) __asm__("FUN_09191358");
    void c14() __asm__("FUN_091913a0");
    void c15() __asm__("FUN_091913c8");
    void c16(const V090d3ba4 &) __asm__("FUN_091913f0");
};
struct C090d3ba4 {
    int check(const H090d3ba4 &h) __asm__("FUN_086fd83c");
    const char *name() __asm__("FUN_086fcfd8");
    void f(const R090d3ba4 &p) __asm__("FUN_090d3ba4");
    char m_cpad_0[148];
    int m_c148;
    char m_cpad_152[28];
    T090d3ba4 *m_stub;
};
void C090d3ba4::f(const R090d3ba4 &p)
{
    CHBTrace trace(&t090d3ba4);
    const H090d3ba4 &h = p.m_head;
    if (check(h))
        return;
    if (p.m_head.m_code == 1001) {
        trace.info(fmt090d3ba4_0, name());
        if (!m_stub)
            hbAssertFailed(1300, file090d3ba4);
        m_stub->c0(h.m_8, h.m_12, h.m_16);
    } else if (p.m_head.m_code == 1002) {
        trace.info(fmt090d3ba4_1, name());
        if (!m_stub)
            hbAssertFailed(1308, file090d3ba4);
        m_stub->c1(h.m_20);
    } else if (p.m_head.m_code == 1003) {
        trace.info(fmt090d3ba4_2, name());
        if (!m_stub)
            hbAssertFailed(1316, file090d3ba4);
        m_stub->c2(m_c148, h.m_24, h.m_28, p.m_head.m_32, h.m_36, h.m_40);
    } else if (p.m_head.m_code == 1004) {
        trace.info(fmt090d3ba4_3, name());
        if (!m_stub)
            hbAssertFailed(1324, file090d3ba4);
        m_stub->c3(p.m_head.m_44);
    } else if (p.m_head.m_code == 1005) {
        trace.info(fmt090d3ba4_4, name());
        if (!m_stub)
            hbAssertFailed(1332, file090d3ba4);
        const H090d3ba4::Sub &sub = p.m_head.m_sub; m_stub->c4(sub.m_20);
    } else if (p.m_head.m_code == 1006) {
        trace.info(fmt090d3ba4_5, name());
        if (!m_stub)
            hbAssertFailed(1340, file090d3ba4);
        const H090d3ba4::Sub &sub = p.m_head.m_sub; m_stub->c5(sub.m_24, p.m_head.m_sub.m_28, p.m_head.m_sub.m_32, sub.m_36, h.m_108);
    } else if (p.m_head.m_code == 1007) {
        trace.info(fmt090d3ba4_6, name());
        if (!m_stub)
            hbAssertFailed(1348, file090d3ba4);
        m_stub->c6();
    } else if (p.m_head.m_code == 1008) {
        trace.info(fmt090d3ba4_7, name());
        if (!m_stub)
            hbAssertFailed(1356, file090d3ba4);
        m_stub->c7();
    } else if (p.m_head.m_code == 1009) {
        trace.info(fmt090d3ba4_8, name());
        if (!m_stub)
            hbAssertFailed(1364, file090d3ba4);
        m_stub->c8();
    } else if (h.m_code == 1010) {
        trace.info(fmt090d3ba4_9, name());
        if (!m_stub)
            hbAssertFailed(1372, file090d3ba4);
        m_stub->c9();
    } else if (h.m_code == 1011) {
        trace.info(fmt090d3ba4_10, name());
        if (!m_stub)
            hbAssertFailed(1380, file090d3ba4);
        m_stub->c10();
    } else if (h.m_code == 1012) {
        trace.info(fmt090d3ba4_11, name());
        if (!m_stub)
            hbAssertFailed(1388, file090d3ba4);
        m_stub->c11();
    } else if (h.m_code == 1013) {
        trace.info(fmt090d3ba4_12, name());
        if (!m_stub)
            hbAssertFailed(1396, file090d3ba4);
        m_stub->c12(h.m_120, h.m_124, h.m_128, h.m_132);
    } else if (h.m_code == 1014) {
        trace.info(fmt090d3ba4_13, name());
        if (!m_stub)
            hbAssertFailed(1404, file090d3ba4);
        m_stub->c13(h.m_136, h.m_140, h.m_144);
    } else if (h.m_code == 1015) {
        trace.info(fmt090d3ba4_14, name());
        if (!m_stub)
            hbAssertFailed(1412, file090d3ba4);
        m_stub->c14();
    } else if (h.m_code == 1016) {
        trace.info(fmt090d3ba4_15, name());
        if (!m_stub)
            hbAssertFailed(1420, file090d3ba4);
        m_stub->c15();
    } else if (h.m_code == 1000) {
        trace.info(fmt090d3ba4_16, name());
        if (!m_stub)
            hbAssertFailed(1428, file090d3ba4);
        m_stub->c16(h.m_152);
    }
}

extern const CHBTraceInfo t090cf0dc __asm__("d_09d7f278");
extern const char file090cf0dc[] __asm__("d_099adcf4");
extern const char fmt090cf0dc_0[] __asm__("d_099aee24");
extern const char fmt090cf0dc_1[] __asm__("d_099aee4c");
extern const char fmt090cf0dc_2[] __asm__("d_099aee7c");
extern const char fmt090cf0dc_3[] __asm__("d_099aeea0");
extern const char fmt090cf0dc_4[] __asm__("d_099aeec0");
extern const char fmt090cf0dc_5[] __asm__("d_099aeee4");
extern const char fmt090cf0dc_6[] __asm__("d_099aef04");
extern const char fmt090cf0dc_7[] __asm__("d_099aef24");
extern const char fmt090cf0dc_8[] __asm__("d_099aef44");
extern const char fmt090cf0dc_9[] __asm__("d_099aef64");
extern const char fmt090cf0dc_10[] __asm__("d_099aef90");
extern const char fmt090cf0dc_11[] __asm__("d_099aefbc");
extern const char fmt090cf0dc_12[] __asm__("d_099aefe4");
extern const char fmt090cf0dc_13[] __asm__("d_099af010");
extern const char fmt090cf0dc_14[] __asm__("d_099af040");
extern const char fmt090cf0dc_15[] __asm__("d_099af070");
extern const char fmt090cf0dc_16[] __asm__("d_099af098");
extern const char fmt090cf0dc_17[] __asm__("d_099af0bc");
extern const char fmt090cf0dc_18[] __asm__("d_099af0e0");
extern const char fmt090cf0dc_19[] __asm__("d_099af100");
extern const char fmt090cf0dc_20[] __asm__("d_099af12c");
extern const char fmt090cf0dc_21[] __asm__("d_099af154");
extern const char fmt090cf0dc_22[] __asm__("d_099af180");
extern const char fmt090cf0dc_23[] __asm__("d_099af1a4");
extern const char fmt090cf0dc_24[] __asm__("d_099af1cc");
extern const char fmt090cf0dc_25[] __asm__("d_099af1f4");
extern const char fmt090cf0dc_26[] __asm__("d_099af218");
extern const char fmt090cf0dc_27[] __asm__("d_099af248");
extern const char fmt090cf0dc_28[] __asm__("d_099af278");
extern const char fmt090cf0dc_29[] __asm__("d_099af2a8");
struct V090cf0dc { int m_0; };
struct H090cf0dc {
    short m_0;
    short m_code;
    char m_pad_4[4];
    V090cf0dc m_8;
    int m_12;
    int m_16;
    int m_20;
    int m_24;
    char m_pad_28[4];
    V090cf0dc m_32;
    V090cf0dc m_36;
    V090cf0dc m_40;
    int m_44;
    int m_48;
    int m_52;
    int m_56;
    int m_60;
    int m_64;
    int m_68;
    V090cf0dc m_72;
    V090cf0dc m_76;
    char m_pad_80[36];
    int m_116;
    int m_120;
    int m_124;
    int m_128;
    int m_132;
    int m_136;
    int m_140;
    int m_144;
    V090cf0dc m_148;
    int m_152;
    int m_156;
    V090cf0dc m_160;
    V090cf0dc m_164;
    V090cf0dc m_168;
    int m_172;
    int m_176;
    int m_180;
    int m_184;
    long long m_188;
    V090cf0dc m_196;
    long long m_200;
    char m_pad_208[4];
    V090cf0dc m_212;
};
struct R090cf0dc { char m_0[20]; H090cf0dc m_head; };
struct T090cf0dc {
    void c0(const V090cf0dc &) __asm__("FUN_0918559c");
    void c1(int) __asm__("FUN_091855d0");
    void c2(int, int, int) __asm__("FUN_09185604");
    void c3() __asm__("FUN_0918564c");
    void c4() __asm__("FUN_09185674");
    void c5() __asm__("FUN_0918569c");
    void c6() __asm__("FUN_091856c4");
    void c7(const V090cf0dc &, const V090cf0dc &) __asm__("FUN_091856ec");
    void c8(const V090cf0dc &) __asm__("FUN_0918572c");
    void c9(int, int, int) __asm__("FUN_09185764");
    void c10(int) __asm__("FUN_091857ac");
    void c11(int) __asm__("FUN_091857e4");
    void c12(int) __asm__("FUN_0918581c");
    void c13(int) __asm__("FUN_09185854");
    void c14(const V090cf0dc &) __asm__("FUN_0918588c");
    void c15(const V090cf0dc &) __asm__("FUN_09186128");
    void c16(int, int, int) __asm__("FUN_091858d0");
    void c17(int, int, int) __asm__("FUN_09185918");
    int c18(const int &, int, int, const V090cf0dc &, int, int) __asm__("FUN_09185960");
    void c19(const V090cf0dc &) __asm__("FUN_091859d0");
    void c20(const V090cf0dc &) __asm__("FUN_09185a08");
    void c21(const V090cf0dc &) __asm__("FUN_09185a40");
    int c22(const int &, int, int, int) __asm__("FUN_09185a78");
    void c23(int) __asm__("FUN_09185adc");
    void c24(long long) __asm__("FUN_09185b14");
    void c25(const V090cf0dc &) __asm__("FUN_09185b54");
    int c26(const int &, long long) __asm__("FUN_09185b8c");
    void c27() __asm__("FUN_09185bec");
    void c28() __asm__("FUN_09185c14");
    int c29(const int &, const V090cf0dc &) __asm__("FUN_09185c3c");
};
struct C090cf0dc {
    int check(const H090cf0dc &h) __asm__("FUN_086fd83c");
    const char *name() __asm__("FUN_086fcfd8");
    void f(const R090cf0dc &p) __asm__("FUN_090cf0dc");
    char m_cpad_0[148];
    int m_c148;
    char m_cpad_152[28];
    T090cf0dc *m_stub;
};
void C090cf0dc::f(const R090cf0dc &p)
{
    CHBTrace trace(&t090cf0dc);
    const H090cf0dc &h = p.m_head;
    if (check(h))
        return;
    if (p.m_head.m_code == 1009) {
        trace.info(fmt090cf0dc_0, name());
        if (!m_stub)
            hbAssertFailed(1975, file090cf0dc);
        m_stub->c0(p.m_head.m_8);
    } else if (h.m_code == 1008) {
        trace.info(fmt090cf0dc_1, name());
        if (!m_stub)
            hbAssertFailed(1983, file090cf0dc);
        m_stub->c1(h.m_12);
    } else if (h.m_code == 1010) {
        trace.info(fmt090cf0dc_2, name());
        if (!m_stub)
            hbAssertFailed(1991, file090cf0dc);
        m_stub->c2(h.m_16, h.m_20, h.m_24);
    } else if (h.m_code == 1011) {
        trace.info(fmt090cf0dc_3, name());
        if (!m_stub)
            hbAssertFailed(1999, file090cf0dc);
        m_stub->c3();
    } else if (h.m_code == 1012) {
        trace.info(fmt090cf0dc_4, name());
        if (!m_stub)
            hbAssertFailed(2007, file090cf0dc);
        m_stub->c4();
    } else if (h.m_code == 1013) {
        trace.info(fmt090cf0dc_5, name());
        if (!m_stub)
            hbAssertFailed(2015, file090cf0dc);
        m_stub->c5();
    } else if (h.m_code == 1014) {
        trace.info(fmt090cf0dc_6, name());
        if (!m_stub)
            hbAssertFailed(2023, file090cf0dc);
        m_stub->c6();
    } else if (h.m_code == 1015) {
        trace.info(fmt090cf0dc_7, name());
        if (!m_stub)
            hbAssertFailed(2031, file090cf0dc);
        m_stub->c7(h.m_32, h.m_36);
    } else if (h.m_code == 1016) {
        trace.info(fmt090cf0dc_8, name());
        if (!m_stub)
            hbAssertFailed(2039, file090cf0dc);
        m_stub->c8(h.m_40);
    } else if (h.m_code == 1017) {
        trace.info(fmt090cf0dc_9, name());
        if (!m_stub)
            hbAssertFailed(2047, file090cf0dc);
        m_stub->c9(h.m_44, h.m_48, h.m_52);
    } else if (h.m_code == 1000) {
        trace.info(fmt090cf0dc_10, name());
        if (!m_stub)
            hbAssertFailed(2055, file090cf0dc);
        m_stub->c10(h.m_56);
    } else if (h.m_code == 1023) {
        trace.info(fmt090cf0dc_11, name());
        if (!m_stub)
            hbAssertFailed(2063, file090cf0dc);
        m_stub->c11(h.m_60);
    } else if (h.m_code == 1024) {
        trace.info(fmt090cf0dc_12, name());
        if (!m_stub)
            hbAssertFailed(2071, file090cf0dc);
        m_stub->c12(h.m_64);
    } else if (h.m_code == 1026) {
        trace.info(fmt090cf0dc_13, name());
        if (!m_stub)
            hbAssertFailed(2079, file090cf0dc);
        m_stub->c13(h.m_68);
    } else if (h.m_code == 1001) {
        trace.info(fmt090cf0dc_14, name());
        if (!m_stub)
            hbAssertFailed(2087, file090cf0dc);
        m_stub->c14(h.m_72);
    } else if (h.m_code == 1018) {
        trace.info(fmt090cf0dc_15, name());
        if (!m_stub)
            hbAssertFailed(2095, file090cf0dc);
        m_stub->c15(h.m_76);
    } else if (h.m_code == 1019) {
        trace.info(fmt090cf0dc_16, name());
        if (!m_stub)
            hbAssertFailed(2103, file090cf0dc);
        m_stub->c16(h.m_116, h.m_120, h.m_124);
    } else if (h.m_code == 1020) {
        trace.info(fmt090cf0dc_17, name());
        if (!m_stub)
            hbAssertFailed(2111, file090cf0dc);
        m_stub->c17(h.m_128, h.m_132, h.m_136);
    } else if (h.m_code == 1021) {
        trace.info(fmt090cf0dc_18, name());
        if (!m_stub)
            hbAssertFailed(2119, file090cf0dc);
        m_stub->c18(m_c148, h.m_140, h.m_144, h.m_148, h.m_152, h.m_156);
    } else if (h.m_code == 1022) {
        trace.info(fmt090cf0dc_19, name());
        if (!m_stub)
            hbAssertFailed(2127, file090cf0dc);
        m_stub->c19(h.m_160);
    } else if (h.m_code == 1002) {
        trace.info(fmt090cf0dc_20, name());
        if (!m_stub)
            hbAssertFailed(2135, file090cf0dc);
        m_stub->c20(h.m_164);
    } else if (h.m_code == 1025) {
        trace.info(fmt090cf0dc_21, name());
        if (!m_stub)
            hbAssertFailed(2143, file090cf0dc);
        m_stub->c21(h.m_168);
    } else if (h.m_code == 1003) {
        trace.info(fmt090cf0dc_22, name());
        if (!m_stub)
            hbAssertFailed(2151, file090cf0dc);
        m_stub->c22(m_c148, h.m_172, h.m_176, h.m_180);
    } else if (h.m_code == 1004) {
        trace.info(fmt090cf0dc_23, name());
        if (!m_stub)
            hbAssertFailed(2159, file090cf0dc);
        m_stub->c23(h.m_184);
    } else if (h.m_code == 1027) {
        trace.info(fmt090cf0dc_24, name());
        if (!m_stub)
            hbAssertFailed(2167, file090cf0dc);
        m_stub->c24(h.m_188);
    } else if (h.m_code == 1029) {
        trace.info(fmt090cf0dc_25, name());
        if (!m_stub)
            hbAssertFailed(2175, file090cf0dc);
        m_stub->c25(h.m_196);
    } else if (h.m_code == 1005) {
        trace.info(fmt090cf0dc_26, name());
        if (!m_stub)
            hbAssertFailed(2183, file090cf0dc);
        m_stub->c26(m_c148, h.m_200);
    } else if (h.m_code == 1006) {
        trace.info(fmt090cf0dc_27, name());
        if (!m_stub)
            hbAssertFailed(2191, file090cf0dc);
        m_stub->c27();
    } else if (h.m_code == 1007) {
        trace.info(fmt090cf0dc_28, name());
        if (!m_stub)
            hbAssertFailed(2199, file090cf0dc);
        m_stub->c28();
    } else if (h.m_code == 1028) {
        trace.info(fmt090cf0dc_29, name());
        if (!m_stub)
            hbAssertFailed(2207, file090cf0dc);
        m_stub->c29(m_c148, h.m_212);
    }
}

extern const CHBTraceInfo t0908c918 __asm__("d_09d7e5f8");
extern const char file0908c918[] __asm__("d_0998f4a8");
extern const char fmt0908c918_0[] __asm__("d_09990820");
extern const char fmt0908c918_1[] __asm__("d_09990848");
extern const char fmt0908c918_2[] __asm__("d_0999086c");
extern const char fmt0908c918_3[] __asm__("d_09990894");
extern const char fmt0908c918_4[] __asm__("d_099908bc");
extern const char fmt0908c918_5[] __asm__("d_099908e0");
extern const char fmt0908c918_6[] __asm__("d_09990904");
extern const char fmt0908c918_7[] __asm__("d_0999092c");
extern const char fmt0908c918_8[] __asm__("d_09990954");
extern const char fmt0908c918_9[] __asm__("d_09990980");
extern const char fmt0908c918_10[] __asm__("d_099909ac");
extern const char fmt0908c918_11[] __asm__("d_099909d8");
extern const char fmt0908c918_12[] __asm__("d_09990a04");
extern const char fmt0908c918_13[] __asm__("d_09990a28");
extern const char fmt0908c918_14[] __asm__("d_09990a54");
extern const char fmt0908c918_15[] __asm__("d_09990a84");
extern const char fmt0908c918_16[] __asm__("d_09990aac");
extern const char fmt0908c918_17[] __asm__("d_09990ad4");
extern const char fmt0908c918_18[] __asm__("d_09990b00");
extern const char fmt0908c918_19[] __asm__("d_09990b30");
extern const char fmt0908c918_20[] __asm__("d_09990b60");
extern const char fmt0908c918_21[] __asm__("d_09990b90");
extern const char fmt0908c918_22[] __asm__("d_09990bc4");
extern const char fmt0908c918_23[] __asm__("d_09990bec");
extern const char fmt0908c918_24[] __asm__("d_09990c18");
extern const char fmt0908c918_25[] __asm__("d_09990c44");
extern const char fmt0908c918_26[] __asm__("d_09990c6c");
extern const char fmt0908c918_27[] __asm__("d_09990c98");
extern const char fmt0908c918_28[] __asm__("d_09990ccc");
struct V0908c918 { int m_0; };
struct H0908c918 {
    short m_0;
    short m_code;
    char m_pad_4[4];
    V0908c918 m_8;
    char m_pad_12[332];
    long long m_344;
    V0908c918 m_352;
    char m_pad_356[332];
    int m_688;
    long long m_692;
    char m_pad_700[4];
    V0908c918 m_704;
    int m_708;
    long long m_712;
    V0908c918 m_720;
    V0908c918 m_724;
    int m_728;
    V0908c918 m_732;
    char m_pad_736[4];
    V0908c918 m_740;
    char m_pad_744[12];
    int m_756;
    V0908c918 m_760;
    char m_pad_764[16];
    V0908c918 m_780;
    char m_pad_784[12];
    V0908c918 m_796;
    int m_800;
    long long m_804;
    V0908c918 m_812;
    V0908c918 m_816;
    int m_820;
    V0908c918 m_824;
    char m_pad_828[4];
    V0908c918 m_832;
    V0908c918 m_836;
    V0908c918 m_840;
    V0908c918 m_844;
    V0908c918 m_848;
    V0908c918 m_852;
};
struct R0908c918 { char m_0[20]; H0908c918 m_head; };
struct T0908c918 {
    int c0(const int &, const V0908c918 &) __asm__("FUN_091258fc");
    int c1(const int &, long long) __asm__("FUN_09125960");
    int c2(const int &, const V0908c918 &, int) __asm__("FUN_091259c0");
    int c3(const int &, long long) __asm__("FUN_09125a38");
    int c4(const int &) __asm__("FUN_09125a98");
    int c5(const int &, const V0908c918 &, int) __asm__("FUN_09125ae0");
    int c6(const int &, long long, const V0908c918 &) __asm__("FUN_09125b44");
    int c7(const int &, const V0908c918 &, int) __asm__("FUN_09125bac");
    int c8(const int &, const V0908c918 &) __asm__("FUN_09125c10");
    int c9(const int &) __asm__("FUN_09125c78");
    int c10(const int &) __asm__("FUN_09125cc0");
    int c11(const int &, const V0908c918 &) __asm__("FUN_09126534");
    int c12(const int &, int) __asm__("FUN_09125d08");
    int c13(const int &, const V0908c918 &) __asm__("FUN_09126604");
    int c14(const int &, const V0908c918 &) __asm__("FUN_0912666c");
    int c15(const int &, const V0908c918 &, int) __asm__("FUN_09125d5c");
    int c16(const int &, long long, const V0908c918 &) __asm__("FUN_09125dc0");
    int c17(const int &, const V0908c918 &, int) __asm__("FUN_09125e28");
    int c18(const int &, const V0908c918 &) __asm__("FUN_09125e8c");
    int c19(const int &) __asm__("FUN_09125ef4");
    int c20(const int &) __asm__("FUN_09125f3c");
    int c21(const int &) __asm__("FUN_09125f84");
    int c22(const int &, const V0908c918 &) __asm__("FUN_09125fcc");
    int c23(const int &, const V0908c918 &) __asm__("FUN_09126024");
    int c24(const int &, const V0908c918 &) __asm__("FUN_0912608c");
    void c25(const V0908c918 &) __asm__("FUN_091260f4");
    int c26(const int &, const V0908c918 &) __asm__("FUN_0912613c");
    int c27(const int &, const V0908c918 &) __asm__("FUN_0912659c");
    int c28(const int &) __asm__("FUN_09126194");
};
struct C0908c918 {
    int check(const H0908c918 &h) __asm__("FUN_086fd83c");
    const char *name() __asm__("FUN_086fcfd8");
    void f(const R0908c918 &p) __asm__("FUN_0908c918");
    char m_cpad_0[148];
    int m_c148;
    char m_cpad_152[28];
    T0908c918 *m_stub;
};
void C0908c918::f(const R0908c918 &p)
{
    CHBTrace trace(&t0908c918);
    const H0908c918 &h = p.m_head;
    if (check(h))
        return;
    if (h.m_code == 1000) {
        trace.info(fmt0908c918_0, name());
        if (!m_stub)
            hbAssertFailed(1896, file0908c918);
        m_stub->c0(m_c148, p.m_head.m_8);
    } else if (h.m_code == 1001) {
        trace.info(fmt0908c918_1, name());
        if (!m_stub)
            hbAssertFailed(1904, file0908c918);
        m_stub->c1(m_c148, h.m_344);
    } else if (h.m_code == 1002) {
        trace.info(fmt0908c918_2, name());
        if (!m_stub)
            hbAssertFailed(1912, file0908c918);
        m_stub->c2(m_c148, h.m_352, h.m_688);
    } else if (h.m_code == 1003) {
        trace.info(fmt0908c918_3, name());
        if (!m_stub)
            hbAssertFailed(1920, file0908c918);
        m_stub->c3(m_c148, h.m_692);
    } else if (h.m_code == 1004) {
        trace.info(fmt0908c918_4, name());
        if (!m_stub)
            hbAssertFailed(1928, file0908c918);
        m_stub->c4(m_c148);
    } else if (h.m_code == 1005) {
        trace.info(fmt0908c918_5, name());
        if (!m_stub)
            hbAssertFailed(1936, file0908c918);
        m_stub->c5(m_c148, h.m_704, h.m_708);
    } else if (h.m_code == 1006) {
        trace.info(fmt0908c918_6, name());
        if (!m_stub)
            hbAssertFailed(1944, file0908c918);
        m_stub->c6(m_c148, h.m_712, h.m_720);
    } else if (h.m_code == 1007) {
        trace.info(fmt0908c918_7, name());
        if (!m_stub)
            hbAssertFailed(1952, file0908c918);
        m_stub->c7(m_c148, h.m_724, h.m_728);
    } else if (h.m_code == 1008) {
        trace.info(fmt0908c918_8, name());
        if (!m_stub)
            hbAssertFailed(1960, file0908c918);
        m_stub->c8(m_c148, h.m_732);
    } else if (h.m_code == 1009) {
        trace.info(fmt0908c918_9, name());
        if (!m_stub)
            hbAssertFailed(1968, file0908c918);
        m_stub->c9(m_c148);
    } else if (h.m_code == 1010) {
        trace.info(fmt0908c918_10, name());
        if (!m_stub)
            hbAssertFailed(1976, file0908c918);
        m_stub->c10(m_c148);
    } else if (h.m_code == 1011) {
        trace.info(fmt0908c918_11, name());
        if (!m_stub)
            hbAssertFailed(1984, file0908c918);
        m_stub->c11(m_c148, h.m_740);
    } else if (h.m_code == 1012) {
        trace.info(fmt0908c918_12, name());
        if (!m_stub)
            hbAssertFailed(1992, file0908c918);
        m_stub->c12(m_c148, h.m_756);
    } else if (h.m_code == 1013) {
        trace.info(fmt0908c918_13, name());
        if (!m_stub)
            hbAssertFailed(2000, file0908c918);
        m_stub->c13(m_c148, h.m_760);
    } else if (h.m_code == 1014) {
        trace.info(fmt0908c918_14, name());
        if (!m_stub)
            hbAssertFailed(2008, file0908c918);
        m_stub->c14(m_c148, h.m_780);
    } else if (h.m_code == 1015) {
        trace.info(fmt0908c918_15, name());
        if (!m_stub)
            hbAssertFailed(2016, file0908c918);
        m_stub->c15(m_c148, h.m_796, h.m_800);
    } else if (h.m_code == 1016) {
        trace.info(fmt0908c918_16, name());
        if (!m_stub)
            hbAssertFailed(2024, file0908c918);
        m_stub->c16(m_c148, h.m_804, h.m_812);
    } else if (h.m_code == 1017) {
        trace.info(fmt0908c918_17, name());
        if (!m_stub)
            hbAssertFailed(2032, file0908c918);
        m_stub->c17(m_c148, h.m_816, h.m_820);
    } else if (h.m_code == 1018) {
        trace.info(fmt0908c918_18, name());
        if (!m_stub)
            hbAssertFailed(2040, file0908c918);
        m_stub->c18(m_c148, h.m_824);
    } else if (h.m_code == 1019) {
        trace.info(fmt0908c918_19, name());
        if (!m_stub)
            hbAssertFailed(2048, file0908c918);
        m_stub->c19(m_c148);
    } else if (h.m_code == 1020) {
        trace.info(fmt0908c918_20, name());
        if (!m_stub)
            hbAssertFailed(2056, file0908c918);
        m_stub->c20(m_c148);
    } else if (h.m_code == 1021) {
        trace.info(fmt0908c918_21, name());
        if (!m_stub)
            hbAssertFailed(2064, file0908c918);
        m_stub->c21(m_c148);
    } else if (h.m_code == 1022) {
        trace.info(fmt0908c918_22, name());
        if (!m_stub)
            hbAssertFailed(2072, file0908c918);
        m_stub->c22(m_c148, h.m_832);
    } else if (h.m_code == 1023) {
        trace.info(fmt0908c918_23, name());
        if (!m_stub)
            hbAssertFailed(2080, file0908c918);
        m_stub->c23(m_c148, h.m_836);
    } else if (h.m_code == 1024) {
        trace.info(fmt0908c918_24, name());
        if (!m_stub)
            hbAssertFailed(2088, file0908c918);
        m_stub->c24(m_c148, h.m_840);
    } else if (h.m_code == 1025) {
        trace.info(fmt0908c918_25, name());
        if (!m_stub)
            hbAssertFailed(2096, file0908c918);
        m_stub->c25(h.m_844);
    } else if (h.m_code == 1026) {
        trace.info(fmt0908c918_26, name());
        if (!m_stub)
            hbAssertFailed(2104, file0908c918);
        m_stub->c26(m_c148, h.m_848);
    } else if (h.m_code == 1027) {
        trace.info(fmt0908c918_27, name());
        if (!m_stub)
            hbAssertFailed(2112, file0908c918);
        m_stub->c27(m_c148, h.m_852);
    } else if (h.m_code == 1028) {
        trace.info(fmt0908c918_28, name());
        if (!m_stub)
            hbAssertFailed(2120, file0908c918);
        m_stub->c28(m_c148);
    }
}
