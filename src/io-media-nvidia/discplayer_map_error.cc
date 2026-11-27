/* asmtree-cflags: -O0 -fomit-frame-pointer */
struct dbg {
    char pad[0x38];
    int verbose;
    int dsp_busy;
};

#define DBG ((volatile struct dbg *)0x08380734)
#define NV ((struct dbg *)0x08380734)
#define DBG_TIME ((long *)0x083807f8)

#define TRACE(fmt, ...) \
    if (DBG->verbose > 0) \
        printf(fmt, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), __VA_ARGS__); \
    else \
        DBG->verbose = DBG->verbose

struct disc_player {
    int x0;
    int x4;
    int x8;
    unsigned flags;
};

struct nv_statvfs {
    char raw[168];
};

extern const char msg_dsp_mutex[] __asm__("s_0829c42c");
extern const char src_file[] __asm__("s_0829c444");
extern const char msg_reset_check[] __asm__("s_0829c4b8");
extern const char path_video_ts[] __asm__("s_0829c508");
extern const char path_cd0[] __asm__("s_0829c528");
extern const char fmt_line[] __asm__("s_0829c534");
extern const char msg_no_media[] __asm__("s_0829c548");
extern const char msg_map_error[] __asm__("s_0829c590");
extern char dsp_mutex[] __asm__("d_08380778");
extern char dsp_cond[] __asm__("d_08380780");

extern "C" {
long time(long *t);
char *ctime(const long *t);
int pthread_self(void);
int printf(const char *fmt, ...);
int pthread_cond_broadcast(void *c);
int access(const char *path, int mode);
int statvfs(const char *path, struct nv_statvfs *st);
}
int dp_mutex_lock(void *m, const char *name, const char *file, int line) __asm__("FUN_08077228");
int dp_mutex_unlock(void *m, const char *name) __asm__("FUN_08077348");
int nv_failed(unsigned hr) __asm__("FUN_0804f7ec");

void dp_dsp_reset_check(struct disc_player *p) __asm__("FUN_08063d24");
int dp_map_error(unsigned hr) __asm__("FUN_08063e20");

void dp_dsp_reset_check(struct disc_player *p)
{
    dp_mutex_lock(dsp_mutex, msg_dsp_mutex, src_file, 126);
    if (p->flags & 2) {
        p->flags &= ~2;
        if (DBG->dsp_busy > 0 && --NV->dsp_busy == 0) {
            TRACE(msg_reset_check, DBG->dsp_busy, DBG);
            pthread_cond_broadcast(dsp_cond);
        }
    }
    dp_mutex_unlock(dsp_mutex, msg_dsp_mutex);
}

int dp_map_error(unsigned hr)
{
    int err;
    struct nv_statvfs st;

    if (nv_failed(hr)) {
        switch (hr) {
        case 0x80000029:
        case 0x80000048:
        case 0x8000004a:
            err = 0x30003;
            break;
        case 0x8000002a:
        case 0x80000049:
            err = 0x30004;
            break;
        case 0x8000002d:
            err = 0x30002;
            break;
        case 0x8000003e:
            err = 0x30001;
            break;
        case 0x80000044:
            err = 0x10003;
            break;
        case 0x8000003f:
            err = 0x70001;
            break;
        case 0x80000047:
            err = 0x20001;
            break;
        case 0x80000043:
            err = 0x40002;
            break;
        default:
            if (hr >= 0x80000029 && hr <= 0x8000003d)
                err = 0x30003;
            else if ((hr >= 0x80000040 && hr <= 0x80000046) || hr == 0x8000001d || hr == 0x8000004d)
                err = 0x40002;
            else
                err = 0x40002;
            break;
        }
    } else
        err = 0;
    if (err != 0x40002 && access(path_video_ts, 0) != 0 && statvfs(path_cd0, &st) == -1) {
        TRACE(fmt_line, msg_no_media);
        err = 0x40001;
    }
    TRACE(msg_map_error, err, hr);
    return err;
}
