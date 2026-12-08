/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void getv(const char *a, const char *b, int *out) __asm__("FUN_0807c07c");

extern const CHBTraceInfo ti08424e94 __asm__("d_09cdb918");
extern char oa08424e94[] __asm__("d_09cdb8fc");
extern char ob08424e94[] __asm__("d_09cdb8ec");
extern const char str08424e94[] __asm__("s_0950f4f4");
char *look08424e94(const char *s) __asm__("FUN_08477f60");
void set08424e94(char *o, int x) __asm__("FUN_08478068");
void fin08424e94(char *o) __asm__("FUN_08477fa4");
char *f08424e94(char *self) __asm__("FUN_08424e94");

char *f08424e94(char *self)
{
    CHBTrace trace(&ti08424e94);
    int v = -1;
    getv(oa08424e94, ob08424e94, &v);
    char *o = look08424e94(str08424e94);
    if (o) {
        set08424e94(o, v > 0);
        fin08424e94(o);
    }
    return self;
}

extern const CHBTraceInfo ti08425098 __asm__("d_09cdb918");
extern char oa08425098[] __asm__("d_09cdb848");
extern char ob08425098[] __asm__("d_09cdb838");
extern const char str08425098[] __asm__("s_0950f4f4");
char *look08425098(const char *s) __asm__("FUN_08477f60");
void set08425098(char *o, int x) __asm__("FUN_084780dc");
void fin08425098(char *o) __asm__("FUN_08477fa4");
char *f08425098(char *self) __asm__("FUN_08425098");

char *f08425098(char *self)
{
    CHBTrace trace(&ti08425098);
    int v = -1;
    getv(oa08425098, ob08425098, &v);
    char *o = look08425098(str08425098);
    if (o) {
        set08425098(o, v > 0);
        fin08425098(o);
    }
    return self;
}

extern const CHBTraceInfo ti084252a0 __asm__("d_09cdb918");
extern char oa084252a0[] __asm__("d_09cdb7a8");
extern char ob084252a0[] __asm__("d_09cdb798");
extern const char str084252a0[] __asm__("s_0950f4f4");
char *look084252a0(const char *s) __asm__("FUN_08477f60");
void set084252a0(char *o, int x) __asm__("FUN_08478220");
void fin084252a0(char *o) __asm__("FUN_08477fa4");
char *f084252a0(char *self) __asm__("FUN_084252a0");

char *f084252a0(char *self)
{
    CHBTrace trace(&ti084252a0);
    int v = -1;
    getv(oa084252a0, ob084252a0, &v);
    char *o = look084252a0(str084252a0);
    if (o) {
        set084252a0(o, (unsigned char)v);
        fin084252a0(o);
    }
    return self;
}

extern const CHBTraceInfo ti08425324 __asm__("d_09cdb918");
extern char oa08425324[] __asm__("d_09cdb77c");
extern char ob08425324[] __asm__("d_09cdb76c");
extern const char str08425324[] __asm__("s_0950f4f4");
char *look08425324(const char *s) __asm__("FUN_08477f60");
void set08425324(char *o, int x) __asm__("FUN_08478258");
void fin08425324(char *o) __asm__("FUN_08477fa4");
char *f08425324(char *self) __asm__("FUN_08425324");

char *f08425324(char *self)
{
    CHBTrace trace(&ti08425324);
    int v = -1;
    getv(oa08425324, ob08425324, &v);
    char *o = look08425324(str08425324);
    if (o) {
        set08425324(o, (unsigned char)v);
        fin08425324(o);
    }
    return self;
}

extern const CHBTraceInfo ti084255e4 __asm__("d_09cdb918");
extern char oa084255e4[] __asm__("d_09cdb6e8");
extern char ob084255e4[] __asm__("d_09cdb6d8");
extern const char str084255e4[] __asm__("s_0950f4f4");
char *look084255e4(const char *s) __asm__("FUN_08477f60");
void set084255e4(char *o, int x) __asm__("FUN_0847833c");
void fin084255e4(char *o) __asm__("FUN_08477fa4");
char *f084255e4(char *self) __asm__("FUN_084255e4");

char *f084255e4(char *self)
{
    CHBTrace trace(&ti084255e4);
    int v = -1;
    getv(oa084255e4, ob084255e4, &v);
    char *o = look084255e4(str084255e4);
    if (o) {
        set084255e4(o, v > 0);
        fin084255e4(o);
    }
    return self;
}
