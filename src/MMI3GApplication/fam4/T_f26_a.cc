/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct X086bec98 { char m_pad[4]; int m_f; };
struct C086bec98 {
    int has(int id) __asm__("FUN_0806ee98");
    void create(X086bec98 *ctx) __asm__("FUN_086bec44");
    void fallback(X086bec98 *ctx, int val, int id) __asm__("FUN_0806f254");
};
int f086bec98(C086bec98 *self, X086bec98 *ctx, int id, int val) __asm__("FUN_086bec98");
int f086bec98(C086bec98 *self, X086bec98 *ctx, int id, int val)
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

struct X086c13f8 { char m_pad[4]; int m_f; };
struct C086c13f8 {
    int has(int id) __asm__("FUN_0806ee98");
    void create(X086c13f8 *ctx) __asm__("FUN_086c13a4");
    void fallback(X086c13f8 *ctx, int val, int id) __asm__("FUN_0806f254");
};
int f086c13f8(C086c13f8 *self, X086c13f8 *ctx, int id, int val) __asm__("FUN_086c13f8");
int f086c13f8(C086c13f8 *self, X086c13f8 *ctx, int id, int val)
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
