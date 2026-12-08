/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CHBTraceInfo t6828 __asm__("d_09d7fc78");
extern const char file6828[] __asm__("s_099c5adc");
extern const char fmt6828a[] __asm__("s_099c619c");
extern const char fmt6828b[] __asm__("s_099c61cc");
int chk6828(char *self, char *p) __asm__("FUN_086fd83c");
int name6828(char *self) __asm__("FUN_086fcfd8");
void g6828(char *o, char *p) __asm__("FUN_08726ab8");
void snd6828(char *o, char *a, char *b, char *c) __asm__("FUN_08726afc");

struct Sub6828 {
    char m_pad[56];
    char *m_56;
};

void f09106828(char *self, char *p) __asm__("FUN_09106828");
void f09106828(char *self, char *p)
{
    CHBTrace trace(&t6828);
    if (chk6828(self, p + 20))
        return;
    short code = *(short *)(p + 22);
    if (code == 1000) {
        int n = name6828(self);
        Sub6828 *s = (Sub6828 *)(self + 124);
        trace.info(fmt6828a, n);
        if (!s->m_56)
            hbAssertFailed(653, file6828);
        g6828(s->m_56, p + 28);
    } else if (code == 1001) {
        int n = name6828(self);
        Sub6828 *s = (Sub6828 *)(self + 124);
        trace.info(fmt6828b, n);
        if (!s->m_56)
            hbAssertFailed(661, file6828);
        snd6828(s->m_56, p + 32, p + 36, p + 40);
    }
}

extern const CHBTraceInfo t55c __asm__("d_09d7f9f8");
extern const char file55c[] __asm__("s_099c1f68");
extern const char fmt55ca[] __asm__("s_099c23f8");
extern const char fmt55cb[] __asm__("s_099c2420");
void g55c(char *o, char *p) __asm__("FUN_091b0304");
int h55c(char *o, char *a, char *b) __asm__("FUN_091b0348");

void f090fe55c(char *self, char *p) __asm__("FUN_090fe55c");
void f090fe55c(char *self, char *p)
{
    CHBTrace trace(&t55c);
    if (chk6828(self, p + 20))
        return;
    short code = *(short *)(p + 22);
    Sub6828 *s;
    if (code == 1000) {
        int n = name6828(self);
        s = (Sub6828 *)(self + 124);
        trace.info(fmt55ca, n);
        if (!s->m_56)
            hbAssertFailed(428, file55c);
        g55c(s->m_56, p + 28);
    } else if (code == 1001) {
        int n = name6828(self);
        s = (Sub6828 *)(self + 124);
        trace.info(fmt55cb, n);
        if (!s->m_56)
            hbAssertFailed(436, file55c);
        h55c(s->m_56, self + 148, p + 32);
    }
}

extern const CHBTraceInfo t6814 __asm__("d_09d7f3b8");
extern const char file6814[] __asm__("s_099b1720");
extern const char fmt6814a[] __asm__("s_099b1ca0");
extern const char fmt6814b[] __asm__("s_099b1cc8");
extern const char fmt6814c[] __asm__("s_099b1cf0");
void g6814(char *o, unsigned char a, char *b) __asm__("FUN_0919510c");
void h6814(char *o, unsigned short a) __asm__("FUN_09195150");
void i6814(char *o, unsigned char a) __asm__("FUN_09195188");

void f090d6814(char *self, char *p) __asm__("FUN_090d6814");
void f090d6814(char *self, char *p)
{
    CHBTrace trace(&t6814);
    if (chk6828(self, p + 20))
        return;
    short code = *(short *)(p + 22);
    Sub6828 *s;
    if (code == 1000) {
        int n = name6828(self);
        s = (Sub6828 *)(self + 124);
        trace.info(fmt6814a, n);
        if (!s->m_56)
            hbAssertFailed(513, file6814);
        g6814(s->m_56, *(unsigned char *)(p + 28), p + 32);
    } else if (code == 1001) {
        int n = name6828(self);
        s = (Sub6828 *)(self + 124);
        trace.info(fmt6814b, n);
        if (!s->m_56)
            hbAssertFailed(521, file6814);
        h6814(s->m_56, *(unsigned short *)(p + 36));
    } else if (code == 1002) {
        int n = name6828(self);
        s = (Sub6828 *)(self + 124);
        trace.info(fmt6814c, n);
        if (!s->m_56)
            hbAssertFailed(529, file6814);
        i6814(s->m_56, *(unsigned char *)(p + 38));
    }
    __asm__ volatile("" : : "r"(p));
}

extern const CHBTraceInfo t3724 __asm__("d_09d7f818");
extern const char file3724[] __asm__("s_099bd760");
extern const char fmt3724a[] __asm__("s_099bde68");
extern const char fmt3724b[] __asm__("s_099bde90");
void g3724(char *o, char *a, unsigned char b) __asm__("FUN_0871b8f8");
void h3724(char *o, char *a) __asm__("FUN_0871b93c");

void f090f3724(char *self, char *p) __asm__("FUN_090f3724");
void f090f3724(char *self, char *p)
{
    CHBTrace trace(&t3724);
    if (chk6828(self, p + 20))
        return;
    short code = *(short *)(p + 22);
    Sub6828 *s;
    if (code == 1000) {
        int n = name6828(self);
        s = (Sub6828 *)(self + 124);
        trace.info(fmt3724a, n);
        if (!s->m_56)
            hbAssertFailed(1111, file3724);
        g3724(s->m_56, p + 28, *(unsigned char *)(p + 32));
    } else if (code == 1001) {
        int n = name6828(self);
        s = (Sub6828 *)(self + 124);
        trace.info(fmt3724b, n);
        if (!s->m_56)
            hbAssertFailed(1119, file3724);
        h3724(s->m_56, p + 36);
    }
    __asm__ volatile("" : : "r"(p));
}

extern const CHBTraceInfo te628 __asm__("d_09d7f6d8");
extern const char fileE628[] __asm__("s_099bb444");
extern const char fmtE628a[] __asm__("s_099bb8bc");
extern const char fmtE628b[] __asm__("s_099bb8e4");
extern const char fmtE628c[] __asm__("s_099bb90c");
void gE628(char *o) __asm__("FUN_0919d3d4");
void hE628(char *o) __asm__("FUN_0919d3fc");
void iE628(char *o) __asm__("FUN_0919d424");

void f090ee628(char *self, char *p) __asm__("FUN_090ee628");
void f090ee628(char *self, char *p)
{
    CHBTrace trace(&te628);
    if (chk6828(self, p + 20))
        return;
    register int code __asm__("r5") = *(short *)(p + 22);
    __asm__("" : "+r"(code));
    Sub6828 *s;
    if (code == 1000) {
        int n = name6828(self);
        s = (Sub6828 *)(self + 124);
        trace.info(fmtE628a, n);
        if (!s->m_56)
            hbAssertFailed(398, fileE628);
        gE628(s->m_56);
    } else if (code == 1001) {
        int n = name6828(self);
        s = (Sub6828 *)(self + 124);
        trace.info(fmtE628b, n);
        if (!s->m_56)
            hbAssertFailed(406, fileE628);
        hE628(s->m_56);
    } else if (code == 1002) {
        int n = name6828(self);
        s = (Sub6828 *)(self + 124);
        trace.info(fmtE628c, n);
        if (!s->m_56)
            hbAssertFailed(414, fileE628);
        iE628(s->m_56);
    }
    __asm__ volatile("" : : "r"(p));
}

extern const CHBTraceInfo tca98 __asm__("d_09d7e918");
extern const char fileCA98[] __asm__("s_09996ca4");
extern const char fmtCA98a[] __asm__("s_09997354");
extern const char fmtCA98b[] __asm__("s_09997388");
extern const char fmtCA98c[] __asm__("s_099973ac");
extern const char fmtCA98d[] __asm__("s_099973d4");
void gCA98(char *o) __asm__("FUN_09142cb8");
void hCA98(char *o, char *a) __asm__("FUN_09142ce0");
void iCA98(char *o, char *a, int b) __asm__("FUN_09142d14");
void jCA98(char *o, int a) __asm__("FUN_09142d54");

void f0909ca98(char *self, char *p) __asm__("FUN_0909ca98");
void f0909ca98(char *self, char *p)
{
    CHBTrace trace(&tca98);
    char *q = p + 20;
    if (chk6828(self, q))
        return;
    short code = *(short *)(p + 22);
    Sub6828 *s;
    if (code == 1000) {
        int n = name6828(self);
        s = (Sub6828 *)(self + 124);
        trace.info(fmtCA98a, n);
        if (!s->m_56)
            hbAssertFailed(650, fileCA98);
        gCA98(s->m_56);
    } else if (code == 1001) {
        int n = name6828(self);
        s = (Sub6828 *)(self + 124);
        trace.info(fmtCA98b, n);
        if (!s->m_56)
            hbAssertFailed(658, fileCA98);
        hCA98(s->m_56, p + 32);
    } else if (code == 1002) {
        int n = name6828(self);
        s = (Sub6828 *)(self + 124);
        trace.info(fmtCA98c, n);
        if (!s->m_56)
            hbAssertFailed(666, fileCA98);
        iCA98(s->m_56, p + 36, *(int *)(q + 20));
    } else if (code == 1003) {
        int n = name6828(self);
        s = (Sub6828 *)(self + 124);
        trace.info(fmtCA98d, n);
        if (!s->m_56)
            hbAssertFailed(674, fileCA98);
        jCA98(s->m_56, *(int *)(q + 24));
    }
}
