/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo infoMix __asm__("d_09cd9620");
int nameA(int v) __asm__("FUN_083816d8");
int nameB(int v) __asm__("FUN_08381cb0");
int checkKey(char *self, const char *key) __asm__("FUN_083898f8");
char *objOf(char *self) __asm__("FUN_08389564");

extern const char fmt0838a1a8[] __asm__("s_094e5850");
extern const char key0838a1a8[] __asm__("s_094e5878");
extern const char err0838a1a8[] __asm__("s_094e588c");

void f0838a1a8(char *self, const int *a, const int *b) __asm__("FUN_0838a1a8");

void f0838a1a8(char *self, const int *a, const int *b)
{
    CHBTrace trace(&infoMix);
    int x = nameA(*a);
    int y = nameB(*b);
    trace.info(fmt0838a1a8, x, y);
    if (!checkKey(self, key0838a1a8))
        return;
    char *o = objOf(self);
    int r = ((int (*)(char *, int, int))(*(int **)o)[0])(o, *a, *b);
    if (r != -1) {
        char *sink = *(char **)(self + 280);
        ((void (*)(char *, int *))(*(int **)sink)[20])(sink, &r);
    } else {
        trace.error(err0838a1a8);
    }
}

extern const char fmt0838a278[] __asm__("s_094e58c0");
extern const char key0838a278[] __asm__("s_094e58ec");
extern const char err0838a278[] __asm__("s_094e5900");

void f0838a278(char *self, const int *a, const int *b, const char *c) __asm__("FUN_0838a278");

void f0838a278(char *self, const int *a, const int *b, const char *c)
{
    CHBTrace trace(&infoMix);
    trace.info(fmt0838a278, nameA(*a), nameB(*b), *c);
    if (!checkKey(self, key0838a278))
        return;
    char *o = objOf(self);
    int r = ((int (*)(char *, int, int))(*(int **)o)[0])(o, *a, *b);
    if (r != -1) {
        char *sink = *(char **)(self + 280);
        ((void (*)(char *, int *, char))(*(int **)sink)[11])(sink, &r, *c);
    } else {
        trace.error(err0838a278);
    }
}

extern const char fmt0838a354[] __asm__("s_094e5934");
extern const char key0838a354[] __asm__("s_094e5968");
extern const char err0838a354[] __asm__("s_094e5980");

void f0838a354(char *self, const int *a, const int *b, const unsigned char *c) __asm__("FUN_0838a354");

void f0838a354(char *self, const int *a, const int *b, const unsigned char *c)
{
    CHBTrace trace(&infoMix);
    trace.info(fmt0838a354, nameA(*a), nameB(*b), *c);
    if (!checkKey(self, key0838a354))
        return;
    char *o = objOf(self);
    int r = ((int (*)(char *, int, int))(*(int **)o)[0])(o, *a, *b);
    if (r != -1) {
        char *sink = *(char **)(self + 280);
        ((void (*)(char *, int *, unsigned char))(*(int **)sink)[17])(sink, &r, *c);
    } else {
        trace.error(err0838a354);
    }
}

extern const char fmt0838a438[] __asm__("s_094e59b8");
extern const char key0838a438[] __asm__("s_094e59ec");
extern const char err0838a438[] __asm__("s_094e5a04");

void f0838a438(char *self, const int *a, const int *b, const unsigned char *c) __asm__("FUN_0838a438");

void f0838a438(char *self, const int *a, const int *b, const unsigned char *c)
{
    CHBTrace trace(&infoMix);
    trace.info(fmt0838a438, nameA(*a), nameB(*b), *c);
    if (!checkKey(self, key0838a438))
        return;
    char *o = objOf(self);
    int r = ((int (*)(char *, int, int))(*(int **)o)[0])(o, *a, *b);
    if (r != -1) {
        char *sink = *(char **)(self + 280);
        ((void (*)(char *, int *, short))(*(int **)sink)[17])(sink, &r, (short)-*c);
    } else {
        trace.error(err0838a438);
    }
}

extern const char fmt0838a520[] __asm__("s_094e5a3c");
extern const char key0838a520[] __asm__("s_094e5a64");
extern const char err0838a520[] __asm__("s_094e5a78");

void f0838a520(char *self, const int *a, const int *b) __asm__("FUN_0838a520");

void f0838a520(char *self, const int *a, const int *b)
{
    CHBTrace trace(&infoMix);
    int x = nameA(*a);
    int y = nameB(*b);
    trace.info(fmt0838a520, x, y);
    if (!checkKey(self, key0838a520))
        return;
    char *o = objOf(self);
    int r = ((int (*)(char *, int, int))(*(int **)o)[0])(o, *a, *b);
    if (r != -1) {
        char *sink = *(char **)(self + 280);
        ((void (*)(char *, int *))(*(int **)sink)[22])(sink, &r);
    } else {
        trace.error(err0838a520);
    }
}

extern const char fmt0838a5f0[] __asm__("s_094e5aac");
extern const char key0838a5f0[] __asm__("s_094e5ad8");
extern const char err0838a5f0[] __asm__("s_094e5ae8");

void f0838a5f0(char *self, const int *a, const int *b, const char *c) __asm__("FUN_0838a5f0");

void f0838a5f0(char *self, const int *a, const int *b, const char *c)
{
    CHBTrace trace(&infoMix);
    trace.info(fmt0838a5f0, nameA(*a), nameB(*b), *c);
    if (!checkKey(self, key0838a5f0))
        return;
    char *o = objOf(self);
    int r = ((int (*)(char *, int, int))(*(int **)o)[0])(o, *a, *b);
    if (r != -1) {
        char *sink = *(char **)(self + 280);
        ((void (*)(char *, int *, char))(*(int **)sink)[10])(sink, &r, *c);
    } else {
        trace.error(err0838a5f0);
    }
}

extern const char fmt0838a6cc[] __asm__("s_094e5b18");
extern const char key0838a6cc[] __asm__("s_094e5b48");
extern const char err0838a6cc[] __asm__("s_094e5b5c");

void f0838a6cc(char *self, const int *a, const int *b, const unsigned char *c) __asm__("FUN_0838a6cc");

void f0838a6cc(char *self, const int *a, const int *b, const unsigned char *c)
{
    CHBTrace trace(&infoMix);
    trace.info(fmt0838a6cc, nameA(*a), nameB(*b), *c);
    if (!checkKey(self, key0838a6cc))
        return;
    char *o = objOf(self);
    int r = ((int (*)(char *, int, int))(*(int **)o)[0])(o, *a, *b);
    if (r != -1) {
        char *sink = *(char **)(self + 280);
        ((void (*)(char *, int *, unsigned char))(*(int **)sink)[16])(sink, &r, *c);
    } else {
        trace.error(err0838a6cc);
    }
}

extern const char fmt0838a7b0[] __asm__("s_094e5b94");
extern const char key0838a7b0[] __asm__("s_094e5bc4");
extern const char err0838a7b0[] __asm__("s_094e5bd8");

void f0838a7b0(char *self, const int *a, const int *b, const unsigned char *c) __asm__("FUN_0838a7b0");

void f0838a7b0(char *self, const int *a, const int *b, const unsigned char *c)
{
    CHBTrace trace(&infoMix);
    trace.info(fmt0838a7b0, nameA(*a), nameB(*b), *c);
    if (!checkKey(self, key0838a7b0))
        return;
    char *o = objOf(self);
    int r = ((int (*)(char *, int, int))(*(int **)o)[0])(o, *a, *b);
    if (r != -1) {
        char *sink = *(char **)(self + 280);
        ((void (*)(char *, int *, short))(*(int **)sink)[16])(sink, &r, (short)-*c);
    } else {
        trace.error(err0838a7b0);
    }
}

extern const char fmt0838a898[] __asm__("s_094e5c10");
extern const char key0838a898[] __asm__("s_094e5c38");
extern const char err0838a898[] __asm__("s_094e5c48");

void f0838a898(char *self, const int *a, const int *b) __asm__("FUN_0838a898");

void f0838a898(char *self, const int *a, const int *b)
{
    CHBTrace trace(&infoMix);
    int x = nameA(*a);
    int y = nameB(*b);
    trace.info(fmt0838a898, x, y);
    if (!checkKey(self, key0838a898))
        return;
    char *o = objOf(self);
    int r = ((int (*)(char *, int, int))(*(int **)o)[0])(o, *a, *b);
    if (r != -1) {
        char *sink = *(char **)(self + 280);
        ((void (*)(char *, int *))(*(int **)sink)[21])(sink, &r);
    } else {
        trace.error(err0838a898);
    }
}

extern const char fmt0838a968[] __asm__("s_094e5c78");
extern const char key0838a968[] __asm__("s_094e5ca8");
extern const char err0838a968[] __asm__("s_094e5cbc");

void f0838a968(char *self, const int *a, const int *b, const char *c) __asm__("FUN_0838a968");

void f0838a968(char *self, const int *a, const int *b, const char *c)
{
    CHBTrace trace(&infoMix);
    trace.info(fmt0838a968, nameA(*a), nameB(*b), *c);
    if (!checkKey(self, key0838a968))
        return;
    char *o = objOf(self);
    int r = ((int (*)(char *, int, int))(*(int **)o)[0])(o, *a, *b);
    if (r != -1) {
        char *sink = *(char **)(self + 280);
        ((void (*)(char *, int *, char))(*(int **)sink)[12])(sink, &r, *c);
    } else {
        trace.error(err0838a968);
    }
}

extern const char fmt0838aa44[] __asm__("s_094e5cf0");
extern const char key0838aa44[] __asm__("s_094e5d24");
extern const char err0838aa44[] __asm__("s_094e5d3c");

void f0838aa44(char *self, const int *a, const int *b, const unsigned char *c) __asm__("FUN_0838aa44");

void f0838aa44(char *self, const int *a, const int *b, const unsigned char *c)
{
    CHBTrace trace(&infoMix);
    trace.info(fmt0838aa44, nameA(*a), nameB(*b), *c);
    if (!checkKey(self, key0838aa44))
        return;
    char *o = objOf(self);
    int r = ((int (*)(char *, int, int))(*(int **)o)[0])(o, *a, *b);
    if (r != -1) {
        char *sink = *(char **)(self + 280);
        ((void (*)(char *, int *, unsigned char))(*(int **)sink)[18])(sink, &r, *c);
    } else {
        trace.error(err0838aa44);
    }
}

extern const char fmt0838ab28[] __asm__("s_094e5d74");
extern const char key0838ab28[] __asm__("s_094e5da8");
extern const char err0838ab28[] __asm__("s_094e5dc0");

void f0838ab28(char *self, const int *a, const int *b, const unsigned char *c) __asm__("FUN_0838ab28");

void f0838ab28(char *self, const int *a, const int *b, const unsigned char *c)
{
    CHBTrace trace(&infoMix);
    trace.info(fmt0838ab28, nameA(*a), nameB(*b), *c);
    if (!checkKey(self, key0838ab28))
        return;
    char *o = objOf(self);
    int r = ((int (*)(char *, int, int))(*(int **)o)[0])(o, *a, *b);
    if (r != -1) {
        char *sink = *(char **)(self + 280);
        ((void (*)(char *, int *, short))(*(int **)sink)[18])(sink, &r, (short)-*c);
    } else {
        trace.error(err0838ab28);
    }
}

extern const char fmt0838ac10[] __asm__("s_094e5df8");
extern const char key0838ac10[] __asm__("s_094e5e24");
extern const char err0838ac10[] __asm__("s_094e5e38");

void f0838ac10(char *self, const int *a, const int *b) __asm__("FUN_0838ac10");

void f0838ac10(char *self, const int *a, const int *b)
{
    CHBTrace trace(&infoMix);
    int x = nameA(*a);
    int y = nameB(*b);
    trace.info(fmt0838ac10, x, y);
    if (!checkKey(self, key0838ac10))
        return;
    char *o = objOf(self);
    int r = ((int (*)(char *, int, int))(*(int **)o)[0])(o, *a, *b);
    if (r != -1) {
        char *sink = *(char **)(self + 280);
        ((void (*)(char *, int *))(*(int **)sink)[23])(sink, &r);
    } else {
        trace.error(err0838ac10);
    }
}

extern const char fmt0838ace0[] __asm__("s_094e5e6c");
extern const char key0838ace0[] __asm__("s_094e5e98");
extern const char err0838ace0[] __asm__("s_094e5ea8");

void f0838ace0(char *self, const int *a, const int *b, const char *c) __asm__("FUN_0838ace0");

void f0838ace0(char *self, const int *a, const int *b, const char *c)
{
    CHBTrace trace(&infoMix);
    trace.info(fmt0838ace0, nameA(*a), nameB(*b), *c);
    if (!checkKey(self, key0838ace0))
        return;
    char *o = objOf(self);
    int r = ((int (*)(char *, int, int))(*(int **)o)[0])(o, *a, *b);
    if (r != -1) {
        char *sink = *(char **)(self + 280);
        ((void (*)(char *, int *, char))(*(int **)sink)[13])(sink, &r, *c);
    } else {
        trace.error(err0838ace0);
    }
}

extern const char fmt0838adbc[] __asm__("s_094e5edc");
extern const char key0838adbc[] __asm__("s_094e5f0c");
extern const char err0838adbc[] __asm__("s_094e5f24");

void f0838adbc(char *self, const int *a, const int *b, const unsigned char *c) __asm__("FUN_0838adbc");

void f0838adbc(char *self, const int *a, const int *b, const unsigned char *c)
{
    CHBTrace trace(&infoMix);
    trace.info(fmt0838adbc, nameA(*a), nameB(*b), *c);
    if (!checkKey(self, key0838adbc))
        return;
    char *o = objOf(self);
    int r = ((int (*)(char *, int, int))(*(int **)o)[0])(o, *a, *b);
    if (r != -1) {
        char *sink = *(char **)(self + 280);
        ((void (*)(char *, int *, unsigned char))(*(int **)sink)[19])(sink, &r, *c);
    } else {
        trace.error(err0838adbc);
    }
}

extern const char fmt0838af88[] __asm__("s_094e5fdc");
extern const char key0838af88[] __asm__("s_094e6004");
extern const char err0838af88[] __asm__("s_094e6014");

void f0838af88(char *self, const int *a, const int *b) __asm__("FUN_0838af88");

void f0838af88(char *self, const int *a, const int *b)
{
    CHBTrace trace(&infoMix);
    int x = nameA(*a);
    int y = nameB(*b);
    trace.info(fmt0838af88, x, y);
    if (!checkKey(self, key0838af88))
        return;
    char *o = objOf(self);
    int r = ((int (*)(char *, int, int))(*(int **)o)[0])(o, *a, *b);
    if (r != -1) {
        char *sink = *(char **)(self + 280);
        ((void (*)(char *, int *))(*(int **)sink)[24])(sink, &r);
    } else {
        trace.error(err0838af88);
    }
}

extern const char fmt0838b134[] __asm__("s_094e60d0");
extern const char key0838b134[] __asm__("s_094e6100");
extern const char err0838b134[] __asm__("s_094e6118");

void f0838b134(char *self, const int *a, const int *b) __asm__("FUN_0838b134");

void f0838b134(char *self, const int *a, const int *b)
{
    CHBTrace trace(&infoMix);
    int x = nameA(*a);
    int y = nameB(*b);
    trace.info(fmt0838b134, x, y);
    if (!checkKey(self, key0838b134))
        return;
    char *o = objOf(self);
    int r = ((int (*)(char *, int, int))(*(int **)o)[0])(o, *a, *b);
    if (r != -1) {
        char *sink = *(char **)(self + 280);
        ((void (*)(char *, int *))(*(int **)sink)[25])(sink, &r);
    } else {
        trace.error(err0838b134);
    }
}

extern const char fmt0838b058[] __asm__("s_094e6048");
extern const char key0838b058[] __asm__("s_094e6080");
extern const char err0838b058[] __asm__("s_094e6098");

void f0838b058(char *self, const int *a, const int *b, const int *c) __asm__("FUN_0838b058");

void f0838b058(char *self, const int *a, const int *b, const int *c)
{
    CHBTrace trace(&infoMix);
    trace.info(fmt0838b058, nameA(*a), nameB(*b), *c);
    if (!checkKey(self, key0838b058))
        return;
    char *o = objOf(self);
    int r = ((int (*)(char *, int, int))(*(int **)o)[0])(o, *a, *b);
    if (r != -1) {
        char *sink = *(char **)(self + 280);
        ((void (*)(char *, int *, short))(*(int **)sink)[14])(sink, &r, (short)*c);
    } else {
        trace.error(err0838b058);
    }
}

extern const char fmt08389eec[] __asm__("s_094e56b0");
extern const char key08389eec[] __asm__("s_094e56dc");
extern const char err08389eec[] __asm__("s_094e56f0");

void f08389eec(char *self, const int *a, const int *b, const unsigned char *c) __asm__("FUN_08389eec");

void f08389eec(char *self, const int *a, const int *b, const unsigned char *c)
{
    CHBTrace trace(&infoMix);
    trace.info(fmt08389eec, nameA(*a), nameB(*a), *c);
    if (!checkKey(self, key08389eec))
        return;
    char *o = objOf(self);
    int r = ((int (*)(char *, int, int))(*(int **)o)[0])(o, *a, *b);
    if (r != -1) {
        char *sink = *(char **)(self + 280);
        ((void (*)(char *, int *, unsigned char))(*(int **)sink)[9])(sink, &r, *c);
    } else {
        trace.error(err08389eec);
    }
}

extern const char fmt08389fcc[] __asm__("s_094e5720");
extern const char key08389fcc[] __asm__("s_094e5768");
extern const char err08389fcc[] __asm__("s_094e5780");

void f08389fcc(char *self, const int *a, const int *b, const unsigned char *c, const int *d) __asm__("FUN_08389fcc");

void f08389fcc(char *self, const int *a, const int *b, const unsigned char *c, const int *d)
{
    CHBTrace trace(&infoMix);
    trace.info(fmt08389fcc, nameA(*a), nameB(*b), *c, *d);
    if (!checkKey(self, key08389fcc))
        return;
    char *o = objOf(self);
    int r = ((int (*)(char *, int, int))(*(int **)o)[0])(o, *a, *b);
    if (r != -1) {
        char *sink = *(char **)(self + 280);
        ((void (*)(char *, int *, unsigned char, int))(*(int **)sink)[15])(sink, &r, *c, *d);
    } else {
        trace.error(err08389fcc);
    }
}

extern const char fmt0838a0b8[] __asm__("s_094e57b8");
extern const char key0838a0b8[] __asm__("s_094e5800");
extern const char err0838a0b8[] __asm__("s_094e5818");

void f0838a0b8(char *self, const int *a, const int *b, const unsigned char *c, const int *d) __asm__("FUN_0838a0b8");

void f0838a0b8(char *self, const int *a, const int *b, const unsigned char *c, const int *d)
{
    CHBTrace trace(&infoMix);
    trace.info(fmt0838a0b8, nameA(*a), nameB(*b), *c, *d);
    if (!checkKey(self, key0838a0b8))
        return;
    char *o = objOf(self);
    int r = ((int (*)(char *, int, int))(*(int **)o)[0])(o, *a, *b);
    if (r != -1) {
        char *sink = *(char **)(self + 280);
        ((void (*)(char *, int *, short, int))(*(int **)sink)[15])(sink, &r, (short)-*c, *d);
    } else {
        trace.error(err0838a0b8);
    }
}

extern const char fmt0838aea0[] __asm__("s_094e5f5c");
extern const char key0838aea0[] __asm__("s_094e5f8c");
extern const char err0838aea0[] __asm__("s_094e5fa4");

void f0838aea0(char *self, const int *a, const int *b, const unsigned char *c) __asm__("FUN_0838aea0");

void f0838aea0(char *self, const int *a, const int *b, const unsigned char *c)
{
    CHBTrace trace(&infoMix);
    trace.info(fmt0838aea0, nameA(*a), nameB(*b), *c);
    if (!checkKey(self, key0838aea0))
        return;
    char *o = objOf(self);
    int r = ((int (*)(char *, int, int))(*(int **)o)[0])(o, *a, *b);
    if (r != -1) {
        char *sink = *(char **)(self + 280);
        ((void (*)(char *, int *, short))(*(int **)sink)[19])(sink, &r, (short)-*c);
    } else {
        trace.error(err0838aea0);
    }
}

extern const char fmt0838b204[] __asm__("s_094e6150");
extern const char key0838b204[] __asm__("s_094e6188");

void f0838b204(char *self, const int *a, const int *b) __asm__("FUN_0838b204");

void f0838b204(char *self, const int *a, const int *b)
{
    CHBTrace trace(&infoMix);
    int x = nameA(*a);
    int y = nameB(*b);
    trace.info(fmt0838b204, x, y);
    if (checkKey(self, key0838b204)) {
        char *sink = *(char **)(self + 280);
        ((void (*)(char *, int, int))(*(int **)sink)[26])(sink, *a, *b);
    }
}

extern const CHBTraceInfo infoSG __asm__("d_09cd962c");
void responseError(char *self, int a, int b, int error) __asm__("FUN_0838b5f4");

extern const char fmt0838b6cc[] __asm__("s_094e6348");
extern const char key0838b6cc[] __asm__("s_094e6380");
extern const char err0838b6cc[] __asm__("s_094e63a0");

void f0838b6cc(char *self, const int *a, const int *b) __asm__("FUN_0838b6cc");

void f0838b6cc(char *self, const int *a, const int *b)
{
    CHBTrace trace(&infoSG);
    int x = nameA(*a);
    int y = nameB(*b);
    trace.info(fmt0838b6cc, x, y);
    if (!checkKey(self, key0838b6cc)) {
        responseError(self, *a, *b, 2);
        return;
    }
    char *o = objOf(self);
    int r = ((int (*)(char *, int, int))(*(int **)o)[0])(o, *a, *b);
    if (r != -1) {
        char *sink = *(char **)(self + 280);
        ((void (*)(char *, int *))(*(int **)sink)[7])(sink, &r);
    } else {
        trace.error(err0838b6cc);
        responseError(self, *a, *b, 2);
    }
}

extern const char fmt0838b7b4[] __asm__("s_094e63dc");
extern const char key0838b7b4[] __asm__("s_094e640c");
extern const char err0838b7b4[] __asm__("s_094e6428");

void f0838b7b4(char *self, const int *a, const int *b) __asm__("FUN_0838b7b4");

void f0838b7b4(char *self, const int *a, const int *b)
{
    CHBTrace trace(&infoSG);
    int x = nameA(*a);
    int y = nameB(*b);
    trace.info(fmt0838b7b4, x, y);
    if (!checkKey(self, key0838b7b4)) {
        responseError(self, *a, *b, 2);
        return;
    }
    char *o = objOf(self);
    int r = ((int (*)(char *, int, int))(*(int **)o)[0])(o, *a, *b);
    if (r != -1) {
        char *sink = *(char **)(self + 280);
        ((void (*)(char *, int *))(*(int **)sink)[6])(sink, &r);
    } else {
        trace.error(err0838b7b4);
        responseError(self, *a, *b, 2);
    }
}

extern const char fmt08389e10[] __asm__("s_094e562c");
extern const char key08389e10[] __asm__("s_094e565c");
extern const char err08389e10[] __asm__("s_094e5678");

void f08389e10(char *self, const int *a, const int *b) __asm__("FUN_08389e10");

void f08389e10(char *self, const int *a, const int *b)
{
    CHBTrace trace(&infoSG);
    int x = nameA(*a);
    int y = nameB(*b);
    trace.info(fmt08389e10, x, y);
    if (!checkKey(self, key08389e10)) {
        ((void (*)(char *, const int *, const int *))(*(int **)self)[51])(self, a, b);
        return;
    }
    char *o = objOf(self);
    int r = ((int (*)(char *, int, int))(*(int **)o)[0])(o, *a, *b);
    if (r != -1) {
        char *sink = *(char **)(self + 280);
        ((void (*)(char *, int *))(*(int **)sink)[8])(sink, &r);
    } else {
        trace.error(err08389e10);
    }
}

extern const CHBTraceInfo infoSGSource __asm__("d_09cd9614");
extern const char fmt0838b298[] __asm__("s_094e61a8");
extern const char key0838b298[] __asm__("s_094e61e0");

void f0838b298(char *self, const int *cluster) __asm__("FUN_0838b298");

void f0838b298(char *self, const int *cluster)
{
    CHBTrace trace(&infoSGSource);
    trace.info(fmt0838b298, *cluster);
    if (checkKey(self, key0838b298)) {
        char *sink = *(char **)(self + 280);
        ((void (*)(char *, int))(*(int **)sink)[27])(sink, *cluster);
    }
}
