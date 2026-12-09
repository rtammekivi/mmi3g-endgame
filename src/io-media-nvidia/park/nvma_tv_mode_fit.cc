/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct nv_res {
    unsigned short w;
    unsigned short h;
};

struct nv_mode {
    unsigned short w;
    unsigned short h;
    int x4;
    float rate;
    char padc[36 - 12];
    unsigned char std;
};

extern nv_res nv_res_c001_a[] __asm__("d_08374fdc");
extern nv_res nv_res_c001_b[] __asm__("d_08374fcc");
extern nv_res nv_res_c002_a[] __asm__("d_0837500c");
extern nv_res nv_res_c002_b[] __asm__("d_08374fec");
extern nv_res nv_res_c002_c[] __asm__("d_08375030");
extern nv_res nv_res_c002_d[] __asm__("d_08375048");
extern nv_res nv_res_c002_e[] __asm__("d_08375064");
extern nv_res nv_res_c002_f[] __asm__("d_08375088");
extern nv_res nv_res_default[] __asm__("d_083750b0");

void nv_mode_update(nv_mode *m) __asm__("FUN_08160c80");

void nv_mode_fit(char *dev, unsigned char head, nv_mode *m) __asm__("FUN_0815cdc0");
void nv_mode_fit(char *dev, unsigned char head, nv_mode *m)
{
    unsigned int bit = 1 << m->std;
    float rate = 60.0f;
    __asm__ volatile ("" : : "r" (rate));
    nv_res *t = nv_res_default;
    int n;
    int cls = *(int *)(dev + head * 0x198 + 0x450);
    __asm__ volatile ("" : : "r" (head));
    if (__builtin_expect(cls == 0xc001, 1)) {
        if (bit & 0x38) {
            t = nv_res_c001_a;
            rate = 50.0f;
            n = 4;
        } else if (bit & 7) {
            t = nv_res_c001_b;
            n = 4;
        }
    } else if (cls == 0xc002) {
        if (bit & 0x38) {
            t = nv_res_c002_a;
            n = 9;
            rate = 50.0f;
        } else if (bit & 7) {
            t = nv_res_c002_b;
            n = 8;
        } else if (bit & 0x600) {
            t = nv_res_c002_c;
            n = 6;
        } else if (bit & 0x900) {
            t = nv_res_c002_d;
            n = 7;
            rate = 50.0f;
        } else if (bit & 0x1000) {
            t = nv_res_c002_e;
            n = 9;
        } else if (bit & 0x6000) {
            t = nv_res_c002_f;
            n = 10;
        }
    }
    else
        n = 2;
    while (--n) {
        if (t->w >= m->w && t->h >= m->h)
            break;
        t++;
    }
    m->w = t->w;
    m->h = t->h;
    m->rate = rate;
    m->rate = rate;
    nv_mode_update(m);
    { int z_; __asm__ volatile ("" : "=z" (z_)); }
}
