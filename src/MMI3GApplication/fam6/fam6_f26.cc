/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct X08968e08 { char m_pad[4]; int m_f; };
struct C08968e08 {
    int has(int id) __asm__("FUN_0806ee98");
    void create(X08968e08 *ctx) __asm__("FUN_08968db8");
    void fallback(X08968e08 *ctx, int val, int id) __asm__("FUN_0806f254");
};
int f08968e08(C08968e08 *self, X08968e08 *ctx, int id, int val) __asm__("FUN_08968e08");
int f08968e08(C08968e08 *self, X08968e08 *ctx, int id, int val)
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

struct X089cafa8 { char m_pad[4]; int m_f; };
struct C089cafa8 {
    int has(int id) __asm__("FUN_0806ee98");
    void create(X089cafa8 *ctx) __asm__("FUN_089caf58");
    void fallback(X089cafa8 *ctx, int val, int id) __asm__("FUN_0806f254");
};
int f089cafa8(C089cafa8 *self, X089cafa8 *ctx, int id, int val) __asm__("FUN_089cafa8");
int f089cafa8(C089cafa8 *self, X089cafa8 *ctx, int id, int val)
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

struct X089edd44 { char m_pad[4]; int m_f; };
struct C089edd44 {
    int has(int id) __asm__("FUN_0806ee98");
    void create(X089edd44 *ctx) __asm__("FUN_089edcf4");
    void fallback(X089edd44 *ctx, int val, int id) __asm__("FUN_0806f254");
};
int f089edd44(C089edd44 *self, X089edd44 *ctx, int id, int val) __asm__("FUN_089edd44");
int f089edd44(C089edd44 *self, X089edd44 *ctx, int id, int val)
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
