/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing -fno-regmove */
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

void nv_fifo_wait(nv_fifo *f, int n) __asm__("FUN_081518e0");

void nv_image_setup(nv_fifo *f, int i, unsigned offset, unsigned pitch, unsigned w, unsigned short h, unsigned fmt,
                    unsigned point) __asm__("FUN_08153320");
void nv_image_setup(nv_fifo *f, int i, unsigned offset, unsigned pitch, unsigned w, unsigned short h, unsigned fmt,
                    unsigned point)
{
    int i4;
    w += 1;
    w &= 0xfffe;
    NV_START(f, 1, 0x218 + (i4 = i * 4), 1);
    NV_OUT(f, offset);
    __asm__ ("" : "+r" (i4));
    __asm__ ("" : "+r" (w));
    __asm__ ("" : "+r" (w));
    NV_START(f, 1, 0x220 + i4, 1);
    NV_OUT(f, fmt |= 0x33001050);
    NV_START(f, 1, 0x228 + i4, 1);
    NV_OUT(f, 0x40000000);
    NV_START(f, 1, 0x230 + i4, 1);
    { unsigned v = pitch << 16; NV_OUT(f, v); }
    NV_START(f, 1, 0x248 + i4, 1);
    NV_OUT(f, point);
    NV_START(f, 1, 0x240 + i4, 1);
    w <<= 16;
    NV_OUT(f, w | h);
}
