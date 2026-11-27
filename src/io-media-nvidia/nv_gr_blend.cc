/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
#define NV_START(f, subch, method, n)                                                                                  \
    do {                                                                                                               \
        if ((f)->free <= (n))                                                                                          \
            nv_fifo_wait((f), (n));                                                                                    \
        (f)->buf[(f)->put++] = ((n) << 18) | ((subch) << 13) | (method);                                              \
        (f)->free -= (n) + 1;                                                                                          \
    } while (0)
#define NV_OUT(f, v) ((f)->buf[(f)->put++] = (v))

struct nv_fifo {
    void *dev;
    int chid;
    void *ch;
    char padc[20 - 12];
    int put;
    int free;
    unsigned int *buf;
};

struct nv_gr {
    char pad0[88];
    nv_fifo *fifo;
};

struct nv_blend {
    char pad0[20];
    unsigned char enable;
    unsigned char src;
    unsigned char dst;
    char pad17[2];
    unsigned char eq;
    char pad1a[2];
    unsigned int color;
    nv_gr *gr;
};

extern const unsigned int nv_blend_factor[] __asm__("d_082c54cc");
extern const unsigned int nv_blend_eq[] __asm__("d_082c5508");

void nv_fifo_wait(nv_fifo *f, int n) __asm__("FUN_081518e0");

void nv_blend_load(nv_blend *b) __asm__("FUN_08153180");
void nv_blend_load(nv_blend *b)
{
    nv_fifo *f = b->gr->fifo;
    if (!b->enable) {
        NV_START(f, 1, 0x304, 1);
        NV_OUT(f, 0);
    } else {
        NV_START(f, 1, 0x304, 1);
        NV_OUT(f, 1);
        NV_START(f, 1, 0x344, 4);
        NV_OUT(f, nv_blend_factor[b->src]);
        NV_OUT(f, nv_blend_factor[b->dst]);
        NV_OUT(f, b->color);
        NV_OUT(f, nv_blend_eq[b->eq]);
    }
}
