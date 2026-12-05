/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __fpscr_values=0x0837a6b4 */
struct nv_point {
    short x;
    short y;
};

struct nv_rect {
    struct nv_point p0;
    struct nv_point p1;
};

static inline void nv_rect_set(struct nv_rect *r, int x0, int y0, int x1, int y1)
{
    r->p0.x = x0;
    r->p0.y = y0;
    r->p1.x = x1;
    r->p1.y = y1;
}

struct urect {
    int x;
    int y;
    unsigned w;
    unsigned h;
};

struct fit_mode {
    int on;
    int x4;
};

struct nv_rect_state;

void nv_rect_state_set_a(struct nv_rect_state *s, int x, int y, int w, int h) __asm__("FUN_080a0ba0");
void nv_rect_state_set_b(struct nv_rect_state *s, int x, int y, int w, int h) __asm__("FUN_080a0be0");

int nedl_aspect_fit(char *self, void *unused, struct nv_rect *out_b, struct nv_rect *out_a, float dst, float src,
                    struct urect A, struct urect B, struct fit_mode m) __asm__("FUN_0809e420");

#define K185 ((double)1.85f)
#define K169 ((double)(16.0f / 9.0f))
#define K16 ((double)1.6f)

int nedl_aspect_fit(char *self, void *unused, struct nv_rect *out_b, struct nv_rect *out_a, float dst, float src,
                    struct urect A, struct urect B, struct fit_mode m)
{
    struct urect a = A;
    struct urect b = B;

    if (m.on || src != 0.0) {
        float r;
        if (src != 0.0f) {
            r = src / dst;
            dst = src;
        } else {
            r = K185 / dst;
            dst = K185;
        }
        if (r > 1.0f) {
            float t = A.h / r;
            unsigned d = (A.h - t) * 0.5;
            a.y += d;
            a.h -= 2 * d;
        }
    }
    if (src == 0.0) {
        if (dst > K169) {
            float s = K169 / dst;
            unsigned h = s * B.h;
            if (B.h > h) {
                unsigned d = (B.h - h) >> 1;
                b.y += d;
                b.h -= 2 * d;
                nv_rect_state_set_a((struct nv_rect_state *)(self + 0x394), B.x, B.y, B.w, d);
                nv_rect_state_set_b((struct nv_rect_state *)(self + 0x394), B.x, B.y + B.h - d, B.w, d);
            }
        } else if (dst < K16) {
            float s = dst / K16;
            unsigned w = s * B.w;
            if (B.w > w) {
                unsigned d = (B.w - w) >> 1;
                b.x += d;
                b.w -= 2 * d;
                nv_rect_state_set_a((struct nv_rect_state *)(self + 0x394), B.x, B.y, d, B.h);
                nv_rect_state_set_b((struct nv_rect_state *)(self + 0x394), B.x + B.w - d, B.y, d, B.h);
            }
        }
    } else if (src > K169) {
        float s = K169 / src;
        unsigned w = s * A.w;
        unsigned d = (A.w - w) >> 1;
        a.x += d;
        a.w -= 2 * d;
    }
    nv_rect_set(out_a, a.x, a.y, a.x + a.w, a.y + a.h);
    nv_rect_set(out_b, b.x, b.y, b.x + b.w, b.y + b.h);
    return 0;
}
