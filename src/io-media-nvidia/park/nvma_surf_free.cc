/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memset=0x08045954 free=0x08045e64 */
extern "C" void *memset(void *d, int c, unsigned int n);
extern "C" void free(void *p);

struct nvma_rm_dev {
    char pad0[36];
    int client;
    int handle;
    char pad2c[0x300 - 44];
    int hw;
};

struct nvma_rm_obj {
    nvma_rm_dev *dev;
    int handle;
};

int nvma_rm_free(int op, void *m) __asm__("FUN_0815b060");

void nvma_rm_obj_destroy(nvma_rm_obj *o) __asm__("FUN_0814f5c0");
void nvma_rm_obj_destroy(nvma_rm_obj *o)
{
    nvma_rm_dev *d = o->dev;
    int q[3];
    int m[24];
    int op;
    q[0] = d->client;
    q[1] = d->handle;
    q[2] = o->handle;
    nvma_rm_free(4, q);
    if (d->hw) {
        int h = o->handle + 1;
        memset(m, 0, sizeof(m));
        m[0] = d->client;
        m[1] = d->handle;
        m[2] = 3;
        m[8] = 0xf00;
        m[10] = 1;
        m[13] = h;
        op = 12;
    } else {
        int h = o->handle;
        int h1 = h + 1;
        m[0] = d->client;
        m[1] = d->handle;
        m[2] = h + 2;
        nvma_rm_free(3, m);
        m[2] = h1;
        op = 10;
    }
    nvma_rm_free(op, m);
    free(o);
    __asm__ volatile ("" : : "r" (m));
}
