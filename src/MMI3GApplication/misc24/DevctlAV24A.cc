/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo ti08430e54 __asm__("d_09cdbf90");
extern const char fmt1_08430e54[] __asm__("s_09514940");
extern const char fmt2_08430e54[] __asm__("s_09514964");
extern int tmo08430e54 __asm__("d_095d00ac");
extern int flag08430e54 __asm__("d_095d00bc");
int devctl08430e54(char *, int, int *, int, int, int) __asm__("FUN_0808028c");
int errno08430e54(char *) __asm__("FUN_08082e10");

int f08430e54(char *self) __asm__("FUN_08430e54");
int f08430e54(char *self)
{
    int ok = 0;
    __asm__("" : "+r"(ok));
    CHBTrace t(&ti08430e54);
    t.info(fmt1_08430e54);
    int v = 0;
    devctl08430e54(self, 0x80040507, &v, 4, 0, tmo08430e54);
    int e = errno08430e54(self);
    t.info(fmt2_08430e54, e);
    switch (e) {
    case 0:
        ok = 1;
        break;
    case 1:
        ok = 0;
        break;
    case 2:
        ok = 1;
        break;
    case 3:
        ok = 0;
        break;
    }
    if (flag08430e54)
        ok = 1;
    return ok;
}

extern const CHBTraceInfo ti0843117c __asm__("d_09cdbf90");
extern const char fmt1_0843117c[] __asm__("s_09514bdc");
extern const char fmt2_0843117c[] __asm__("s_09514c14");
extern const char fmt3_0843117c[] __asm__("s_09514c70");
extern int tmo0843117c __asm__("d_095d00a4");
extern int flag0843117c __asm__("d_095d00bc");
int devctl0843117c(char *, int, int *, int, int, int) __asm__("FUN_0808028c");
int errno0843117c(char *) __asm__("FUN_08082e10");

int f0843117c(char *self, int a) __asm__("FUN_0843117c");
int f0843117c(char *self, int a)
{
    int ok = 1;
    CHBTrace t(&ti0843117c);
    t.info(fmt1_0843117c, a);
    int v = *(int *)(self + 52) | a;
    char *o = self + 12;
    devctl0843117c(o, 0x80040504, &v, 4, 0, tmo0843117c);
    int e = errno0843117c(o);
    t.info(fmt2_0843117c, e);
    switch (e) {
    case 0:
        ok = 1;
        break;
    case 1:
        ok = 0;
        break;
    case 2:
        ok = 1;
        break;
    case 3:
        ok = 0;
        break;
    }
    if (flag0843117c)
        ok = 1;
    if (ok)
        *(int *)(self + 52) = v;
    t.info(fmt3_0843117c, *(int *)(self + 48), *(int *)(self + 52));
    return ok;
}

extern const CHBTraceInfo ti08431264 __asm__("d_09cdbf90");
extern const char fmt1_08431264[] __asm__("s_09514ce0");
extern const char fmt2_08431264[] __asm__("s_09514d1c");
extern const char fmt3_08431264[] __asm__("s_09514d7c");
extern int tmo08431264 __asm__("d_095d00a4");
extern int flag08431264 __asm__("d_095d00bc");
int devctl08431264(char *, int, int *, int, int, int) __asm__("FUN_0808028c");
int errno08431264(char *) __asm__("FUN_08082e10");

int f08431264(char *self, int a) __asm__("FUN_08431264");
int f08431264(char *self, int a)
{
    int ok = 1;
    CHBTrace t(&ti08431264);
    t.info(fmt1_08431264, a);
    int v = *(int *)(self + 52) & ~a;
    char *o = self + 12;
    devctl08431264(o, 0x80040504, &v, 4, 0, tmo08431264);
    int e = errno08431264(o);
    t.info(fmt2_08431264, e);
    switch (e) {
    case 0:
        ok = 1;
        break;
    case 1:
        ok = 0;
        break;
    case 2:
        ok = 1;
        break;
    case 3:
        ok = 0;
        break;
    }
    if (flag08431264)
        ok = 1;
    if (ok)
        *(int *)(self + 52) = v;
    t.info(fmt3_08431264, *(int *)(self + 48), *(int *)(self + 52));
    return ok;
}
