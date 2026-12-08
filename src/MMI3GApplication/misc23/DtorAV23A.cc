/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdlPv=0x0807e414 */
void operator delete(void *);

extern int vt08423048[] __asm__("d_0950e6e0");
extern int vt08423048b[] __asm__("d_0950e774");
extern int vt08423048c[] __asm__("d_0950e8e4");
extern int vt08423048d[] __asm__("d_0950e8f8");
void m08423048(char *) __asm__("FUN_08423160");
void n08423048(char *) __asm__("FUN_08469ce0");
void o08423048(char *) __asm__("FUN_084195dc");
void f08423048(char *self) __asm__("FUN_08423048");

void f08423048(char *self)
{
    *(int *)self = (int)vt08423048;
    *(int *)(self + 20) = (int)vt08423048b;
    *(int *)(self + 0x2e0) = (int)vt08423048c;
    char *q = self + 0x2fc;
    *(int *)q = (int)vt08423048d;
    m08423048(self + 0x384);
    n08423048(q);
    o08423048(self);
    operator delete(self);
}
