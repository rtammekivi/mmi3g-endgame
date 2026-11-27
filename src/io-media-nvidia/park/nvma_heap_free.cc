/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memset=0x08045954 */
extern "C" void *memset(void *d, int c, unsigned int n);

struct nvma_rm_dev {
    char pad0[36];
    int client;
    int handle;
};

struct nvma_mem {
    unsigned char id;
    char pad1[3];
    int offset;
    int handle;
};

void nvma_rm_free(int op, void *m) __asm__("FUN_0815b060");

int nvma_heap_free(nvma_rm_dev *d, nvma_mem *mem) __asm__("FUN_0814f2a0");
int nvma_heap_free(nvma_rm_dev *d, nvma_mem *mem)
{
    unsigned int id = mem->id;
    int m[24];
    if (id == 1) {
        int h = mem->handle;
        memset(m, 0, sizeof(m));
        m[13] = h;
        m[0] = d->client;
        m[1] = d->handle;
        m[2] = 3;
        m[8] = 0xf00;
        m[10] = id;
        nvma_rm_free(12, m);
    }
    return 1;
}
