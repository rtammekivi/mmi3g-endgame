#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <devctl.h>
#include <pthread.h>
#include <sys/mman.h>
#include "nvts.h"

struct extra_param {
    unsigned short subcmd;
    unsigned short size;
    unsigned short extra;
};

struct nv_region {
    unsigned phys;
    unsigned size;
    unsigned pad;
    unsigned vaddr;
};

struct nv_mmap {
    unsigned vaddr;
    unsigned end;
    unsigned type;
    unsigned size;
    int handle;
    unsigned flags;
    int x;
    struct nv_mmap *next;
};

struct nv_device {
    int refcount;
    struct nv_region reg;
    struct nv_region mem;
    char name[128];
    struct nv_mmap *maps;
};

struct nv_clidev {
    int handle;
    int x4;
    int fd;
    int osevent[20];
    int opencount;
    unsigned flags;
    struct nv_mmap *maps;
    struct nv_device *dev;
    struct nv_clidev *next;
};

struct nv_dsp_info {
    unsigned flags;
    unsigned x4;
    uint64_t x8;
    uint64_t x10;
    uint64_t reg_phys;
    uint64_t reg_size;
    uint64_t mem_phys;
    uint64_t mem_size;
};

struct nv_alloc_msg {
    unsigned type;
    unsigned size;
    unsigned status;
    unsigned pad;
    unsigned char data[0x3b8];
};

struct nv_free_msg {
    unsigned type;
    unsigned status;
    unsigned char data[0x3b4];
};

struct nv_query_msg {
    unsigned handle;
    unsigned x;
    unsigned subcmd;
    unsigned status;
    unsigned char data[0x3b4];
};

struct nv_init_msg {
    unsigned handle;
    unsigned x;
    unsigned status;
    unsigned char data[0x3b4];
};

union nv_write_msg {
    struct {
        unsigned char data[0x2000];
        unsigned addr;
        unsigned len;
    } w;
    unsigned timeout;
};

static struct extra_param ExtraParamSizeFree[] = {
    { 13, 16, 0 },
    { 0xffff, 12, 0 },
    { 0, 0, 0 },
};

static struct extra_param ExtraParamSizeQuery[] = {
    { 14, 32, 0 },
    { 1, 136, 0 },
    { 2, 8, 0 },
    { 15, 24, 0 },
    { 17, 28, 0 },
    { 18, 12, 0 },
    { 0, 0, 0 },
};

static struct extra_param ExtraParamSizeProgram[] = {
    { 4, 28, 0 },
    { 14, 4104, 0 },
    { 0, 0, 0 },
};

static inline unsigned getExtraParamSize(const char *name, unsigned subcmd, struct extra_param *table, unsigned *extra)
{
    struct extra_param *p;

    for (p = table; p->subcmd != 0; p++) {
        if (p->subcmd == subcmd || p->subcmd == 0xffff) {
            if (extra)
                *extra = p->extra ? p->extra - p->size : 0;
            return p->size;
        }
    }
    fprintf(stderr, "NVTS: %s: no matching _%s subcmd for %d\n", __func__, name, subcmd);
    if (extra)
        *extra = 0;
    return 0;
}

static pthread_mutex_t nvTsApiUnixLock = PTHREAD_MUTEX_INITIALIZER;
static struct nv_clidev *nv_clidev_mappings = NULL;
static int ctl_fd = -1;
static int done_fd = -1;
static struct nv_device nv_device_mappings[1];
static struct nv_dsp_info dsp_info;

static int init_api_layer(void)
{
    struct nv_dsp_info *info;
    const char *ctl_name = "/dev/nvdsprm0";
    const char *done_name = "/dev/shmem/nvdsprm.finished";
    int ret;
    int i;

    done_fd = open(done_name, O_RDWR);
    if (done_fd < 0) {
        if (errno == ENOENT) {
            fprintf(stderr, "NVTS: tsrm initialization not complete yet, waiting for file '%s'\n", done_name);
            for (i = 0; i < 100 && done_fd < 0; i++) {
                delay(10);
                done_fd = open(done_name, O_RDWR);
            }
        }
        if (done_fd < 0)
            goto fail;
    }
    ctl_fd = open(ctl_name, O_RDWR);
    if (ctl_fd < 0)
        goto fail;
    info = &dsp_info;
    ret = devctl(ctl_fd, __DIOTF(_DCMD_MISC, 10, struct nv_dsp_info), &dsp_info, sizeof(dsp_info), NULL) >= 0 ? 1 : -1;
    if (ret < 0)
        goto fail;
    return 1;
fail:
    return 0;
}

static struct nv_clidev *find_clidev(int handle, int x)
{
    struct nv_clidev *p;

    for (p = nv_clidev_mappings; p; p = p->next) {
        if (p->handle == handle && (!x || p->x4 == x))
            return p;
    }
    return NULL;
}

static struct nv_clidev *find_clidev_by_fd(int fd)
{
    struct nv_clidev *p;

    for (p = nv_clidev_mappings; p; p = p->next) {
        if (p->fd == fd)
            return p;
    }
    return NULL;
}

static struct nv_clidev *allocate_clidev(int handle, int x)
{
    struct nv_clidev *c;
    int i;

    pthread_mutex_lock(&nvTsApiUnixLock);
    c = malloc(sizeof(*c));
    if (!c) {
        pthread_mutex_unlock(&nvTsApiUnixLock);
        return NULL;
    }
    memset(c, 0, sizeof(*c));
    c->fd = -1;
    for (i = 0; i < 20; i++)
        c->osevent[i] = -1;
    c->handle = handle;
    c->x4 = x;
    c->next = nv_clidev_mappings;
    nv_clidev_mappings = c;
    pthread_mutex_unlock(&nvTsApiUnixLock);
    return c;
}

static struct nv_device *find_device_mapping(void)
{
    return nv_device_mappings;
}

static struct nv_mmap *find_mmap_by_handle(struct nv_clidev *c, int handle)
{
    struct nv_mmap *m;

    for (m = c->maps; m; m = m->next) {
        if (m->handle == handle)
            break;
    }
    return m;
}

static struct nv_mmap *remember_mmap(struct nv_clidev *c, struct nv_mmap **list, unsigned type, unsigned vaddr,
                                     unsigned size, unsigned flags, int handle, int x)
{
    struct nv_mmap *m;

    if (handle && find_mmap_by_handle(c, handle))
        return NULL;
    m = malloc(sizeof(*m));
    if (m) {
        m->vaddr = vaddr;
        m->end = vaddr + size;
        m->type = type;
        m->size = size;
        m->handle = handle;
        m->flags = flags;
        m->x = x;
        m->next = *list;
        *list = m;
    }
    return m;
}

static void *mmap_xxx(int fd, unsigned type, unsigned off, unsigned size, unsigned flags, int id)
{
    void *addr = MAP_FAILED;

    switch (type) {
    case 12:
    case 13: {
        struct nv_clidev *c;
        struct nv_region *r = NULL;

        c = find_clidev_by_fd(fd);
        if (!c)
            break;
        switch (type) {
        case 13:
            r = &c->dev->mem;
            break;
        case 12:
            r = &c->dev->reg;
            break;
        }
        addr = mmap_device_memory(NULL, size, PROT_READ | PROT_WRITE | PROT_NOCACHE, MAP_SHARED | MAP_NOSYNCFILE,
                                  r->phys + off);
        break;
    }
    case 14: {
        char *name;
        int shm;
        int prot;

        name = malloc(32);
        sprintf(name, "/dev/tsshmem/NVshm-%04X", id);
        shm = shm_open(name, O_RDWR, 0777);
        if (shm >= 0) {
            prot = PROT_READ | PROT_WRITE;
            switch ((flags >> 12) & 15) {
            case 0:
            case 2:
                prot |= PROT_NOCACHE;
            }
            addr = mmap(NULL, size, prot, MAP_SHARED, shm, 0);
            close(shm);
        }
        shm_unlink(name);
        free(name);
        break;
    }
    }
    return addr;
}

static struct nv_mmap *mmap_memory(struct nv_clidev *c, struct nv_mmap **list, unsigned type, unsigned off,
                                   unsigned size, unsigned flags, int handle, int id)
{
    unsigned base;
    unsigned delta;
    unsigned len;
    void *addr;

    base = off & ~0xfff;
    delta = off - base;
    len = size;
    len += delta;
    len += 0xfff;
    len &= ~0xfff;
    addr = mmap_xxx(c->fd, type, base, len, flags, id);
    if (addr != MAP_FAILED) {
        if (handle && (c->flags & 2))
            msync(addr, len, MS_INVALIDATE);
        return remember_mmap(c, list, type, (unsigned)addr, len, 0, handle, id);
    }
    return NULL;
}

static void munmap_memory(struct nv_mmap *m)
{
    int ret;

    if (m->vaddr) {
        if (!(m->flags & 1))
            ret = munmap((void *)m->vaddr, m->size);
        m->vaddr = 0;
        m->end = 0;
        m->size = -1;
    }
}

static void destroy_mmap(struct nv_mmap **list, struct nv_mmap *m)
{
    struct nv_mmap *p;
    struct nv_mmap *prev = NULL;
    struct nv_mmap *cur;

    p = *list;
    while (p) {
        cur = p;
        p = p->next;
        if (cur == m) {
            munmap_memory(m);
            if (!prev)
                *list = p;
            else
                prev->next = p;
            free(m);
            break;
        }
        prev = cur;
    }
}

static void free_all_mmap_memory(struct nv_mmap **list)
{
    struct nv_mmap *p;
    struct nv_mmap *next;

    p = *list;
    while (p) {
        munmap_memory(p);
        next = p->next;
        free(p);
        p = next;
    }
    *list = NULL;
}

static int fixup_mem_address(struct nv_clidev *c, unsigned *out, unsigned addr, unsigned size, int handle)
{
    struct nv_mmap *m;
    unsigned base;
    unsigned delta;
    unsigned len;
    unsigned va;

    if (addr + size > c->dev->mem.size)
        return 1;
    base = addr & ~0xfff;
    delta = addr - base;
    len = size;
    len += delta;
    len += 0xfff;
    len &= ~0xfff;
    if (c->dev->mem.vaddr) {
        va = c->dev->mem.vaddr + addr;
        pthread_mutex_lock(&nvTsApiUnixLock);
        m = remember_mmap(c, &c->maps, 13, va, len, 1, handle, 0);
        pthread_mutex_unlock(&nvTsApiUnixLock);
    } else {
        pthread_mutex_lock(&nvTsApiUnixLock);
        m = mmap_memory(c, &c->maps, 13, base, len, 0, handle, 0);
        pthread_mutex_unlock(&nvTsApiUnixLock);
        if (!m)
            return 1;
        va = m->vaddr + delta;
    }
    *out = va;
    return 0;
}

static int fixup_reg_address(struct nv_clidev *c, unsigned *out, unsigned addr, unsigned size, int handle)
{
    struct nv_mmap *m;
    unsigned base;
    unsigned delta;
    unsigned len;
    unsigned va;

    if (addr + size > c->dev->reg.size)
        return 1;
    base = addr & ~0xfff;
    delta = addr - base;
    len = size;
    len += delta;
    len += 0xfff;
    len &= ~0xfff;
    if (c->dev->reg.vaddr) {
        va = c->dev->reg.vaddr + addr;
        pthread_mutex_lock(&nvTsApiUnixLock);
        m = remember_mmap(c, &c->maps, 12, va, len, 1, handle, 0);
        pthread_mutex_unlock(&nvTsApiUnixLock);
    } else {
        pthread_mutex_lock(&nvTsApiUnixLock);
        m = mmap_memory(c, &c->maps, 12, base, len, 0, handle, 0);
        pthread_mutex_unlock(&nvTsApiUnixLock);
        if (!m)
            return 1;
        va = m->vaddr + delta;
    }
    *out = va;
    return 0;
}

static int open_actual_device(struct nv_clidev *c)
{
    int fd;
    int n;

    if (c->opencount > 21)
        return -1;
    if (c->dev->name[0] == 0) {
        n = snprintf(c->dev->name, sizeof(c->dev->name), "/dev/nvdsprm%d", 0);
        if (n < 0)
            return -1;
    }
    fd = open(c->dev->name, O_RDWR);
    if (fd < 0) {
        if (errno == EACCES)
            exit(-1);
        return -1;
    }
    c->opencount++;
    return fd;
}

static int close_actual_device(struct nv_clidev *c, int fd)
{
    if (c->fd != fd)
        return -1;
    free_all_mmap_memory(&c->maps);
    if (c->dev && c->dev->refcount) {
        c->dev->refcount--;
        if (c->dev->refcount == 0) {
            free_all_mmap_memory(&c->dev->maps);
            if (c->dev)
                memset(c->dev, 0, sizeof(*c->dev));
        }
    }
    close(c->fd);
    c->opencount--;
    return 0;
}

static int map_actual_device(struct nv_clidev *c)
{
    struct nv_mmap *m;
    int ret = 0;

    pthread_mutex_lock(&nvTsApiUnixLock);
    if (!c->dev->mem.vaddr) {
        m = mmap_memory(c, &c->dev->maps, 13, 0, c->dev->mem.size, 0, 0, 0);
        if (!m) {
            ret = 1;
            goto out;
        }
        c->dev->mem.vaddr = m->vaddr;
    }
    if (!c->dev->reg.vaddr) {
        m = mmap_memory(c, &c->dev->maps, 12, 0, c->dev->reg.size, 0, 0, 0);
        if (!m) {
            ret = 1;
            goto out;
        }
        c->dev->reg.vaddr = m->vaddr;
    }
    c->dev->refcount++;
out:
    pthread_mutex_unlock(&nvTsApiUnixLock);
    return 0;
}

static int *find_osevent_by_fd(struct nv_clidev *c, int fd)
{
    int i;

    if (fd < 0)
        goto out;
    for (i = 0; i < 20; i++) {
        if (c->osevent[i] == fd)
            return &c->osevent[i];
    }
out:
    return NULL;
}

static int save_osevent_fd(struct nv_clidev *c, int fd)
{
    int i;

    for (i = 0; i < 20; i++) {
        if (c->osevent[i] < 0) {
            c->osevent[i] = fd;
            return 0;
        }
    }
    return -1;
}

static void free_osevent_fd(struct nv_clidev *c, int fd)
{
    int i;

    for (i = 0; i < 20; i++) {
        if (c->osevent[i] < 0)
            continue;
        if (fd > 0 && c->osevent[i] != fd)
            continue;
        close(c->osevent[i]);
        c->osevent[i] = -1;
        c->opencount--;
    }
}

static void free_clidev(struct nv_clidev *c)
{
    struct nv_clidev *p;
    struct nv_clidev *cur;
    struct nv_clidev *prev = NULL;

    p = nv_clidev_mappings;
    while (p) {
        cur = p;
        p = p->next;
        if (c == cur) {
            free_all_mmap_memory(&c->maps);
            close_actual_device(c, c->fd);
            if (!prev)
                nv_clidev_mappings = p;
            else
                prev->next = p;
            if (c)
                memset(c, 0, sizeof(*c));
            free(c);
            break;
        }
        prev = cur;
    }
}

static int firstcall = 1;

static void free_client(int handle)
{
    struct nv_clidev *p;
    struct nv_clidev *c;

    pthread_mutex_lock(&nvTsApiUnixLock);
    p = nv_clidev_mappings;
    while (p) {
        c = p;
        p = c->next;
        if (c->handle == handle) {
            free_osevent_fd(c, -1);
            free_clidev(c);
        }
    }
    firstcall = 1;
    pthread_mutex_unlock(&nvTsApiUnixLock);
}

static NvError issue_api_cmd_qnx(int fd, int dcmd, unsigned size, void *msg, void *data, unsigned in, unsigned out,
                             void *user)
{
    unsigned total;

    total = in + out + ((char *)data - (char *)msg);
    if (in)
        memcpy(data, user, in);
    if (devctl(fd, dcmd, msg, total, NULL) < 0)
        return 1;
    if (in)
        memcpy(user, data, in);
    return 0;
}

NvError NvTSAlloc(unsigned type, void *param, unsigned size)
{
    struct nv_alloc_msg msg;
    struct nv_clidev *c;
    NvError err = 0;
    int fd;
    unsigned extra = 0;

    pthread_mutex_lock(&nvTsApiUnixLock);
    if (firstcall) {
        if (!init_api_layer()) {
            pthread_mutex_unlock(&nvTsApiUnixLock);
            err = 1;
            goto out;
        }
        firstcall = 0;
    }
    pthread_mutex_unlock(&nvTsApiUnixLock);
    if (size > sizeof(msg.data))
        return 5;
    fd = ctl_fd;
    switch (type) {
    case 2: {
        struct nv_client_param *p;

        p = param;
        c = find_clidev(p->handle, p->x);
        if (c) {
            err = 3;
            goto fail;
        }
        c = allocate_clidev(p->handle, p->x);
        if (!c) {
            err = 5;
            goto fail;
        }
        c->dev = find_device_mapping();
        if (!c->dev) {
            err = 5;
            goto fail;
        }
        c->fd = open_actual_device(c);
        if (c->fd < 0) {
            err = 1;
            goto fail;
        }
        c->dev->reg.phys = dsp_info.reg_phys;
        c->dev->reg.size = dsp_info.reg_size;
        c->dev->mem.phys = dsp_info.mem_phys;
        c->dev->mem.size = dsp_info.mem_size;
        c->flags = dsp_info.flags;
        if ((err = map_actual_device(c)) != 0)
            goto fail;
        break;
    fail:
        if (c) {
            pthread_mutex_lock(&nvTsApiUnixLock);
            free_clidev(c);
            pthread_mutex_unlock(&nvTsApiUnixLock);
        }
        goto out;
    }
    case 6: {
        struct nv_client_param *p;
        int ofd;

        p = param;
        c = find_clidev(p->handle, p->x);
        if (!c) {
            err = 2;
            goto out;
        }
        ofd = open_actual_device(c);
        if (ofd >= 0) {
            pthread_mutex_lock(&nvTsApiUnixLock);
            if (save_osevent_fd(c, ofd) != 0) {
                close(ofd);
                ofd = -1;
            }
            pthread_mutex_unlock(&nvTsApiUnixLock);
        }
        if (ofd < 0) {
            err = 1;
            goto out;
        }
        p->fd = ofd;
        fd = ofd;
        break;
    }
    }
    msg.type = type;
    msg.size = size;
    err = issue_api_cmd_qnx(fd, __DIOTF(_DCMD_MISC, 0x22, struct nv_alloc_msg), type, &msg, msg.data, size, extra,
                            param);
    if (!err)
        err = msg.status;
    if (err)
        goto out;
    switch (type) {
    case 4: {
        struct nv_map_param *p;

        p = param;
        c = find_clidev(p->handle, p->x);
        if (!c) {
            err = 2;
            goto out;
        }
        if (fixup_mem_address(c, &p->addr0, p->addr0, 4, p->id)) {
            err = 1;
            break;
        }
        if (fixup_mem_address(c, &p->addr1, p->addr1, 4, p->id))
            err = 1;
        break;
    }
    case 3:
    case 7: {
        unsigned handle;
        unsigned x;
        unsigned len;
        unsigned id;
        unsigned flags;
        unsigned *paddr;
        unsigned addr;
        int clear = 0;
        int kind = -1;

        switch (type) {
        case 3: {
            struct nv_shm_param *p;

            p = param;
            handle = p->handle;
            x = p->x;
            len = p->last + 1;
            id = p->id;
            flags = p->flags;
            paddr = &p->addr;
            clear = 1;
            break;
        }
        case 7: {
            struct nv_mem_param *p;

            p = param;
            handle = p->handle;
            x = p->x;
            len = p->last + 1;
            id = p->id;
            flags = 0;
            paddr = &p->addr;
            clear = 0;
            kind = p->kind;
            break;
        }
        default:
            err = 1;
            goto out;
        }
        addr = *paddr;
        c = find_clidev(handle, x);
        if (!c) {
            err = 2;
            goto out;
        }
        if (type == 3) {
            struct nv_mmap *m;
            int shm = 0;

            shm = *paddr;
            pthread_mutex_lock(&nvTsApiUnixLock);
            m = mmap_memory(c, &c->maps, 14, addr, len, flags, id, shm);
            pthread_mutex_unlock(&nvTsApiUnixLock);
            if (!m) {
                err = 1;
                goto out;
            }
            if (clear)
                memset((void *)m->vaddr, 0, len);
            *paddr = m->vaddr;
        } else {
            switch (kind) {
            case 0:
                if (fixup_mem_address(c, paddr, addr, len, id))
                    err = 1;
                break;
            case 1:
                if (fixup_reg_address(c, paddr, addr, len, id))
                    err = 1;
                break;
            }
        }
        break;
    }
    }
out:
    return err;
}

NvError NvTSFree(unsigned type, void *param)
{
    struct nv_free_msg msg;
    unsigned size;
    unsigned extra;
    struct nv_client_param *p;
    struct nv_clidev *c;
    struct nv_mmap *m;
    NvError err = 0;
    int fd;

    p = param;
    fd = ctl_fd;
    size = getExtraParamSize("FREE", type, ExtraParamSizeFree, &extra);
    if (size > sizeof(msg.data))
        return 5;
    switch (type) {
    case 9:
    case 14:
        if ((c = find_clidev(p->handle, p->x)) != NULL) {
            pthread_mutex_lock(&nvTsApiUnixLock);
            if ((m = find_mmap_by_handle(c, p->fd)) != NULL)
                destroy_mmap(&c->maps, m);
            else
                err = 2;
            pthread_mutex_unlock(&nvTsApiUnixLock);
        } else
            err = 2;
        break;
    case 13: {
        struct nv_client_param *q;
        int ofd;
        int i;

        q = param;
        ofd = q->fd;
        c = find_clidev(q->handle, q->x);
        if (c) {
            pthread_mutex_lock(&nvTsApiUnixLock);
            for (i = 0; i < 20; i++) {
                if (c->osevent[i] == ofd)
                    break;
            }
            if (i == 20)
                err = 2;
            else
                fd = ofd;
            pthread_mutex_unlock(&nvTsApiUnixLock);
        } else
            err = 2;
        break;
    }
    }
    if (err)
        goto out;
    msg.type = type;
    err = issue_api_cmd_qnx(fd, __DIOTF(_DCMD_MISC, 0x23, struct nv_free_msg), type, &msg, msg.data, size, extra,
                            param);
    if (!err)
        err = msg.status;
    if (err)
        goto out;
    switch (msg.type) {
    case 1:
        free_client(p->handle);
        break;
    case 2:
        if ((c = find_clidev(p->handle, p->x)) != NULL) {
            pthread_mutex_lock(&nvTsApiUnixLock);
            free_clidev(c);
            pthread_mutex_unlock(&nvTsApiUnixLock);
        }
        break;
    case 4:
        if ((c = find_clidev(p->handle, p->x)) != NULL) {
            pthread_mutex_lock(&nvTsApiUnixLock);
            if ((m = find_mmap_by_handle(c, p->fd)) != NULL)
                destroy_mmap(&c->maps, m);
            pthread_mutex_unlock(&nvTsApiUnixLock);
        }
        break;
    case 13: {
        struct nv_client_param *q;
        int ofd;

        q = param;
        ofd = q->fd;
        for (c = nv_clidev_mappings; c; c = c->next) {
            if (find_osevent_by_fd(c, ofd))
                free_osevent_fd(c, ofd);
        }
        break;
    }
    }
out:
    return err;
}

NvError NvTSQuery(unsigned handle, unsigned x, unsigned subcmd, void *user)
{
    struct nv_query_msg msg;
    unsigned size;
    unsigned extra;
    struct nv_clidev *c;
    NvError r;

    msg.handle = handle;
    msg.x = x;
    msg.subcmd = subcmd;
    size = getExtraParamSize("QUERY", subcmd, ExtraParamSizeQuery, &extra);
    if (size > sizeof(msg.data))
        return 5;
    c = find_clidev(handle, x);
    if (!c)
        return 2;
    r = issue_api_cmd_qnx(c->fd, __DIOTF(_DCMD_MISC, 0x24, struct nv_query_msg), subcmd, &msg, msg.data, size, extra,
                          user);
    if (!r)
        r = msg.status;
    return r;
}

NvError NvTSProgram(unsigned handle, unsigned x, unsigned subcmd, void *user)
{
    struct nv_query_msg msg;
    unsigned size;
    unsigned extra;
    struct nv_clidev *c;
    NvError r;

    msg.handle = handle;
    msg.x = x;
    msg.subcmd = subcmd;
    size = getExtraParamSize("PROGRAM", subcmd, ExtraParamSizeProgram, &extra);
    if (size > sizeof(msg.data))
        return 5;
    c = find_clidev(handle, x);
    if (!c)
        return 2;
    r = issue_api_cmd_qnx(c->fd, __DIOTF(_DCMD_MISC, 0x25, struct nv_query_msg), subcmd, &msg, msg.data, size, extra,
                          user);
    if (!r)
        r = msg.status;
    return r;
}

NvError NvTSInit(unsigned handle, unsigned x)
{
    struct nv_init_msg msg;
    unsigned in = 0;
    unsigned out = 0;
    struct nv_clidev *c;
    NvError r;

    msg.handle = handle;
    msg.x = x;
    c = find_clidev(handle, x);
    if (!c)
        return 2;
    r = issue_api_cmd_qnx(c->fd, __DIOTF(_DCMD_MISC, 0x21, struct nv_init_msg), 0, &msg, msg.data, in, out, NULL);
    if (!r)
        r = msg.status;
    return r;
}

int nvTsWrite(int fd, void *buf, unsigned dest, unsigned len)
{
    unsigned i;
    union nv_write_msg msg;
    int ret = 0;

    msg.w.addr = dest;
    msg.w.len = sizeof(msg.w.data);
    for (i = 0; i < len >> 13; i++) {
        memcpy(msg.w.data, (char *)buf + i * sizeof(msg.w.data), msg.w.len);
        if (devctl(fd, __DIOT(_DCMD_ALL, 5, union nv_write_msg), &msg, sizeof(msg), NULL) == -1) {
            ret = 1;
            break;
        }
        msg.w.addr += msg.w.len;
    }
    if (ret == 0 && (len & 0x1fff)) {
        msg.w.len = len & 0x1fff;
        memcpy(msg.w.data, (char *)buf + i * sizeof(msg.w.data), msg.w.len);
        if (devctl(fd, __DIOT(_DCMD_ALL, 5, union nv_write_msg), &msg, sizeof(msg), NULL) == -1)
            ret = 1;
    }
    return ret;
}

int nvTsTestDevCtl(int fd, void *buf, unsigned dest, unsigned len)
{
    union nv_write_msg msg;
    int ret = 0;

    msg.w.addr = dest;
    if (len > sizeof(msg.w.data))
        len = sizeof(msg.w.data);
    msg.w.len = len;
    memcpy(msg.w.data, buf, msg.w.len);
    if (devctl(fd, __DIOT(_DCMD_ALL, 7, union nv_write_msg), &msg, sizeof(msg), NULL) == -1)
        ret = 1;
    return ret;
}

static unsigned char code[] = {
#include "dspcode.inc"
};

NvError NvTSTest(unsigned handle, unsigned x)
{
    struct nv_clidev *c;
    NvError r;
    unsigned off = 0;
    unsigned i = 0;
    unsigned dest;
    unsigned len;

    r = NvTSInit(handle, x);
    if (r)
        return 1;
    c = find_clidev(handle, x);
    if (!c)
        return 2;
    dest = code[off] << 24 | code[off + 1] << 16 | code[off + 2] << 8 | code[off + 3];
    off += 4;
    len = code[off] << 24 | code[off + 1] << 16 | code[off + 2] << 8 | code[off + 3];
    off += 4;
    for (i = 0; i < 20; i++)
        ;
    if (nvTsTestDevCtl(c->fd, code + off, dest, 20) == 1)
        return 1;
    return 0;
}

NvError NvTSBootDsp(unsigned handle, unsigned x)
{
    union nv_write_msg msg;
    struct nv_clidev *c;
    NvError r;

    r = NvTSInit(handle, x);
    if (r)
        return 1;
    c = find_clidev(handle, x);
    if (!c)
        return 2;
    msg.timeout = 1000000;
    if (devctl(c->fd, __DIOT(_DCMD_ALL, 1, union nv_write_msg), &msg, sizeof(msg), NULL) == -1)
        return 1;
    return 0;
}

NvError NvTSMsg(unsigned handle, unsigned x, unsigned dir, void *param)
{
    struct nv_msg_param *p;
    unsigned dcmd;
    union nv_write_msg msg;
    int fd = -1;

    p = param;
    fd = p->fd;
    switch (dir) {
    case 1:
        dcmd = __DIOT(_DCMD_ALL, 3, union nv_write_msg);
        memcpy(&msg, p->data, sizeof(p->data));
        break;
    case 2:
        dcmd = __DIOTF(_DCMD_ALL, 4, union nv_write_msg);
        break;
    default:
        return 1;
    }
    if (devctl(fd, dcmd, &msg, 64, NULL) == -1)
        return 1;
    if (dir == 2)
        memcpy(p->data, &msg, sizeof(p->data));
    return 0;
}

NvError NvTSUnblockOSEvent(unsigned handle, unsigned x, int fd)
{
    unsigned dcmd;
    union nv_write_msg msg;
    int ofd = -1;

    ofd = fd;
    dcmd = __DIOT(_DCMD_ALL, 8, union nv_write_msg);
    if (devctl(ofd, dcmd, &msg, sizeof(msg), NULL) == -1)
        return 1;
    return 0;
}
