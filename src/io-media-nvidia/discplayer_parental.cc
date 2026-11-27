/* asmtree-cflags: -O0 -fomit-frame-pointer */
struct nv_settings {
    unsigned char x0;
    unsigned char x1;
    unsigned char parental_level;
    unsigned char x3;
};

struct dbg {
    struct nv_settings settings;
    char pad[0x38 - 4];
    int verbose;
};

#define DBG ((volatile struct dbg *)0x08380734)
#define NV ((struct dbg *)0x08380734)
#define DBG_TIME ((long *)0x083807f8)

#define TRACE(fmt, ...) \
    if (DBG->verbose > 0) \
        printf(fmt, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), __VA_ARGS__); \
    else \
        DBG->verbose = DBG->verbose

struct pml_event {
    char pad[0x38];
    int level;
    char pad2[0x50 - 0x3c];
    int x50;
    int x54;
};

struct iom_graph {
    int x0;
    int x4;
    int x8;
    int xc;
    void *owner;
    char pad[40 - 20];
    char stop_mutex[8];
    char pad2[0x1b8 - 48];
    struct pml_event pml;
};

struct dp_nav {
    char pad[0xb0a8];
    struct iom_graph *graph;
};

extern const char src_file[] __asm__("s_0829c444");
extern const char fmt_line[] __asm__("s_0829c534");
extern const char msg_pml_request[] __asm__("s_0829c82c");
extern const char msg_pml_continue[] __asm__("s_0829c86c");
extern const char msg_stop_mutex[] __asm__("s_0829c8c4");
extern const char msg_pml_mutex[] __asm__("s_0829c8dc");
extern const char msg_pml_cond[] __asm__("s_0829c8f4");
extern const char msg_pml_accepted[] __asm__("s_0829c908");
extern const char msg_pml_mismatch[] __asm__("s_0829c938");
extern const char msg_pml_result[] __asm__("s_0829c980");
extern char pml_mutex[] __asm__("d_08380788");
extern char pml_cond[] __asm__("d_08380790");

extern "C" {
long time(long *t);
char *ctime(const long *t);
int pthread_self(void);
int printf(const char *fmt, ...);
}
int dp_mutex_lock(void *m, const char *name, const char *file, int line) __asm__("FUN_08077228");
int dp_mutex_trylock(void *m, const char *name, const char *file, int line) __asm__("FUN_080770b4");
int dp_mutex_unlock(void *m, const char *name) __asm__("FUN_08077348");
int dp_cond_wait(void *c, const char *cname, void *m, const char *mname) __asm__("FUN_0807743c");
void nv_emit(void *owner, int what, void *data, int len) __asm__("FUN_0807b580");

int dp_parental_check(struct dp_nav *n, unsigned char level) __asm__("FUN_08064e98");

int dp_parental_check(struct dp_nav *n, unsigned char level)
{
    int hr = 0x8000002d;
    struct nv_settings saved;

    saved = NV->settings;
    TRACE(msg_pml_request, level);
    if (NV->settings.parental_level == 0 || DBG->settings.parental_level >= level) {
        TRACE(msg_pml_continue, level, NV->settings.parental_level);
        hr = 0;
    } else if (dp_mutex_trylock(n->graph->stop_mutex, msg_stop_mutex, src_file, 539) == 0) {
        dp_mutex_lock(pml_mutex, msg_pml_mutex, src_file, 542);
        n->graph->pml.level = level;
        dp_mutex_unlock(n->graph->stop_mutex, msg_stop_mutex);
        n->graph->pml.x50 = 0x100;
        nv_emit(n->graph->owner, 11, &n->graph->pml, 88);
        dp_cond_wait(pml_cond, msg_pml_cond, pml_mutex, msg_pml_mutex);
        dp_mutex_unlock(pml_mutex, msg_pml_mutex);
        if (DBG->settings.parental_level >= level) {
            TRACE(fmt_line, msg_pml_accepted);
            NV->settings = saved;
            hr = 0;
        } else {
            TRACE(fmt_line, msg_pml_mismatch);
        }
        NV->settings = saved;
        n->graph->pml.level = 0;
        n->graph->pml.x50 = 0x100;
        nv_emit(n->graph->owner, 11, &n->graph->pml, 88);
    }
    TRACE(msg_pml_result, hr);
    return hr;
}
