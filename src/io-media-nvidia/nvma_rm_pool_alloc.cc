/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memset=0x08045954 */
extern "C" void *memset(void *d, int c, unsigned int n);
extern int nvma_error __asm__("d_0838215c");

struct nvma_rm_dev {
    char pad0[36];
    int client;
    int handle;
    char pad2c[0x2d4 - 44];
    unsigned char caps;
    char pad2d5[3];
    int base;
    int sys_base;
    int sys_off;
};

int nvma_next_seq(nvma_rm_dev *d) __asm__("FUN_08152020");
int nvma_send(int op, void *msg, int len) __asm__("FUN_0815a4a0");
int nvma_rm_free(int op, void *m) __asm__("FUN_0815b060");

int nvma_rm_pool_alloc(nvma_rm_dev *d, int n, int *h, int *t, int *addr) __asm__("FUN_0814f680");
int nvma_rm_pool_alloc(nvma_rm_dev *d, int n, int *h, int *t, int *addr)
{
    int q[9];
    int m[24];
    int size = n * 16;
    int rm = 0;
    if (!addr && (d->caps & 1))
        rm = 1;
    *t = nvma_next_seq(d);
    *h = nvma_next_seq(d);
    int k = *h;
    __builtin_memset(q, 0, sizeof(q));
    q[0] = d->client;
    q[1] = d->handle;
    q[2] = *t;
    q[3] = 2;
    q[4] = 0;
    if (rm) {
        memset(m, 0, sizeof(m));
        m[0] = d->client;
        m[1] = d->handle;
        m[2] = 2;
        m[6] = 0xf00;
        m[7] = k;
        m[8] = 6;
        m[9] = 0xc000;
        m[11] = size;
        if (nvma_send(13, m, sizeof(m))) {
            nvma_error = 2;
            return 0;
        }
        int off = m[14];
        q[5] = *h;
        q[6] = m == 0;
        q[7] = size - 1;
        if (nvma_send(15, q, sizeof(q))) {
            nvma_error = 3;
            int hv = *h;
            memset(m, 0, sizeof(m));
            m[0] = d->client;
            m[1] = d->handle;
            m[2] = 3;
            m[8] = 0xf00;
            m[10] = 1;
            m[13] = hv;
            nvma_rm_free(12, m);
            return 0;
        }
        if (addr)
            *addr = d->base + off;
        return 1;
    }
    q[5] = 0x80;
    q[6] = d->sys_off;
    q[7] = size - 1;
    if (nvma_send(15, q, sizeof(q))) {
        nvma_error = 3;
        return 0;
    }
    if (addr)
        *addr = d->sys_base + d->sys_off;
    d->sys_off += size;
    return 1;
}
