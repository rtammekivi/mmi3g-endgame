/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
/* asmtree-syms: free=0x08045e64 */
extern "C" void free(void *p);

struct nvma_dev;
struct nv_fifo;

struct nvma_vip_buf {
    unsigned char used;
    char pad1[3];
    unsigned int offset;
    char pad8[4];
    unsigned long long fence;
};

struct nvma_vip {
    char pad0[32];
    nvma_dev *dev;
    char pad24[68 - 36];
    nv_fifo *fifo;
    unsigned short pitch;
    unsigned char nbuf;
    nvma_vip_buf *bufs;
    void *status;
};

struct nvma_vip_ops {
    void *pad0[7];
    int (*teardown)(nvma_vip *v);
};
extern nvma_vip_ops nvma_vip_ops_obj __asm__("d_082c5474");

struct nvma_mem_ops {
    void *pad0[8];
    int (*release)(nvma_dev *dev, nvma_vip_buf *b);
};
extern nvma_mem_ops nvma_mem_ops_obj __asm__("d_082c53f8");

struct nv_fifo_ops {
    void *pad0[6];
    int (*close)(nv_fifo *f);
};
extern nv_fifo_ops nv_fifo_ops_obj __asm__("d_082c5438");

int nvma_vip_free(nvma_vip *v) __asm__("FUN_08156500");
int nvma_vip_free(nvma_vip *v)
{
    nvma_dev *dev = v->dev;
    if (v->status)
        nvma_vip_ops_obj.teardown(v);
    for (int i = 0; i < v->nbuf; i++)
        if (v->bufs[i].used)
            nvma_mem_ops_obj.release(dev, &v->bufs[i]);
    if (v->fifo) {
        nv_fifo_ops_obj.close(v->fifo);
        v->fifo = 0;
    }
    free(v->bufs);
    return 1;
}
