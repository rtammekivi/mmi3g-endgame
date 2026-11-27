/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
extern int nvma_error __asm__("d_0838215c");

struct nvma_rm {
    char pad0[36];
    int client;
    int handle;
};

struct nvma_ctl_msg {
    int a[7];
};

struct nvma_free_msg {
    int client;
    int parent;
    int handle;
};

struct nvma_disp {
    char pad0[32];
    struct nvma_rm *rm;
    char pad24[22];
    unsigned char b3a;
    char pad3b;
    int x3c;
    int x40;
    int *x44;
    char pad48[16];
    int x58;
    char pad5c[8];
    int h[11];
};

int nvma_rm_control(int client, int handle, int op, void *msg) __asm__("FUN_0815b940");
int nvma_rm_free(int op, void *m) __asm__("FUN_0815b060");

int nvma_disp_release(struct nvma_disp *d) __asm__("FUN_08150160");
int nvma_disp_release(struct nvma_disp *d)
{
    struct nvma_rm *rm = d->rm;
    struct nvma_ctl_msg p = { { 0 } };
    int i;
    p.a[0] = d->x44[1];
    p.a[2] = 0;
    p.a[3] = 0;
    p.a[4] = 0;
    for (i = 0; i <= 10; i++) {
        if (!d->h[i])
            break;
        p.a[1] = d->h[i];
        if (nvma_rm_control(rm->client, rm->handle, 4, &p))
            goto fail;
        d->h[i] = 0;
    }
    {
        struct nvma_free_msg m = { 0, 0, 0 };
        m.client = rm->client;
        m.parent = rm->handle;
        if (d->x58) {
            m.handle = d->x58;
            if (nvma_rm_free(13, &m))
                goto fail;
            d->x58 = 0;
        }
        if (d->x40) {
            m.handle = d->x40;
            if (nvma_rm_free(3, &m))
                goto fail;
            d->x40 = 0;
        }
        if (d->x3c) {
            m.handle = d->x3c;
            if (nvma_rm_free(10, &m)) {
            fail:
                nvma_error = 3;
                return 0;
            }
            d->x3c = 0;
        }
    }
    return 1;
}


int nvma_disp_set_mode(struct nvma_disp *d, unsigned char mode) __asm__("FUN_081502c0");
int nvma_disp_set_mode(struct nvma_disp *d, unsigned char mode)
{
    struct nvma_rm *rm = d->rm;
    struct nvma_ctl_msg p;
    p.a[0] = 0;
    switch (mode) {
    case 0:
        p.a[1] = 8;
        break;
    case 1:
        p.a[1] = 7;
        p.a[2] = d->b3a * 2;
        break;
    default:
        goto out;
    }
    if (nvma_rm_control(rm->client, rm->handle, 13, &p)) {
        nvma_error = 3;
        return 0;
    }
out:
    return 1;
}
