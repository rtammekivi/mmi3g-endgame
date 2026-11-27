/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct nvma_rpc_dev {
    char pad0[36];
    int client;
    int handle;
};

struct nvma_free_msg {
    int client;
    int parent;
    int handle;
};

void nvma_rm_free(int op, nvma_free_msg *m) __asm__("FUN_0815b060");

int nvma_dev_close(nvma_rpc_dev *d) __asm__("FUN_0814e540");
int nvma_dev_close(nvma_rpc_dev *d)
{
    nvma_free_msg m;
    m.client = d->client;
    m.parent = d->handle;
    m.handle = d->handle;
    nvma_rm_free(2, &m);
    m.handle = d->client;
    nvma_rm_free(1, &m);
    return 1;
}
