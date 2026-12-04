/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: free=0x08045e64 malloc=0x08045300 munmap=0x08045108 mmap=0x08045438 mmap_device_memory=0x08045744 sprintf=0x08045aec shm_open=0x08045144 shm_unlink=0x08045a44 strncpy=0x0804575c strtol=0x080454bc pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c snprintf=0x080450fc open=0x08045d38 exit=0x08045c78 strerror=0x080450b4 memset=0x08045954 close=0x08045e10 fprintf=0x0804557c __get_errno_ptr=0x08045684 _Stderr=0x08380678 */
extern "C" void free(void *p);
extern "C" void *malloc(unsigned int n);
extern "C" int munmap(void *p, unsigned int len);
extern "C" void *mmap(void *a, unsigned int len, int prot, int flags, int fd, long off);
extern "C" void *mmap_device_memory(void *a, unsigned int len, int prot, int flags, unsigned long long phys);
extern "C" int sprintf(char *b, const char *fmt, ...);
extern "C" int shm_open(const char *name, int flags, ...);
extern "C" int shm_unlink(const char *name);
extern "C" char *strncpy(char *d, const char *s, unsigned int n);
extern "C" long strtol(const char *s, char **end, int base);
extern "C" int pthread_mutex_lock(void *m);
extern "C" int pthread_mutex_unlock(void *m);
extern "C" int snprintf(char *b, unsigned int n, const char *fmt, ...);
extern "C" int open(const char *path, int flags, ...);
extern "C" void exit(int code) __attribute__((noreturn));
extern "C" int fprintf(void *f, const char *fmt, ...);
extern "C" int *__get_errno_ptr(void);
extern "C" char *strerror(int e);
extern "C" void *memset(void *p, int c, unsigned int n);
extern "C" int close(int fd);
extern "C" char _Stderr[];
extern const char s_dev_fmt[] __asm__("s_082b51f8");
extern const char s_perm[] __asm__("s_082b5208");
extern const char s_reg_fail[] __asm__("s_082b5250");
extern const char s_fb_fail[] __asm__("s_082b528c");
extern const char s_dup_handle[] __asm__("s_082b52c8");
extern const char s_shm_fmt[] __asm__("s_082b52fc");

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

struct nv_dev {
    int refs;
    unsigned long long reg_phys;
    unsigned int reg_size;
    char pad10[20 - 16];
    unsigned int reg_base;
    unsigned long long fb_phys;
    unsigned int fb_size;
    char pad24[40 - 36];
    unsigned int fb_base;
    char path[128];
    nv_map *maps;
    int xb0;
};

struct nv_clidev {
    int handle;
    char pad4[8 - 4];
    int id;
    int fds[20];
    int opens;
    unsigned int flags;
    nv_map *maps;
    nv_dev *dev;
    nv_clidev *next;
};

struct nv_version {
    int x0;
    int major;
    int minor;
};

extern nv_version nv_rm_version __asm__("d_08382300");
extern char nv_map_mutex[] __asm__("d_08374fb8");

extern nv_clidev *nv_clidevs __asm__("d_08382248");

void nv_map_unmap(nv_map *m) __asm__("FUN_0815cc60");
int nv_rm_free_client(nv_clidev *c, int id) __asm__("FUN_0815ccc0");
nv_map *nv_map_add(nv_clidev *c, nv_map **l, int region, void *p, unsigned int len, int u, int h, int id) __asm__("FUN_0815ca00");
nv_map *nv_map_region(nv_clidev *c, nv_map **l, int region, unsigned int len, unsigned long long off, int f, int h, int id) __asm__("FUN_0815c120");

void nv_clidev_close_fds(nv_clidev *c, int fd) __asm__("FUN_0815c7e0");
void nv_clidev_destroy(nv_clidev *c) __asm__("FUN_0815c860");


nv_map *nv_map_add(nv_clidev *c, nv_map **list, int region, void *p, unsigned int len, int unmapped, int handle, int id)
{
    if (handle) {
        nv_map *m;
        for (m = c->maps; m; m = m->next)
            if (m->handle == handle)
                break;
        if (m)
            fprintf(_Stderr, s_dup_handle, handle);
    }
    nv_map *n = (nv_map *)malloc(sizeof(nv_map));
    if (n) {
        n->start = (unsigned int)p;
        n->end = (unsigned int)p + len;
        n->region = region;
        n->len = len;
        n->handle = handle;
        n->unmapped = unmapped;
        n->next = *list;
        n->id = id;
        *list = n;
    }
    return n;
}

void *nv_mmap(int fd, unsigned int region, unsigned long long off, unsigned int len, int x, unsigned int flags, int id) __asm__("FUN_0815cac0");
void *nv_mmap(int fd, unsigned int region, unsigned long long off, unsigned int len, int x, unsigned int flags, int id)
{
    void *r = (void *)-1;
    switch (region) {
    case 12:
    case 13: {
        nv_clidev *c;
        for (c = nv_clidevs; c; c = c->next)
            if (c->id == fd)
                break;
        if (!c)
            break;
        unsigned long long *phys = 0;
        if (region == 12)
            phys = &c->dev->reg_phys;
        else if (region == 13)
            phys = &c->dev->fb_phys;
        r = mmap_device_memory(0, len, 0xb00, 65, *phys + off);
        break;
    }
    case 14: {
        char *name = (char *)malloc(32);
        sprintf(name, s_shm_fmt, id);
        int sfd = shm_open(name, 2, 0777);
        if (sfd >= 0) {
            int prot = 0x300;
            unsigned int t = (flags >> 12) & 15;
            if (__builtin_expect(t == 0 || t == 2, 0))
                prot |= 0x800;
            r = mmap(0, len, prot, 1, sfd, 0);
            close(sfd);
        }
        shm_unlink(name);
        free(name);
        break;
    }
    }
    return r;
}
