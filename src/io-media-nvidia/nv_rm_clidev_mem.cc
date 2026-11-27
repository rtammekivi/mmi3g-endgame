/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: free=0x08045e64 strncpy=0x0804575c strtol=0x080454bc pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c snprintf=0x080450fc open=0x08045d38 exit=0x08045c78 strerror=0x080450b4 memset=0x08045954 close=0x08045e10 fprintf=0x0804557c __get_errno_ptr=0x08045684 _Stderr=0x08380678 */
extern "C" void free(void *p);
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
    char pad4[12 - 4];
    unsigned int reg_size;
    char pad10[20 - 16];
    unsigned int reg_base;
    char pad18[32 - 24];
    unsigned int fb_size;
    char pad24[40 - 36];
    unsigned int fb_base;
    char path[128];
    nv_map *maps;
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

void nv_map_remove(nv_map **list, nv_map *m) __asm__("FUN_0815c280");
void nv_map_remove(nv_map **list, nv_map *m)
{
    nv_map *prev = 0;
    nv_map *p = *list;
    while (p) {
        nv_map *cur = p;
        p = p->next;
        if (cur == m) {
            nv_map_unmap(cur);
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

int nv_rm_check_version(const char *s) __asm__("FUN_0815c300");
int nv_rm_check_version(const char *s)
{
    char buf[16];
    char *end;
    strncpy(buf, s, 14);
    int major = strtol(buf, &end, 0);
    int minor = strtol(end + 1, &end, 0);
    return major == nv_rm_version.major && minor == nv_rm_version.minor ? 0x80 : -1;
}

int nv_map_fb(nv_clidev *c, unsigned long long *out, unsigned long long off, unsigned int len, int handle) __asm__("FUN_0815c380");
int nv_map_fb(nv_clidev *c, unsigned long long *out, unsigned long long off, unsigned int len, int handle)
{
    nv_dev *d = c->dev;
    unsigned long long fs = d->fb_size;
    if (off + len > fs)
        return 1;
    unsigned long long base = off & ~0xfffULL;
    unsigned int pg = off - base;
    unsigned int size = (len + pg + 0xfff) & ~0xfff;
    unsigned int addr;
    if (d->fb_base) {
        addr = d->fb_base + (unsigned int)off;
        pthread_mutex_lock(nv_map_mutex);
        nv_map_add(c, &c->maps, 13, (void *)addr, size, 1, handle, 0);
        pthread_mutex_unlock(nv_map_mutex);
    } else {
        pthread_mutex_lock(nv_map_mutex);
        nv_map *m = nv_map_region(c, &c->maps, 13, size, base, 0, handle, 0);
        pthread_mutex_unlock(nv_map_mutex);
        if (!m)
            return 1;
        addr = m->start + pg;
    }
    *out = addr;
    return 0;
}

int nv_map_reg(nv_clidev *c, unsigned long long *out, unsigned long long off, unsigned int len, int handle) __asm__("FUN_0815c4a0");
int nv_map_reg(nv_clidev *c, unsigned long long *out, unsigned long long off, unsigned int len, int handle)
{
    nv_dev *d = c->dev;
    unsigned long long fs = d->reg_size;
    if (off + len > fs)
        return 1;
    unsigned long long base = off & ~0xfffULL;
    unsigned int pg = off - base;
    unsigned int size = (len + pg + 0xfff) & ~0xfff;
    unsigned int addr;
    if (d->reg_base) {
        addr = d->reg_base + (unsigned int)off;
        pthread_mutex_lock(nv_map_mutex);
        nv_map_add(c, &c->maps, 12, (void *)addr, size, 1, handle, 0);
        pthread_mutex_unlock(nv_map_mutex);
    } else {
        pthread_mutex_lock(nv_map_mutex);
        nv_map *m = nv_map_region(c, &c->maps, 12, size, base, 0, handle, 0);
        pthread_mutex_unlock(nv_map_mutex);
        if (!m)
            return 1;
        addr = m->start + pg;
    }
    *out = addr;
    return 0;
}

int nv_clidev_open(nv_clidev *c, int inst) __asm__("FUN_0815c5c0");
int nv_clidev_open(nv_clidev *c, int inst)
{
    if (inst > 1)
        return -1;
    if (c->opens > 21)
        return -1;
    if (!c->dev->path[0]) {
        if (snprintf(c->dev->path, 128, s_dev_fmt, inst) < 0)
            return -1;
    }
    int fd = open(c->dev->path, 2);
    if (fd < 0) {
        if (*__get_errno_ptr() != 13)
            return -1;
        fprintf(_Stderr, s_perm, c->dev->path);
        exit(-1);
    }
    c->opens++;
    return fd;
}

int nv_clidev_map_dev(nv_clidev *c) __asm__("FUN_0815c680");
int nv_clidev_map_dev(nv_clidev *c)
{
    nv_map *m;
    pthread_mutex_lock(nv_map_mutex);
    if (!c->dev->fb_base) {
        m = nv_map_region(c, &c->dev->maps, 13, c->dev->fb_size, 0, 0, 0, 0);
        if (!m) {
            fprintf(_Stderr, s_fb_fail, c->dev->fb_size >> 20, c->dev->path, strerror(*__get_errno_ptr()));
            goto out;
        }
        c->dev->fb_base = m->start;
    }
    if (!c->dev->reg_base) {
        m = nv_map_region(c, &c->dev->maps, 12, c->dev->reg_size, 0, 0, 0, 0);
        if (!m) {
            fprintf(_Stderr, s_reg_fail, c->dev->reg_size >> 20, c->dev->path, strerror(*__get_errno_ptr()));
            goto out;
        }
        c->dev->reg_base = m->start;
    }
    c->dev->refs++;
out:
    pthread_mutex_unlock(nv_map_mutex);
    return 0;
}

void nv_clidev_close_fds(nv_clidev *c, int fd) __asm__("FUN_0815c7e0");
void nv_clidev_close_fds(nv_clidev *c, int fd)
{
    int i;
    for (i = 0; i < 20; i++) {
        if (c->fds[i] >= 0 && (fd <= 0 || c->fds[i] == fd)) {
            close(c->fds[i]);
            c->fds[i] = -1;
            c->opens--;
        }
    }
}

static inline void nv_map_free_list(nv_map **pm)
{
    nv_map *m = *pm;
    while (m) {
        nv_map_unmap(m);
        nv_map *n = m->next;
        free(m);
        m = n;
    }
    *pm = 0;
}

void nv_clidev_destroy(nv_clidev *c) __asm__("FUN_0815c860");
void nv_clidev_destroy(nv_clidev *c)
{
    nv_clidev *prev = 0;
    nv_clidev *p = nv_clidevs;
    while (p) {
        nv_clidev *cur = p;
        p = p->next;
        if (c == cur) {
            nv_map_free_list(&cur->maps);
            nv_rm_free_client(c, c->id);
            if (prev)
                prev->next = p;
            else
                nv_clidevs = p;
            if (c)
                memset(c, 0, sizeof(*c));
            free(c);
            return;
        }
        prev = cur;
    }
}

void nv_clidev_close_all(int handle) __asm__("FUN_0815c960");
void nv_clidev_close_all(int handle)
{
    pthread_mutex_lock(nv_map_mutex);
    nv_clidev *c = nv_clidevs;
    while (c) {
        nv_clidev *cur = c;
        c = c->next;
        if (cur->handle == handle) {
            nv_clidev_close_fds(cur, -1);
            nv_clidev_destroy(cur);
        }
    }
    pthread_mutex_unlock(nv_map_mutex);
}
