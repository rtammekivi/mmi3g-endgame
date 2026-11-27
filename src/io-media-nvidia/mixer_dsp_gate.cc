/* asmtree-cflags: -O0 -fomit-frame-pointer */
struct dbg {
    char pad[0x38];
    int verbose;
    int dsp_users;
    int dsp_busy;
};

#define DBG ((volatile struct dbg *)0x08380734)
#define GATE ((struct dbg *)0x08380734)
#define DBG_TIME ((long *)0x08380798)

extern const char fmt_s[] __asm__("s_08296e94");
extern const char msg_gate_open[] __asm__("s_08296ea8");
extern const char msg_dsp_mutex[] __asm__("s_08296ebc");
extern const char src_file[] __asm__("s_08296ed4");
extern const char msg_dsp_cond[] __asm__("s_08296f3c");
extern const char msg_gate_open_end[] __asm__("s_08296f50");
extern const char msg_gate_close[] __asm__("s_08296f68");
extern const char msg_gate_close_end[] __asm__("s_08296f80");
extern char dsp_mutex[] __asm__("d_08380778");
extern char dsp_cond[] __asm__("d_08380780");

extern "C" {
long time(long *t);
char *ctime(const long *t);
int pthread_self(void);
int printf(const char *fmt, ...);
int pthread_cond_broadcast(void *c);
}
int mutex_lock_dbg(void *m, const char *name, const char *file, int line) __asm__("FUN_0804f3c0");
int mutex_unlock_dbg(void *m, const char *name) __asm__("FUN_0804f4e0");
int cond_wait_dbg(void *c, const char *cname, void *m, const char *mname) __asm__("FUN_0804f5d4");

void mixer_dsp_gate_open(void) __asm__("FUN_0804a840");
void mixer_dsp_gate_close(void) __asm__("FUN_0804a978");

void mixer_dsp_gate_open(void)
{
    if (DBG->verbose > 0)
        printf(fmt_s, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), msg_gate_open);
    else
        DBG->verbose = DBG->verbose;
    if (mutex_lock_dbg(dsp_mutex, msg_dsp_mutex, src_file, 65) == 0) {
        while (DBG->dsp_busy)
            cond_wait_dbg(dsp_cond, msg_dsp_cond, dsp_mutex, msg_dsp_mutex);
        DBG->dsp_users++;
        mutex_unlock_dbg(dsp_mutex, msg_dsp_mutex);
    }
    if (DBG->verbose > 0)
        printf(fmt_s, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), msg_gate_open_end);
    else
        DBG->verbose = DBG->verbose;
}

void mixer_dsp_gate_close(void)
{
    if (DBG->verbose > 0)
        printf(fmt_s, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), msg_gate_close);
    else
        DBG->verbose = DBG->verbose;
    if (mutex_lock_dbg(dsp_mutex, msg_dsp_mutex, src_file, 75) == 0) {
        if (--GATE->dsp_users == 0 && DBG->dsp_busy)
            pthread_cond_broadcast(dsp_cond);
        while (DBG->dsp_busy)
            cond_wait_dbg(dsp_cond, msg_dsp_cond, dsp_mutex, msg_dsp_mutex);
        mutex_unlock_dbg(dsp_mutex, msg_dsp_mutex);
    }
    if (DBG->verbose > 0)
        printf(fmt_s, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), msg_gate_close_end);
    else
        DBG->verbose = DBG->verbose;
}
