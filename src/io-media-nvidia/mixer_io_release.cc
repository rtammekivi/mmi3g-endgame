/* asmtree-cflags: -O0 -fomit-frame-pointer */
struct dbg {
    char pad[0x38];
    int verbose;
};

#define DBG ((volatile struct dbg *)0x08380734)
#define DBG_TIME ((long *)0x08380798)

struct phys_input {
    char pad[0xe];
    unsigned short flags;
};

struct mixer_io {
    int x0;
    int x4;
    struct phys_input *in;
    unsigned flags;
    int active;
    int enabled;
};

struct graph_funcs;

extern const char fmt_s[] __asm__("s_08296e94");
extern const char msg_no_input[] __asm__("s_08297ebc");
extern const struct graph_funcs nvaudio_graph_funcs __asm__("d_082980d4");

extern "C" {
long time(long *t);
char *ctime(const long *t);
int pthread_self(void);
int printf(const char *fmt, ...);
}
void nv_mixer_update(void) __asm__("FUN_0804e950");
int graph_register(void *dll, const struct graph_funcs *funcs, void *cfg) __asm__("FUN_08078b00");

void nv_io_release_input(struct mixer_io *io) __asm__("FUN_0804f240");
void nvaudio_dll_init(void *dll, void *cfg) __asm__("FUN_0804f304");

void nv_io_release_input(struct mixer_io *io)
{
    if (io->in == 0) {
        if (DBG->verbose > 0)
            printf(fmt_s, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), msg_no_input);
        else
            DBG->verbose = DBG->verbose;
    } else {
        io->in->flags &= ~0x20;
        io->in = 0;
    }
    if (io->enabled) {
        io->enabled = 0;
        if (io->active)
            nv_mixer_update();
    }
}

void nvaudio_dll_init(void *dll, void *cfg)
{
    graph_register(dll, &nvaudio_graph_funcs, cfg);
}
