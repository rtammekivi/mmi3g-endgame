/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
struct nvma_dev;

struct nvma_surf {
    char pad0[20];
    int kind;
    char pad18[28 - 24];
    nvma_dev *dev;
    char pad20[36 - 32];
    unsigned short width;
    unsigned short height;
    int chroma;
    int pitch;
    char pad30[112 - 48];
    unsigned char id;
    char pad71[116 - 113];
    int base;
};

struct nvma_field {
    unsigned char kind;
    unsigned char state;
    char pad2[8 - 2];
    nvma_surf *surf;
};

struct nvma_queue {
    nvma_field e[7];
};

struct nvma_obj8 {
    char pad0[200];
    nvma_queue q;
};

void nvma_surf_flush(nvma_surf *s, int mask) __asm__("FUN_0814dde0");
void nvma_surf_release(nvma_surf *s, int mask) __asm__("FUN_0814b140");
void nv_gr_blit(nvma_dev *g, unsigned char fmt, unsigned char c, unsigned char d, int x, int y, int w, int h, unsigned short sx, unsigned short sy, unsigned short dx, unsigned short dy, unsigned short cw, unsigned short ch) __asm__("FUN_0814bc60");
void nvma_obj8_step_a(nvma_obj8 *o, nvma_surf *mask) __asm__("FUN_0815db60");
void nvma_obj8_step_b(nvma_obj8 *o, nvma_surf *mask) __asm__("FUN_0815e100");

static inline void nvma_copy_field(nvma_surf *d, nvma_surf *s, int f)
{
    nvma_dev *g = d->dev;
    nv_gr_blit(g, 1, d->id, s->id, d->base + f * d->pitch, s->base + f * s->pitch, d->pitch * 2, s->pitch * 2, 0, 0, 0, 0, s->width, s->height >> 1);
    nv_gr_blit(g, 2, d->id, s->id, d->chroma + f * d->pitch, s->chroma + f * s->pitch, d->pitch * 2, s->pitch * 2, 0, 0, 0, 0, s->width >> 1, s->height >> 2);
}

static inline bool nvma_obj8_ready(nvma_queue *q)
{
    if (q->e[0].state == 1 || q->e[0].state == 2) return 1; return 0;
}

static inline unsigned char nvma_obj8_pending(nvma_queue *q, int n)
{
    for (int i = 0; i <= n - 1; i++)
        if (q->e[i].state)
            return true;
    return false;
}

nvma_surf *nvma_obj8_blit_a(nvma_obj8 *o, nvma_surf *dst, nvma_surf *mask) __asm__("FUN_0815d560");
nvma_surf *nvma_obj8_blit_a(nvma_obj8 *o, nvma_surf *dst, nvma_surf *mask)
{
    nvma_surf *r = 0;
    nvma_queue *q = &o->q;
    nvma_obj8_step_a(o, mask);
    if (mask == 0) {
        while (!nvma_obj8_ready(q) && nvma_obj8_pending(q, 6))
            nvma_obj8_step_a(o, 0);
    }
    switch (q->e[0].state) {
    case 1:
        r = q->e[0].surf;
        r->kind = q->e[0].kind;
        break;
    case 2:
        if (q->e[0].surf == q->e[1].surf) {
            r = q->e[0].surf;
            r->kind = 3;
        } else {
            r = dst;
            r->kind = 3;
            nvma_surf_flush(r, 3);
            nvma_copy_field(r, q->e[0].surf, q->e[0].kind != 1);
            nvma_copy_field(r, q->e[1].surf, q->e[1].kind != 1);
            nvma_surf_release(r, 2);
        }
        break;
    case 0:
    case 3:
    case 4:
        break;
    }
    return r;
}

nvma_surf *nvma_obj8_blit_b(nvma_obj8 *o, nvma_surf *dst, nvma_surf *mask) __asm__("FUN_0815d860");
nvma_surf *nvma_obj8_blit_b(nvma_obj8 *o, nvma_surf *dst, nvma_surf *mask)
{
    nvma_surf *r = 0;
    nvma_queue *q = &o->q;
    nvma_obj8_step_b(o, mask);
    if (mask == 0) {
        while (!nvma_obj8_ready(q) && nvma_obj8_pending(q, 7))
            nvma_obj8_step_b(o, 0);
    }
    switch (q->e[0].state) {
    case 1:
        r = q->e[0].surf;
        r->kind = q->e[0].kind;
        break;
    case 2:
        if (q->e[0].surf == q->e[1].surf) {
            r = q->e[0].surf;
            r->kind = 3;
        } else {
            r = dst;
            r->kind = 3;
            nvma_surf_flush(r, 3);
            nvma_copy_field(r, q->e[0].surf, q->e[0].kind != 1);
            nvma_copy_field(r, q->e[1].surf, q->e[1].kind != 1);
            nvma_surf_release(r, 2);
        }
        break;
    case 0:
    case 3:
    case 4:
        break;
    }
    return r;
}
