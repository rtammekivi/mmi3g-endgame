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
    nvma_field e[6];
    unsigned int n;
    float diff[2];
    int score;
    int phase;
};

struct nvma_dev {
    char pad0[88];
    void *fifo;
    char pad5c[168 - 92];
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
    unsigned long long fence[4];
    char pad90[192 - 144];
    int film;
    int count;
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
    if (sum == 0)
        sum = 1;
    return (float)sum / (float)(o->width * o->height * 8);
}

void nvma_obj8_step_a(nvma_obj8 *o, nvma_surf *s) __asm__("FUN_0815db60");
void nvma_obj8_step_a(nvma_obj8 *o, nvma_surf *s)
{
    nvma_dev *dev = o->dev;
    nvma_queue *q = &o->q;
    memcpy(&q->e[0], &q->e[1], 5 * sizeof(nvma_field));
    nvma_field *a = &q->e[5];
    nvma_field *b = &q->e[4];
    nvma_field *c = &q->e[2];
    if (s) {
        a->kind = s->kind;
        a->state = 1;
        a->slot = -1;
        a->surf = s;
        if (b->state && b->kind != a->kind) {
            b->slot = o->slot;
            o->slot = (o->slot + 1) % 4;
            nvma_surf_flush(a->surf, 2);
            nvma_surf_flush(b->surf, 2);
            dev->compare(o, a, b);
            nvma_surf_release(a->surf, 1);
            nvma_surf_release(b->surf, 1);
        }
    } else {
        a->state = 0;
    }
    if (!c->state || c->slot < 0) {
        if (o->film == 1) {
            o->film = 0;
            q->n = 0;
            q->phase = 0;
            q->score = 0;
        }
    } else {
        q->n++;
        q->diff[q->n & 1] = nvma_field_diff(o, c->slot);
        if (q->n > 1) {
            float r = q->diff[0] / q->diff[1];
            float hi, lo;
            if (r < 1.0) {
                r = 1.0 - 1.0 / r;
                hi = q->diff[1];
                lo = q->diff[0];
            } else {
                r = r - 1.0;
                hi = q->diff[0];
                lo = q->diff[1];
            }
            if (r > 135.0 && hi > 0.0004 && lo < 0.0001) {
                q->score++;
                if (q->score <= 0)
                    q->score = 1;
            } else if (r < -135.0 && hi > 0.0004 && lo < 0.0001) {
                q->score--;
                if (q->score > -1)
                    q->score = -1;
            } else {
                q->score = 0;
            }
            if (q->phase == 1) {
                float d1 = q->diff[1];
                if (q->score < 0 || (r < 0.0f && d1 > 0.00015) || d1 > 0.002) {
                    o->film = 0;
                    q->phase = 0;
                    if (q->e[0].state == 2)
                        q->e[0].state = 1;
                    if (q->e[1].state)
                        q->e[1].state = 1;
                }
            } else if (q->phase == -1) {
                float d0 = q->diff[0];
                if (q->score > 0 || (r > 0.0f && d0 > 0.00015) || d0 > 0.002) {
                    o->film = 0;
                    q->phase = 0;
                    if (q->e[0].state == 2)
                        q->e[0].state = 1;
                    if (q->e[1].state)
                        q->e[1].state = 1;
                }
            } else if (q->score > 7) {
                o->film = 1;
                q->phase = 1;
            } else if (q->score <= -8) {
                o->film = 1;
                q->phase = -1;
            }
            if (o->film == 1) {
                char k = q->n & 1;
                if (q->phase < 0)
                    k ^= 1;
                if (k)
                    c->state = 2;
                else if (q->e[1].state == 2)
                    c->state = 3;
            }
        }
    }
    if (o->film == 1)
        o->count = 0;
    else
        o->count++;
}
