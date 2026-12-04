/* asmtree-cflags: -O0 -fomit-frame-pointer */
/* asmtree-syms: _ZN7CPlayerC1Ei=0x08053798 _Znwj=0x08045c60 _ZdlPv=0x08045420 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Resume=0x082958a0 _Unwind_SjLj_Unregister=0x082952a0 */
struct dbg {
    char pad[0x38];
    int verbose;
};

#define DBG ((volatile struct dbg *)0x08380734)
#define DBG_TIME ((long *)0x083807c4)

#define TRACE(lvl, fmt, ...) \
    if (DBG->verbose > (lvl)) \
        printf(fmt, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), __VA_ARGS__); \
    else \
        DBG->verbose = DBG->verbose

struct CPlayer {
    CPlayer(int ok);
    virtual ~CPlayer();
    char d[120];
};

struct nv_list {
    int count;
    int serial;
    char pad[20 - 8];
    char mutex[8];
};

struct mutexattr {
    int d[8];
};

struct pos_info {
    int interval;
    char pad[20 - 4];
    int x20;
    int x24;
    char rest[64 - 28];
};

struct track_info {
    char pad[36];
    int x36;
    char rest[64 - 40];
};

struct track_tail {
    char pad[52];
    int x52;
    int x56;
};

struct nv_track {
    void *owner;
    struct nv_list *list;
    void *x8;
    char pad0[20 - 12];
    char mutex20[8];
    char gr_mutex[8];
    char mutex36[8];
    char bt_mutex[8];
    char cond52[8];
    char bt_cond[8];
    int x68;
    int copy_thread;
    int thread;
    char pad1[88 - 80];
    char io[100 - 88];
    unsigned state;
    char pad2[112 - 104];
    CPlayer *graph;
    char pad3[120 - 116];
    int id;
    struct pos_info pos;
    struct track_info a;
    char pad4[0xebc - 0xfc];
    struct track_tail tail;
};

extern const char fmt_s[] __asm__("s_0829819c");
extern const char src_file[] __asm__("s_082981d4");
extern const char msg_in[] __asm__("s_08299810");
extern const char msg_list_mutex[] __asm__("s_08299824");
extern const char msg_ready[] __asm__("s_08299830");
extern const char msg_destroy[] __asm__("s_08299860");
extern const char msg_failed[] __asm__("s_08299888");
extern const char msg_nvidia_mutex[] __asm__("s_082994ac");
extern char nvidia_mutex[] __asm__("d_082c41ec");

extern "C" {
long time(long *t);
char *ctime(const long *t);
int pthread_self(void);
int printf(const char *fmt, ...);
void *calloc(unsigned n, unsigned size);
void free(void *p);
int pthread_mutexattr_init(struct mutexattr *a);
int pthread_mutexattr_setrecursive(struct mutexattr *a, int r);
int pthread_mutex_init(void *m, struct mutexattr *a);
int pthread_mutex_destroy(void *m);
int pthread_cond_init(void *c, void *a);
int pthread_cond_destroy(void *c);
}
int nv_lock(void *m, const char *name, const char *file, int line) __asm__("FUN_08062710");
int nv_unlock(void *m, const char *name) __asm__("FUN_08062830");
int nv_io_register(void *io, int x) __asm__("FUN_0804c4fc");

struct nv_track *nvaudio_create(struct nv_list *list, void *owner, void *x) __asm__("FUN_080575f0");
int nvaudio_create_noop(void *a, void *b, void *c) __asm__("FUN_08057bb0");

struct nv_track *nvaudio_create(struct nv_list *list, void *owner, void *x)
{
    struct mutexattr attr;
    struct nv_track *t;

    TRACE(0, fmt_s, msg_in);
    pthread_mutexattr_init(&attr);
    pthread_mutexattr_setrecursive(&attr, 2);
    t = (struct nv_track *)calloc(1, sizeof(struct nv_track));
    if (t) {
        if (!(t->graph = new CPlayer((int)t))) {
            free(t);
            return 0;
        }
        nv_lock(nvidia_mutex, msg_nvidia_mutex, src_file, 1659);
        nv_unlock(nvidia_mutex, msg_nvidia_mutex);
        t->owner = owner;
        t->list = list;
        t->x8 = x;
        t->copy_thread = -1;
        t->thread = -1;
        t->x68 = -1;
        t->a.x36 = -1;
        t->pos.interval = 750;
        t->tail.x56 = 3;
        t->state = 32;
        t->tail.x52 = 3;
        t->pos.x24 = t->pos.x20 = 1000;
        if (!pthread_mutex_init(t->gr_mutex, &attr)) {
            if (!pthread_mutex_init(t->bt_mutex, 0)) {
                if (!pthread_mutex_init(t->mutex36, 0)) {
                    if (!pthread_mutex_init(t->mutex20, 0)) {
                        if (!pthread_cond_init(t->bt_cond, 0)) {
                            if (!pthread_cond_init(t->cond52, 0)) {
                                if (nv_io_register(t->io, 1) != -1) {
                                    nv_lock(list->mutex, msg_list_mutex, src_file, 1680);
                                    t->id = ++list->count;
                                    list->serial++;
                                    nv_unlock(list->mutex, msg_list_mutex);
                                    TRACE(0, fmt_s, msg_ready);
                                    return t;
                                }
                                pthread_cond_destroy(t->cond52);
                            }
                            pthread_cond_destroy(t->bt_cond);
                        }
                        pthread_mutex_destroy(t->mutex20);
                    }
                    pthread_mutex_destroy(t->mutex36);
                }
                pthread_mutex_destroy(t->bt_mutex);
            }
            TRACE(0, fmt_s, msg_destroy);
            pthread_mutex_destroy(t->gr_mutex);
        }
        delete t->graph;
        free(t);
    }
    TRACE(0, fmt_s, msg_failed);
    return 0;
}

int nvaudio_create_noop(void *a, void *b, void *c)
{
    return 0;
}
