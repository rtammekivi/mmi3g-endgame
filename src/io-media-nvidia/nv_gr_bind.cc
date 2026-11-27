/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
/* asmtree-syms: memset=0x08045954 */
extern "C" void *memset(void *, int, unsigned);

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

struct nv_fifo_ops {
    void *pad0[4];
    int (*create_obj)(void *dev, int chid, int cls, int *handle);
};
extern nv_fifo_ops nv_fifo_ops_obj __asm__("d_082c5438");

void nv_fifo_wait(nv_fifo *f, int n) __asm__("FUN_081518e0");
void nv_fifo_kick(nv_fifo *f) __asm__("FUN_081519a0");

struct nv_mat {
    float v[16];
};

struct nv_vec {
    float v[4];
};

int nv_gr_bind(nv_fifo *f) __asm__("FUN_08154e00");
int nv_gr_bind(nv_fifo *f)
{
    int handle;
    nv_mat m;
    void *dev = f->dev;
    if (!nv_fifo_ops_obj.create_obj(dev, f->chid, 0x1796, &handle))
        return 0;
    NV_START(f, 1, 0, 1);
    NV_OUT(f, handle);
    NV_START(f, 1, 0x180, 7);
    NV_OUT(f, 1);
    NV_OUT(f, 1);
    NV_OUT(f, 2);
    NV_OUT(f, 1);
    NV_OUT(f, 1);
    NV_OUT(f, 1);
    NV_OUT(f, 1);
    NV_START(f, 1, 0x2c0, 8);
    NV_OUT(f, 0x7ff0800);
    NV_OUT(f, 0);
    NV_OUT(f, 0);
    NV_OUT(f, 0);
    NV_OUT(f, 0);
    NV_OUT(f, 0);
    NV_OUT(f, 0);
    NV_OUT(f, 0);
    NV_START(f, 1, 0x2e0, 8);
    NV_OUT(f, 0x7ff0800);
    NV_OUT(f, 0);
    NV_OUT(f, 0);
    NV_OUT(f, 0);
    NV_OUT(f, 0);
    NV_OUT(f, 0);
    NV_OUT(f, 0);
    NV_OUT(f, 0);
    NV_START(f, 1, 0x2b4, 1);
    NV_OUT(f, 0);
    NV_START(f, 1, 0x358, 1);
    NV_OUT(f, 0x1010101);
    NV_START(f, 1, 0x37c, 1);
    NV_OUT(f, 0x1d01);
    NV_START(f, 1, 0x38c, 2);
    NV_OUT(f, 0x1b02);
    NV_OUT(f, 0x1b02);
    NV_START(f, 1, 0x3a0, 1);
    NV_OUT(f, 0x900);
    NV_START(f, 1, 0x3e8, 1);
    NV_OUT(f, 1);
    NV_START(f, 1, 0x3f0, 1);
    NV_OUT(f, 3);
    memset(&m, 0, sizeof(m));
    m.v[4] = -2048.0f;
    m.v[0] = 1.0f;
    m.v[1] = 1.0f;
    m.v[5] = -2048.0f;
    m.v[2] = 16777215.0f;
    m.v[3] = 1.0f;
    NV_START(f, 1, 0x440, 16);
    *(nv_mat *)&f->buf[f->put] = m;
    f->put += 16;
    m.v[0] = 0.0f;
    m.v[1] = 0.0f;
    m.v[2] = 0.0f;
    m.v[3] = 1.0f;
    NV_START(f, 1, 0xca0, 4);
    *(nv_vec *)&f->buf[f->put] = *(nv_vec *)&m;
    f->put += 4;
    nv_fifo_kick(f);
    return 1;
}
