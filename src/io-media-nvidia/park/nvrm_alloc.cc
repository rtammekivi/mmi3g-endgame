/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: devctl=0x08045690 memcpy=0x0804524c getpid=0x08045210 memset=0x08045954 close=0x08045e10 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c */
extern "C" void *memcpy(void *d, const void *s, unsigned int n);
extern "C" int devctl(int fd, int cmd, void *data, int n, int *info);
extern "C" int getpid(void);
extern "C" void *memset(void *p, int c, unsigned int n);
extern "C" int close(int fd);
extern "C" int pthread_mutex_lock(void *m);
extern "C" int pthread_mutex_unlock(void *m);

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
    int x10;
    unsigned int reg_base;
    unsigned long long fb_phys;
    unsigned int fb_size;
    int x24;
    unsigned int fb_base;
    char path[128];
    nv_map *maps;
    int xb0;
};

struct nv_card {
    int flags;
    int major;
    int minor;
    int x0c;
    int x10;
    int x14;
    unsigned long long reg_phys;
    unsigned int reg_size;
    int x24;
    unsigned long long fb_phys;
    unsigned int fb_size;
    int x34;
};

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

struct nvrm_alloc_msg {
    unsigned int op;
    unsigned int size;
    int status;
    int x0c;
    char data[0x3b8];
};

struct nvrm_dma_msg {
    int client;
    int dev;
    int parent;
    int handle;
    unsigned int flags;
    int memory;
    unsigned int offset;
    unsigned int limit;
    int other;
};

extern nv_clidev *nv_clidevs __asm__("d_08382248");
extern char nv_map_mutex[] __asm__("d_08374fb8");
extern nv_dev nv_devs[] __asm__("d_0838224c");
extern nv_card nv_cards[] __asm__("d_08382300");
extern int nvrm_ctl_value __asm__("d_08382338");
extern int nvrm_need_open __asm__("d_08374fc8");
extern int nvrm_ctl_fd __asm__("d_08374fc0");

void nv_clidev_destroy(nv_clidev *c) __asm__("FUN_0815c860");
int nvrm_open(void) __asm__("FUN_0815bda0");
nv_clidev *nvrm_client_new(int id, int dev) __asm__("FUN_0815bf80");
int nv_rm_check_version(const char *s) __asm__("FUN_0815c300");
int nv_clidev_open(nv_clidev *c, int inst) __asm__("FUN_0815c5c0");
int nv_clidev_map_dev(nv_clidev *c) __asm__("FUN_0815c680");
nv_map *nv_clidev_find_map(nv_clidev *c, unsigned int a, unsigned int n) __asm__("FUN_0815c040");
nv_map *nv_find_map(unsigned int a, unsigned int n, nv_clidev **out) __asm__("FUN_0815c0a0");
nv_map *nv_map_region(nv_clidev *c, nv_map **l, int region, unsigned int len, unsigned long long off, int f, int h, int id) __asm__("FUN_0815c120");
int nv_map_fb(nv_clidev *c, unsigned long long *out, unsigned long long off, unsigned int len, int handle) __asm__("FUN_0815c380");
int nv_map_reg(nv_clidev *c, unsigned long long *out, unsigned long long off, unsigned int len, int handle) __asm__("FUN_0815c4a0");

static inline int nvrm_xfer(int fd, int cmd, void *p, void *data, int n, void *out, int extra)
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

static inline int nv_dev_index(nv_dev *d)
{
    for (int i = 0; i < 1; i++)
        if (d == &nv_devs[i])
            return i;
    return -1;
}

static inline int nv_card_index(int inst)
{
    int n = inst - 128;
    if (n > 0)
        n = 0;
    return n;
}

int nvrm_alloc(unsigned int op, int *msg, unsigned int size) __asm__("FUN_0815a4a0");
int nvrm_alloc(unsigned int op, int *msg, unsigned int size)
{
    nvrm_alloc_msg m;
    nv_clidev *other;
    nv_clidev *c;
    int cached = 0;
    int err = 0;
    int fd;
    unsigned int *attr = 0;
    pthread_mutex_lock(nv_map_mutex);
    if (nvrm_need_open) {
        if (!nvrm_open()) {
            pthread_mutex_unlock(nv_map_mutex);
            err = 1;
            goto out;
        }
        nvrm_need_open = 0;
    }
    pthread_mutex_unlock(nv_map_mutex);
    if (size > sizeof(m.data))
        return 5;
    fd = nvrm_ctl_fd;
    switch (op) {
    case 1:
        if (msg[0] != 65) {
            err = 4;
            goto out;
        }
        break;
    case 2: {
        int inst;
        int card;
        nv_card *k;
        nv_dev *d;
        int r;
        c = nv_clidev_find(msg[0], msg[1]);
        if (c) {
            err = 3;
            goto fail;
        }
        c = nvrm_client_new(msg[0], msg[1]);
        if (!c) {
            err = 5;
            goto fail;
        }
        inst = msg[2];
        if (inst == 255) {
            inst = nv_rm_check_version((const char *)msg[4]);
            msg[2] = inst;
        }
        c->device = &nv_devs[card = nv_card_index(inst)];
        if (!c->device) {
            err = 5;
            goto fail;
        }
        c->id = nv_clidev_open(c, card);
        if (c->id < 0) {
            err = 1;
            goto fail;
        }
        c->device->reg_phys = nv_cards[card].reg_phys;
        c->device->reg_size = nv_cards[card].reg_size;
        c->device->fb_phys = nv_cards[card].fb_phys;
        c->device->fb_size = nv_cards[card].fb_size;
        c->flags = nv_cards[card].flags;
        err = nv_clidev_map_dev(c);
        if (err)
            goto fail;
        r = devctl(nvrm_ctl_fd, 0xc0040502, &nvrm_ctl_value, 4, 0);
        if (r < 0)
            nvrm_ctl_value = r == 0;
        break;
    fail:
        if (c) {
            pthread_mutex_lock(nv_map_mutex);
            nv_clidev_destroy(c);
            pthread_mutex_unlock(nv_map_mutex);
        }
        goto out;
    }
    case 3: {
        nvrm_dma_msg q = {0};
        unsigned int offset;
        nv_map *p;
        q.client = msg[0];
        q.parent = msg[1];
        q.handle = msg[2];
        q.flags = msg[3];
        q.limit = msg[8];
        c = nv_clidev_find(msg[0], 0);
        if (!c) {
            err = 4;
            goto out;
        }
        other = c;
        pthread_mutex_lock(nv_map_mutex);
        p = nv_clidev_find_map(c, msg[4], msg[8] + 1);
        if (!p)
            p = nv_find_map(msg[4], msg[8] + 1, &other);
        pthread_mutex_unlock(nv_map_mutex);
        if (!p) {
            err = 4;
            goto out;
        }
        offset = msg[4] - p->start;
        q.memory = p->handle;
        q.offset = offset;
        q.dev = c->dev;
        if (c->handle != other->handle) {
            q.flags |= 0x80000000;
            q.other = other->handle;
        }
        err = nvrm_alloc(15, (int *)&q, sizeof(q));
        goto out;
    }
    case 6:
    case 13: {
        unsigned int *flags;
        switch (msg[2]) {
        case 1:
            flags = (unsigned int *)&msg[9];
            attr = (unsigned int *)&msg[21];
            break;
        case 2:
            flags = (unsigned int *)&msg[9];
            attr = (unsigned int *)&msg[19];
            break;
        case 6:
            flags = (unsigned int *)&msg[9];
            attr = (unsigned int *)&msg[21];
            break;
        case 10:
            flags = 0;
            attr = 0;
            break;
        case 14:
            flags = (unsigned int *)&msg[9];
            attr = (unsigned int *)&msg[21];
            break;
        default:
            err = 5;
            goto out;
        }
        msg[6] = getpid();
        cached = op == 6;
        if (attr)
            cached |= ((*attr >> 25) & 3) == 1;
        if (cached && flags)
            *flags |= 8;
        break;
    }
    case 14: {
        int i;
        int inst;
        int cfd;
        c = nv_clidev_find(msg[0], msg[1]);
        if (!c) {
            err = 2;
            goto out;
        }
        inst = nv_dev_index(c->device);
        if (inst < 0) {
            err = 1;
            goto out;
        }
        cfd = nv_clidev_open(c, inst);
        if (cfd < 0)
            goto nofd;
        pthread_mutex_lock(nv_map_mutex);
        for (i = 0; i < 20; i++)
            if (c->fds[i] < 0) {
                c->fds[i] = cfd;
                goto added;
            }
        close(cfd);
        cfd = -1;
    added:
        pthread_mutex_unlock(nv_map_mutex);
        if (cfd < 0)
            goto nofd;
        msg[2] = cfd;
        fd = cfd;
        break;
    nofd:
        err = 1;
        goto out;
    }
    }
    m.op = op;
    m.size = size;
    err = nvrm_xfer(fd, 0xc3c80522, &m, m.data, size + 16, msg, size);
    if (err)
        goto out;
    err = m.status;
    if (err)
        goto out;
    switch (op) {
    case 4:
        c = nv_clidev_find(msg[0], msg[1]);
        if (!c) {
            err = 2;
            break;
        }
        if (nv_map_reg(c, (unsigned long long *)&msg[8], *(unsigned long long *)&msg[8], 0x10000, msg[2]))
            err = 1;
        break;
    case 12:
        c = nv_clidev_find(msg[0], msg[1]);
        if (!c) {
            err = 2;
            break;
        }
        if (nv_map_reg(c, (unsigned long long *)&msg[6], *(unsigned long long *)&msg[6], 0x1000, msg[2]))
            err = 1;
        break;
    case 6:
    case 13: {
        unsigned long long *dst;
        unsigned int addr;
        unsigned int limit;
        int handle;
        c = nv_clidev_find(msg[0], msg[1]);
        if (!c) {
            err = 3;
            break;
        }
        switch (msg[2]) {
        case 1:
            handle = msg[7];
            addr = msg[17];
            dst = (unsigned long long *)&msg[18];
            limit = msg[20];
            break;
        case 2:
            handle = msg[7];
            addr = msg[14];
            dst = (unsigned long long *)&msg[16];
            limit = msg[18];
            break;
        case 6:
        case 14:
            handle = msg[7];
            addr = msg[16];
            dst = (unsigned long long *)&msg[18];
            limit = msg[20];
            break;
        case 10:
            goto out;
        default:
            err = 2;
            goto out;
        }
        if (dst) {
            if (attr)
                cached = ((*attr >> 25) & 3) == 1;
            if (cached) {
                unsigned long long base = addr & ~0xfffULL;
                unsigned int pg = addr - base;
                pthread_mutex_lock(nv_map_mutex);
                nv_map *p = nv_map_region(c, &c->maps, 11, limit + 1, addr, 0, handle, 0);
                pthread_mutex_unlock(nv_map_mutex);
                if (!p) {
                    err = 5;
                    break;
                }
                *dst = p->start + pg;
            } else if (nv_map_fb(c, dst, addr, limit + 1, handle))
                err = 5;
        }
        break;
    }
    case 9:
    case 10:
    case 11: {
        int client;
        int dev;
        int handle;
        int f;
        int zero = 0;
        int kind = -1;
        int id;
        unsigned long long *dst;
        unsigned int len;
        unsigned long long off;
        nv_map *p;
        switch (op) {
        case 9:
            handle = msg[3];
            f = 0;
            dst = (unsigned long long *)&msg[4];
            client = msg[0];
            dev = msg[1];
            len = msg[7] + 1;
            kind = msg[2];
            break;
        case 10:
            handle = msg[2];
            f = msg[3];
            zero = 1;
            dst = (unsigned long long *)&msg[4];
            client = msg[0];
            dev = msg[1];
            len = msg[6] + 1;
            break;
        case 11:
            handle = msg[2];
            f = msg[3];
            zero = 1;
            dst = (unsigned long long *)&msg[6];
            client = msg[0];
            dev = msg[1];
            len = msg[5];
            break;
        default:
            err = 1;
            goto out;
        }
        off = *dst;
        c = nv_clidev_find(client, dev);
        if (!c) {
            err = 2;
            break;
        }
        if (op == 10 || op == 11 || (op == 9 && kind == 2)) {
            id = 0;
            if (op == 10)
                id = *(int *)dst;
            pthread_mutex_lock(nv_map_mutex);
            p = nv_map_region(c, &c->maps, 14, len, off, f, handle, id);
            pthread_mutex_unlock(nv_map_mutex);
            if (!p) {
                err = 1;
                break;
            }
            if (zero)
                memset((void *)p->start, 0, len);
            *dst = p->start;
        } else if (kind == 0) {
            if (nv_map_fb(c, dst, (unsigned int)off, len, handle))
                err = 1;
        } else if (kind == 1) {
            if (nv_map_reg(c, dst, (unsigned int)off, len, handle))
                err = 1;
        }
        break;
    }
    }
out:
    return err;
}
