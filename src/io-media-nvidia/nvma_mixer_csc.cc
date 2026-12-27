/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
/* asmtree-syms: memcpy=0x0804524c pow=0x08045750 */
extern "C" void *memcpy(void *d, const void *s, unsigned int n);
extern "C" double pow(double x, double y);

struct nvma_primaries {
    float rx;
    float ry;
    float gx;
    float gy;
    float bx;
    float by;
    float wx;
    float wy;
    float gamma_r;
    float gamma_g;
    float gamma_b;
};

struct nvma_head {
    int id;
    float gamma_r;
    float gamma_g;
    float gamma_b;
    char pad10[116 - 16];
    float rx;
    float ry;
    float gx;
    float gy;
    float bx;
    float by;
    float wx;
    float wy;
    unsigned int flags;
    char pad98[0x198 - 0x98];
};

struct nvma_dev {
    char pad0[0x418];
    nvma_head heads[2];
};

struct nvma_mixer {
    char pad0[88];
    nvma_dev *dev;
    char pad5c[1176 - 92];
    float cct;
    int head;
    float gain_r;
    float gain_g;
    float gain_b;
};

void nvma_cct_to_xy(float *px, float *py, float t) __asm__("FUN_08152cc0");
void mat3_invert(double *m) __asm__("FUN_08152ea0");

static inline void mat3_diag_ratio(double *v, double *a, const double *b)
{
    mat3_invert(a);
    v[0] = a[0] * b[0] + a[1] * b[3] + a[2] * b[6];
    v[1] = a[3] * b[1] + a[4] * b[4] + a[5] * b[7];
    v[2] = a[6] * b[2] + a[7] * b[5] + a[8] * b[8];
}

static inline void vec3_normalize(double *v)
{
    double max = v[0] > v[1] ? v[0] : v[1];
    if (v[2] > max)
        max = v[2];
    v[0] /= max;
    v[1] /= max;
    v[2] /= max;
}

static inline void nvma_white_xyz(const nvma_primaries *p, double *w)
{
    w[0] = p->wx / p->wy;
    w[1] = 1.0;
    w[2] = (1.0 - p->wx - p->wy) / p->wy;
}

static inline void mat3_solve(double *t, double *w)
{
    t[1] /= t[0];
    t[2] /= t[0];
    w[0] /= t[0];
    t[4] /= t[3];
    t[5] /= t[3];
    w[1] /= t[3];
    t[7] /= t[6];
    t[8] /= t[6];
    w[2] /= t[6];
    t[4] = t[1] - t[4];
    t[5] = t[2] - t[5];
    w[1] = w[0] - w[1];
    t[7] = t[1] - t[7];
    t[8] = t[2] - t[8];
    w[2] = w[0] - w[2];
    t[5] /= t[4];
    w[1] /= t[4];
    t[8] /= t[7];
    w[2] /= t[7];
    t[8] = t[5] - t[8];
    w[2] = w[1] - w[2];
    w[2] /= t[8];
    w[1] -= w[2] * t[5];
    w[0] -= w[1] * t[1];
    w[0] -= w[2] * t[2];
}

static inline void mat3_scale(double *m, const double *w)
{
    m[0] *= w[0];
    m[1] *= w[1];
    m[2] *= w[2];
    m[3] *= w[0];
    m[4] *= w[1];
    m[5] *= w[2];
    m[6] *= w[0];
    m[7] *= w[1];
    m[8] *= w[2];
}

static inline void nvma_primaries_xyz(const nvma_primaries *p, double *m)
{
    m[0] = p->rx;
    m[1] = p->gx;
    m[2] = p->bx;
    m[3] = p->ry;
    m[4] = p->gy;
    m[5] = p->by;
    m[6] = 1.0 - m[0] - m[3];
    m[7] = 1.0 - m[1] - m[4];
    m[8] = 1.0 - m[2] - m[5];
}

void nvma_mixer_csc(nvma_mixer *m) __asm__("FUN_081520c0");
void nvma_mixer_csc(nvma_mixer *m)
{
    nvma_dev *dev = m->dev;
    nvma_head *h = &dev->heads[m->head];
    nvma_primaries dst;
    nvma_primaries src;
    double a[9];
    double b[9];
    double v[3];
    double ta[9];
    double wa[3];
    double tb[9];
    double wb[3];
    float x, y;

    nvma_cct_to_xy(&x, &y, m->cct);
    if (h->flags & 1) {
        src.rx = h->rx;
        src.ry = h->ry;
        src.gx = h->gx;
        src.gy = h->gy;
        src.bx = h->bx;
        src.by = h->by;
        src.wx = h->wx;
        src.wy = h->wy;
        src.gamma_r = h->gamma_r;
        src.gamma_g = h->gamma_g;
        src.gamma_b = h->gamma_b;
    } else {
        src.rx = 0.67f;
        src.ry = 0.33f;
        src.gx = 0.21f;
        src.gy = 0.71f;
        src.bx = 0.14f;
        src.by = 0.08f;
        src.wx = 0.31f;
        src.wy = 0.316f;
        src.gamma_r = 2.2f;
        src.gamma_g = 2.2f;
        src.gamma_b = 2.2f;
    }
    memcpy(&dst, &src, sizeof dst);
    dst.wx = x;
    dst.wy = y;
    nvma_primaries_xyz(&src, a);
    nvma_white_xyz(&src, wa);
    ta[0] = a[0];
    ta[1] = a[1];
    ta[2] = a[2];
    ta[3] = a[3];
    ta[4] = a[4];
    ta[5] = a[5];
    ta[6] = a[6];
    ta[7] = a[7];
    ta[8] = a[8];
    mat3_solve(ta, wa);
    mat3_scale(a, wa);
    nvma_primaries_xyz(&dst, b);
    nvma_white_xyz(&dst, wb);
    tb[0] = b[0];
    tb[1] = b[1];
    tb[2] = b[2];
    tb[3] = b[3];
    tb[4] = b[4];
    tb[5] = b[5];
    tb[6] = b[6];
    tb[7] = b[7];
    tb[8] = b[8];
    mat3_solve(tb, wb);
    mat3_scale(b, wb);
    mat3_diag_ratio(v, a, b);
    vec3_normalize(v);
    v[0] = pow(v[0], 1.0 / src.gamma_r);
    v[1] = pow(v[1], 1.0 / src.gamma_g);
    v[2] = pow(v[2], 1.0 / src.gamma_b);
    if (v[0] < 0.0)
        v[0] = 0.0;
    if (v[1] < 0.0)
        v[1] = 0.0;
    m->gain_r = v[0];
    m->gain_g = v[1];
    m->gain_b = v[2];
}
