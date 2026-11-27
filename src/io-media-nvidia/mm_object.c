/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: strlen=0x08045d20 free=0x08045e64 memset=0x08045954 memcpy=0x0804524c pthread_mutex_init=0x08045d14 pthread_mutex_destroy=0x08045c3c iofunc_attr_init=0x080451a4 iofunc_open=0x08045d68 dispatch_create=0x08045b64 iofunc_func_init=0x08045c6c resmgr_attach=0x08045270 __get_errno_ptr=0x08045684 */
struct mm_class {
    unsigned short size;
};

struct mm_registry;

struct mm_object {
    void *x0;
    char pad[0x30 - 4];
    long long handle;
    char pad1[0x58 - 0x38];
    struct mm_registry *reg;
    unsigned index;
    unsigned namelen;
    char *name;
    void (*destroy)(struct mm_object *o);
    const struct mm_class *cls;
};

struct mm_locked {
    struct mm_object obj;
    char pad[0x78 - 0x70];
    char mutex[8];
};

struct mm_ops {
    void *x0;
    void *x4;
    void (*release)(void *h);
};

struct mm_owner {
    char pad[0x78];
    void *cur;
};

struct mm_handle {
    struct mm_locked obj;
    char pad[0xa0 - 0x80];
    struct mm_owner *owner;
    void *prev;
    void *h;
    const struct mm_ops *ops;
};

struct connect_funcs {
    unsigned nfuncs;
    void *open;
    void *unlink;
    void *rename;
    void *mknod;
    void *readlink;
    void *link;
    void *unblock;
    void *mount;
};

struct io_funcs {
    unsigned nfuncs;
    void *read;
    void *write;
    void *close_ocb;
    void *stat;
    void *notify;
    void *devctl;
    void *unblock;
    void *pathconf;
    void *lseek;
    void *chmod;
    void *chown;
    void *utime;
    void *openfd;
    void *fdinfo;
    void *rest[11];
};

struct mm_server {
    char pad[0x10];
    void *mount;
    char pad0[0x18 - 0x14];
    struct mm_object root;
    char pad1[0x90 - 0x88];
    struct mm_object *graphs;
    struct mm_object *ctrl_dir;
    struct mm_object *modules;
    struct connect_funcs connect;
    struct io_funcs io;
    char pad5[0x12c - 0x128];
    int id;
    void *dpp;
    struct mm_object *objects;
    char rattr[0x160 - 0x138];
    char *mountpoint;
    void *options;
    void *x168;
};

struct mod_funcs {
    int (*init)(void *m, void *args);
    void (*fini)(void);
};

struct mm_log {
    const char *module;
    const struct mod_funcs *funcs;
};

struct mod_args {
    void *x168;
    void *options;
};

struct mm_dll {
    struct mm_server *server;
    char pad[0x58 - 4];
    struct mm_registry *reg;
    char pad0[0x68 - 0x5c];
    void (*destroy)(struct mm_object *o);
    const struct mm_class *cls;
    struct mm_log *log;
    struct mm_object *next;
    struct mm_handle *handles;
};

struct ctrl_funcs {
    const char *name;
    void *(*init)(void *args);
};

struct ctrl_args {
    void *cfg;
    void *mutex;
    void *obj;
};

struct graph_ops {
    void *(*create)(void *cfg, void *mutex, void *obj);
    void (*destroy)(void *h);
};

struct graph_dll {
    void *module;
    void *x4;
    void *(*init)(void *args);
    void (*fini)(void *cfg);
    const struct graph_ops *ops;
};

struct graph_args {
    const struct graph_dll *funcs;
    void *options;
    void *cfg;
    void *x168;
};

struct graph_dir {
    char pad[0x78];
    struct mm_dll *owner;
    struct mm_handle *next;
    struct graph_dll *dll;
    void *cfg;
};

struct open_msg {
    char pad[0x18];
    unsigned mode;
};

struct graph_open {
    void *ctp;
    char info[0x50 - 4];
    struct graph_dir *dir;
    struct mm_handle *obj;
    const char *name;
};

struct mm_registry {
    char pad[0x28];
    long long count;
    char pad1[0x70 - 0x30];
    struct mm_object **table;
};

extern const char msg_mutex_init[] __asm__("s_082a03a4");
extern const struct mm_class ctrl_dir_class __asm__("d_082a03c8");
extern const char str_controls[] __asm__("s_082a03d0");
extern const struct mm_class ctrl_class __asm__("d_082a03dc");
extern const char msg_ctrl_init[] __asm__("s_082a03e4");
extern const char msg_ctrl_failed[] __asm__("s_082a0400");
extern const char msg_graph_destroy[] __asm__("s_082a0428");
extern const char msg_graph_destroyed[] __asm__("s_082a0450");
extern const struct mm_class graph_class __asm__("d_082a0470");
extern const char msg_graph_create[] __asm__("s_082a0478");
extern const char msg_graph_create_failed[] __asm__("s_082a0498");
extern const char msg_graph_created[] __asm__("s_082a04b8");
extern const char msg_graph_cleanup[] __asm__("s_082a04d4");
extern const char str_graphs[] __asm__("s_082a04ec");
extern const struct mm_class graph_dir_class __asm__("d_082a04f4");
extern const char str_graph_options[] __asm__("s_082a04fc");
extern const char str_graph[] __asm__("s_082a050c");
extern const char msg_graph_init[] __asm__("s_082a0514");
extern const char msg_graph_init_failed[] __asm__("s_082a052c");
extern const char msg_cleanup_done[] __asm__("s_082a0550");
extern const char msg_module_cleanup[] __asm__("s_082a0568");
extern const struct mm_class module_class __asm__("d_082a0580");
extern const char msg_module_init[] __asm__("s_082a0588");
extern const char msg_module_init_failed[] __asm__("s_082a05a4");
extern const char str_modules[] __asm__("s_082a05c8");
extern const char msg_modules_done[] __asm__("s_082a05d0");
extern const char msg_resmgr_failed[] __asm__("s_082a05e8");
extern char mm_mount[] __asm__("d_082c476c");
extern struct mm_log *module_table __asm__("d_08296554");
int io_open(void) __asm__("FUN_0807ce20");
int io_mknod(void) __asm__("FUN_0807d3e0");
int io_unlink(void) __asm__("FUN_0807d100");
int io_close_ocb(void) __asm__("FUN_0807d280");
int io_read(void) __asm__("FUN_0807af00");
int io_lseek(void) __asm__("FUN_0807b540");
int io_notify(void) __asm__("FUN_0807b4a0");
int io_unblock(void) __asm__("FUN_0807b2e0");
int io_devctl(void) __asm__("FUN_0807ab60");
int io_fdinfo(void) __asm__("FUN_0807d420");

unsigned strlen(const char *s);
void free(void *p);
void *memset(void *d, int c, unsigned n);
void *memcpy(void *d, const void *s, unsigned n);
int pthread_mutex_init(void *m, void *attr);
int pthread_mutex_destroy(void *m);
int iofunc_attr_init(void *attr, unsigned mode, void *dattr, void *info);
int iofunc_open(void *ctp, void *msg, void *attr, void *dattr, void *info);
void *dispatch_create(void);
void iofunc_func_init(unsigned nconnect, struct connect_funcs *connect, unsigned nio, struct io_funcs *io);
int resmgr_attach(void *dpp, void *attr, const char *path, int type, unsigned flags, const void *connect, const void *io, void *handle);
int *__get_errno_ptr(void);
void *xmalloc(unsigned n) __asm__("FUN_0807bb00");
void *xrealloc(void *p, unsigned n) __asm__("FUN_0807bb40");
void *node_add(void *n, const char *name, const char *attr, const char *value) __asm__("FUN_080783a0");
void *module_options(const char *name) __asm__("FUN_0807bd60");
void io_log(const char *module, int level, const char *fmt, ...) __asm__("FUN_0807c420");

void mm_object_free(struct mm_object *o) __asm__("FUN_08078440");
void mm_object_destroy(struct mm_object *o) __asm__("FUN_08078480");
struct mm_object *mm_object_create(struct mm_registry *r, const char *name, const struct mm_class *cls) __asm__("FUN_080784a0");
void mm_locked_destroy(struct mm_locked *o) __asm__("FUN_080785e0");
struct mm_locked *mm_locked_create(struct mm_registry *r, const char *name, const struct mm_class *cls) __asm__("FUN_08078620");
void mm_registry_destroy(struct mm_registry *r) __asm__("FUN_080786a0");
void mm_dir_attr_init(struct mm_object *o) __asm__("FUN_08078740");
struct mm_object *mm_dir_create(struct mm_registry *r, const char *name, const struct mm_class *cls) __asm__("FUN_08078780");
void mm_handle_destroy(struct mm_handle *o) __asm__("FUN_080787c0");
int ctrl_register(struct mm_dll *dll, const struct ctrl_funcs *funcs, void *cfg) __asm__("FUN_08078800");
void graph_instance_destroy(struct mm_handle *o) __asm__("FUN_08078900");
int graph_instance_create(struct graph_open *go, struct open_msg *msg) __asm__("FUN_08078980");
void graph_dir_destroy(struct graph_dir *d) __asm__("FUN_08078aa0");
int graph_register(struct mm_dll *dll, const struct graph_dll *funcs, void *cfg) __asm__("FUN_08078b00");
void mm_server_cleanup(struct mm_server *srv) __asm__("FUN_08078c20");
void module_destroy(struct mm_dll *m) __asm__("FUN_08078c80");
void module_unload(struct mm_dll *m) __asm__("FUN_08078ce0");
struct mm_dll *module_register(struct mm_server *srv, struct mm_log *info) __asm__("FUN_08078d40");
int mm_server_init(struct mm_server *srv) __asm__("FUN_08078e60");

void mm_object_free(struct mm_object *o)
{
    o->reg->table[o->index] = 0;
    o->destroy(o);
    free(o);
}

void mm_object_destroy(struct mm_object *o)
{
}

struct mm_object *mm_object_create(struct mm_registry *r, const char *name, const struct mm_class *cls)
{
    struct mm_object **slot;
    unsigned i;
    unsigned n;
    unsigned size;
    unsigned len;
    unsigned nlen;
    struct mm_object *o;

    slot = r->table;
    i = 0;
    while (i < r->count && *slot) {
        slot++;
        i++;
    }
    if (i == r->count) {
        n = i + 4 + (i >> 2);
        slot = xrealloc(r->table, n * sizeof(*slot));
        if (!slot)
            return 0;
        r->count = n;
        r->table = slot;
        slot += n;
        do
            *--slot = 0;
        while (--n != i);
    }
    size = cls->size;
    len = strlen(name);
    nlen = len + 1;
    o = xmalloc(nlen + size);
    if (o) {
        *slot = o;
        memset(o, 0, size);
        o->index = i;
        o->handle = (int)o;
        o->namelen = len;
        o->name = memcpy((char *)o + size, name, nlen);
        o->destroy = mm_object_destroy;
        o->reg = r;
        o->cls = cls;
    }
    return o;
}

void mm_locked_destroy(struct mm_locked *o)
{
    pthread_mutex_destroy(o->mutex);
    mm_object_destroy(&o->obj);
}

struct mm_locked *mm_locked_create(struct mm_registry *r, const char *name, const struct mm_class *cls)
{
    struct mm_locked *o;
    int err;

    o = (struct mm_locked *)mm_object_create(r, name, cls);
    if (o) {
        if ((err = pthread_mutex_init(o->mutex, 0)) == 0) {
            o->obj.destroy = (void (*)(struct mm_object *))mm_locked_destroy;
            return o;
        }
        io_log(0, 2, msg_mutex_init, err);
        mm_object_free(&o->obj);
    }
    return 0;
}

void mm_registry_destroy(struct mm_registry *r)
{
    int i;

    for (i = 0; i < r->count; i++)
        if (r->table[i])
            mm_object_free(r->table[i]);
    free(r->table);
    r->table = 0;
    r->count = 0;
    mm_object_destroy((struct mm_object *)r);
}

void mm_dir_attr_init(struct mm_object *o)
{
    iofunc_attr_init(o, 0x41ff, o->reg, 0);
}

struct mm_object *mm_dir_create(struct mm_registry *r, const char *name, const struct mm_class *cls)
{
    struct mm_object *o;

    o = mm_object_create(r, name, cls);
    if (o) {
        o->destroy = (void (*)(struct mm_object *))mm_registry_destroy;
        mm_dir_attr_init(o);
    }
    return o;
}

void mm_handle_destroy(struct mm_handle *o)
{
    const struct mm_ops *ops = o->ops;

    o->owner->cur = o->prev;
    ops->release(o->h);
    mm_locked_destroy(&o->obj);
}

int ctrl_register(struct mm_dll *dll, const struct ctrl_funcs *funcs, void *cfg)
{
    struct mm_server *srv;
    struct mm_object *dir;
    const char *name;
    struct mm_handle *o;
    struct ctrl_args a;
    void *h;

    srv = dll->server;
    if ((dir = srv->ctrl_dir) != 0 ||
        (dir = srv->ctrl_dir = mm_dir_create((struct mm_registry *)&srv->root, str_controls, &ctrl_dir_class)) != 0) {
        name = funcs->name;
        if ((o = (struct mm_handle *)mm_locked_create((struct mm_registry *)dir, name, &ctrl_class)) != 0) {
            iofunc_attr_init(o, 0x51ff, dir, 0);
            a.cfg = cfg;
            a.mutex = o->obj.mutex;
            a.obj = o;
            io_log(dll->log->module, 7, msg_ctrl_init, name);
            if ((h = funcs->init(&a)) != 0) {
                o->h = h;
                o->ops = (const struct mm_ops *)funcs;
                o->prev = dll->handles;
                dll->handles = o;
                o->owner = (struct mm_owner *)dll;
                o->obj.obj.destroy = (void (*)(struct mm_object *))mm_handle_destroy;
                return 0;
            }
            io_log(0, 1, msg_ctrl_failed, name);
            mm_object_free(&o->obj.obj);
        }
    }
    return -1;
}

void graph_instance_destroy(struct mm_handle *o)
{
    struct graph_dll *dll;

    dll = ((struct graph_dir *)o->obj.obj.reg)->dll;
    io_log(dll->module, 7, msg_graph_destroy, o->obj.obj.name);
    dll->ops->destroy(o->owner);
    io_log(dll->module, 6, msg_graph_destroyed, o->obj.obj.name);
    mm_locked_destroy(&o->obj);
}

int graph_instance_create(struct graph_open *go, struct open_msg *msg)
{
    struct graph_dir *dir;
    struct mm_handle *o;
    int r;
    struct graph_dll *dll;
    void *h;

    dir = go->dir;
    if ((o = (struct mm_handle *)mm_locked_create((struct mm_registry *)dir, go->name, &graph_class)) == 0)
        r = 12;
    else {
        msg->mode = (msg->mode & 0x1ff) | 0x5000;
        if ((r = iofunc_open(go->ctp, msg, o, dir, go->info)) == 0) {
            dll = dir->dll;
            io_log(dll->module, 7, msg_graph_create);
            if ((o->owner = h = dll->ops->create(dir->cfg, o->obj.mutex, o)) != 0) {
                io_log(dll->module, 6, msg_graph_created, o->obj.obj.name);
                o->obj.obj.destroy = (void (*)(struct mm_object *))graph_instance_destroy;
                go->obj = o;
                return 0;
            }
            io_log(dll->module, 2, msg_graph_create_failed);
            r = 5;
        }
        mm_object_free(&o->obj.obj);
    }
    return r;
}

void graph_dir_destroy(struct graph_dir *d)
{
    struct graph_dll *dll;

    dll = d->dll;
    d->owner->handles = d->next;
    mm_registry_destroy((struct mm_registry *)d);
    io_log(dll->module, 6, msg_graph_cleanup, ((struct mm_object *)d)->name);
    dll->fini(d->cfg);
}

int graph_register(struct mm_dll *dll, const struct graph_dll *funcs, void *cfg)
{
    struct mm_server *srv;
    struct mm_object *gdir;
    const char *name;
    struct graph_dir *d;
    struct graph_args a;
    void *h;

    srv = dll->server;
    if ((gdir = srv->graphs) != 0 ||
        (gdir = srv->graphs = mm_dir_create((struct mm_registry *)&srv->root, str_graphs, &ctrl_dir_class)) != 0) {
        name = funcs->module;
        if ((d = (struct graph_dir *)mm_dir_create((struct mm_registry *)gdir, name, &graph_dir_class)) != 0) {
            a.funcs = funcs;
            a.cfg = cfg;
            a.options = node_add(srv->options, str_graph_options, str_graph, name);
            a.x168 = srv->x168;
            io_log(dll->log->module, 7, msg_graph_init, name);
            if ((h = funcs->init(&a)) != 0) {
                d->owner = dll;
                d->next = dll->handles;
                dll->handles = (struct mm_handle *)d;
                d->cfg = h;
                d->dll = (struct graph_dll *)funcs;
                ((struct mm_object *)d)->destroy = (void (*)(struct mm_object *))graph_dir_destroy;
                return 0;
            }
            io_log(dll->log->module, 1, msg_graph_init_failed, name);
            mm_object_free((struct mm_object *)d);
        }
    }
    return -1;
}

void mm_server_cleanup(struct mm_server *srv)
{
    while (srv->objects)
        mm_object_free(srv->objects);
    io_log(0, 6, msg_cleanup_done);
}

void module_destroy(struct mm_dll *m)
{
    struct mm_dll *d = m;
    struct mm_handle *h;

    m->server->objects = m->next;
    while ((h = d->handles) != 0)
        mm_object_free((struct mm_object *)h);
    mm_object_destroy((struct mm_object *)m);
}

void module_unload(struct mm_dll *m)
{
    const struct mod_funcs *f;

    module_destroy(m);
    f = m->log->funcs;
    if (f->fini) {
        io_log(0, 6, msg_module_cleanup, m->log->module);
        f->fini();
    }
}

struct mm_dll *module_register(struct mm_server *srv, struct mm_log *info)
{
    struct mm_object *dir;
    struct mm_dll *m;
    const struct mod_funcs *f;
    struct mod_args a;

    dir = srv->modules;
    if ((m = (struct mm_dll *)mm_object_create((struct mm_registry *)dir, info->module, &module_class)) != 0) {
        iofunc_attr_init(m, 0x51ff, dir, 0);
        m->next = srv->objects;
        srv->objects = (struct mm_object *)m;
        m->log = info;
        f = info->funcs;
        if (f->init) {
            m->destroy = (void (*)(struct mm_object *))module_destroy;
            a.x168 = srv->x168;
            a.options = module_options(info->module);
            io_log(0, 7, msg_module_init, info->module);
            if (f->init(m, &a) != 0) {
                io_log(0, 1, msg_module_init_failed, info->module);
                mm_object_free((struct mm_object *)m);
                return 0;
            }
        }
        m->destroy = (void (*)(struct mm_object *))module_unload;
    }
    return m;
}

int mm_server_init(struct mm_server *srv)
{
    struct mm_log *m;
    int i;

    if ((srv->dpp = dispatch_create()) != 0) {
        iofunc_func_init(8, &srv->connect, 26, &srv->io);
        srv->connect.open = io_open;
        srv->connect.mknod = io_mknod;
        srv->connect.unlink = io_unlink;
        srv->io.close_ocb = io_close_ocb;
        srv->io.read = io_read;
        srv->io.lseek = io_lseek;
        srv->io.notify = io_notify;
        srv->io.unblock = io_unblock;
        srv->io.devctl = io_devctl;
        srv->io.fdinfo = io_fdinfo;
        srv->mount = mm_mount;
        srv->root.name = srv->mountpoint;
        if ((srv->id = resmgr_attach(srv->dpp, srv->rattr, srv->mountpoint, 0, 0x100, &srv->connect, &srv->io, srv)) >=
            0) {
            m = module_table;
            i = 0;
            srv->root.reg = 0;
            srv->root.namelen = strlen(srv->root.name);
            mm_dir_attr_init(&srv->root);
            srv->root.cls = &ctrl_dir_class;
            srv->root.x0 = srv;
            srv->root.handle = (int)&srv->root;
            if ((srv->modules = mm_dir_create((struct mm_registry *)&srv->root, str_modules, &ctrl_dir_class)) == 0)
                return -1;
            for (; m->funcs; m++, i++)
                ;
            while (--i >= 0)
                if (module_register(srv, --m) == 0)
                    return -1;
            io_log(0, 6, msg_modules_done);
            return 0;
        }
    }
    io_log(0, 1, msg_resmgr_failed, *__get_errno_ptr());
    return -1;
}
