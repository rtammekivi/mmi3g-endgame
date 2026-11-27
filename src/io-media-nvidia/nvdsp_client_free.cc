/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: free=0x08045e64 malloc=0x08045300 munmap=0x08045108 mmap=0x08045438 mmap_device_memory=0x08045744 sprintf=0x08045aec shm_open=0x08045144 shm_unlink=0x08045a44 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c snprintf=0x080450fc open=0x08045d38 exit=0x08045c78 memset=0x08045954 close=0x08045e10 msync=0x08045b04 __get_errno_ptr=0x08045684 puts=0x080452ac */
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
extern "C" int puts(const char *s);
extern const char s_client_fail[] __asm__("s_082b4b68");
extern const char s_event_fail[] __asm__("s_082b4b88");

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



static inline void nvdsp_map_free_list(nvdsp_map **pm)
{
    nvdsp_map *m = *pm;
    while (m) {
        nvdsp_map_unmap(m);
        nvdsp_map *n = m->next;
        free(m);
        m = n;
    }
    *pm = 0;
}

void nvdsp_map_unmap(nvdsp_map *m)
{
    if (m->start) {
        if ((m->unmapped & 1) == 0)
            munmap((void *)m->start, m->len);
        m->end = m->start = 0;
        m->len = 0xffffffff;
    }
}

int nvdsp_free_client(nvdsp_client *c, int fd)
{
    if (c->fd != fd)
        return -1;
    nvdsp_map_free_list(&c->maps);
    nvdsp_dev *d = c->dev;
    if (d && d->refs && --d->refs == 0) {
        nvdsp_map_free_list(&d->maps);
        if (c->dev)
            memset(c->dev, 0, sizeof(nvdsp_dev));
    }
    close(c->fd);
    c->opens--;
    return 0;
}

struct nvdsp_pair {
    int a;
    int b;
};

struct nvdsp_quad {
    int a;
    int b;
    int c;
    int d;
};

int nvdsp_call(int cmd, void *p, int n) __asm__("FUN_081570c0");

int nvdsp_client_alloc(int arg) __asm__("FUN_08158f80");
int nvdsp_client_alloc(int arg)
{
    union { long long ll; nvdsp_pair p; } q;
    q.ll = 0;
    if (nvdsp_call(1, &q, 8)) {
        puts(s_client_fail);
        return -1;
    }
    int h = q.p.b;
    nvdsp_pair q2 = { 0 };
    q2.a = h;
    q2.b = arg;
    if (nvdsp_call(2, &q2, 8))
        return -1;
    return h;
}

int nvdsp_event_alloc(int a, int b) __asm__("FUN_08159000");
int nvdsp_event_alloc(int a, int b)
{
    nvdsp_quad q = { 0 };
    q.a = b;
    q.c = 0;
    q.b = a;
    if (nvdsp_call(6, &q, 16))
        puts(s_event_fail);
    return q.c;
}
