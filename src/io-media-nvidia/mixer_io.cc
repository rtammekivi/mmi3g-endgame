/* asmtree-cflags: -O0 -fomit-frame-pointer */
struct io_node;

struct dbg {
    char pad[0x34];
    struct io_node *iolist;
    int verbose;
    int dsp_users;
    int dsp_busy;
};

#define DBG ((volatile struct dbg *)0x08380734)
#define NV ((struct dbg *)0x08380734)
#define DBG_TIME ((long *)0x08380798)

struct mixer_channel {
    const char *name;
    int x4;
    int x8;
    int xc;
    int x10;
};

struct mixer_io {
    int x0;
    int x4;
    int x8;
    unsigned flags;
    int x10;
    int enabled;
};

struct mixer_output {
    int id;
    int x4;
    struct mixer_channel *ch;
    struct mixer_output *next;
};

struct mixer {
    int x0;
    int x4;
    int x8;
    int xc;
    struct mixer_output *outputs;
};

struct io_node {
    struct mixer_io *io;
    struct io_node *next;
};

extern const char fmt_s[] __asm__("s_08296e94");
extern const char src_file[] __asm__("s_08296ed4");
extern const char msg_nvidia_mutex[] __asm__("s_0829728c");
extern const char msg_channel_found[] __asm__("s_082975a8");
extern const char msg_io_register[] __asm__("s_082975d4");
extern const char msg_iolist_alloc_failed[] __asm__("s_082975e4");
extern const char msg_io_register_end[] __asm__("s_08297618");
extern const char msg_io_enable[] __asm__("s_08297628");
extern const char msg_io_enable_end[] __asm__("s_08297638");
extern const char msg_io_disable[] __asm__("s_08297648");
extern const char msg_io_disable_end[] __asm__("s_08297658");
extern const char msg_io_deregister[] __asm__("s_08297668");
extern const char msg_io_deregister_end[] __asm__("s_0829767c");
extern const char msg_dsp_mutex[] __asm__("s_08296ebc");
extern const char msg_output_remove[] __asm__("s_08297690");
extern const char msg_output_remove_end[] __asm__("s_082976a4");
extern const char msg_output_add[] __asm__("s_082976b8");
extern const char str_mixer_prefix[] __asm__("s_082976c8");
extern const char msg_output_taken[] __asm__("s_082976d0");
extern const char msg_output_add_end[] __asm__("s_08297708");
extern const char msg_no_channel[] __asm__("s_08297718");
extern const char msg_d010[] __asm__("s_08297760");
extern struct mixer_channel mixer_channels[] __asm__("d_082c41f4");
extern char nvidia_mutex[] __asm__("d_082c41ec");
extern char dsp_mutex[] __asm__("d_08380778");
extern char dsp_cond[] __asm__("d_08380780");

extern "C" {
long time(long *t);
char *ctime(const long *t);
int pthread_self(void);
int printf(const char *fmt, ...);
void *malloc(unsigned n);
void free(void *p);
int pthread_cond_broadcast(void *c);
int *__get_errno_ptr(void) __attribute__((__const__));
}
int mutex_lock_dbg(void *m, const char *name, const char *file, int line) __asm__("FUN_0804f3c0");
int mutex_unlock_dbg(void *m, const char *name) __asm__("FUN_0804f4e0");
void mixer_dsp_gate_open(void) __asm__("FUN_0804a840");
void mixer_dsp_gate_close(void) __asm__("FUN_0804a978");
void nv_io_release_input(struct mixer_io *io) __asm__("FUN_0804f240");
void nv_mixer_update(void) __asm__("FUN_0804e950");
void nv_io_enable(struct mixer_io *io, int update) __asm__("FUN_0804c6f8");
void nv_io_disable(struct mixer_io *io, int update) __asm__("FUN_0804c878");
void nv_io_deregister(struct mixer_io *io) __asm__("FUN_0804ca04");

struct mixer_channel *mixer_find_channel(const char *name, struct mixer_channel *tab, int n) __asm__("FUN_0804c424");
int nv_io_register(struct mixer_io *io, int flag) __asm__("FUN_0804c4fc");

struct mixer_channel *mixer_find_channel(const char *name, struct mixer_channel *tab, int n)
{
    int i;

    for (i = n; i > 0;)
        if (__builtin_strcmp(name, tab[--i].name) == 0) {
            if (DBG->verbose > 0)
                printf(msg_channel_found, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), name);
            else
                DBG->verbose = DBG->verbose;
            return &tab[i];
        }
    *__get_errno_ptr() = 48;
    return 0;
}

int nv_io_register(struct mixer_io *io, int flag)
{
    struct io_node *n;

    if (DBG->verbose > 0)
        printf(fmt_s, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), msg_io_register);
    else
        DBG->verbose = DBG->verbose;
    mutex_lock_dbg(nvidia_mutex, msg_nvidia_mutex, src_file, 439);
    if (flag)
        io->flags |= 0x20;
    n = (struct io_node *)malloc(8);
    if (n == 0) {
        if (DBG->verbose > 0)
            printf(fmt_s, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), msg_iolist_alloc_failed);
        else
            DBG->verbose = DBG->verbose;
        mutex_unlock_dbg(nvidia_mutex, msg_nvidia_mutex);
        if (DBG->verbose > 0)
            printf(fmt_s, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), msg_io_register_end);
        else
            DBG->verbose = DBG->verbose;
        return -1;
    }
    nv_io_disable(io, 0);
    n->next = NV->iolist;
    n->io = io;
    NV->iolist = n;
    mutex_unlock_dbg(nvidia_mutex, msg_nvidia_mutex);
    if (DBG->verbose > 0)
        printf(fmt_s, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), msg_io_register_end);
    else
        DBG->verbose = DBG->verbose;
    return 0;
}

void nv_io_enable(struct mixer_io *io, int update)
{
    struct io_node *n;
    struct io_node **prev;

    if (DBG->verbose > 0)
        printf(fmt_s, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), msg_io_enable);
    else
        DBG->verbose = DBG->verbose;
    mixer_dsp_gate_open();
    mutex_lock_dbg(nvidia_mutex, msg_nvidia_mutex, src_file, 464);
    if (io->enabled == 0) {
        io->enabled = 1;
        prev = &NV->iolist;
        for (n = NV->iolist; n != 0; n = n->next) {
            if (n->io == io) {
                *prev = n->next;
                n->next = NV->iolist;
                NV->iolist = n;
                break;
            }
            prev = &n->next;
        }
    }
    if (update)
        nv_mixer_update();
    mutex_unlock_dbg(nvidia_mutex, msg_nvidia_mutex);
    mixer_dsp_gate_close();
    if (DBG->verbose > 0)
        printf(fmt_s, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), msg_io_enable_end);
    else
        DBG->verbose = DBG->verbose;
}

void nv_io_disable(struct mixer_io *io, int update)
{
    if (DBG->verbose > 0)
        printf(fmt_s, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), msg_io_disable);
    else
        DBG->verbose = DBG->verbose;
    mutex_lock_dbg(nvidia_mutex, msg_nvidia_mutex, src_file, 493);
    if (io->enabled)
        io->enabled = 0;
    if (update) {
        if (!(io->flags & 2))
            nv_mixer_update();
    } else {
        mutex_lock_dbg(dsp_mutex, msg_dsp_mutex, src_file, 501);
        if ((io->flags & 2) && --NV->dsp_users == 0 && DBG->dsp_busy)
            pthread_cond_broadcast(dsp_cond);
        mutex_unlock_dbg(dsp_mutex, msg_dsp_mutex);
    }
    mutex_unlock_dbg(nvidia_mutex, msg_nvidia_mutex);
    if (DBG->verbose > 0)
        printf(fmt_s, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), msg_io_disable_end);
    else
        DBG->verbose = DBG->verbose;
}

void nv_io_deregister(struct mixer_io *io)
{
    struct io_node *n;
    struct io_node **prev;

    if (DBG->verbose > 0)
        printf(fmt_s, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), msg_io_deregister);
    else
        DBG->verbose = DBG->verbose;
    mutex_lock_dbg(nvidia_mutex, msg_nvidia_mutex, src_file, 513);
    nv_io_release_input(io);
    prev = &NV->iolist;
    nv_io_disable(io, 1);
    for (n = NV->iolist; n != 0; n = n->next) {
        if (n->io == io) {
            *prev = n->next;
            free(n);
            break;
        }
        prev = &n->next;
    }
    mutex_unlock_dbg(nvidia_mutex, msg_nvidia_mutex);
    if (DBG->verbose > 0)
        printf(fmt_s, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), msg_io_deregister_end);
    else
        DBG->verbose = DBG->verbose;
}

void nv_output_remove(struct mixer *m, struct mixer_output *o) __asm__("FUN_0804cb68");
int nv_output_add(struct mixer *m, const char *name, struct mixer_output **out) __asm__("FUN_0804cca8");
void nv_route_init(void) __asm__("FUN_0804cfac");
void nv_print(const char *s, int x) __asm__("FUN_0804d010");

void nv_output_remove(struct mixer *m, struct mixer_output *o)
{
    struct mixer_output *cur;
    struct mixer_output **pp = &m->outputs;

    if (DBG->verbose > 0)
        printf(fmt_s, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), msg_output_remove);
    else
        DBG->verbose = DBG->verbose;
    mutex_lock_dbg(nvidia_mutex, msg_nvidia_mutex, src_file, 530);
    while ((cur = *pp) != 0) {
        if (cur == o) {
            *pp = cur->next;
            free(cur);
        } else
            pp = &cur->next;
    }
    mutex_unlock_dbg(nvidia_mutex, msg_nvidia_mutex);
    if (DBG->verbose > 0)
        printf(fmt_s, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), msg_output_remove_end);
    else
        DBG->verbose = DBG->verbose;
}

int nv_output_add(struct mixer *m, const char *name, struct mixer_output **out)
{
    struct mixer_channel *ch;
    struct mixer_output *cur;
    struct mixer_output *node;

    if (DBG->verbose > 0)
        printf(fmt_s, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), msg_output_add);
    else
        DBG->verbose = DBG->verbose;
    if (__builtin_strncmp(name, str_mixer_prefix, 6) == 0)
        name += 6;
    ch = mixer_find_channel(name, mixer_channels, 11);
    if (ch != 0) {
        mutex_lock_dbg(nvidia_mutex, msg_nvidia_mutex, src_file, 549);
        for (cur = m->outputs; cur != 0; cur = cur->next)
            if (cur->ch->x4 == ch->x4) {
                if (DBG->verbose > 0)
                    printf(fmt_s, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), msg_output_taken);
                else
                    DBG->verbose = DBG->verbose;
                mutex_unlock_dbg(nvidia_mutex, msg_nvidia_mutex);
                return -2;
            }
        node = (struct mixer_output *)malloc(16);
        if (node != 0) {
            if ((node->next = m->outputs) != 0)
                node->id = node->next->id + 1;
            else
                node->id = 1;
            node->ch = ch;
            node->x4 = 0;
            m->outputs = node;
            if (out)
                *out = node;
            mutex_unlock_dbg(nvidia_mutex, msg_nvidia_mutex);
            if (DBG->verbose > 0)
                printf(fmt_s, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), msg_output_add_end);
            else
                DBG->verbose = DBG->verbose;
            return node->id;
        }
        mutex_unlock_dbg(nvidia_mutex, msg_nvidia_mutex);
    }
    if (DBG->verbose > 0)
        printf(msg_no_channel, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), name);
    else
        DBG->verbose = DBG->verbose;
    if (DBG->verbose > 0)
        printf(fmt_s, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), msg_output_add_end);
    else
        DBG->verbose = DBG->verbose;
    return -1;
}

struct route {
    int id;
    int a;
    int b;
};

extern struct route nv_routes[5] __asm__("d_083806f8");
#define ROUTES nv_routes

void nv_route_init(void)
{
    ROUTES[0].id = 1;
    ROUTES[0].a = 0;
    ROUTES[0].b = 0;
    ROUTES[1].id = 2;
    ROUTES[1].a = 0;
    ROUTES[1].b = 0;
    ROUTES[2].id = 3;
    ROUTES[2].a = 0;
    ROUTES[2].b = 0;
    ROUTES[3].id = 4;
    ROUTES[3].a = 0;
    ROUTES[3].b = 0;
    ROUTES[4].id = 5;
    ROUTES[4].a = 0;
    ROUTES[4].b = 0;
}

void nv_print(const char *s, int x)
{
    printf(msg_d010, s);
}
