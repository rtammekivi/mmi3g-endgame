/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int chkH(char *self, char *p) __asm__("FUN_086fd83c");
int nameH(char *self) __asm__("FUN_086fcfd8");

struct SubH {
    char m_pad[56];
    char *m_56;
};

extern const CHBTraceInfo t09113530 __asm__("0x09d7fe58");
extern const char file09113530[] __asm__("s_099cb4cc");
extern const char fmt09113530_0[] __asm__("s_099cba38");
extern const char fmt09113530_1[] __asm__("s_099cba5c");
extern const char fmt09113530_2[] __asm__("s_099cba80");
void g09113530_0(char *o, char *, unsigned char) __asm__("FUN_091b8ea8");
void g09113530_1(char *o, char *) __asm__("FUN_091b8eec");
void g09113530_2(char *o, char *) __asm__("FUN_091b8f28");

void f09113530(char *self, char *p) __asm__("FUN_09113530");
void f09113530(char *self, char *p)
{
    CHBTrace trace(&t09113530);
    if (chkH(self, p + 20))
        return;
    SubH *s;
    if (*(short *)(p + 22) == 1000) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt09113530_0, n);
        if (!s->m_56)
            hbAssertFailed(860, file09113530);
        g09113530_0(s->m_56, p + 28, *(unsigned char *)(p + 32));
    } else if (*(short *)(p + 22) == 1001) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt09113530_1, n);
        if (!s->m_56)
            hbAssertFailed(868, file09113530);
        g09113530_1(s->m_56, p + 36);
    } else if (*(short *)(p + 22) == 1002) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt09113530_2, n);
        if (!s->m_56)
            hbAssertFailed(876, file09113530);
        g09113530_2(s->m_56, p + 44);
    }
    __asm__ volatile("" : : "r"(p));
}

extern const CHBTraceInfo t0911584c __asm__("0x09d7fef8");
extern const char file0911584c[] __asm__("s_099cc09c");
extern const char fmt0911584c_0[] __asm__("s_099cc8fc");
extern const char fmt0911584c_1[] __asm__("s_099cc920");
extern const char fmt0911584c_2[] __asm__("s_099cc948");
extern const char fmt0911584c_3[] __asm__("s_099cc970");
extern const char fmt0911584c_4[] __asm__("s_099cc994");
extern const char fmt0911584c_5[] __asm__("s_099cc9b8");
extern const char fmt0911584c_6[] __asm__("s_099cc9dc");
int g0911584c_0(char *o, char *, char *) __asm__("FUN_08737c84");
int g0911584c_1(char *o, char *, unsigned char, char *, char *, char *, unsigned char) __asm__("FUN_08737cd8");
int g0911584c_2(char *o, char *, char *) __asm__("FUN_08737d6c");
int g0911584c_3(char *o, char *, char *) __asm__("FUN_08737dd0");
int g0911584c_4(char *o, char *, int) __asm__("FUN_08737e34");
int g0911584c_5(char *o, char *, int) __asm__("FUN_08737e88");
int g0911584c_6(char *o, char *, int) __asm__("FUN_08737edc");

void f0911584c(char *self, char *p) __asm__("FUN_0911584c");
void f0911584c(char *self, char *p)
{
    CHBTrace trace(&t0911584c);
    char *q = p + 20;
    if (chkH(self, q))
        return;
    if (*(short *)(p + 22) == 1000) {
        int n = nameH(self);
        SubH *s = (SubH *)(self + 124);
        trace.info(fmt0911584c_0, n);
        if (!s->m_56)
            hbAssertFailed(650, file0911584c);
        g0911584c_0(s->m_56, self + 148, p + 28);
    } else if (*(short *)(q + 2) == 1001) {
        int n = nameH(self);
        SubH *s = (SubH *)(self + 124);
        trace.info(fmt0911584c_1, n);
        if (!s->m_56)
            hbAssertFailed(658, file0911584c);
        g0911584c_1(s->m_56, self + 148, *(unsigned char *)(p + 32), p + 36, p + 40, p + 44, *(unsigned char *)(p + 48));
    } else if (*(short *)(q + 2) == 1002) {
        int n = nameH(self);
        SubH *s = (SubH *)(self + 124);
        trace.info(fmt0911584c_2, n);
        if (!s->m_56)
            hbAssertFailed(666, file0911584c);
        g0911584c_2(s->m_56, self + 148, p + 52);
    } else if (*(short *)(q + 2) == 1003) {
        int n = nameH(self);
        SubH *s = (SubH *)(self + 124);
        trace.info(fmt0911584c_3, n);
        if (!s->m_56)
            hbAssertFailed(674, file0911584c);
        g0911584c_3(s->m_56, self + 148, p + 56);
    } else if (*(short *)(q + 2) == 1004) {
        int n = nameH(self);
        SubH *s = (SubH *)(self + 124);
        trace.info(fmt0911584c_4, n);
        if (!s->m_56)
            hbAssertFailed(682, file0911584c);
        g0911584c_4(s->m_56, self + 148, *(int *)(q + 40));
    } else if (*(short *)(q + 2) == 1005) {
        int n = nameH(self);
        SubH *s = (SubH *)(self + 124);
        trace.info(fmt0911584c_5, n);
        if (!s->m_56)
            hbAssertFailed(690, file0911584c);
        g0911584c_5(s->m_56, self + 148, *(int *)(q + 44));
    } else if (*(short *)(q + 2) == 1006) {
        int n = nameH(self);
        SubH *s = (SubH *)(self + 124);
        trace.info(fmt0911584c_6, n);
        if (!s->m_56)
            hbAssertFailed(698, file0911584c);
        g0911584c_6(s->m_56, self + 148, *(int *)(q + 48));
    }
    __asm__ volatile("" : : "r"(p));
}

extern const CHBTraceInfo t09117c5c __asm__("0x09d7ff98");
extern const char file09117c5c[] __asm__("s_099cd268");
extern const char fmt09117c5c_0[] __asm__("s_099cd720");
extern const char fmt09117c5c_1[] __asm__("s_099cd744");
void g09117c5c_0(char *o, unsigned short) __asm__("FUN_091bdc48");
void g09117c5c_1(char *o, unsigned short) __asm__("FUN_091bdc80");

void f09117c5c(char *self, char *p) __asm__("FUN_09117c5c");
void f09117c5c(char *self, char *p)
{
    CHBTrace trace(&t09117c5c);
    if (chkH(self, p + 20))
        return;
    SubH *s;
    if (*(short *)(p + 22) == 1000) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt09117c5c_0, n);
        if (!s->m_56)
            hbAssertFailed(419, file09117c5c);
        g09117c5c_0(s->m_56, *(unsigned short *)(p + 28));
    } else if (*(short *)(p + 22) == 1001) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt09117c5c_1, n);
        if (!s->m_56)
            hbAssertFailed(427, file09117c5c);
        g09117c5c_1(s->m_56, *(unsigned short *)(p + 30));
    }
    __asm__ volatile("" : : "r"(p));
}

extern const CHBTraceInfo t0911ac50 __asm__("0x09d80038");
extern const char file0911ac50[] __asm__("s_099cdd18");
extern const char fmt0911ac50_0[] __asm__("s_099cebcc");
extern const char fmt0911ac50_1[] __asm__("s_099cebf4");
extern const char fmt0911ac50_2[] __asm__("s_099cec20");
extern const char fmt0911ac50_3[] __asm__("s_099cec48");
extern const char fmt0911ac50_4[] __asm__("s_099cec74");
extern const char fmt0911ac50_5[] __asm__("s_099ceca0");
extern const char fmt0911ac50_6[] __asm__("s_099cecc8");
extern const char fmt0911ac50_7[] __asm__("s_099cecf4");
extern const char fmt0911ac50_8[] __asm__("s_099ced20");
extern const char fmt0911ac50_9[] __asm__("s_099ced4c");
extern const char fmt0911ac50_10[] __asm__("s_099ced7c");
extern const char fmt0911ac50_11[] __asm__("s_099ceda0");
extern const char fmt0911ac50_12[] __asm__("s_099cedc8");
extern const char fmt0911ac50_13[] __asm__("s_099cedf4");
extern const char fmt0911ac50_14[] __asm__("s_099cee18");
extern const char fmt0911ac50_15[] __asm__("s_099cee40");
extern const char fmt0911ac50_16[] __asm__("s_099cee70");
extern const char fmt0911ac50_17[] __asm__("s_099cee9c");
void g0911ac50_0(char *o, int, char *) __asm__("FUN_091c1028");
void g0911ac50_1(char *o, char *, char *) __asm__("FUN_091c1064");
void g0911ac50_2(char *o, char *) __asm__("FUN_091c10a4");
void g0911ac50_3(char *o, char *) __asm__("FUN_091c10dc");
void g0911ac50_4(char *o, char *) __asm__("FUN_091c1114");
void g0911ac50_5(char *o, char *) __asm__("FUN_091c114c");
void g0911ac50_6(char *o, int) __asm__("FUN_091c1184");
void g0911ac50_7(char *o, int) __asm__("FUN_091c11bc");
void g0911ac50_8(char *o, char *, char *) __asm__("FUN_091c11f4");
void g0911ac50_9(char *o, char *) __asm__("FUN_091c1724");
void g0911ac50_10(char *o, char *, char *) __asm__("FUN_091c1234");
void g0911ac50_11(char *o, char *) __asm__("FUN_091c1278");
void g0911ac50_12(char *o, int, char *) __asm__("FUN_091c12b0");
void g0911ac50_13(char *o, char) __asm__("FUN_091c12ec");
void g0911ac50_14(char *o, char *, char *) __asm__("FUN_091c1328");
void g0911ac50_15(char *o, int) __asm__("FUN_091c1368");
void g0911ac50_16(char *o) __asm__("FUN_091c13a0");
void g0911ac50_17(char *o) __asm__("FUN_091c13c8");

void f0911ac50(char *self, char *p) __asm__("FUN_0911ac50");
void f0911ac50(char *self, char *p)
{
    CHBTrace trace(&t0911ac50);
    char *q = p + 20;
    if (chkH(self, q))
        return;
    SubH *s;
    if (*(short *)(p + 22) == 1000) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt0911ac50_0, n);
        if (!s->m_56)
            hbAssertFailed(1652, file0911ac50);
        g0911ac50_0(s->m_56, *(int *)(q + 8), p + 32);
    } else if (*(short *)(q + 2) == 1001) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt0911ac50_1, n);
        if (!s->m_56)
            hbAssertFailed(1660, file0911ac50);
        g0911ac50_1(s->m_56, p + 36, p + 40);
    } else if (*(short *)(q + 2) == 1002) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt0911ac50_2, n);
        if (!s->m_56)
            hbAssertFailed(1668, file0911ac50);
        g0911ac50_2(s->m_56, p + 44);
    } else if (*(short *)(q + 2) == 1003) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt0911ac50_3, n);
        if (!s->m_56)
            hbAssertFailed(1676, file0911ac50);
        g0911ac50_3(s->m_56, p + 48);
    } else if (*(short *)(q + 2) == 1004) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt0911ac50_4, n);
        if (!s->m_56)
            hbAssertFailed(1684, file0911ac50);
        g0911ac50_4(s->m_56, p + 52);
    } else if (*(short *)(q + 2) == 1005) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt0911ac50_5, n);
        if (!s->m_56)
            hbAssertFailed(1692, file0911ac50);
        g0911ac50_5(s->m_56, p + 56);
    } else if (*(short *)(q + 2) == 1006) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt0911ac50_6, n);
        if (!s->m_56)
            hbAssertFailed(1700, file0911ac50);
        g0911ac50_6(s->m_56, *(int *)(q + 40));
    } else if (*(short *)(q + 2) == 1007) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt0911ac50_7, n);
        if (!s->m_56)
            hbAssertFailed(1708, file0911ac50);
        g0911ac50_7(s->m_56, *(int *)(q + 44));
    } else if (*(short *)(q + 2) == 1008) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt0911ac50_8, n);
        if (!s->m_56)
            hbAssertFailed(1716, file0911ac50);
        g0911ac50_8(s->m_56, q + 48, q + 52);
    } else if (*(short *)(q + 2) == 1009) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt0911ac50_9, n);
        if (!s->m_56)
            hbAssertFailed(1724, file0911ac50);
        g0911ac50_9(s->m_56, q + 56);
    } else if (*(short *)(q + 2) == 1010) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt0911ac50_10, n);
        if (!s->m_56)
            hbAssertFailed(1732, file0911ac50);
        g0911ac50_10(s->m_56, q + 72, q + 76);
    } else if (*(short *)(q + 2) == 1011) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt0911ac50_11, n);
        if (!s->m_56)
            hbAssertFailed(1740, file0911ac50);
        g0911ac50_11(s->m_56, q + 80);
    } else if (*(short *)(q + 2) == 1012) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt0911ac50_12, n);
        if (!s->m_56)
            hbAssertFailed(1748, file0911ac50);
        g0911ac50_12(s->m_56, *(int *)(q + 84), q + 88);
    } else if (*(short *)(q + 2) == 1013) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt0911ac50_13, n);
        if (!s->m_56)
            hbAssertFailed(1756, file0911ac50);
        g0911ac50_13(s->m_56, *(char *)(q + 92));
    } else if (*(short *)(q + 2) == 1014) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt0911ac50_14, n);
        if (!s->m_56)
            hbAssertFailed(1764, file0911ac50);
        g0911ac50_14(s->m_56, q + 96, q + 100);
    } else if (*(short *)(q + 2) == 1015) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt0911ac50_15, n);
        if (!s->m_56)
            hbAssertFailed(1772, file0911ac50);
        g0911ac50_15(s->m_56, *(int *)(q + 104));
    } else if (*(short *)(q + 2) == 1016) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt0911ac50_16, n);
        if (!s->m_56)
            hbAssertFailed(1780, file0911ac50);
        g0911ac50_16(s->m_56);
    } else if (*(short *)(q + 2) == 1017) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt0911ac50_17, n);
        if (!s->m_56)
            hbAssertFailed(1788, file0911ac50);
        g0911ac50_17(s->m_56);
    }
    __asm__ volatile("" : : "r"(p));
}

extern const CHBTraceInfo t09120a64 __asm__("0x09d80178");
extern const char file09120a64[] __asm__("s_099d0d34");
extern const char fmt09120a64_0[] __asm__("s_099d124c");
extern const char fmt09120a64_1[] __asm__("s_099d1274");
extern const char fmt09120a64_2[] __asm__("s_099d129c");
void g09120a64_0(char *o, short) __asm__("FUN_091c6934");
void g09120a64_1(char *o, char *) __asm__("FUN_091c696c");
void g09120a64_2(char *o, char *) __asm__("FUN_091c69a0");

void f09120a64(char *self, char *p) __asm__("FUN_09120a64");
void f09120a64(char *self, char *p)
{
    CHBTrace trace(&t09120a64);
    if (chkH(self, p + 20))
        return;
    SubH *s;
    if (*(short *)(p + 22) == 1000) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt09120a64_0, n);
        if (!s->m_56)
            hbAssertFailed(428, file09120a64);
        g09120a64_0(s->m_56, *(short *)(p + 28));
    } else if (*(short *)(p + 22) == 1001) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt09120a64_1, n);
        if (!s->m_56)
            hbAssertFailed(436, file09120a64);
        g09120a64_1(s->m_56, p + 32);
    } else if (*(short *)(p + 22) == 1002) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt09120a64_2, n);
        if (!s->m_56)
            hbAssertFailed(444, file09120a64);
        g09120a64_2(s->m_56, p + 36);
    }
    __asm__ volatile("" : : "r"(p));
}

extern const CHBTraceInfo t0905d484 __asm__("0x09d7df38");
extern const char file0905d484[] __asm__("s_0998a850");
extern const char fmt0905d484_0[] __asm__("s_0998aca4");
int g0905d484_0(char *o, char *, int) __asm__("FUN_0906ef00");

void f0905d484(char *self, char *p) __asm__("FUN_0905d484");
void f0905d484(char *self, char *p)
{
    CHBTrace trace(&t0905d484);
    char *h = p + 20;
    if (chkH(self, h))
        return;
    short code = *(short *)(p + 22);
    __asm__ volatile("" : : "r"(p));
    if (code == 1000) {
        int n = nameH(self);
        SubH *s = (SubH *)(self + 124);
        trace.info(fmt0905d484_0, n);
        if (!s->m_56)
            hbAssertFailed(409, file0905d484);
        g0905d484_0(s->m_56, self + 148, *(int *)(h + 8));
    }
}
