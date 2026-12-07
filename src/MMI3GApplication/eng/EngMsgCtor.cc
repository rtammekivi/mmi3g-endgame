/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void base08902c38(char *) __asm__("FUN_08c78038");
extern char vt08902c38[] __asm__("d_096bcb88");
extern const CHBTraceInfo i08902c38 __asm__("d_09d034b4");
void c08902c38(char *self, int a, int b, int c, long long k) __asm__("FUN_08902c38");
void c08902c38(char *self, int a, int b, int c, long long k)
{
    base08902c38(self);
    *(char **)self = vt08902c38;
    *(long long *)(self + 44) = k;
    *(int *)(self + 36) = a;
    *(int *)(self + 40) = b;
    *(int *)(self + 52) = c;
    CHBTrace t(&i08902c38);
}

void base08902d30(char *) __asm__("FUN_08c78038");
extern char vt08902d30[] __asm__("d_096bcbc0");
extern const CHBTraceInfo i08902d30 __asm__("d_09d0346c");
void c08902d30(char *self, int a, int b, int c, long long k) __asm__("FUN_08902d30");
void c08902d30(char *self, int a, int b, int c, long long k)
{
    base08902d30(self);
    *(char **)self = vt08902d30;
    *(long long *)(self + 44) = k;
    *(int *)(self + 36) = a;
    *(int *)(self + 40) = b;
    *(int *)(self + 52) = c;
    CHBTrace t(&i08902d30);
}

void base08902f80(char *) __asm__("FUN_08c78038");
extern char vt08902f80[] __asm__("d_096bcb6c");
extern const CHBTraceInfo i08902f80 __asm__("d_09d034d8");
void mem08902f80(char *, void *) __asm__("FUN_0831b288");
void c08902f80(char *self, int a, int b, int c, long long k, void *m) __asm__("FUN_08902f80");
void c08902f80(char *self, int a, int b, int c, long long k, void *m)
{
    base08902f80(self);
    *(char **)self = vt08902f80;
    *(long long *)(self + 44) = k;
    *(int *)(self + 36) = a;
    *(int *)(self + 40) = b;
    *(int *)(self + 52) = c;
    mem08902f80(self + 56, m);
    CHBTrace t(&i08902f80);
}

void base08902ff0(char *) __asm__("FUN_08c78038");
extern char vt08902ff0[] __asm__("d_096bcba4");
extern const CHBTraceInfo i08902ff0 __asm__("d_09d03490");
void mem08902ff0(char *, void *) __asm__("FUN_0806c508");
void c08902ff0(char *self, int a, int b, int c, long long k, void *m) __asm__("FUN_08902ff0");
void c08902ff0(char *self, int a, int b, int c, long long k, void *m)
{
    base08902ff0(self);
    *(char **)self = vt08902ff0;
    *(long long *)(self + 44) = k;
    *(int *)(self + 36) = a;
    *(int *)(self + 40) = b;
    *(int *)(self + 52) = c;
    mem08902ff0(self + 56, m);
    CHBTrace t(&i08902ff0);
}
