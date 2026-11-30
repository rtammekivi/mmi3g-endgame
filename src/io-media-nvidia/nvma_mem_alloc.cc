/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memset=0x08045954 */
extern "C" void *memset(void *d, int c, unsigned int n);

extern int nvma_error __asm__("d_0838215c");

struct nvma_rm_dev {
    char pad0[36];
    int client;
    int handle;
    char pad2c[0x2d4 - 44];
    unsigned int caps;
    int base;
    char pad2dc[0x300 - 0x2dc];
    int hw;
};

struct nvma_heap {
    unsigned char mask;
    unsigned char val;
    char pad2[2];
    int type;
};
extern nvma_heap nvma_heaps[] __asm__("d_082c53b8");

struct nvma_mem {
    unsigned char id;
    char pad1[3];
    int offset;
    int handle;
};

int nvma_next_seq(nvma_rm_dev *d) __asm__("FUN_08152020");
int nvma_send(int op, void *msg, int len) __asm__("FUN_0815a4a0");
void nvma_rm_free(int op, void *m) __asm__("FUN_0815b060");
int nvma_sys_alloc(nvma_rm_dev *d, int size, int handle, int obj, int flag) __asm__("FUN_081505c0");

int nvma_vid_alloc(nvma_rm_dev *d, int size, int *handle, int *obj, int *offset) __asm__("FUN_0814ec40");
int nvma_vid_alloc(nvma_rm_dev *d, int size, int *handle, int *obj, int *offset)
{
    int ret = 0;
    int m[24];
    *handle = nvma_next_seq(d);
    if (d->hw) {
        *obj = 1;
        int h = *handle;
        memset(m, 0, sizeof(m));
        m[0] = d->client;
        m[1] = d->handle;
        m[2] = 2;
        m[6] = 0xf00;
        m[7] = h;
        m[8] = 6;
        m[9] = 0xc000;
        m[11] = size;
        if (nvma_send(13, m, sizeof(m))) {
            nvma_error = 2;
            return 0;
        }
        *offset = m[14];
        ret = d->base + m[14];
    }
    else if (d->caps & 2) {
        *obj = 2;
        nvma_error = 5;
    } else {
        *obj = nvma_next_seq(d);
        *offset = 0;
        ret = nvma_sys_alloc(d, size, *handle, *obj, 0);
        if (!ret)
            nvma_error = 5;
    }
    return ret;
}

int nvma_sys_mem_alloc(nvma_rm_dev *d, int size, int *handle, int *obj, int *offset) __asm__("FUN_0814ed80");
int nvma_sys_mem_alloc(nvma_rm_dev *d, int size, int *handle, int *obj, int *offset)
{
    int m[24];
    *handle = nvma_next_seq(d);
    int ret = 0;
    if (d->hw) {
        *obj = 1;
        int h = *handle;
        memset(m, 0, sizeof(m));
        m[0] = d->client;
        m[1] = d->handle;
        m[2] = 2;
        m[6] = 0xf00;
        m[7] = h;
        m[8] = 6;
        m[9] = 0xc000;
        m[11] = size;
        if (nvma_send(13, m, sizeof(m))) {
            nvma_error = 2;
            return 0;
        }
        *offset = m[14];
        ret = d->base + m[14];
    } else {
        *obj = nvma_next_seq(d);
        *offset = 0;
        ret = nvma_sys_alloc(d, size, *handle, *obj, 1);
        if (!ret)
            nvma_error = 5;
    }
    return ret;
}

void nvma_vid_free(nvma_rm_dev *d, int handle, int obj) __asm__("FUN_0814eea0");
void nvma_vid_free(nvma_rm_dev *d, int handle, int obj)
{
    int m[24];
    int op;
    int *a;
    if (d->hw) {
        memset(m, 0, sizeof(m));
        m[0] = d->client;
        m[1] = d->handle;
        m[2] = 3;
        m[8] = 0xf00;
        m[10] = 1;
        m[13] = handle;
        op = 12;
        a = m;
    } else {
        if (obj == 2)
            return;
        m[0] = d->client;
        m[1] = d->handle;
        m[2] = obj;
        nvma_rm_free(3, m);
        m[2] = handle;
        op = 10;
        a = m;
    }
    nvma_rm_free(op, a);
}
