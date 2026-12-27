/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
/* asmtree-syms: sqrt=0x08044ff4 __fpscr_values=0x0837a6b4 */
extern "C" double sqrt(double x);

struct nvma_mode {
    unsigned short w;
    unsigned short h;
    float hfreq;
    float rate;
    int xc;
    int x10;
    int x14;
    int x18;
    int x1c;
    unsigned int fmts;
    unsigned char fmt;
    unsigned char mode;
};

struct nvma_head {
    char pad0[16];
    unsigned char type;
    char pad11[60 - 17];
    nvma_mode native;
    float rate_min;
    float rate_max;
    float hfreq_min;
    float hfreq_max;
    char pad74[148 - 116];
    unsigned int flags;
    char pad98[0x198 - 152];
};

struct nvma_disp {
    char pad0[0x418];
    nvma_head heads[4];
};

extern const nvma_mode nvma_mode_vga __asm__("d_082c54a4");

void nvma_mode_update(nvma_mode *m) __asm__("FUN_08160c80");
void nvma_tv_mode_fit(nvma_disp *d, unsigned char head, nvma_mode *m) __asm__("FUN_0815cdc0");
void nvma_mode_fit(nvma_mode *m, float rate_min, float rate_max, float hfreq_min, float hfreq_max) __asm__("FUN_08151660");

void nvma_head_cfg(nvma_disp *d, unsigned char head, nvma_mode *m) __asm__("FUN_081514a0");
void nvma_head_cfg(nvma_disp *d, unsigned char head, nvma_mode *m)
{
    nvma_head *hd = &d->heads[head];
    const nvma_mode *def = &hd->native;
    m->w &= ~7;
    if (m->w == 0 || m->h == 0) {
        if (hd->flags & 4)
            *m = *def;
        else
            *m = nvma_mode_vga;
    }
    switch (hd->type) {
    case 1:
        if (hd->flags & 4)
            *m = *def;
        else
            *m = nvma_mode_vga;
        return;
    case 2:
        nvma_tv_mode_fit(d, head, m);
        return;
    }
    if (hd->flags & 2)
        nvma_mode_fit(m, hd->rate_min, hd->rate_max, hd->hfreq_min, hd->hfreq_max);
    else if (hd->flags & 4)
        *m = *def;
    else
        nvma_mode_update(m);
}

void nvma_mode_fit(nvma_mode *m, float rate_min, float rate_max, float hfreq_min, float hfreq_max)
{
    if (m->rate > rate_max)
        m->rate = rate_max;
    else if (m->rate < rate_min)
        m->rate = rate_min;
    float rate = m->rate;
    float aspect = (float)m->h / (float)m->w;
    while (1) {
        nvma_mode_update(m);
        float r = hfreq_max / m->hfreq;
        if (r < 1.0) {
            float t = (r - 0.00001) * m->rate;
            if (t >= rate_min && t > 60.0f) {
                m->rate = t;
                continue;
            }
            double s = sqrt(r);
            m->w = (int)((float)m->w * s) & ~31;
            m->h = (int)(m->w * aspect + 0.5);
            m->rate = rate;
            continue;
        }
        r = hfreq_min / m->hfreq;
        if (r <= 1.0)
            return;
        float t = (r + 0.00001) * m->rate;
        if (t <= rate_max)
            m->rate = t;
        else {
            double s = sqrt(r);
            m->w = ((int)((float)m->w * s) + 31) & ~31;
            m->h = (int)(m->w * aspect + 1.5);
            m->rate = rate;
        }
    }
}
