/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9M09061de8C1ERKiij=0x09066fc0 _ZN9M0906a3d8C1ERKiij=0x0906c2ac _ZN9M0906e538C1ERKiij=0x0906f884 _ZN9M0906ff9cC1ERKiij=0x09071054 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct M09061de8 {
    char m_pad[40];
    int m_f;
    char m_tail[596];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M09061de8(const int &a, int kind, unsigned id);
};
void r09061de8(char *self, M09061de8 *o) __asm__("FUN_0806ebec");
void f09061de8(char *self, char *ctx) __asm__("FUN_09061de8");
void f09061de8(char *self, char *ctx)
{
    M09061de8 *o = new M09061de8(*(int *)(ctx + 8), 517, *(unsigned *)ctx);
    o->m_f = *(int *)(ctx + 4);
    r09061de8(self, o);
}

struct M0906a3d8 {
    char m_pad[40];
    int m_f;
    char m_tail[272];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M0906a3d8(const int &a, int kind, unsigned id);
};
void r0906a3d8(char *self, M0906a3d8 *o) __asm__("FUN_0806ebec");
void f0906a3d8(char *self, char *ctx) __asm__("FUN_0906a3d8");
void f0906a3d8(char *self, char *ctx)
{
    M0906a3d8 *o = new M0906a3d8(*(int *)(ctx + 8), 517, *(unsigned *)ctx);
    o->m_f = *(int *)(ctx + 4);
    r0906a3d8(self, o);
}

struct M0906e538 {
    char m_pad[40];
    int m_f;
    char m_tail[588];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M0906e538(const int &a, int kind, unsigned id);
};
void r0906e538(char *self, M0906e538 *o) __asm__("FUN_0806ebec");
void f0906e538(char *self, char *ctx) __asm__("FUN_0906e538");
void f0906e538(char *self, char *ctx)
{
    M0906e538 *o = new M0906e538(*(int *)(ctx + 8), 517, *(unsigned *)ctx);
    o->m_f = *(int *)(ctx + 4);
    r0906e538(self, o);
}

struct M0906ff9c {
    char m_pad[40];
    int m_f;
    char m_tail[216];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M0906ff9c(const int &a, int kind, unsigned id);
};
void r0906ff9c(char *self, M0906ff9c *o) __asm__("FUN_0806ebec");
void f0906ff9c(char *self, char *ctx) __asm__("FUN_0906ff9c");
void f0906ff9c(char *self, char *ctx)
{
    M0906ff9c *o = new M0906ff9c(*(int *)(ctx + 8), 517, *(unsigned *)ctx);
    o->m_f = *(int *)(ctx + 4);
    r0906ff9c(self, o);
}
