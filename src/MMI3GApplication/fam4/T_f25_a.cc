/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9M086bec44C1ERKiij=0x0860909c _ZN9M086c13a4C1ERKiij=0x086c4148 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct M086bec44 {
    char m_pad[40];
    int m_f;
    char m_tail[152];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M086bec44(const int &a, int kind, unsigned id);
};
void r086bec44(char *self, M086bec44 *o) __asm__("FUN_0806ebec");
void f086bec44(char *self, char *ctx) __asm__("FUN_086bec44");
void f086bec44(char *self, char *ctx)
{
    M086bec44 *o = new M086bec44(*(int *)(ctx + 8), 517, *(unsigned *)ctx);
    o->m_f = *(int *)(ctx + 4);
    r086bec44(self, o);
}

struct M086c13a4 {
    char m_pad[40];
    int m_f;
    char m_tail[232];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M086c13a4(const int &a, int kind, unsigned id);
};
void r086c13a4(char *self, M086c13a4 *o) __asm__("FUN_0806ebec");
void f086c13a4(char *self, char *ctx) __asm__("FUN_086c13a4");
void f086c13a4(char *self, char *ctx)
{
    M086c13a4 *o = new M086c13a4(*(int *)(ctx + 8), 517, *(unsigned *)ctx);
    o->m_f = *(int *)(ctx + 4);
    r086c13a4(self, o);
}
