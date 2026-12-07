/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo ti08425d1c __asm__("d_09cdb930");
extern const char fmt08425d1c[] __asm__("s_0950f98c");
void f08425d1c(char *self, int &a) __asm__("FUN_08425d1c");

struct L08425d1c {
    CHBTrace t;
    char *p;
    L08425d1c() : t(&ti08425d1c) {}
};

void f08425d1c(char *self, int &a)
{
    L08425d1c l;
    l.t.info(fmt08425d1c);
    register char *b __asm__("r5") = (char *)&l;
    char *p = *(char **)(self + 616);
    if (p)
        (*(void (**)(char *, int &))(*(char **)p + 32))(p, a);
    else {
        char *vt = *(char **)self;
        register int k __asm__("r1") = 196;
        __asm__ volatile("" : "+r"(k));
        b += 4;
        __asm__ volatile("" : "+r"(b));
        l.p = p;
        (*(void (**)(char *, char **))(vt + k))(self, (char **)b);
    }
}

extern const CHBTraceInfo ti08425f64 __asm__("d_09cdb930");
extern const char fmt08425f64[] __asm__("s_0950fa60");
void f08425f64(char *self, int &a) __asm__("FUN_08425f64");

struct L08425f64 {
    CHBTrace t;
    char *p;
    L08425f64() : t(&ti08425f64) {}
};

void f08425f64(char *self, int &a)
{
    L08425f64 l;
    l.t.info(fmt08425f64);
    register char *b __asm__("r5") = (char *)&l;
    char *p = *(char **)(self + 624);
    if (p)
        (*(void (**)(char *, int &))(*(char **)p + 8))(p, a);
    else {
        char *vt = *(char **)self;
        register int k __asm__("r1") = 208;
        __asm__ volatile("" : "+r"(k));
        b += 4;
        __asm__ volatile("" : "+r"(b));
        l.p = p;
        (*(void (**)(char *, char **))(vt + k))(self, (char **)b);
    }
}

extern const CHBTraceInfo ti084262e8 __asm__("d_09cdb930");
extern const char fmt084262e8[] __asm__("s_0950fbbc");
void f084262e8(char *self, int &a) __asm__("FUN_084262e8");

struct L084262e8 {
    CHBTrace t;
    char *p;
    L084262e8() : t(&ti084262e8) {}
};

void f084262e8(char *self, int &a)
{
    L084262e8 l;
    l.t.info(fmt084262e8);
    register char *b __asm__("r5") = (char *)&l;
    char *p = *(char **)(self + 644);
    if (p)
        (*(void (**)(char *, int &))(*(char **)p + 20))(p, a);
    else {
        char *vt = *(char **)self;
        register int k __asm__("r1") = 248;
        __asm__ volatile("" : "+r"(k));
        b += 4;
        __asm__ volatile("" : "+r"(b));
        l.p = p;
        (*(void (**)(char *, char **))(vt + k))(self, (char **)b);
    }
}

extern const CHBTraceInfo ti08426408 __asm__("d_09cdb930");
extern const char fmt08426408[] __asm__("s_0950fc7c");
void f08426408(char *self, int &a) __asm__("FUN_08426408");

struct L08426408 {
    CHBTrace t;
    char *p;
    L08426408() : t(&ti08426408) {}
};

void f08426408(char *self, int &a)
{
    L08426408 l;
    l.t.info(fmt08426408);
    register char *b __asm__("r5") = (char *)&l;
    char *p = *(char **)(self + 648);
    if (p)
        (*(void (**)(char *, int &))(*(char **)p + 12))(p, a);
    else {
        char *vt = *(char **)self;
        register int k __asm__("r1") = 256;
        __asm__ volatile("" : "+r"(k));
        b += 4;
        __asm__ volatile("" : "+r"(b));
        l.p = p;
        (*(void (**)(char *, char **))(vt + k))(self, (char **)b);
    }
}

extern const CHBTraceInfo ti08426584 __asm__("d_09cdb930");
extern const char fmt08426584[] __asm__("s_0950fd40");
void f08426584(char *self, int &a) __asm__("FUN_08426584");

struct L08426584 {
    CHBTrace t;
    char *p;
    L08426584() : t(&ti08426584) {}
};

void f08426584(char *self, int &a)
{
    L08426584 l;
    l.t.info(fmt08426584);
    register char *b __asm__("r5") = (char *)&l;
    char *p = *(char **)(self + 648);
    if (p)
        (*(void (**)(char *, int &))(*(char **)p + 24))(p, a);
    else {
        char *vt = *(char **)self;
        register int k __asm__("r1") = 272;
        __asm__ volatile("" : "+r"(k));
        b += 4;
        __asm__ volatile("" : "+r"(b));
        l.p = p;
        (*(void (**)(char *, char **))(vt + k))(self, (char **)b);
    }
}

extern const CHBTraceInfo ti08425e0c __asm__("d_09cdb930");
extern const char fmt08425e0c[] __asm__("s_0950f9e8");
void f08425e0c(char *self) __asm__("FUN_08425e0c");

struct L08425e0c {
    CHBTrace t;
    char *p;
    L08425e0c() : t(&ti08425e0c) {}
};

void f08425e0c(char *self)
{
    L08425e0c l;
    l.t.info(fmt08425e0c);
    register char *b __asm__("r5") = (char *)&l;
    char *p = *(char **)(self + 620);
    if (p)
        (*(void (**)(char *))(*(char **)p + 12))(p);
    else {
        char *vt = *(char **)self;
        register int k __asm__("r1") = 224;
        __asm__ volatile("" : "+r"(k));
        b += 4;
        __asm__ volatile("" : "+r"(b));
        l.p = p;
        (*(void (**)(char *, char **))(vt + k))(self, (char **)b);
    }
}

extern const CHBTraceInfo ti08425fd8 __asm__("d_09cdb930");
extern const char fmt08425fd8[] __asm__("s_0950fa90");
void f08425fd8(char *self) __asm__("FUN_08425fd8");

struct L08425fd8 {
    CHBTrace t;
    char *p;
    L08425fd8() : t(&ti08425fd8) {}
};

void f08425fd8(char *self)
{
    L08425fd8 l;
    l.t.info(fmt08425fd8);
    register char *b __asm__("r5") = (char *)&l;
    char *p = *(char **)(self + 628);
    if (p)
        (*(void (**)(char *))(*(char **)p + 8))(p);
    else {
        char *vt = *(char **)self;
        register int k __asm__("r1") = 212;
        __asm__ volatile("" : "+r"(k));
        b += 4;
        __asm__ volatile("" : "+r"(b));
        l.p = p;
        (*(void (**)(char *, char **))(vt + k))(self, (char **)b);
    }
}

extern const CHBTraceInfo ti08426044 __asm__("d_09cdb930");
extern const char fmt08426044[] __asm__("s_0950fab4");
void f08426044(char *self) __asm__("FUN_08426044");

struct L08426044 {
    CHBTrace t;
    char *p;
    L08426044() : t(&ti08426044) {}
};

void f08426044(char *self)
{
    L08426044 l;
    l.t.info(fmt08426044);
    register char *b __asm__("r5") = (char *)&l;
    char *p = *(char **)(self + 628);
    if (p)
        (*(void (**)(char *))(*(char **)p + 12))(p);
    else {
        char *vt = *(char **)self;
        register int k __asm__("r1") = 216;
        __asm__ volatile("" : "+r"(k));
        b += 4;
        __asm__ volatile("" : "+r"(b));
        l.p = p;
        (*(void (**)(char *, char **))(vt + k))(self, (char **)b);
    }
}

extern const CHBTraceInfo ti08426208 __asm__("d_09cdb930");
extern const char fmt08426208[] __asm__("s_0950fb5c");
void f08426208(char *self) __asm__("FUN_08426208");

struct L08426208 {
    CHBTrace t;
    char *p;
    L08426208() : t(&ti08426208) {}
};

void f08426208(char *self)
{
    L08426208 l;
    l.t.info(fmt08426208);
    register char *b __asm__("r5") = (char *)&l;
    char *p = *(char **)(self + 644);
    if (p)
        (*(void (**)(char *))(*(char **)p + 12))(p);
    else {
        char *vt = *(char **)self;
        register int k __asm__("r1") = 240;
        __asm__ volatile("" : "+r"(k));
        b += 4;
        __asm__ volatile("" : "+r"(b));
        l.p = p;
        (*(void (**)(char *, char **))(vt + k))(self, (char **)b);
    }
}

extern const CHBTraceInfo ti08425d90 __asm__("d_09cdb930");
extern const char fmt08425d90[] __asm__("s_0950f9b8");
void f08425d90(char *self, int &a, int &b) __asm__("FUN_08425d90");

struct L08425d90 {
    CHBTrace t;
    char *p;
    L08425d90() : t(&ti08425d90) {}
};

void f08425d90(char *self, int &a, int &b)
{
    L08425d90 l;
    l.t.info(fmt08425d90);
    register char *b __asm__("r5") = (char *)&l;
    char *p = *(char **)(self + 620);
    if (p)
        (*(void (**)(char *, int &, int &))(*(char **)p + 8))(p, a, b);
    else {
        char *vt = *(char **)self;
        register int k __asm__("r1") = 220;
        __asm__ volatile("" : "+r"(k));
        b += 4;
        __asm__ volatile("" : "+r"(b));
        l.p = p;
        (*(void (**)(char *, char **))(vt + k))(self, (char **)b);
    }
}

extern const CHBTraceInfo ti08425e78 __asm__("d_09cdb930");
extern const char fmt08425e78[] __asm__("s_0950fa08");
void f08425e78(char *self, int &a, int &b) __asm__("FUN_08425e78");

struct L08425e78 {
    CHBTrace t;
    char *p;
    L08425e78() : t(&ti08425e78) {}
};

void f08425e78(char *self, int &a, int &b)
{
    L08425e78 l;
    l.t.info(fmt08425e78);
    register char *b __asm__("r5") = (char *)&l;
    char *p = *(char **)(self + 620);
    if (p)
        (*(void (**)(char *, int &, int &))(*(char **)p + 16))(p, a, b);
    else {
        char *vt = *(char **)self;
        register int k __asm__("r1") = 200;
        __asm__ volatile("" : "+r"(k));
        b += 4;
        __asm__ volatile("" : "+r"(b));
        l.p = p;
        (*(void (**)(char *, char **))(vt + k))(self, (char **)b);
    }
}

extern const CHBTraceInfo ti084266a0 __asm__("d_09cdb930");
extern const char fmt084266a0[] __asm__("s_0950fe04");
void f084266a0(char *self, int &a, int &b) __asm__("FUN_084266a0");

struct L084266a0 {
    CHBTrace t;
    char *p;
    L084266a0() : t(&ti084266a0) {}
};

void f084266a0(char *self, int &a, int &b)
{
    L084266a0 l;
    l.t.info(fmt084266a0);
    register char *b __asm__("r5") = (char *)&l;
    char *p = *(char **)(self + 652);
    if (p)
        (*(void (**)(char *, int &, int &))(*(char **)p + 12))(p, a, b);
    else {
        char *vt = *(char **)self;
        register int k __asm__("r1") = 264;
        __asm__ volatile("" : "+r"(k));
        b += 4;
        __asm__ volatile("" : "+r"(b));
        l.p = p;
        (*(void (**)(char *, char **))(vt + k))(self, (char **)b);
    }
}

extern const CHBTraceInfo ti084260b0 __asm__("d_09cdb930");
extern const char fmt084260b0[] __asm__("s_0950fad8");
void f084260b0(char *self, int &a) __asm__("FUN_084260b0");

struct L084260b0 {
    CHBTrace t;
    char *p;
    L084260b0() : t(&ti084260b0) {}
};

void f084260b0(char *self, int &a)
{
    L084260b0 l;
    l.t.info(fmt084260b0);
    register char *b __asm__("r5") = (char *)&l;
    char *p = *(char **)(self + 640);
    if (p)
        (*(void (**)(char *, int &))(*(char **)p + 8))(p, a);
    else {
        char *vt = *(char **)self;
        register int k __asm__("r1") = 232;
        __asm__ volatile("" : "+r"(k));
        b += 4;
        __asm__ volatile("" : "+r"(b));
        l.p = p;
        (*(void (**)(char *, char **))(vt + k))(self, (char **)b);
    }
}

extern const CHBTraceInfo ti08426194 __asm__("d_09cdb930");
extern const char fmt08426194[] __asm__("s_0950fb30");
void f08426194(char *self, int &a) __asm__("FUN_08426194");

struct L08426194 {
    CHBTrace t;
    char *p;
    L08426194() : t(&ti08426194) {}
};

void f08426194(char *self, int &a)
{
    L08426194 l;
    l.t.info(fmt08426194);
    register char *b __asm__("r5") = (char *)&l;
    char *p = *(char **)(self + 644);
    if (p)
        (*(void (**)(char *, int &))(*(char **)p + 8))(p, a);
    else {
        char *vt = *(char **)self;
        register int k __asm__("r1") = 236;
        __asm__ volatile("" : "+r"(k));
        b += 4;
        __asm__ volatile("" : "+r"(b));
        l.p = p;
        (*(void (**)(char *, char **))(vt + k))(self, (char **)b);
    }
}

extern const CHBTraceInfo ti08426274 __asm__("d_09cdb930");
extern const char fmt08426274[] __asm__("s_0950fb80");
void f08426274(char *self, int &a) __asm__("FUN_08426274");

struct L08426274 {
    CHBTrace t;
    char *p;
    L08426274() : t(&ti08426274) {}
};

void f08426274(char *self, int &a)
{
    L08426274 l;
    l.t.info(fmt08426274);
    register char *b __asm__("r5") = (char *)&l;
    char *p = *(char **)(self + 644);
    if (p)
        (*(void (**)(char *, int &))(*(char **)p + 16))(p, a);
    else {
        char *vt = *(char **)self;
        register int k __asm__("r1") = 244;
        __asm__ volatile("" : "+r"(k));
        b += 4;
        __asm__ volatile("" : "+r"(b));
        l.p = p;
        (*(void (**)(char *, char **))(vt + k))(self, (char **)b);
    }
}

extern const CHBTraceInfo ti08425ef4 __asm__("d_09cdb930");
extern const char fmt08425ef4[] __asm__("s_0950fa3c");
void f08425ef4(char *self, int &a) __asm__("FUN_08425ef4");

struct L08425ef4 {
    CHBTrace t;
    char *p;
    L08425ef4() : t(&ti08425ef4) {}
};

void f08425ef4(char *self, int &a)
{
    L08425ef4 l;
    l.t.info(fmt08425ef4);
    register char *b __asm__("r5") = (char *)&l;
    char *p = *(char **)(self + 620);
    if (p)
        (*(void (**)(char *, int &))(*(char **)p + 20))(p, a);
    else {
        char *vt = *(char **)self;
        register int k __asm__("r1") = 204;
        __asm__ volatile("" : "+r"(k));
        b += 4;
        __asm__ volatile("" : "+r"(b));
        l.p = p;
        (*(void (**)(char *, char **))(vt + k))(self, (char **)b);
    }
}

extern const CHBTraceInfo ti08426124 __asm__("d_09cdb930");
extern const char fmt08426124[] __asm__("s_0950fb08");
void f08426124(char *self, int &a) __asm__("FUN_08426124");

struct L08426124 {
    CHBTrace t;
    char *p;
    L08426124() : t(&ti08426124) {}
};

void f08426124(char *self, int &a)
{
    L08426124 l;
    l.t.info(fmt08426124);
    register char *b __asm__("r5") = (char *)&l;
    char *p = *(char **)(self + 640);
    if (p)
        (*(void (**)(char *, int &))(*(char **)p + 12))(p, a);
    else {
        char *vt = *(char **)self;
        register int k __asm__("r1") = 228;
        __asm__ volatile("" : "+r"(k));
        b += 4;
        __asm__ volatile("" : "+r"(b));
        l.p = p;
        (*(void (**)(char *, char **))(vt + k))(self, (char **)b);
    }
}

