/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void g081057dc(char *, int) __asm__("FUN_08102f14");
void f081057dc(char *self, int *a) __asm__("FUN_081057dc");
void f081057dc(char *self, int *a)
{
    char *s = self + 124;
    *(int *)(s + 24) = *a;
    g081057dc(self, 0xc0000027);
}

void g08105840(char *, int) __asm__("FUN_08102f14");
void f08105840(char *self, int *a) __asm__("FUN_08105840");
void f08105840(char *self, int *a)
{
    char *s = self + 124;
    *(int *)(s + 16) = *a;
    g08105840(self, 0xc0000011);
}

void g081058e0(char *, int) __asm__("FUN_08102f14");
void f081058e0(char *self, int *a) __asm__("FUN_081058e0");
void f081058e0(char *self, int *a)
{
    char *s = self + 124;
    *(int *)(s + 4) = *a;
    g081058e0(self, 0xc0000013);
}

void g0832f2cc(char *, int) __asm__("FUN_0832f258");
void f0832f2cc(char *self, int *a) __asm__("FUN_0832f2cc");
void f0832f2cc(char *self, int *a)
{
    char *s = self + 64;
    *(int *)(s + 44) = *a;
    g0832f2cc(self, 0xc0000000);
}
