/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9M0853a590C1ERKiij=0x0852d4c0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct M0853a590 {
    char m_pad[40];
    int m_f;
    char m_tail[640];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M0853a590(const int &a, int kind, unsigned id);
};
void r0853a590(char *self, M0853a590 *o) __asm__("FUN_0806ebec");
void f0853a590(char *self, char *ctx) __asm__("FUN_0853a590");
void f0853a590(char *self, char *ctx)
{
    M0853a590 *o = new M0853a590(*(int *)(ctx + 8), 517, *(unsigned *)ctx);
    o->m_f = *(int *)(ctx + 4);
    r0853a590(self, o);
}
