/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memcpy=0x0804524c devctl=0x08045690 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c */
extern "C" void *memcpy(void *d, const void *s, unsigned int n);
extern "C" int devctl(int fd, int cmd, void *p, unsigned int n, int *info);
extern "C" int pthread_mutex_lock(void *m);
extern "C" int pthread_mutex_unlock(void *m);
extern const char s_free[] __asm__("s_082b4a8c");

struct nvdsp_map {
    char *start;
    char *end;
    int region;
    unsigned int len;
    int handle;
    int unmapped;
    int id;
    nvdsp_map *next;
};

struct nvdsp_dev;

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

struct nvdsp_free_req {
    unsigned int cmd;
    int result;
    char data[0x3b4];
};

struct nvdsp_free_arg {
    int id;
    int sub;
    int handle;
};

extern nvdsp_client *nvdsp_clients __asm__("d_08382160");
extern int nvdsp_rm_fd __asm__("d_082c5574");
extern const unsigned short nvdsp_free_params[] __asm__("d_082c551c");
extern char nvdsp_lock[] __asm__("nvdsp_lock");
__asm__(".set nvdsp_lock, d_082c53a3 + 0x1c9");

int nvdsp_extra_param_size(const char *name, unsigned int sub, const unsigned short *t, int *extra) __asm__("FUN_08158280");
void nvdsp_map_remove(nvdsp_map **list, nvdsp_map *m) __asm__("FUN_081585e0");
void nvdsp_close_fds(nvdsp_client *c, int fd) __asm__("FUN_081589c0");
void nvdsp_client_destroy(nvdsp_client *c) __asm__("FUN_08158a40");
void nvdsp_close_all(int id) __asm__("FUN_08158b40");

static inline int nvdsp_req_ioctl(int fd, int cmd, nvdsp_free_req *p, int n, void *out, int extra)
{
    if (devctl(fd, cmd, p, n, 0) < 0)
        return 1;
    if (extra)
        memcpy(out, p->data, extra);
    return 0;
}

static inline nvdsp_client *nvdsp_find(int id, int sub)
{
    for (nvdsp_client *c = nvdsp_clients; c; c = c->next)
        if (c->id == id && (!sub || c->sub == sub))
            return c;
    return 0;
}

static inline int *nvdsp_find_fd(nvdsp_client *c, int fd)
{
    if (fd >= 0)
        for (int i = 0; i < 20; i++)
            if (c->fds[i] == fd)
                return &c->fds[i];
    return 0;
}

int nvdsp_call_free(unsigned int cmd, void *p) __asm__("FUN_08157640");
int nvdsp_call_free(unsigned int cmd, void *p)
{
    nvdsp_free_req q;
    int extra;
    nvdsp_client *c;

    int fd = nvdsp_rm_fd;
    int err = 0;
    unsigned int n = nvdsp_extra_param_size(s_free, cmd, nvdsp_free_params, &extra);
    nvdsp_free_arg *a = (nvdsp_free_arg *)p;
    if (n > sizeof q.data)
        return 5;
    switch (cmd) {
    case 9:
    case 14: {
        c = nvdsp_find(a->id, a->sub);
        if (!c) {
            err = 2;
        } else {
            pthread_mutex_lock(nvdsp_lock);
            nvdsp_map *m;
            int k = a->handle;
            for (m = c->maps; m; m = m->next)
                if (m->handle == k)
                    break;
            if (m)
                nvdsp_map_remove(&c->maps, m);
            else
                err = 2;
            pthread_mutex_unlock(nvdsp_lock);
        }
        break;
    }
    case 13: {
        int h = a->handle;
        c = nvdsp_find(a->id, a->sub);
        if (c) {
            pthread_mutex_lock(nvdsp_lock);
            int i;
            for (i = 0; i < 20; i++)
                if (c->fds[i] == h)
                    break;
            if (i == 20)
                err = 2;
            else
                fd = h;
            pthread_mutex_unlock(nvdsp_lock);
        } else {
            err = 2;
        }
        break;
    }
    }
    if (__builtin_expect(err != 0, 0))
        return err;
    char *d = q.data;
    q.cmd = cmd;
    int len = extra + n + 8;
    if (n)
        memcpy(d, p, n);
    err = nvdsp_req_ioctl(fd, 0xc3bc0523, &q, len, p, n);
    if (__builtin_expect(err == 0, 1))
        err = q.result;
    if (err)
        return err;
    switch (q.cmd) {
    case 1:
        nvdsp_close_all(a->id);
        break;
    case 2: {
        c = nvdsp_find(a->id, a->sub);
        if (c) {
            pthread_mutex_lock(nvdsp_lock);
            nvdsp_client_destroy(c);
            pthread_mutex_unlock(nvdsp_lock);
        }
        break;
    }
    case 4: {
        c = nvdsp_find(a->id, a->sub);
        if (c) {
            pthread_mutex_lock(nvdsp_lock);
            nvdsp_map *m;
            int k = a->handle;
            for (m = c->maps; m; m = m->next)
                if (m->handle == k)
                    break;
            if (m)
                nvdsp_map_remove(&c->maps, m);
            pthread_mutex_unlock(nvdsp_lock);
        }
        break;
    }
    case 13: {
        int h = a->handle;
        for (c = nvdsp_clients; c; c = c->next)
            if (nvdsp_find_fd(c, h))
                nvdsp_close_fds(c, h);
        break;
    }
    }
    return err;
}
