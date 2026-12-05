/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-expensive-optimizations -fno-cse-skip-blocks */
struct gf_ref {
    int a;
    int bottom;
};

struct gf_mbi {
    char x0[6];
    signed char intra;
};

struct gf_pa {
    char pad0[48];
    int field;
    int bottom;
};

struct gf_pb {
    int x23c;
    int cur;
    int x244;
    int x248;
    int x24c;
    gf_mbi *mb;
};

struct gf_ctx {
    int x0;
    int x4;
    gf_ref ref[1][33];
    char pad110[0x1fc - 0x110];
    union {
        gf_pa a;
        struct {
            char pad1fc[48];
            int field;
        };
    };
    char pad234[0x23c - 0x234];
    gf_pb b;
};

void gf_mv_field(gf_ctx *c, int *src, int idx, int list, int *dst) __asm__("FUN_081e5740");

void gf_mv_field(gf_ctx *c, int *src, int idx, int list, int *dst)
{
    int cur;
    int ref;
    gf_pa *a;

    if (c->field || c->b.mb->intra) {
        a = &c->a;
        if (a->field) {
            cur = a->bottom;
            ref = c->ref[list][idx].bottom;
        } else {
            cur = c->b.cur & 1;
            ref = cur;
            if (idx & 1)
                ref = !cur;
        }
        if (!ref && cur) {
            dst[0] = src[0];
            dst[1] = src[1] + 2;
            return;
        }
        if (ref && !cur) {
            dst[0] = src[0];
            dst[1] = src[1] - 2;
            return;
        }
    }
    dst[0] = src[0];
    dst[1] = src[1];
}
