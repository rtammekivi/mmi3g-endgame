/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: devctl=0x08045690 memcpy=0x0804524c getpid=0x08045210 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c */
extern "C" void *memcpy(void *d, const void *s, unsigned int n);
extern "C" int devctl(int fd, int cmd, void *data, int n, int *info);
extern "C" int getpid(void);
extern "C" int pthread_mutex_lock(void *m);
extern "C" int pthread_mutex_unlock(void *m);
extern const char s_free[] __asm__("s_082b4e44");
extern const unsigned short nvrm_free_params[] __asm__("d_08374e9c");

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

struct nv_dev;

struct nv_clidev {
    int handle;
    int dev;
    int id;
    int fds[20];
    int opens;
    unsigned int flags;
    nv_map *maps;
    nv_dev *device;
    nv_clidev *next;
};

struct nvrm_free_msg {
    unsigned int op;
    int status;
    char data[0x3b8];
};

extern nv_clidev *nv_clidevs __asm__("d_08382248");
extern char nv_map_mutex[] __asm__("d_08374fb8");
extern int nvrm_ctl_fd __asm__("d_08374fc0");

int getExtraParamSize(const char *name, unsigned int sub, const unsigned short *t, int *extra) __asm__("FUN_0815bd00");
void nv_map_remove(nv_map **list, nv_map *m) __asm__("FUN_0815c280");
void nv_clidev_close_fds(nv_clidev *c, int fd) __asm__("FUN_0815c7e0");
void nv_clidev_destroy(nv_clidev *c) __asm__("FUN_0815c860");
void nv_clidev_close_all(int handle) __asm__("FUN_0815c960");

static inline int nvrm_xfer(int fd, int cmd, void *p, int n, void *data, void *out, int extra)
{
    if (extra)
        memcpy(data, out, extra);
    if (devctl(fd, cmd, p, n, 0) < 0)
        return 1;
    if (extra)
        memcpy(out, data, extra);
    return 0;
}

static inline nv_clidev *nv_clidev_find(int handle, int dev)
{
    for (nv_clidev *c = nv_clidevs; c; c = c->next)
        if (c->handle == handle && (!dev || c->dev == dev))
            return c;
    return 0;
}

static inline nv_map *nv_map_find(nv_clidev *c, int handle)
{
    nv_map *m;
    for (m = c->maps; m; m = m->next)
        if (m->handle == handle)
            break;
    return m;
}

static inline int *nv_clidev_find_fd(nv_clidev *c, int fd)
{
    if (fd >= 0)
        for (int i = 0; i < 20; i++)
            if (c->fds[i] == fd)
                return &c->fds[i];
    return 0;
}

int nvrm_free(unsigned int op, int *msg) __asm__("FUN_0815b060");
int nvrm_free(unsigned int op, int *msg)
{
    nvrm_free_msg m;
    int extra;
    int err = 0;
    nv_clidev *c;
    int fd = nvrm_ctl_fd;
    unsigned int size = getExtraParamSize(s_free, op, nvrm_free_params, &extra);
    if (size > sizeof(m.data))
        return 5;
    switch (op) {
    case 6:
    case 12:
        if (msg[2] == 3)
            msg[8] = getpid();
        else
            err = 2;
        break;
    case 7:
    case 9:
    case 10:
    case 14: {
        c = nv_clidev_find(msg[0], msg[1]);
        if (c) {
            pthread_mutex_lock(nv_map_mutex);
            nv_map *p = nv_map_find(c, msg[2]);
            if (p)
                nv_map_remove(&c->maps, p);
            else
                err = 2;
            pthread_mutex_unlock(nv_map_mutex);
        } else
            err = 2;
        break;
    }
    case 13: {
        int cfd = msg[2];
        c = nv_clidev_find(msg[0], msg[1]);
        if (c) {
            int i;
            pthread_mutex_lock(nv_map_mutex);
            for (i = 0; i < 20; i++)
                if (c->fds[i] == cfd)
                    break;
            if (i == 20)
                err = 2;
            else
                fd = cfd;
            pthread_mutex_unlock(nv_map_mutex);
        } else
            err = 2;
        break;
    }
    }
    if (err)
        goto out;
    m.op = op;
    err = nvrm_xfer(fd, 0xc3c00523, &m, extra + size + 8, m.data, msg, size);
    if (err == 0) {
        err = m.status;
        if (err == 0) {
            switch (m.op) {
            case 1:
                nv_clidev_close_all(msg[0]);
                break;
            case 2: {
                c = nv_clidev_find(msg[0], msg[1]);
                if (c) {
                    pthread_mutex_lock(nv_map_mutex);
                    nv_clidev_destroy(c);
                    pthread_mutex_unlock(nv_map_mutex);
                }
                break;
            }
            case 4:
            case 11: {
                c = nv_clidev_find(msg[0], msg[1]);
                if (c) {
                    pthread_mutex_lock(nv_map_mutex);
                    nv_map *p = nv_map_find(c, msg[2]);
                    if (p)
                        nv_map_remove(&c->maps, p);
                    pthread_mutex_unlock(nv_map_mutex);
                }
                break;
            }
            case 6:
            case 12: {
                c = nv_clidev_find(msg[0], msg[1]);
                if (c) {
                    pthread_mutex_lock(nv_map_mutex);
                    nv_map *p = nv_map_find(c, msg[13]);
                    if (p)
                        nv_map_remove(&c->maps, p);
                    else
                        err = 2;
                    pthread_mutex_unlock(nv_map_mutex);
                } else
                    err = 2;
                break;
            }
            case 13: {
                int cfd = msg[2];
                for (c = nv_clidevs; c; c = c->next)
                    if (nv_clidev_find_fd(c, cfd))
                        nv_clidev_close_fds(c, cfd);
                break;
            }
            }
        }
    }
out:
    return err;
}
