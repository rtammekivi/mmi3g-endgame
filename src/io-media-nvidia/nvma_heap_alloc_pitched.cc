/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing -fno-gcse */
/* asmtree-syms: memset=0x08045954 __udivsi3_i4=0x0804548c */
extern "C" void *memset(void *d, int c, unsigned int n);
extern int nvma_error __asm__("d_0838215c");

struct nvma_rm_dev {
    char pad0[36];
    int client;
    int handle;
    char pad2c[0x2d0 - 44];
    unsigned short pitch_align;
    unsigned short height_align;
    unsigned int caps;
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
int nvma_rm_get(int client, int handle, int op, void *out) __asm__("FUN_0815b5a0");

template <class T> static inline void nv_align(T &v, unsigned int m)
{
    v = (v + m) & ~m;
}

int nvma_heap_alloc_pitched(nvma_rm_dev *d, unsigned int *pitch, unsigned short h, int kind, nvma_mem *mem) __asm__("FUN_0814f060");
int nvma_heap_alloc_pitched(nvma_rm_dev *d, unsigned int *pitch, unsigned short h, int kind, nvma_mem *mem)
{
    unsigned char id = mem->id;
    if (kind != 2)
        return 0;
    unsigned int pa = d->pitch_align - 1;
    unsigned int ha = d->height_align - 1;
    nv_align(*pitch, pa);
    nv_align(h, ha);
    {
        unsigned int q[6];
        q[0] = *pitch;
        q[1] = h;
        q[2] = 8;
        q[3] = 0;
        if (nvma_rm_get(d->client, d->handle, 13, q)) {
            nvma_error = 3;
            return 0;
        }
        *pitch = q[4];
        h = q[5] / q[4];
    }
    int hd = nvma_next_seq(d);
    int heap = 2;
    nvma_heap *e = &nvma_heaps[heap];
    if (!id)
        id = 1;
    int off;
    do {
        if (id == 1) {
            if ((e->mask & d->caps) == e->val) {
                int type = e->type;
                unsigned int lines = h;
                int m[24];
                memset(m, 0, sizeof(m));
                m[0] = d->client;
                m[1] = d->handle;
                m[2] = 6;
                m[6] = 0xf00;
                m[7] = hd;
                m[8] = type;
                m[9] = 0xc000;
                m[11] = lines;
                m[12] = *pitch;
                m[13] = *pitch * lines;
                m[21] = 0x200;
                if (!nvma_send(13, m, sizeof(m))) {
                    *pitch = m[12];
                    off = m[16];
                    break;
                }
            }
        } else {
            id = 1;
            unsigned int c = d->caps;
            if ((e->mask & c) == e->val) {
                int type = e->type;
                unsigned int lines = h;
                int m[24];
                memset(m, 0, sizeof(m));
                m[0] = d->client;
                m[1] = d->handle;
                m[2] = 6;
                m[6] = 0xf00;
                m[7] = hd;
                m[8] = type;
                m[9] = 0xc000;
                m[11] = lines;
                m[12] = *pitch;
                m[13] = *pitch * lines;
                m[21] = 0x200;
                if (!nvma_send(13, m, sizeof(m))) {
                    *pitch = m[12];
                    off = m[16];
                    break;
                }
            }
        }
        return 0;
    } while (0);
    mem->handle = hd;
    mem->offset = off;
    mem->id = id;
    return 1;
}
