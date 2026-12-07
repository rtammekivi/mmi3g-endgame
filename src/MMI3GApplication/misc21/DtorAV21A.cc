/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */

extern int vt08437728[] __asm__("d_09517fb4");
extern int vt084376ec[] __asm__("d_09518394");
extern int vt08422fb8[] __asm__("d_0950e6e0");
extern int vt08422fb8b[] __asm__("d_0950e774");
extern int vt08422fb8c[] __asm__("d_0950e8e4");
extern int vt08422fb8d[] __asm__("d_0950e8f8");
void b08437728(int *) __asm__("FUN_0844f930");
void c084376ec(int *, int *) __asm__("FUN_0844f8c4");
void f08437728(int *self) __asm__("FUN_08437728");
void f084376ec(int *self) __asm__("FUN_084376ec");
void m08422fb8(char *) __asm__("FUN_08423160");
void n08422fb8(char *) __asm__("FUN_08469ce0");
void o08422fb8(char *) __asm__("FUN_084195dc");
void f08422fb8(char *self) __asm__("FUN_08422fb8");

void f08437728(int *self)
{
    self[0] = (int)vt08437728;
    self[4] = (int)vt08437728 + 88;
    b08437728(self);
}

void f084376ec(int *self)
{
    c084376ec(self, vt084376ec);
    self[0] = (int)vt08437728;
    self[4] = (int)vt08437728 + 88;
}

void f08422fb8(char *self)
{
    *(int *)self = (int)vt08422fb8;
    *(int *)(self + 20) = (int)vt08422fb8b;
    *(int *)(self + 0x2e0) = (int)vt08422fb8c;
    char *q = self + 0x2fc;
    *(int *)q = (int)vt08422fb8d;
    m08422fb8(self + 0x384);
    n08422fb8(q);
    o08422fb8(self);
}
