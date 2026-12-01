/* asmtree-cflags: -O0 -fomit-frame-pointer */
/* asmtree-syms: _ZN6nv_uniC1Ev=0x08062fd8 _ZN6nv_uniD1Ev=0x08062e08 _ZN6nv_uniaSEPKc=0x080b72e0 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Resume=0x082958a0 _Unwind_SjLj_Unregister=0x082952a0 */
struct dbg {
    char pad[0x38];
    int verbose;
};

#define DBG ((volatile struct dbg *)0x08380734)
#define DBG_TIME ((long *)0x083807c4)
#define CD_CHANGED (*(int *)0x083807cc)

#define TRACE(lvl, fmt, ...) \
    if (DBG->verbose > (lvl)) \
        printf(fmt, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), __VA_ARGS__); \
    else \
        DBG->verbose = DBG->verbose

struct nv_uni {
    nv_uni();
    ~nv_uni();
    nv_uni &operator=(const char *s);
    char b[4];
};

struct sv_vec;

extern char nvidia_mutex[] __asm__("d_082c41ec");
extern const char fmt_s[] __asm__("s_0829819c");
extern const char src_file[] __asm__("s_082981d4");
extern const char msg_nvidia_mutex[] __asm__("s_082994ac");
extern const char str_cd0[] __asm__("s_082994bc");
extern const char msg_add_drive[] __asm__("s_082994c8");
extern const char msg_add_failed[] __asm__("s_08299518");

extern "C" {
long time(long *t);
char *ctime(const long *t);
int pthread_self(void);
int printf(const char *fmt, ...);
}
int nv_lock(void *m, const char *name, const char *file, int line) __asm__("FUN_08062710");
int nv_unlock(void *m, const char *name) __asm__("FUN_08062830");
int sv_get(sv_vec **p) __asm__("FUN_080acb00");
int cd_dev_name(sv_vec *v, nv_uni *name) __asm__("FUN_080a8f80");
int sv_add(sv_vec *v, const nv_uni &a, const nv_uni &b) __asm__("FUN_080ad5c0");
int nv_failed(int r) throw() __asm__("FUN_0804f7ec");

int nv_add_drive(void) __asm__("FUN_08056144");

int nv_add_drive(void)
{
    int rc;

    nv_lock(nvidia_mutex, msg_nvidia_mutex, src_file, 1463);
    if (CD_CHANGED == 0) {
        nv_uni dev;
        sv_vec *v;

        sv_get(&v);
        cd_dev_name(v, &dev);
        rc = sv_add(v, nv_uni() = str_cd0, dev);
        TRACE(0, fmt_s, msg_add_drive);
        if (nv_failed(rc))
            TRACE(0, fmt_s, msg_add_failed);
        else
            CD_CHANGED = 1;
    }
    nv_unlock(nvidia_mutex, msg_nvidia_mutex);
    return 0;
}

__asm__(".set _ZN6nv_uniC1Ev, FUN_08062fd8\n.set _ZN6nv_uniD1Ev, FUN_08062e08\n.set _ZN6nv_uniaSEPKc, FUN_080b72e0");
