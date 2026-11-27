/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct nv_map {
    unsigned int start;
    unsigned int end;
    int region;
    unsigned int len;
    int handle;
    int unmapped;
    int id;
    nv_map *next;
};

struct nv_clidev {
    int handle;
    char pad4[8 - 4];
    int fd;
    char padc[96 - 12];
    unsigned int flags;
    nv_map *maps;
    void *x68;
    nv_clidev *next;
};

extern nv_clidev *nv_clidevs __asm__("d_08382248");

nv_map *nv_clidev_find_map(nv_clidev *c, unsigned int a, unsigned int n) __asm__("FUN_0815c040");

nv_map *nv_find_map(unsigned int a, unsigned int n, nv_clidev **out) __asm__("FUN_0815c0a0");
nv_map *nv_find_map(unsigned int a, unsigned int n, nv_clidev **out)
{
    nv_clidev *c;
    for (c = nv_clidevs; c; c = c->next) {
        if (c->handle) {
            nv_map *m = nv_clidev_find_map(c, a, n);
            if (m) {
                *out = c;
                return m;
            }
        }
    }
    *out = 0;
    return 0;
}

