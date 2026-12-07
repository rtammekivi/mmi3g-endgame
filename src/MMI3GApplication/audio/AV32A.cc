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

extern const CHBTraceInfo t09093eb4 __asm__("0x09d7e738");
extern const char file09093eb4[] __asm__("s_09992d0c");
extern const char fmt09093eb4_0[] __asm__("s_099934dc");
extern const char fmt09093eb4_1[] __asm__("s_09993508");
extern const char fmt09093eb4_2[] __asm__("s_09993534");
extern const char fmt09093eb4_3[] __asm__("s_09993560");
extern const char fmt09093eb4_4[] __asm__("s_09993594");
extern const char fmt09093eb4_5[] __asm__("s_099935d4");
void g09093eb4_0(char *o, char *) __asm__("FUN_09131e58");
void g09093eb4_1(char *o, char *) __asm__("FUN_09131e8c");
void g09093eb4_2(char *o, char *) __asm__("FUN_09131ec0");
void g09093eb4_3(char *o, char *) __asm__("FUN_09131ef4");
void g09093eb4_4(char *o, char *) __asm__("FUN_09131f28");
void g09093eb4_5(char *o, char *) __asm__("FUN_09131f5c");

void f09093eb4(char *self, char *p) __asm__("FUN_09093eb4");
void f09093eb4(char *self, char *p)
{
    CHBTrace trace(&t09093eb4);
    if (chkH(self, p + 20))
        return;
    SubH *s;
    if (*(short *)(p + 22) == 1000) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt09093eb4_0, n);
        if (!s->m_56)
            hbAssertFailed(480, file09093eb4);
        g09093eb4_0(s->m_56, p + 28);
    } else if (*(short *)(p + 22) == 1001) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt09093eb4_1, n);
        if (!s->m_56)
            hbAssertFailed(488, file09093eb4);
        g09093eb4_1(s->m_56, p + 32);
    } else if (*(short *)(p + 22) == 1002) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt09093eb4_2, n);
        if (!s->m_56)
            hbAssertFailed(496, file09093eb4);
        g09093eb4_2(s->m_56, p + 36);
    } else if (*(short *)(p + 22) == 1003) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt09093eb4_3, n);
        if (!s->m_56)
            hbAssertFailed(504, file09093eb4);
        g09093eb4_3(s->m_56, p + 40);
    } else if (*(short *)(p + 22) == 1004) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt09093eb4_4, n);
        if (!s->m_56)
            hbAssertFailed(512, file09093eb4);
        g09093eb4_4(s->m_56, p + 44);
    } else if (*(short *)(p + 22) == 1005) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt09093eb4_5, n);
        if (!s->m_56)
            hbAssertFailed(520, file09093eb4);
        g09093eb4_5(s->m_56, p + 48);
    }
    __asm__ volatile("" : : "r"(p));
}

extern const CHBTraceInfo t09091768 __asm__("0x09d7e698");
extern const char file09091768[] __asm__("s_09991830");
extern const char fmt09091768_0[] __asm__("s_099922bc");
extern const char fmt09091768_1[] __asm__("s_099922e4");
extern const char fmt09091768_2[] __asm__("s_09992314");
extern const char fmt09091768_3[] __asm__("s_0999233c");
extern const char fmt09091768_4[] __asm__("s_09992364");
extern const char fmt09091768_5[] __asm__("s_09992388");
extern const char fmt09091768_6[] __asm__("s_099923ac");
extern const char fmt09091768_7[] __asm__("s_099923d0");
extern const char fmt09091768_8[] __asm__("s_09992404");
extern const char fmt09091768_9[] __asm__("s_09992424");
extern const char fmt09091768_10[] __asm__("s_09992450");
void g09091768_0(char *o, char *) __asm__("FUN_0912bd58");
void g09091768_1(char *o, int) __asm__("FUN_0912bd8c");
void g09091768_2(char *o, int, unsigned short) __asm__("FUN_0912bdc0");
void g09091768_3(char *o, char *) __asm__("FUN_0912be04");
void g09091768_4(char *o, char *) __asm__("FUN_0912be3c");
void g09091768_5(char *o, int) __asm__("FUN_0912be74");
void g09091768_6(char *o, char *) __asm__("FUN_0912beac");
void g09091768_7(char *o, char *) __asm__("FUN_0912bee4");
void g09091768_8(char *o, char *) __asm__("FUN_0912bf1c");
void g09091768_9(char *o, int, char *, unsigned short) __asm__("FUN_0912bf54");
void g09091768_10(char *o, char *) __asm__("FUN_0912bfa0");

void f09091768(char *self, char *p) __asm__("FUN_09091768");
void f09091768(char *self, char *p)
{
    CHBTrace trace(&t09091768);
    char *q = p + 20;
    if (chkH(self, q))
        return;
    SubH *s;
    if (*(short *)(p + 22) == 1000) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt09091768_0, n);
        if (!s->m_56)
            hbAssertFailed(1332, file09091768);
        g09091768_0(s->m_56, p + 28);
    } else if (*(short *)(q + 2) == 1001) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt09091768_1, n);
        if (!s->m_56)
            hbAssertFailed(1340, file09091768);
        g09091768_1(s->m_56, *(int *)(q + 12));
    } else if (*(short *)(q + 2) == 1002) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt09091768_2, n);
        if (!s->m_56)
            hbAssertFailed(1348, file09091768);
        g09091768_2(s->m_56, *(int *)(q + 16), *(unsigned short *)(p + 40));
    } else if (*(short *)(q + 2) == 1003) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt09091768_3, n);
        if (!s->m_56)
            hbAssertFailed(1356, file09091768);
        g09091768_3(s->m_56, p + 44);
    } else if (*(short *)(q + 2) == 1004) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt09091768_4, n);
        if (!s->m_56)
            hbAssertFailed(1364, file09091768);
        g09091768_4(s->m_56, p + 48);
    } else if (*(short *)(q + 2) == 1005) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt09091768_5, n);
        if (!s->m_56)
            hbAssertFailed(1372, file09091768);
        g09091768_5(s->m_56, *(int *)(q + 32));
    } else if (*(short *)(q + 2) == 1006) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt09091768_6, n);
        if (!s->m_56)
            hbAssertFailed(1380, file09091768);
        g09091768_6(s->m_56, p + 56);
    } else if (*(short *)(q + 2) == 1007) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt09091768_7, n);
        if (!s->m_56)
            hbAssertFailed(1388, file09091768);
        g09091768_7(s->m_56, q + 40);
    } else if (*(short *)(q + 2) == 1008) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt09091768_8, n);
        if (!s->m_56)
            hbAssertFailed(1396, file09091768);
        g09091768_8(s->m_56, q + 44);
    } else if (*(short *)(q + 2) == 1009) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt09091768_9, n);
        if (!s->m_56)
            hbAssertFailed(1404, file09091768);
        g09091768_9(s->m_56, *(int *)(q + 48), q + 52, *(unsigned short *)(q + 56));
    } else if (*(short *)(q + 2) == 1010) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt09091768_10, n);
        if (!s->m_56)
            hbAssertFailed(1412, file09091768);
        g09091768_10(s->m_56, q + 60);
    }
    __asm__ volatile("" : : "r"(p));
}

extern const CHBTraceInfo t090bef48 __asm__("0x09d7eeb8");
extern const char file090bef48[] __asm__("s_099a72dc");
extern const char fmt090bef48_0[] __asm__("s_099a7f78");
extern const char fmt090bef48_1[] __asm__("s_099a7fa0");
extern const char fmt090bef48_2[] __asm__("s_099a7fc8");
extern const char fmt090bef48_3[] __asm__("s_099a7ff0");
extern const char fmt090bef48_4[] __asm__("s_099a801c");
extern const char fmt090bef48_5[] __asm__("s_099a8048");
extern const char fmt090bef48_6[] __asm__("s_099a806c");
extern const char fmt090bef48_7[] __asm__("s_099a8094");
extern const char fmt090bef48_8[] __asm__("s_099a80c8");
extern const char fmt090bef48_9[] __asm__("s_099a80f8");
extern const char fmt090bef48_10[] __asm__("s_099a812c");
void g090bef48_0(char *o, char *, int, unsigned short, unsigned char, unsigned short, unsigned char) __asm__("FUN_0916a574");
void g090bef48_1(char *o, char *) __asm__("FUN_0916a5f0");
void g090bef48_2(char *o, char *, unsigned short, unsigned char, int, char *) __asm__("FUN_0916a628");
void g090bef48_3(char *o, unsigned short, unsigned char, int, unsigned short) __asm__("FUN_0916a698");
void g090bef48_4(char *o, char *) __asm__("FUN_0916a6f4");
void g090bef48_5(char *o, int) __asm__("FUN_0916a72c");
void g090bef48_6(char *o, char *) __asm__("FUN_0916a764");
void g090bef48_7(char *o, char *) __asm__("FUN_0916a79c");
void g090bef48_8(char *o, char *) __asm__("FUN_0916a7d4");
void g090bef48_9(char *o, unsigned short) __asm__("FUN_0916a80c");
void g090bef48_10(char *o, char *) __asm__("FUN_0916a844");

void f090bef48(char *self, char *p) __asm__("FUN_090bef48");
void f090bef48(char *self, char *p)
{
    CHBTrace trace(&t090bef48);
    char *q = p + 20;
    if (chkH(self, q))
        return;
    SubH *s;
    if (*(short *)(p + 22) == 1000) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090bef48_0, n);
        if (!s->m_56)
            hbAssertFailed(1542, file090bef48);
        g090bef48_0(s->m_56, p + 28, *(int *)(q + 12), *(unsigned short *)(p + 36), *(unsigned char *)(p + 38), *(unsigned short *)(p + 40), *(unsigned char *)(p + 42));
    } else if (*(short *)(q + 2) == 1001) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090bef48_1, n);
        if (!s->m_56)
            hbAssertFailed(1550, file090bef48);
        g090bef48_1(s->m_56, p + 44);
    } else if (*(short *)(q + 2) == 1002) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090bef48_2, n);
        if (!s->m_56)
            hbAssertFailed(1558, file090bef48);
        g090bef48_2(s->m_56, p + 48, *(unsigned short *)(p + 52), *(unsigned char *)(p + 54), *(int *)(q + 36), p + 60);
    } else if (*(short *)(q + 2) == 1003) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090bef48_3, n);
        if (!s->m_56)
            hbAssertFailed(1566, file090bef48);
        g090bef48_3(s->m_56, *(unsigned short *)(p + 64), *(unsigned char *)(p + 66), *(int *)(q + 48), *(unsigned short *)(p + 72));
    } else if (*(short *)(q + 2) == 1004) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090bef48_4, n);
        if (!s->m_56)
            hbAssertFailed(1574, file090bef48);
        g090bef48_4(s->m_56, p + 76);
    } else if (*(short *)(q + 2) == 1005) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090bef48_5, n);
        if (!s->m_56)
            hbAssertFailed(1582, file090bef48);
        g090bef48_5(s->m_56, *(int *)(q + 60));
    } else if (*(short *)(q + 2) == 1006) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090bef48_6, n);
        if (!s->m_56)
            hbAssertFailed(1590, file090bef48);
        g090bef48_6(s->m_56, p + 84);
    } else if (*(short *)(q + 2) == 1007) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090bef48_7, n);
        if (!s->m_56)
            hbAssertFailed(1598, file090bef48);
        g090bef48_7(s->m_56, q + 68);
    } else if (*(short *)(q + 2) == 1008) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090bef48_8, n);
        if (!s->m_56)
            hbAssertFailed(1606, file090bef48);
        g090bef48_8(s->m_56, q + 72);
    } else if (*(short *)(q + 2) == 1009) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090bef48_9, n);
        if (!s->m_56)
            hbAssertFailed(1614, file090bef48);
        g090bef48_9(s->m_56, *(unsigned short *)(q + 76));
    } else if (*(short *)(q + 2) == 1010) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090bef48_10, n);
        if (!s->m_56)
            hbAssertFailed(1622, file090bef48);
        g090bef48_10(s->m_56, q + 80);
    }
    __asm__ volatile("" : : "r"(p));
}

extern const CHBTraceInfo t090b2abc __asm__("0x09d7ec38");
extern const char file090b2abc[] __asm__("s_099a0f9c");
extern const char fmt090b2abc_0[] __asm__("s_099a1c20");
extern const char fmt090b2abc_1[] __asm__("s_099a1c50");
extern const char fmt090b2abc_2[] __asm__("s_099a1c84");
extern const char fmt090b2abc_3[] __asm__("s_099a1cc0");
extern const char fmt090b2abc_4[] __asm__("s_099a1cf4");
extern const char fmt090b2abc_5[] __asm__("s_099a1d28");
extern const char fmt090b2abc_6[] __asm__("s_099a1d60");
extern const char fmt090b2abc_7[] __asm__("s_099a1d94");
extern const char fmt090b2abc_8[] __asm__("s_099a1dc4");
extern const char fmt090b2abc_9[] __asm__("s_099a1df4");
extern const char fmt090b2abc_10[] __asm__("s_099a1e20");
extern const char fmt090b2abc_11[] __asm__("s_099a1e50");
extern const char fmt090b2abc_12[] __asm__("s_099a1e7c");
extern const char fmt090b2abc_13[] __asm__("s_099a1ea8");
void g090b2abc_0(char *o, int) __asm__("FUN_0915b320");
void g090b2abc_1(char *o, int) __asm__("FUN_0915b354");
void g090b2abc_2(char *o, char *) __asm__("FUN_0915b388");
void g090b2abc_3(char *o, int) __asm__("FUN_0915b3c0");
void g090b2abc_4(char *o, int) __asm__("FUN_0915b3f4");
void g090b2abc_5(char *o, int) __asm__("FUN_0915b428");
void g090b2abc_6(char *o, char *) __asm__("FUN_0915b45c");
void g090b2abc_7(char *o, int) __asm__("FUN_0915b494");
void g090b2abc_8(char *o, int) __asm__("FUN_0915b4cc");
void g090b2abc_9(char *o, int) __asm__("FUN_0915b504");
void g090b2abc_10(char *o, int) __asm__("FUN_0915b53c");
void g090b2abc_11(char *o, int) __asm__("FUN_0915b574");
void g090b2abc_12(char *o, int) __asm__("FUN_0915b5ac");
void g090b2abc_13(char *o, int) __asm__("FUN_0915b5e4");

void f090b2abc(char *self, char *p) __asm__("FUN_090b2abc");
void f090b2abc(char *self, char *p)
{
    CHBTrace trace(&t090b2abc);
    char *q = p + 20;
    if (chkH(self, q))
        return;
    SubH *s;
    if (*(short *)(p + 22) == 1000) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090b2abc_0, n);
        if (!s->m_56)
            hbAssertFailed(767, file090b2abc);
        g090b2abc_0(s->m_56, *(int *)(q + 8));
    } else if (*(short *)(q + 2) == 1001) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090b2abc_1, n);
        if (!s->m_56)
            hbAssertFailed(775, file090b2abc);
        g090b2abc_1(s->m_56, *(int *)(q + 12));
    } else if (*(short *)(q + 2) == 1002) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090b2abc_2, n);
        if (!s->m_56)
            hbAssertFailed(783, file090b2abc);
        g090b2abc_2(s->m_56, p + 36);
    } else if (*(short *)(q + 2) == 1003) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090b2abc_3, n);
        if (!s->m_56)
            hbAssertFailed(791, file090b2abc);
        g090b2abc_3(s->m_56, *(int *)(q + 20));
    } else if (*(short *)(q + 2) == 1004) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090b2abc_4, n);
        if (!s->m_56)
            hbAssertFailed(799, file090b2abc);
        g090b2abc_4(s->m_56, *(int *)(q + 24));
    } else if (*(short *)(q + 2) == 1005) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090b2abc_5, n);
        if (!s->m_56)
            hbAssertFailed(807, file090b2abc);
        g090b2abc_5(s->m_56, *(int *)(q + 28));
    } else if (*(short *)(q + 2) == 1006) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090b2abc_6, n);
        if (!s->m_56)
            hbAssertFailed(815, file090b2abc);
        g090b2abc_6(s->m_56, p + 52);
    } else if (*(short *)(q + 2) == 1007) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090b2abc_7, n);
        if (!s->m_56)
            hbAssertFailed(823, file090b2abc);
        g090b2abc_7(s->m_56, *(int *)(q + 36));
    } else if (*(short *)(q + 2) == 1008) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090b2abc_8, n);
        if (!s->m_56)
            hbAssertFailed(831, file090b2abc);
        g090b2abc_8(s->m_56, *(int *)(q + 40));
    } else if (*(short *)(q + 2) == 1009) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090b2abc_9, n);
        if (!s->m_56)
            hbAssertFailed(839, file090b2abc);
        g090b2abc_9(s->m_56, *(int *)(q + 44));
    } else if (*(short *)(q + 2) == 1010) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090b2abc_10, n);
        if (!s->m_56)
            hbAssertFailed(847, file090b2abc);
        g090b2abc_10(s->m_56, *(int *)(q + 48));
    } else if (*(short *)(q + 2) == 1011) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090b2abc_11, n);
        if (!s->m_56)
            hbAssertFailed(855, file090b2abc);
        g090b2abc_11(s->m_56, *(int *)(q + 52));
    } else if (*(short *)(q + 2) == 1012) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090b2abc_12, n);
        if (!s->m_56)
            hbAssertFailed(863, file090b2abc);
        g090b2abc_12(s->m_56, *(int *)(q + 56));
    } else if (*(short *)(q + 2) == 1013) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090b2abc_13, n);
        if (!s->m_56)
            hbAssertFailed(871, file090b2abc);
        g090b2abc_13(s->m_56, *(int *)(q + 60));
    }
    __asm__ volatile("" : : "r"(p));
}

extern const CHBTraceInfo t090c2450 __asm__("0x09d7ef58");
extern const char file090c2450[] __asm__("s_099a8bb0");
extern const char fmt090c2450_0[] __asm__("s_099a94ac");
extern const char fmt090c2450_1[] __asm__("s_099a94d0");
extern const char fmt090c2450_2[] __asm__("s_099a94f4");
extern const char fmt090c2450_3[] __asm__("s_099a9518");
extern const char fmt090c2450_4[] __asm__("s_099a9540");
extern const char fmt090c2450_5[] __asm__("s_099a956c");
extern const char fmt090c2450_6[] __asm__("s_099a9594");
extern const char fmt090c2450_7[] __asm__("s_099a95c4");
extern const char fmt090c2450_8[] __asm__("s_099a95f8");
extern const char fmt090c2450_9[] __asm__("s_099a962c");
extern const char fmt090c2450_10[] __asm__("s_099a9654");
extern const char fmt090c2450_11[] __asm__("s_099a967c");
extern const char fmt090c2450_12[] __asm__("s_099a96a4");
extern const char fmt090c2450_13[] __asm__("s_099a96c8");
void g090c2450_0(char *o, char *) __asm__("FUN_09172164");
void g090c2450_1(char *o, char *) __asm__("FUN_09172198");
void g090c2450_2(char *o, char *) __asm__("FUN_091721cc");
void g090c2450_3(char *o, char *) __asm__("FUN_09172954");
void g090c2450_4(char *o, char) __asm__("FUN_09172200");
void g090c2450_5(char *o, char *) __asm__("FUN_09172238");
void g090c2450_6(char *o, char *) __asm__("FUN_0917227c");
void g090c2450_7(char *o, char *) __asm__("FUN_091722c0");
void g090c2450_8(char *o, char *) __asm__("FUN_09172304");
void g090c2450_9(char *o, char *, char *) __asm__("FUN_09172348");
void g090c2450_10(char *o, char *) __asm__("FUN_0917239c");
void g090c2450_11(char *o, char *, char *, int) __asm__("FUN_091723e0");
void g090c2450_12(char *o, char *, int, int, int) __asm__("FUN_09172440");
void g090c2450_13(char *o, char *) __asm__("FUN_09172490");

void f090c2450(char *self, char *p) __asm__("FUN_090c2450");
void f090c2450(char *self, char *p)
{
    CHBTrace trace(&t090c2450);
    char *q = p + 20;
    if (chkH(self, q))
        return;
    SubH *s;
    if (*(short *)(p + 22) == 1000) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090c2450_0, n);
        if (!s->m_56)
            hbAssertFailed(748, file090c2450);
        g090c2450_0(s->m_56, p + 28);
    } else if (*(short *)(q + 2) == 1001) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090c2450_1, n);
        if (!s->m_56)
            hbAssertFailed(756, file090c2450);
        g090c2450_1(s->m_56, p + 32);
    } else if (*(short *)(q + 2) == 1002) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090c2450_2, n);
        if (!s->m_56)
            hbAssertFailed(764, file090c2450);
        g090c2450_2(s->m_56, p + 36);
    } else if (*(short *)(q + 2) == 1003) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090c2450_3, n);
        if (!s->m_56)
            hbAssertFailed(772, file090c2450);
        g090c2450_3(s->m_56, p + 40);
    } else if (*(short *)(q + 2) == 1004) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090c2450_4, n);
        if (!s->m_56)
            hbAssertFailed(780, file090c2450);
        g090c2450_4(s->m_56, *(char *)(p + 56));
    } else if (*(short *)(q + 2) == 1005) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090c2450_5, n);
        if (!s->m_56)
            hbAssertFailed(788, file090c2450);
        g090c2450_5(s->m_56, p + 60);
    } else if (*(short *)(q + 2) == 1006) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090c2450_6, n);
        if (!s->m_56)
            hbAssertFailed(796, file090c2450);
        g090c2450_6(s->m_56, p + 64);
    } else if (*(short *)(q + 2) == 1007) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090c2450_7, n);
        if (!s->m_56)
            hbAssertFailed(804, file090c2450);
        g090c2450_7(s->m_56, q + 48);
    } else if (*(short *)(q + 2) == 1008) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090c2450_8, n);
        if (!s->m_56)
            hbAssertFailed(812, file090c2450);
        g090c2450_8(s->m_56, q + 52);
    } else if (*(short *)(q + 2) == 1009) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090c2450_9, n);
        if (!s->m_56)
            hbAssertFailed(820, file090c2450);
        g090c2450_9(s->m_56, q + 56, q + 60);
    } else if (*(short *)(q + 2) == 1010) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090c2450_10, n);
        if (!s->m_56)
            hbAssertFailed(828, file090c2450);
        g090c2450_10(s->m_56, q + 64);
    } else if (*(short *)(q + 2) == 1011) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090c2450_11, n);
        if (!s->m_56)
            hbAssertFailed(836, file090c2450);
        g090c2450_11(s->m_56, q + 68, q + 72, *(int *)(q + 76));
    } else if (*(short *)(q + 2) == 1012) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090c2450_12, n);
        if (!s->m_56)
            hbAssertFailed(844, file090c2450);
        g090c2450_12(s->m_56, q + 80, *(int *)(q + 84), *(int *)(q + 88), *(int *)(q + 92));
    } else if (*(short *)(q + 2) == 1013) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090c2450_13, n);
        if (!s->m_56)
            hbAssertFailed(852, file090c2450);
        g090c2450_13(s->m_56, q + 96);
    }
    __asm__ volatile("" : : "r"(p));
}

extern const CHBTraceInfo t090ab598 __asm__("0x09d7eaf8");
extern const char file090ab598[] __asm__("s_0999d9c8");
extern const char fmt090ab598_0[] __asm__("s_0999e8a4");
extern const char fmt090ab598_1[] __asm__("s_0999e8cc");
extern const char fmt090ab598_2[] __asm__("s_0999e8f8");
extern const char fmt090ab598_3[] __asm__("s_0999e930");
extern const char fmt090ab598_4[] __asm__("s_0999e968");
extern const char fmt090ab598_5[] __asm__("s_0999e9a4");
extern const char fmt090ab598_6[] __asm__("s_0999e9cc");
extern const char fmt090ab598_7[] __asm__("s_0999e9f8");
extern const char fmt090ab598_8[] __asm__("s_0999ea24");
extern const char fmt090ab598_9[] __asm__("s_0999ea50");
extern const char fmt090ab598_10[] __asm__("s_0999ea7c");
extern const char fmt090ab598_11[] __asm__("s_0999eaa4");
extern const char fmt090ab598_12[] __asm__("s_0999ead4");
extern const char fmt090ab598_13[] __asm__("s_0999eafc");
extern const char fmt090ab598_14[] __asm__("s_0999eb24");
void g090ab598_0(char *o, char *) __asm__("FUN_091526e8");
void g090ab598_1(char *o, char *) __asm__("FUN_0915271c");
void g090ab598_2(char *o, char *) __asm__("FUN_09152750");
void g090ab598_3(char *o, int) __asm__("FUN_09152788");
void g090ab598_4(char *o, char *) __asm__("FUN_091527c0");
void g090ab598_5(char *o, char *) __asm__("FUN_091527f8");
void g090ab598_6(char *o, char *) __asm__("FUN_0915282c");
void g090ab598_7(char *o, char *) __asm__("FUN_09152864");
void g090ab598_8(char *o, char *) __asm__("FUN_0915289c");
void g090ab598_9(char *o, char *) __asm__("FUN_091528d4");
void g090ab598_10(char *o, char *) __asm__("FUN_0915290c");
void g090ab598_11(char *o, char *) __asm__("FUN_09152944");
void g090ab598_12(char *o, char *) __asm__("FUN_0915297c");
void g090ab598_13(char *o, char *) __asm__("FUN_091529b4");
void g090ab598_14(char *o, int) __asm__("FUN_091529ec");

void f090ab598(char *self, char *p) __asm__("FUN_090ab598");
void f090ab598(char *self, char *p)
{
    CHBTrace trace(&t090ab598);
    char *q = p + 20;
    if (chkH(self, q))
        return;
    SubH *s;
    if (*(short *)(p + 22) == 1000) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090ab598_0, n);
        if (!s->m_56)
            hbAssertFailed(907, file090ab598);
        g090ab598_0(s->m_56, p + 28);
    } else if (*(short *)(q + 2) == 1001) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090ab598_1, n);
        if (!s->m_56)
            hbAssertFailed(915, file090ab598);
        g090ab598_1(s->m_56, p + 32);
    } else if (*(short *)(q + 2) == 1002) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090ab598_2, n);
        if (!s->m_56)
            hbAssertFailed(923, file090ab598);
        g090ab598_2(s->m_56, p + 36);
    } else if (*(short *)(q + 2) == 1003) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090ab598_3, n);
        if (!s->m_56)
            hbAssertFailed(931, file090ab598);
        g090ab598_3(s->m_56, *(int *)(q + 20));
    } else if (*(short *)(q + 2) == 1004) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090ab598_4, n);
        if (!s->m_56)
            hbAssertFailed(939, file090ab598);
        g090ab598_4(s->m_56, p + 44);
    } else if (*(short *)(q + 2) == 1005) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090ab598_5, n);
        if (!s->m_56)
            hbAssertFailed(947, file090ab598);
        g090ab598_5(s->m_56, p + 48);
    } else if (*(short *)(q + 2) == 1006) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090ab598_6, n);
        if (!s->m_56)
            hbAssertFailed(955, file090ab598);
        g090ab598_6(s->m_56, p + 52);
    } else if (*(short *)(q + 2) == 1007) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090ab598_7, n);
        if (!s->m_56)
            hbAssertFailed(963, file090ab598);
        g090ab598_7(s->m_56, q + 36);
    } else if (*(short *)(q + 2) == 1008) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090ab598_8, n);
        if (!s->m_56)
            hbAssertFailed(971, file090ab598);
        g090ab598_8(s->m_56, q + 40);
    } else if (*(short *)(q + 2) == 1009) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090ab598_9, n);
        if (!s->m_56)
            hbAssertFailed(979, file090ab598);
        g090ab598_9(s->m_56, q + 44);
    } else if (*(short *)(q + 2) == 1010) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090ab598_10, n);
        if (!s->m_56)
            hbAssertFailed(987, file090ab598);
        g090ab598_10(s->m_56, q + 48);
    } else if (*(short *)(q + 2) == 1011) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090ab598_11, n);
        if (!s->m_56)
            hbAssertFailed(995, file090ab598);
        g090ab598_11(s->m_56, q + 52);
    } else if (*(short *)(q + 2) == 1012) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090ab598_12, n);
        if (!s->m_56)
            hbAssertFailed(1003, file090ab598);
        g090ab598_12(s->m_56, q + 56);
    } else if (*(short *)(q + 2) == 1013) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090ab598_13, n);
        if (!s->m_56)
            hbAssertFailed(1011, file090ab598);
        g090ab598_13(s->m_56, q + 60);
    } else if (*(short *)(q + 2) == 1014) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090ab598_14, n);
        if (!s->m_56)
            hbAssertFailed(1019, file090ab598);
        g090ab598_14(s->m_56, *(int *)(q + 64));
    }
    __asm__ volatile("" : : "r"(p));
}

extern const CHBTraceInfo t090af654 __asm__("0x09d7eb98");
extern const char file090af654[] __asm__("s_0999f574");
extern const char fmt090af654_0[] __asm__("s_099a02dc");
extern const char fmt090af654_1[] __asm__("s_099a0308");
extern const char fmt090af654_2[] __asm__("s_099a0330");
extern const char fmt090af654_3[] __asm__("s_099a0358");
extern const char fmt090af654_4[] __asm__("s_099a0384");
extern const char fmt090af654_5[] __asm__("s_099a03b0");
extern const char fmt090af654_6[] __asm__("s_099a03e0");
extern const char fmt090af654_7[] __asm__("s_099a0414");
extern const char fmt090af654_8[] __asm__("s_099a0444");
extern const char fmt090af654_9[] __asm__("s_099a046c");
extern const char fmt090af654_10[] __asm__("s_099a0498");
extern const char fmt090af654_11[] __asm__("s_099a04c0");
extern const char fmt090af654_12[] __asm__("s_099a04f0");
extern const char fmt090af654_13[] __asm__("s_099a051c");
extern const char fmt090af654_14[] __asm__("s_099a054c");
extern const char fmt090af654_15[] __asm__("s_099a057c");
extern const char fmt090af654_16[] __asm__("s_099a05a8");
extern const char fmt090af654_17[] __asm__("s_099a05d0");
void g090af654_0(char *o, char *) __asm__("FUN_09157a38");
void g090af654_1(char *o, char *) __asm__("FUN_09157a7c");
void g090af654_2(char *o, char *) __asm__("FUN_09157ac0");
void g090af654_3(char *o, char *) __asm__("FUN_09157b04");
void g090af654_4(char *o, char *) __asm__("FUN_09157b3c");
void g090af654_5(char *o, char *) __asm__("FUN_09157b80");
void g090af654_6(char *o, char *) __asm__("FUN_09157bc4");
void g090af654_7(char *o, int) __asm__("FUN_09157c0c");
void g090af654_8(char *o, char *) __asm__("FUN_09157c44");
void g090af654_9(char *o, char *) __asm__("FUN_09157c7c");
void g090af654_10(char *o, char *) __asm__("FUN_09157cb4");
void g090af654_11(char *o, char *) __asm__("FUN_09157cec");
void g090af654_12(char *o, char *) __asm__("FUN_09157d24");
void g090af654_13(char *o, char *) __asm__("FUN_09157d5c");
void g090af654_14(char *o, char *) __asm__("FUN_09157d94");
void g090af654_15(char *o, char *) __asm__("FUN_09157dcc");
void g090af654_16(char *o, char *) __asm__("FUN_09157e04");
void g090af654_17(char *o, char *) __asm__("FUN_09157e3c");

void f090af654(char *self, char *p) __asm__("FUN_090af654");
void f090af654(char *self, char *p)
{
    CHBTrace trace(&t090af654);
    char *q = p + 20;
    if (chkH(self, q))
        return;
    SubH *s;
    if (*(short *)(p + 22) == 1000) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090af654_0, n);
        if (!s->m_56)
            hbAssertFailed(2143, file090af654);
        g090af654_0(s->m_56, p + 28);
    } else if (*(short *)(q + 2) == 1001) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090af654_1, n);
        if (!s->m_56)
            hbAssertFailed(2151, file090af654);
        g090af654_1(s->m_56, p + 44);
    } else if (*(short *)(q + 2) == 1002) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090af654_2, n);
        if (!s->m_56)
            hbAssertFailed(2159, file090af654);
        g090af654_2(s->m_56, p + 48);
    } else if (*(short *)(q + 2) == 1003) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090af654_3, n);
        if (!s->m_56)
            hbAssertFailed(2167, file090af654);
        g090af654_3(s->m_56, p + 56);
    } else if (*(short *)(q + 2) == 1004) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090af654_4, n);
        if (!s->m_56)
            hbAssertFailed(2175, file090af654);
        g090af654_4(s->m_56, p + 60);
    } else if (*(short *)(q + 2) == 1005) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090af654_5, n);
        if (!s->m_56)
            hbAssertFailed(2183, file090af654);
        g090af654_5(s->m_56, p + 124);
    } else if (*(short *)(q + 2) == 1006) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090af654_6, n);
        if (!s->m_56)
            hbAssertFailed(2191, file090af654);
        g090af654_6(s->m_56, q + 152);
    } else if (*(short *)(q + 2) == 1007) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090af654_7, n);
        if (!s->m_56)
            hbAssertFailed(2199, file090af654);
        g090af654_7(s->m_56, *(int *)(q + 164));
    } else if (*(short *)(q + 2) == 1008) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090af654_8, n);
        if (!s->m_56)
            hbAssertFailed(2207, file090af654);
        g090af654_8(s->m_56, q + 168);
    } else if (*(short *)(q + 2) == 1009) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090af654_9, n);
        if (!s->m_56)
            hbAssertFailed(2215, file090af654);
        g090af654_9(s->m_56, q + 172);
    } else if (*(short *)(q + 2) == 1010) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090af654_10, n);
        if (!s->m_56)
            hbAssertFailed(2223, file090af654);
        g090af654_10(s->m_56, q + 176);
    } else if (*(short *)(q + 2) == 1011) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090af654_11, n);
        if (!s->m_56)
            hbAssertFailed(2231, file090af654);
        g090af654_11(s->m_56, q + 180);
    } else if (*(short *)(q + 2) == 1012) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090af654_12, n);
        if (!s->m_56)
            hbAssertFailed(2239, file090af654);
        g090af654_12(s->m_56, q + 184);
    } else if (*(short *)(q + 2) == 1013) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090af654_13, n);
        if (!s->m_56)
            hbAssertFailed(2247, file090af654);
        g090af654_13(s->m_56, q + 188);
    } else if (*(short *)(q + 2) == 1014) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090af654_14, n);
        if (!s->m_56)
            hbAssertFailed(2255, file090af654);
        g090af654_14(s->m_56, q + 192);
    } else if (*(short *)(q + 2) == 1015) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090af654_15, n);
        if (!s->m_56)
            hbAssertFailed(2263, file090af654);
        g090af654_15(s->m_56, q + 196);
    } else if (*(short *)(q + 2) == 1016) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090af654_16, n);
        if (!s->m_56)
            hbAssertFailed(2271, file090af654);
        g090af654_16(s->m_56, q + 200);
    } else if (*(short *)(q + 2) == 1017) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090af654_17, n);
        if (!s->m_56)
            hbAssertFailed(2279, file090af654);
        g090af654_17(s->m_56, q + 204);
    }
    __asm__ volatile("" : : "r"(p));
}

extern const CHBTraceInfo t090a74d0 __asm__("0x09d7ea58");
extern const char file090a74d0[] __asm__("s_0999af04");
extern const char fmt090a74d0_0[] __asm__("s_0999c630");
extern const char fmt090a74d0_1[] __asm__("s_0999c668");
extern const char fmt090a74d0_2[] __asm__("s_0999c6a4");
extern const char fmt090a74d0_3[] __asm__("s_0999c6e0");
extern const char fmt090a74d0_4[] __asm__("s_0999c71c");
extern const char fmt090a74d0_5[] __asm__("s_0999c750");
extern const char fmt090a74d0_6[] __asm__("s_0999c784");
extern const char fmt090a74d0_7[] __asm__("s_0999c7b8");
extern const char fmt090a74d0_8[] __asm__("s_0999c7e8");
extern const char fmt090a74d0_9[] __asm__("s_0999c810");
extern const char fmt090a74d0_10[] __asm__("s_0999c844");
extern const char fmt090a74d0_11[] __asm__("s_0999c878");
extern const char fmt090a74d0_12[] __asm__("s_0999c8b0");
extern const char fmt090a74d0_13[] __asm__("s_0999c8ec");
extern const char fmt090a74d0_14[] __asm__("s_0999c920");
extern const char fmt090a74d0_15[] __asm__("s_0999c954");
extern const char fmt090a74d0_16[] __asm__("s_0999c98c");
extern const char fmt090a74d0_17[] __asm__("s_0999c9c0");
extern const char fmt090a74d0_18[] __asm__("s_0999c9f0");
extern const char fmt090a74d0_19[] __asm__("s_0999ca20");
extern const char fmt090a74d0_20[] __asm__("s_0999ca54");
extern const char fmt090a74d0_21[] __asm__("s_0999ca88");
extern const char fmt090a74d0_22[] __asm__("s_0999cab8");
extern const char fmt090a74d0_23[] __asm__("s_0999cae8");
extern const char fmt090a74d0_24[] __asm__("s_0999cb18");
void g090a74d0_0(char *o, char *) __asm__("FUN_0914eb20");
void g090a74d0_1(char *o, int) __asm__("FUN_0914eb54");
void g090a74d0_2(char *o, int) __asm__("FUN_0914eb88");
void g090a74d0_3(char *o, int) __asm__("FUN_0914ebbc");
void g090a74d0_4(char *o, char *) __asm__("FUN_0914ebf0");
void g090a74d0_5(char *o, char *) __asm__("FUN_0914ec28");
void g090a74d0_6(char *o, int) __asm__("FUN_0914ec60");
void g090a74d0_7(char *o, int) __asm__("FUN_0914ec98");
void g090a74d0_8(char *o, int) __asm__("FUN_0914ecd0");
void g090a74d0_9(char *o) __asm__("FUN_0914ed08");
void g090a74d0_10(char *o) __asm__("FUN_0914ed30");
void g090a74d0_11(char *o, int) __asm__("FUN_0914ed58");
void g090a74d0_12(char *o, int) __asm__("FUN_0914ed8c");
void g090a74d0_13(char *o, int) __asm__("FUN_0914edc0");
void g090a74d0_14(char *o, int) __asm__("FUN_0914edf4");
void g090a74d0_15(char *o, char *) __asm__("FUN_0914ee28");
void g090a74d0_16(char *o, int) __asm__("FUN_0914ee6c");
void g090a74d0_17(char *o, int) __asm__("FUN_0914eea0");
void g090a74d0_18(char *o, char *) __asm__("FUN_0914eed4");
void g090a74d0_19(char *o, int) __asm__("FUN_0914ef18");
void g090a74d0_20(char *o, int) __asm__("FUN_0914ef50");
void g090a74d0_21(char *o, int) __asm__("FUN_0914ef88");
void g090a74d0_22(char *o, int) __asm__("FUN_0914efc0");
void g090a74d0_23(char *o, int) __asm__("FUN_0914eff8");
void g090a74d0_24(char *o, char *) __asm__("FUN_0914f030");

void f090a74d0(char *self, char *p) __asm__("FUN_090a74d0");
void f090a74d0(char *self, char *p)
{
    CHBTrace trace(&t090a74d0);
    char *q = p + 20;
    if (chkH(self, q))
        return;
    SubH *s;
    if (*(short *)(p + 22) == 1000) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090a74d0_0, n);
        if (!s->m_56)
            hbAssertFailed(2123, file090a74d0);
        g090a74d0_0(s->m_56, p + 28);
    } else if (*(short *)(q + 2) == 1001) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090a74d0_1, n);
        if (!s->m_56)
            hbAssertFailed(2131, file090a74d0);
        g090a74d0_1(s->m_56, *(int *)(q + 12));
    } else if (*(short *)(q + 2) == 1002) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090a74d0_2, n);
        if (!s->m_56)
            hbAssertFailed(2139, file090a74d0);
        g090a74d0_2(s->m_56, *(int *)(q + 16));
    } else if (*(short *)(q + 2) == 1003) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090a74d0_3, n);
        if (!s->m_56)
            hbAssertFailed(2147, file090a74d0);
        g090a74d0_3(s->m_56, *(int *)(q + 20));
    } else if (*(short *)(q + 2) == 1004) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090a74d0_4, n);
        if (!s->m_56)
            hbAssertFailed(2155, file090a74d0);
        g090a74d0_4(s->m_56, p + 44);
    } else if (*(short *)(q + 2) == 1005) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090a74d0_5, n);
        if (!s->m_56)
            hbAssertFailed(2163, file090a74d0);
        g090a74d0_5(s->m_56, p + 48);
    } else if (*(short *)(q + 2) == 1006) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090a74d0_6, n);
        if (!s->m_56)
            hbAssertFailed(2171, file090a74d0);
        g090a74d0_6(s->m_56, *(int *)(q + 32));
    } else if (*(short *)(q + 2) == 1007) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090a74d0_7, n);
        if (!s->m_56)
            hbAssertFailed(2179, file090a74d0);
        g090a74d0_7(s->m_56, *(int *)(q + 36));
    } else if (*(short *)(q + 2) == 1008) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090a74d0_8, n);
        if (!s->m_56)
            hbAssertFailed(2187, file090a74d0);
        g090a74d0_8(s->m_56, *(int *)(q + 40));
    } else if (*(short *)(q + 2) == 1009) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090a74d0_9, n);
        if (!s->m_56)
            hbAssertFailed(2195, file090a74d0);
        g090a74d0_9(s->m_56);
    } else if (*(short *)(q + 2) == 1010) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090a74d0_10, n);
        if (!s->m_56)
            hbAssertFailed(2203, file090a74d0);
        g090a74d0_10(s->m_56);
    } else if (*(short *)(q + 2) == 1011) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090a74d0_11, n);
        if (!s->m_56)
            hbAssertFailed(2211, file090a74d0);
        g090a74d0_11(s->m_56, *(int *)(q + 48));
    } else if (*(short *)(q + 2) == 1012) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090a74d0_12, n);
        if (!s->m_56)
            hbAssertFailed(2219, file090a74d0);
        g090a74d0_12(s->m_56, *(int *)(q + 52));
    } else if (*(short *)(q + 2) == 1013) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090a74d0_13, n);
        if (!s->m_56)
            hbAssertFailed(2227, file090a74d0);
        g090a74d0_13(s->m_56, *(int *)(q + 56));
    } else if (*(short *)(q + 2) == 1014) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090a74d0_14, n);
        if (!s->m_56)
            hbAssertFailed(2235, file090a74d0);
        g090a74d0_14(s->m_56, *(int *)(q + 60));
    } else if (*(short *)(q + 2) == 1015) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090a74d0_15, n);
        if (!s->m_56)
            hbAssertFailed(2243, file090a74d0);
        g090a74d0_15(s->m_56, q + 64);
    } else if (*(short *)(q + 2) == 1016) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090a74d0_16, n);
        if (!s->m_56)
            hbAssertFailed(2251, file090a74d0);
        g090a74d0_16(s->m_56, *(int *)(q + 80));
    } else if (*(short *)(q + 2) == 1017) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090a74d0_17, n);
        if (!s->m_56)
            hbAssertFailed(2259, file090a74d0);
        g090a74d0_17(s->m_56, *(int *)(q + 84));
    } else if (*(short *)(q + 2) == 1018) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090a74d0_18, n);
        if (!s->m_56)
            hbAssertFailed(2267, file090a74d0);
        g090a74d0_18(s->m_56, q + 88);
    } else if (*(short *)(q + 2) == 1019) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090a74d0_19, n);
        if (!s->m_56)
            hbAssertFailed(2275, file090a74d0);
        g090a74d0_19(s->m_56, *(int *)(q + 96));
    } else if (*(short *)(q + 2) == 1020) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090a74d0_20, n);
        if (!s->m_56)
            hbAssertFailed(2283, file090a74d0);
        g090a74d0_20(s->m_56, *(int *)(q + 100));
    } else if (*(short *)(q + 2) == 1021) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090a74d0_21, n);
        if (!s->m_56)
            hbAssertFailed(2291, file090a74d0);
        g090a74d0_21(s->m_56, *(int *)(q + 104));
    } else if (*(short *)(q + 2) == 1022) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090a74d0_22, n);
        if (!s->m_56)
            hbAssertFailed(2299, file090a74d0);
        g090a74d0_22(s->m_56, *(int *)(q + 108));
    } else if (*(short *)(q + 2) == 1023) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090a74d0_23, n);
        if (!s->m_56)
            hbAssertFailed(2307, file090a74d0);
        g090a74d0_23(s->m_56, *(int *)(q + 112));
    } else if (*(short *)(q + 2) == 1024) {
        int n = nameH(self);
        s = (SubH *)(self + 124);
        trace.info(fmt090a74d0_24, n);
        if (!s->m_56)
            hbAssertFailed(2315, file090a74d0);
        g090a74d0_24(s->m_56, q + 116);
    }
    __asm__ volatile("" : : "r"(p));
}
