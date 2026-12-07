/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct X09061e3c { char m_pad[4]; int m_f; };
struct C09061e3c {
    int has(int id) __asm__("FUN_0806ee98");
    void create(X09061e3c *ctx) __asm__("FUN_09061de8");
    void fallback(X09061e3c *ctx, int val, int id) __asm__("FUN_0806f254");
};
int f09061e3c(C09061e3c *self, X09061e3c *ctx, int id, int val) __asm__("FUN_09061e3c");
int f09061e3c(C09061e3c *self, X09061e3c *ctx, int id, int val)
{
    int result = 0;
    if (self->has(id)) {
        ctx->m_f = val;
        self->create(ctx);
    } else {
        self->fallback(ctx, val, id);
        result = 1;
    }
    return result;
}

struct X0906a42c { char m_pad[4]; int m_f; };
struct C0906a42c {
    int has(int id) __asm__("FUN_0806ee98");
    void create(X0906a42c *ctx) __asm__("FUN_0906a3d8");
    void fallback(X0906a42c *ctx, int val, int id) __asm__("FUN_0806f254");
};
int f0906a42c(C0906a42c *self, X0906a42c *ctx, int id, int val) __asm__("FUN_0906a42c");
int f0906a42c(C0906a42c *self, X0906a42c *ctx, int id, int val)
{
    int result = 0;
    if (self->has(id)) {
        ctx->m_f = val;
        self->create(ctx);
    } else {
        self->fallback(ctx, val, id);
        result = 1;
    }
    return result;
}

struct X0906e58c { char m_pad[4]; int m_f; };
struct C0906e58c {
    int has(int id) __asm__("FUN_0806ee98");
    void create(X0906e58c *ctx) __asm__("FUN_0906e538");
    void fallback(X0906e58c *ctx, int val, int id) __asm__("FUN_0806f254");
};
int f0906e58c(C0906e58c *self, X0906e58c *ctx, int id, int val) __asm__("FUN_0906e58c");
int f0906e58c(C0906e58c *self, X0906e58c *ctx, int id, int val)
{
    int result = 0;
    if (self->has(id)) {
        ctx->m_f = val;
        self->create(ctx);
    } else {
        self->fallback(ctx, val, id);
        result = 1;
    }
    return result;
}

struct X0906fff0 { char m_pad[4]; int m_f; };
struct C0906fff0 {
    int has(int id) __asm__("FUN_0806ee98");
    void create(X0906fff0 *ctx) __asm__("FUN_0906ff9c");
    void fallback(X0906fff0 *ctx, int val, int id) __asm__("FUN_0806f254");
};
int f0906fff0(C0906fff0 *self, X0906fff0 *ctx, int id, int val) __asm__("FUN_0906fff0");
int f0906fff0(C0906fff0 *self, X0906fff0 *ctx, int id, int val)
{
    int result = 0;
    if (self->has(id)) {
        ctx->m_f = val;
        self->create(ctx);
    } else {
        self->fallback(ctx, val, id);
        result = 1;
    }
    return result;
}
