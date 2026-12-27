/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: devctl=0x08045690 memcpy=0x0804524c memset=0x08045954 close=0x08045e10 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c nvdsp_lock=0x082c556c nvdsp_closed=0x082c557c nvdsp_rm_fd=0x082c5574 */
extern "C" void *memcpy(void *d, const void *s, unsigned int n);
extern "C" void *memset(void *p, int c, unsigned int n);
extern "C" int devctl(int fd, int cmd, void *data, int n, int *info);
extern "C" int close(int fd);
extern "C" int pthread_mutex_lock(void *m);
extern "C" int pthread_mutex_unlock(void *m);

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

struct nvdsp_info {
    unsigned int flags;
    char pad4[20];
    unsigned long long reg_phys;
    unsigned int reg_size, h1;
    unsigned long long fb_phys;
    unsigned int fb_size, h3;
};

struct nvdsp_req {
    unsigned int cmd;
    unsigned int size;
    int result;
    int x0c;
    char data[0x3b8];
};

struct nvdsp_open_args {
    int id;
    int sub;
    int fd;
};

struct nvdsp_map_args {
    int id;
    int sub;
    int handle;
    unsigned int flags;
    unsigned int addr;
    unsigned int limit;
};

struct nvdsp_map_dev_args {
    int id;
    int sub;
    int type;
    int handle;
    unsigned int addr;
    int x14;
    unsigned int limit;
};

struct nvdsp_event_args {
    int id;
    int sub;
    int handle;
    char pad0c[36];
    unsigned int put;
    unsigned int get;
};

extern nvdsp_client *nvdsp_clients __asm__("d_08382160");
extern nvdsp_dev nvdsp_device __asm__("d_08382164");
extern nvdsp_info nvdsp_rm_info __asm__("d_08382210");
extern char nvdsp_lock[] __asm__("nvdsp_lock");
extern int nvdsp_closed __asm__("nvdsp_closed");
extern int nvdsp_rm_fd __asm__("nvdsp_rm_fd");
__asm__(".set nvdsp_lock, d_082c53a3 + 0x1c9\n\t.set nvdsp_closed, d_082c53a3 + 0x1d9\n\t.set nvdsp_rm_fd, d_082c53a3 + 0x1d1");

int nvdsp_rm_open(void) __asm__("FUN_08158320");
nvdsp_client *nvdsp_client_new(int id, int sub) __asm__("FUN_08158440");
nvdsp_map *nvdsp_map_region(nvdsp_client *c, nvdsp_map **list, int region, unsigned int off, unsigned int len, unsigned int flags, int handle, int id) __asm__("FUN_08158500");
int nvdsp_map_fb(nvdsp_client *c, unsigned int *out, unsigned int off, unsigned int len, int handle) __asm__("FUN_08158660");
int nvdsp_map_reg(nvdsp_client *c, unsigned int *out, unsigned int off, unsigned int len, int handle) __asm__("FUN_08158760");
int nvdsp_client_open(nvdsp_client *c) __asm__("FUN_08158860");
int nvdsp_client_map_dev(nvdsp_client *c) __asm__("FUN_08158900");
void nvdsp_client_destroy(nvdsp_client *c) __asm__("FUN_08158a40");

static inline int nvdsp_req_ioctl(int fd, int cmd, nvdsp_req *p, int n, void *out, int extra)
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

int nvdsp_call(unsigned int cmd, void *p, unsigned int n) __asm__("FUN_081570c0");
int nvdsp_call(unsigned int cmd, void *p, unsigned int n)
{
    nvdsp_req q;
    int ret = 0;
    int fd;
    nvdsp_client *c;
    char *d;
    int len16;

    pthread_mutex_lock(nvdsp_lock);
    if (nvdsp_closed) {
        if (!nvdsp_rm_open()) {
            pthread_mutex_unlock(nvdsp_lock);
            goto bad;
        }
        nvdsp_closed = 0;
    }
    pthread_mutex_unlock(nvdsp_lock);
    if (n > sizeof q.data)
        return 5;
    fd = nvdsp_rm_fd;
    switch (cmd) {
    case 2: {
        nvdsp_open_args *a = (nvdsp_open_args *)p;
        c = nvdsp_find(a->id, a->sub);
        if (c) {
            ret = 3;
            goto fail;
        } else {
            c = nvdsp_client_new(a->id, a->sub);
            if (!c) {
                ret = 5;
                goto fail;
            }
            c->dev = &nvdsp_device;
            if (!c->dev) {
                ret = 5;
                goto fail;
            }
            c->fd = nvdsp_client_open(c);
            if (c->fd < 0) {
                ret = 1;
                goto fail;
            }
            c->dev->reg_phys = nvdsp_rm_info.reg_phys;
            c->dev->reg_size = nvdsp_rm_info.reg_size;
            c->dev->fb_phys = nvdsp_rm_info.fb_phys;
            c->dev->fb_size = nvdsp_rm_info.fb_size;
            c->flags = nvdsp_rm_info.flags;
            ret = nvdsp_client_map_dev(c);
            if (ret == 0)
                break;
        }
    fail:
        if (c) {
            pthread_mutex_lock(nvdsp_lock);
            nvdsp_client_destroy(c);
            pthread_mutex_unlock(nvdsp_lock);
        }
        goto out;
    }
    case 6: {
        nvdsp_open_args *a = (nvdsp_open_args *)p;
        c = nvdsp_find(a->id, a->sub);
        ret = 2;
        if (!c)
            goto out;
        int f = nvdsp_client_open(c);
        if (f < 0)
            goto bad;
        pthread_mutex_lock(nvdsp_lock);
        for (int i = 0; i < 20; i++) {
            if (c->fds[i] < 0) {
                c->fds[i] = f;
                goto stored;
            }
        }
        close(f);
        f = -1;
    stored:
        pthread_mutex_unlock(nvdsp_lock);
        if (f < 0)
            goto bad;
        a->fd = f;
        fd = f;
        break;
    }
    }
    q.cmd = cmd;
    q.size = n;
    d = q.data;
    len16 = n + 16;
    if (n)
        memcpy(d, p, n);
    ret = nvdsp_req_ioctl(fd, 0xc3c80522, &q, len16, p, n);
    if (ret == 0)
        ret = q.result;
    if (ret == 0) {
        switch (cmd) {
        case 4: {
            nvdsp_event_args *a = (nvdsp_event_args *)p;
            c = nvdsp_find(a->id, a->sub);
            if (!c)
                ret = 2;
            else if (nvdsp_map_fb(c, &a->put, a->put, 4, a->handle))
                ret = 1;
            else if (nvdsp_map_fb(c, &a->get, a->get, 4, a->handle))
                ret = 1;
            break;
        }
        case 3:
        case 7: {
            unsigned int flags;
            int zero = 0;
            int type = -1;
            unsigned int len;
            unsigned int *addr;
            int id, sub, handle;
            switch (cmd) {
            case 3: {
                nvdsp_map_args *a = (nvdsp_map_args *)p;
                id = a->id;
                sub = a->sub;
                handle = a->handle;
                flags = a->flags;
                addr = &a->addr;
                len = a->limit + 1;
                zero = 1;
                break;
            }
            case 7: {
                nvdsp_map_dev_args *a = (nvdsp_map_dev_args *)p;
                id = a->id;
                sub = a->sub;
                handle = a->handle;
                addr = &a->addr;
                len = a->limit + 1;
                flags = 0;
                type = a->type;
                break;
            }
            default:
                ret = 1;
                goto out;
            }
            unsigned int off = *addr;
            c = nvdsp_find(id, sub);
            if (!c) {
                ret = 2;
                break;
            }
            if (cmd == 3) {
                pthread_mutex_lock(nvdsp_lock);
                nvdsp_map *m = nvdsp_map_region(c, &c->maps, 14, off, len, flags, handle, off);
                pthread_mutex_unlock(nvdsp_lock);
                if (!m) {
                    ret = 1;
                    break;
                }
                if (zero)
                    memset((void *)m->start, 0, len);
                *addr = m->start;
            } else if (type == 0) {
                if (nvdsp_map_fb(c, addr, off, len, handle))
                    ret = 1;
            } else if (type == 1) {
                if (nvdsp_map_reg(c, addr, off, len, handle))
                    ret = 1;
            }
            break;
        }
        }
    }
    goto out;
bad:
    ret = 1;
out:
    return ret;
}
