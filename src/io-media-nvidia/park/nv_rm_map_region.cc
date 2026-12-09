/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: fprintf=0x0804557c fwrite=0x08045c0c msync=0x08045b04 __get_errno_ptr=0x08045684 _Stderr=0x08380678 */
extern "C" int fprintf(void *f, const char *fmt, ...);
extern "C" unsigned int fwrite(const void *p, unsigned int sz, unsigned int n, void *f);
extern "C" int msync(void *p, unsigned int len, int flags);
extern "C" int *__get_errno_ptr(void);
extern "C" char _Stderr[];
extern const char s_mmap_failed[] __asm__("s_082b5018");
extern const char s_mmap_hint[] __asm__("s_082b5058");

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
void *nv_mmap(int fd, int region, unsigned long long off, unsigned int len, int x, int flags, int id) __asm__("FUN_0815cac0");
nv_map *nv_map_add(nv_clidev *c, nv_map **l, int region, void *p, unsigned int len, int u, int h, int id) __asm__("FUN_0815ca00");

nv_map *nv_map_region(nv_clidev *c, nv_map **list, int region, unsigned int len, unsigned long long off, int flags,
                      int handle, int id) __asm__("FUN_0815c120");
nv_map *nv_map_region(nv_clidev *c, nv_map **list, int region, unsigned int len, unsigned long long off, int flags,
                      int handle, int id)
{
    unsigned long long base = off & ~0xfffULL;
    unsigned int size = (len + (unsigned int)(off - base) + 0xfff) & ~0xfff;
    void *p = nv_mmap(c->fd, region, base, size, 0, flags, id);
    __asm__ volatile ("" : : "r" (base));
    register __typeof__(1) k_1 __asm__("r14") = 1;
    if (!(p == (void *)-k_1)) {
    if (handle && (c->flags & 2))
        msync(p, size, 4);
    return nv_map_add(c, list, region, p, size, 0, handle, id);

} 
        fprintf(_Stderr, s_mmap_failed, base, size >> 10, region);
        int e = *__get_errno_ptr();
        if (e == 11 || e == 12)
            fwrite(s_mmap_hint, 1, 413, _Stderr);
        return 0;
    
}
