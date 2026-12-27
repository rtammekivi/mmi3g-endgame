/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct nvma_mode {
    unsigned short w;
    unsigned short h;
    float hfreq;
    float rate;
    unsigned int active;
    unsigned int hsync;
    unsigned int vsync;
    unsigned int total;
    unsigned int clock;
    int x20;
    unsigned char std;
};

int nvma_mode_gtf(nvma_mode *m) __asm__("FUN_08160c80");

int nvma_mode_gtf(nvma_mode *m)
{
    int w = m->w;
    int h = m->h;
    float rate = m->rate;
    float period_us = 1000000.0 / rate;
    float hperiod_est = (period_us - 550.0) / (float)(h + 1);
    int vsync_bp = (int)(550.0 / hperiod_est + 0.5);
    int vtotal = vsync_bp + h + 1;
    float vtotalf = vtotal;
    float vfreq_est = 1000000.0 / (hperiod_est * vtotalf);
    float hperiod = hperiod_est / (rate / vfreq_est);
    float duty = 30.0 - hperiod * 300.0 / 1000.0;
    int hblank = (int)((float)w * duty / (100.0 - duty) + 0.5) & ~15;
    int htotal = w + hblank;
    float htotalf = htotal;
    float clock = htotalf / hperiod;
    int hsync = (int)(htotalf * 0.08 + 0.5) & ~7;
    int hfront = (hblank >> 1) - hsync;

    m->active = (h << 16) | w;
    m->hsync = (w + hfront) | (hsync << 16);
    m->vsync = (h + 1) | (1 << 16);
    m->total = htotal | (vtotal << 16);
    m->clock = (int)(clock * 100.0 + 0.5);
    m->x20 = 1;
    m->hfreq = (float)m->clock * 10.0 / htotalf;
    m->rate = m->hfreq * 1000.0 / vtotalf;
    return 1;
}
