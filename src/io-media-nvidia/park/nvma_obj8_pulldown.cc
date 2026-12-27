/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
/* asmtree-syms: __movstr_i4_even=0x0804506c __fpscr_values=0x0837a6b4 */
extern "C" void *memcpy(void *d, const void *s, unsigned int n);

struct nvma_obj8;

struct nvma_surf {
    char pad0[20];
    int kind;
};

struct nvma_field {
    unsigned char kind;
    unsigned char state;
    int slot;
    nvma_surf *surf;
};

struct nvma_queue {
    nvma_field e[7];
    unsigned int n;
    volatile unsigned int phase;
    float low;
    float last;
};

struct nvma_dev {
    char pad0[88];
    void *fifo;
    char pad5c[164 - 92];
    void (*compare)(nvma_obj8 *o, nvma_field *a, nvma_field *b);
};

struct nvma_obj8 {
    char pad0[28];
    nvma_dev *dev;
    char pad20[66 - 32];
    unsigned short width;
    unsigned short height;
    char pad46[86 - 70];
    unsigned short stat_w;
    unsigned short stat_h;
    char pad5a[92 - 90];
    unsigned char *stat;
    char pad60[108 - 96];
    short slot;
    char pad6e[112 - 110];
    unsigned long long fence[5];
    char pad98[192 - 152];
    int film;
    unsigned int count;
    nvma_queue q;
};

void nvma_surf_flush(nvma_surf *s, int mask) __asm__("FUN_0814dde0");
void nvma_surf_release(nvma_surf *s, int mask) __asm__("FUN_0814b140");
void nv_fifo_wait_fence(void *f, unsigned long long seq) __asm__("FUN_0814b0c0");


static inline float nvma_field_diff(nvma_obj8 *o, int slot)
{
    unsigned int sum = 0;
    nv_fifo_wait_fence(o->dev->fifo, o->fence[slot]);
    int n = o->stat_w * o->stat_h;
    unsigned char *p = o->stat + slot * n;
    while (n--)
        sum += *p++;
    return (float)sum / (float)(o->width * o->height * 8);
}

void nvma_obj8_step_b(nvma_obj8 *o, nvma_surf *s) __asm__("FUN_0815e100");
void nvma_obj8_step_b(nvma_obj8 *o, nvma_surf *s)
{
    nvma_dev *dev = o->dev;
    nvma_queue *q = &o->q;
    int i;
    memcpy(&q->e[0], &q->e[1], 6 * sizeof(nvma_field));
    nvma_field *a = &q->e[6];
    nvma_field *b = &q->e[4];
    nvma_field *c = &q->e[2];
    if (s) {
        a->kind = s->kind;
        a->state = 1;
        a->slot = -1;
        a->surf = s;
        nvma_field *p = &q->e[5];
        if (q->e[5].state && b->state && a->kind == b->kind && p->kind != a->kind) {
            b->slot = o->slot;
            o->slot = (o->slot + 1) % 5;
            nvma_surf_flush(a->surf, 2);
            nvma_surf_flush(b->surf, 2);
            dev->compare(o, a, b);
            nvma_surf_release(a->surf, 1);
            nvma_surf_release(b->surf, 1);
        }
    } else {
        a->state = 0;
    }
    if (!(c->kind && c->slot >= 0)) {
        q->n = 0;
        q->phase = 0;
        if (o->film == 1) {
            o->film = 0;
            for (i = 0; i < 2; i++)
                if (q->e[i].state)
                    q->e[i].state = 1;
        }
    } else {
        float d = nvma_field_diff(o, c->slot);
        if (q->n == 0 || q->phase == 4) {
            q->phase = 0;
            if (d < 0.001) {
                q->n++;
                q->low = d;
                if (o->film == 0) {
                    if (q->n > 2 || (o->count <= 10 && q->n > 1))
                        o->film = 1;
                }
                if (o->film == 1)
                    c->state = 2;
            } else {
                q->n = 0;
                if (o->film == 1) {
                    o->film = 0;
                    for (i = 0; i < 2; i++)
                        if (q->e[i].state)
                            q->e[i].state = 1;
                }
            }
        } else {
            unsigned p = q->phase;
            q->phase = p + 1;
            if (o->film == 0) {
                if (q->low == 0.0)
                    q->low = 0.00005f;
                if (d < 0.01 && d < q->low * 50.0 && (o->count > 11 || d < q->low * 40.0)) {
                    q->phase = 0;
                    if (d < 0.001) {
                        q->n = 1;
                        q->low = d;
                    } else {
                        q->n = 0;
                    }
                }
            } else {
                switch (p) {
                case 0:
                    c->state = 3;
                    break;
                case 1:
                    c->state = 4;
                    break;
                case 2:
                    q->last = d;
                    c->state = 2;
                    break;
                case 3:
                    if (d == 0.0)
                        d = 0.00005f;
                    if (q->last > d * 1.5 && q->last > 0.01)
                        q->e[1].state = 1;
                    else
                        c->state = 3;
                    break;
                }
            }
        }
    }
    if (o->film == 1)
        o->count = 0;
    else
        o->count++;
}
