/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: free=0x08045e64 malloc=0x08045300 munmap=0x08045108 mmap=0x08045438 mmap_device_memory=0x08045744 sprintf=0x08045aec shm_open=0x08045144 shm_unlink=0x08045a44 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c snprintf=0x080450fc open=0x08045d38 exit=0x08045c78 memset=0x08045954 close=0x08045e10 msync=0x08045b04 __get_errno_ptr=0x08045684 */
extern "C" void free(void *p);
extern "C" void *malloc(unsigned int n);
extern "C" int munmap(void *p, unsigned int len);
extern "C" void *mmap(void *a, unsigned int len, int prot, int flags, int fd, long off);
extern "C" void *mmap_device_memory(void *a, unsigned int len, int prot, int flags, unsigned long long phys);
extern "C" int sprintf(char *b, const char *fmt, ...);
extern "C" int shm_open(const char *name, int flags, ...);
extern "C" int shm_unlink(const char *name);
extern "C" int pthread_mutex_lock(void *m);
extern "C" int pthread_mutex_unlock(void *m);
extern "C" int snprintf(char *b, unsigned int n, const char *fmt, ...);
extern "C" int open(const char *path, int flags, ...);
extern "C" void exit(int code) __attribute__((noreturn));
extern "C" int *__get_errno_ptr(void);
extern "C" void *memset(void *p, int c, unsigned int n);
extern "C" int close(int fd);
extern "C" int msync(void *p, unsigned int len, int flags);
extern const char s_dev_fmt[] __asm__("s_082b4b40");
extern const char s_shm_fmt[] __asm__("s_082b4b50");

struct nvdsp_map {
    unsigned int start;
    unsigned int end;
    int region;
    unsigned int len;
    int handle;
    int unmapped;
    int id;
    nvdsp_map *next;
};

struct nvdsp_dev {
    int refs;
    unsigned int reg_phys;
    unsigned int reg_size;
    int x0c;
    unsigned int reg_base;
    unsigned int fb_phys;
    unsigned int fb_size;
    int x1c;
    unsigned int fb_base;
    char path[128];
    nvdsp_map *maps;
};

struct nvdsp_client {
    int id;
    int sub;
    int fd;
    int fds[20];
    int opens;
    unsigned int flags;
    nvdsp_map *maps;
    nvdsp_dev *dev;
    nvdsp_client *next;
};

extern nvdsp_client *nvdsp_clients __asm__("d_08382160");
extern char nvdsp_lock[] __asm__("nvdsp_lock");
extern int nvdsp_closed __asm__("nvdsp_closed");
__asm__(".set nvdsp_lock, d_082c53a3 + 0x1c9\n\t.set nvdsp_closed, d_082c53a3 + 0x1d9");

void nvdsp_map_unmap(nvdsp_map *m) __asm__("FUN_08158e20");
int nvdsp_free_client(nvdsp_client *c, int fd) __asm__("FUN_08158e80");
nvdsp_map *nvdsp_map_add(nvdsp_client *c, nvdsp_map **l, int region, void *p, unsigned int len, int u, int h, int id) __asm__("FUN_08158be0");
void *nvdsp_mmap(int fd, unsigned int region, unsigned int off, unsigned int len, unsigned int flags, int id) __asm__("FUN_08158c80");
void nvdsp_close_fds(nvdsp_client *c, int fd) __asm__("FUN_081589c0");
void nvdsp_client_destroy(nvdsp_client *c) __asm__("FUN_08158a40");
nvdsp_map *nvdsp_map_region(nvdsp_client *c, nvdsp_map **list, int region, unsigned int off, unsigned int len, unsigned int flags, int handle, int id) __asm__("FUN_08158500");

nvdsp_client *nvdsp_client_new(int id, int sub) __asm__("FUN_08158440");
nvdsp_client *nvdsp_client_new(int id, int sub)
{
    pthread_mutex_lock(nvdsp_lock);
    nvdsp_client *c = (nvdsp_client *)malloc(sizeof *c);
    if (!c) {
        pthread_mutex_unlock(nvdsp_lock);
        return 0;
    }
    memset(c, 0, sizeof *c);
    c->fd = -1;
    for (int i = 0; i < 20; i++)
        c->fds[i] = -1;
    c->id = id;
    c->next = nvdsp_clients;
    nvdsp_clients = c;
    c->sub = sub;
    pthread_mutex_unlock(nvdsp_lock);
    return c;
}

nvdsp_map *nvdsp_map_region(nvdsp_client *c, nvdsp_map **list, int region, unsigned int off, unsigned int len, unsigned int flags, int handle, int id)
{
    unsigned int base = off & ~0xfff;
    unsigned int size = (len + (off - base) + 0xfff) & ~0xfff;
    void *p = nvdsp_mmap(c->fd, region, base, size, flags, id);
    if (p == (void *)-1)
        return 0;
    if (handle && (c->flags & 2))
        msync(p, size, 4);
    return nvdsp_map_add(c, list, region, p, size, 0, handle, id);
}

void nvdsp_map_remove(nvdsp_map **list, nvdsp_map *m) __asm__("FUN_081585e0");
void nvdsp_map_remove(nvdsp_map **list, nvdsp_map *m)
{
    nvdsp_map *prev = 0;
    nvdsp_map *p = *list;
    while (p) {
        nvdsp_map *cur = p;
        p = p->next;
        if (cur == m) {
            nvdsp_map_unmap(cur);
            if (prev)
                prev->next = p;
            else
                *list = p;
            free(m);
            return;
        }
        prev = cur;
    }
}
