/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct nvma_res {
    unsigned short w;
    unsigned short h;
};

struct nvma_mode {
    unsigned short w;
    unsigned short h;
    float hfreq;
    float rate;
    char padc[36 - 12];
    unsigned char std;
};

struct nvma_tv_head {
    int cls;
    char pad4[0x198 - 4];
};

struct nvma_tv_dev {
    char pad0[0x450];
    nvma_tv_head heads[2];
};

extern nvma_res nvma_res_c001_a[] __asm__("d_08374fdc");
extern nvma_res nvma_res_c001_b[] __asm__("d_08374fcc");
extern nvma_res nvma_res_c002_a[] __asm__("d_0837500c");
extern nvma_res nvma_res_c002_b[] __asm__("d_08374fec");
extern nvma_res nvma_res_c002_c[] __asm__("d_08375030");
extern nvma_res nvma_res_c002_d[] __asm__("d_08375048");
extern nvma_res nvma_res_c002_e[] __asm__("d_08375064");
extern nvma_res nvma_res_c002_f[] __asm__("d_08375088");
extern nvma_res nvma_res_default[] __asm__("d_083750b0");

int nvma_mode_gtf(nvma_mode *m) __asm__("FUN_08160c80");
void nvma_tv_mode_fit(nvma_tv_dev *dev, unsigned char head, nvma_mode *m) __asm__("FUN_0815cdc0");

void nvma_tv_mode_fit(nvma_tv_dev *dev, unsigned char head, nvma_mode *m)
{
    nvma_tv_head *hd = &dev->heads[head];
    unsigned int bit = 1 << m->std;
    nvma_res *t = nvma_res_default;
    int n = 2;
    float rate = 60.0f;
    int cls = hd->cls;

    switch (cls) {
    case 0xc001:
        if (bit & 0x38) {
            t = nvma_res_c001_a;
            n = 4;
            rate = 50.0f;
        } else if (bit & 7) {
            t = nvma_res_c001_b;
            n = 4;
        }
        break;
    case 0xc002:
        if (bit & 0x38) {
            t = nvma_res_c002_a;
            n = 9;
            rate = 50.0f;
        } else if (bit & 7) {
            t = nvma_res_c002_b;
            n = 8;
        } else if (bit & 0x600) {
            t = nvma_res_c002_c;
            n = 6;
        } else if (bit & 0x900) {
            t = nvma_res_c002_d;
            n = 7;
            rate = 50.0f;
        } else if (bit & 0x1000) {
            t = nvma_res_c002_e;
            n = 9;
        } else if (bit & 0x6000) {
            t = nvma_res_c002_f;
            n = 10;
        }
    }
    while (--n && (t->w < m->w || t->h < m->h))
        t++;
    m->w = t->w;
    m->h = t->h;
    m->rate = rate;
    nvma_mode_gtf(m);
    m->rate = rate;
}
