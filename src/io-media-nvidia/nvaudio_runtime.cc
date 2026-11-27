/* asmtree-cflags: -O0 -fomit-frame-pointer */
struct dbg {
    char pad[0x38];
    int verbose;
};

#define DBG ((volatile struct dbg *)0x08380734)
#define DBG_TIME ((long *)0x083807c4)

extern const char msg_trylocking[] __asm__("s_0829b83c");
extern const char msg_trylocked[] __asm__("s_0829b874");
extern const char msg_trylock_busy[] __asm__("s_0829b8b0");
extern const char msg_locking[] __asm__("s_0829b8d4");
extern const char msg_locked[] __asm__("s_0829b904");
extern const char msg_unlocking[] __asm__("s_0829b940");
extern const char msg_unlocked[] __asm__("s_0829b964");
extern const char msg_waiting[] __asm__("s_0829b994");

extern const char msg_file_mutex[] __asm__("s_08298f58");
extern int id3_frame_ids[16] __asm__("d_083807d0");
#define ATOMIC_MUTEX ((void *)0x083806c8)

struct vec;
struct it {
    unsigned *p;
};

extern "C" {
int pthread_create(void *t, void *a, void *(*f)(void *), void *arg) __attribute__((weak));
char *strchr(const char *s, int c);
char *strrchr(const char *s, int c);
long time(long *t);
char *ctime(const long *t);
int pthread_self(void);
int printf(const char *fmt, ...);
int pthread_mutex_lock(void *m);
int pthread_mutex_trylock(void *m) __attribute__((weak));
int pthread_mutex_unlock(void *m);
int pthread_cond_wait(void *c, void *m);
}

void nv_track_unlock_file(char *t, int a, int b, int c) __asm__("FUN_080624a4");
void id3_static_init(int init, int prio) __asm__("FUN_080624d0");
int mutex_trylock_dbg(void *m, const char *name, const char *file, int line) __asm__("FUN_0806259c");
int mutex_lock_dbg(void *m, const char *name, const char *file, int line) __asm__("FUN_08062710");
int mutex_unlock_dbg(void *m, const char *name) __asm__("FUN_08062830");
int cond_wait_dbg(void *c, const char *cname, void *m, const char *mname) __asm__("FUN_08062924");

void nv_track_unlock_file(char *t, int a, int b, int c)
{
    mutex_unlock_dbg(t + 28, msg_file_mutex);
}

void id3_static_init(int init, int prio)
{
    if (prio == 0xffff && init == 1) {
        id3_frame_ids[0] = "TIT2"[3] << 24 | "TIT2"[2] << 16 | "TIT2"[1] << 8 | "TIT2"[0];
        id3_frame_ids[1] = "TPE1"[3] << 24 | "TPE1"[2] << 16 | "TPE1"[1] << 8 | "TPE1"[0];
        id3_frame_ids[2] = "TCOM"[3] << 24 | "TCOM"[2] << 16 | "TCOM"[1] << 8 | "TCOM"[0];
        id3_frame_ids[3] = "TALB"[3] << 24 | "TALB"[2] << 16 | "TALB"[1] << 8 | "TALB"[0];
        id3_frame_ids[4] = "TCON"[3] << 24 | "TCON"[2] << 16 | "TCON"[1] << 8 | "TCON"[0];
        id3_frame_ids[5] = "TIT3"[3] << 24 | "TIT3"[2] << 16 | "TIT3"[1] << 8 | "TIT3"[0];
    }
}

int mutex_trylock_dbg(void *m, const char *name, const char *file, int line)
{
    int r;

    if (DBG->verbose > 8)
        printf(msg_trylocking, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), m, name, pthread_self());
    else
        DBG->verbose = DBG->verbose;
    r = pthread_mutex_trylock(m);
    if (r == 0) {
        if (DBG->verbose > 8)
            printf(msg_trylocked, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), name, m, pthread_self(),
                   file, line);
        else
            DBG->verbose = DBG->verbose;
    } else {
        if (DBG->verbose > 8)
            printf(msg_trylock_busy, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self());
        else
            DBG->verbose = DBG->verbose;
    }
    return r;
}

int mutex_lock_dbg(void *m, const char *name, const char *file, int line)
{
    int r;

    if (DBG->verbose > 8)
        printf(msg_locking, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), m, name, pthread_self());
    else
        DBG->verbose = DBG->verbose;
    r = pthread_mutex_lock(m);
    if (DBG->verbose > 8)
        printf(msg_locked, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), name, m, pthread_self(), file,
               line);
    else
        DBG->verbose = DBG->verbose;
    return r;
}

int mutex_unlock_dbg(void *m, const char *name)
{
    int r;

    if (DBG->verbose > 8)
        printf(msg_unlocking, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), m, name);
    else
        DBG->verbose = DBG->verbose;
    r = pthread_mutex_unlock(m);
    if (DBG->verbose > 8)
        printf(msg_unlocked, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), pthread_self());
    else
        DBG->verbose = DBG->verbose;
    return r;
}

int cond_wait_dbg(void *c, const char *cname, void *m, const char *mname)
{
    int r;

    if (DBG->verbose > 8)
        printf(msg_waiting, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), cname, c, mname, m,
               pthread_self());
    else
        DBG->verbose = DBG->verbose;
    r = pthread_cond_wait(c, m);
    return r;
}

int gthread_active_p(void) __asm__("FUN_08062ab8");
int gthread_mutex_lock(void *m) __asm__("FUN_08062a30");
int gthread_mutex_unlock(void *m) __asm__("FUN_08062a64");
int exchange_and_add(volatile int *mem, int val) __asm__("FUN_080629e8");
void atomic_add(volatile int *mem, int val) __asm__("FUN_08062a98");

int exchange_and_add(volatile int *mem, int val)
{
    int result;

    gthread_mutex_lock(ATOMIC_MUTEX);
    result = *mem;
    *mem += val;
    gthread_mutex_unlock(ATOMIC_MUTEX);
    return result;
}

int gthread_mutex_lock(void *m)
{
    if (gthread_active_p())
        return pthread_mutex_lock(m);
    else
        return 0;
}

int gthread_mutex_unlock(void *m)
{
    if (gthread_active_p())
        return pthread_mutex_unlock(m);
    else
        return 0;
}

void atomic_add(volatile int *mem, int val)
{
    exchange_and_add(mem, val);
}

int gthread_active_p(void)
{
    return pthread_create != 0;
}

void nv_destroy_a(void *p) __asm__("FUN_08053f0c");
void nv_destroy_b(void *p) __asm__("FUN_08054150");
int nv_print_rate(void *x, int which, unsigned char a, unsigned char b, unsigned char c, int *out) __asm__("FUN_080548fc");
void nv_dev_on_ptm(void *d, long long pts) __asm__("FUN_0805520c");
void nv_dev_on_track_ptm(void *d, int idx, long long pts, long long x) __asm__("FUN_08055290");
void nv_dev_on_end(void *d) __asm__("FUN_080558ac");
void nv_dev_stop(void *d) __asm__("FUN_08055be0");
void nv_dev_on_error(void *d, int err) __asm__("FUN_08055ef4");
void nv_dtor(void *p) __asm__("FUN_08062e24");
it vec_end(struct vec *v) __asm__("FUN_080637c0");
it vec_begin(struct vec *v) __asm__("FUN_0806376c");
int it_diff(const it &a, const it &b) __asm__("FUN_080637f0");
it vec_cbegin(struct vec *v) __asm__("FUN_0806383c");
it it_add(const it &a, const int &n) __asm__("FUN_08063884");
unsigned &it_deref(const it &a) __asm__("FUN_080638c0");

void global_init(void) __asm__("FUN_08062acc");
void thunk_a12(char *p) __asm__("FUN_08062ae8");
void thunk_a8(char *p) __asm__("FUN_08062b08");
void thunk_a4(char *p) __asm__("FUN_08062b28");
void thunk_b12(char *p) __asm__("FUN_08062b48");
void thunk_b8(char *p) __asm__("FUN_08062b68");
void thunk_b4(char *p) __asm__("FUN_08062b88");
void thunk_rate(char *p, int which, unsigned char a, unsigned char b, unsigned char c, int *out) __asm__("FUN_08062ba8");
void thunk_ptm(char *p, long long pts) __asm__("FUN_08062c10");
void thunk_track_ptm(char *p, int idx, long long pts, long long x) __asm__("FUN_08062c3c");
void thunk_end(char *p) __asm__("FUN_08062c80");
void thunk_stop12(char *p) __asm__("FUN_08062ca0");
void thunk_stop4(char *p) __asm__("FUN_08062cc0");
void thunk_error12(char *p, int err) __asm__("FUN_08062ce0");
void thunk_error4(char *p, int err) __asm__("FUN_08062d04");
unsigned vec_size(struct vec *v) __asm__("FUN_08062d28");
unsigned &vec_at(struct vec *v, unsigned i) __asm__("FUN_08062d6c");
char *nv_strchr(char *s, int c) __asm__("FUN_08062db8");
char *nv_strrchr(char *s, int c) __asm__("FUN_08062de0");
void nv_delete(void *p) __asm__("FUN_08062e08");

void global_init(void)
{
    id3_static_init(1, 0xffff);
}

void thunk_a12(char *p)
{
    nv_destroy_a(p - 12);
}

void thunk_a8(char *p)
{
    nv_destroy_a(p - 8);
}

void thunk_a4(char *p)
{
    nv_destroy_a(p - 4);
}

void thunk_b12(char *p)
{
    nv_destroy_b(p - 12);
}

void thunk_b8(char *p)
{
    nv_destroy_b(p - 8);
}

void thunk_b4(char *p)
{
    nv_destroy_b(p - 4);
}

void thunk_rate(char *p, int which, unsigned char a, unsigned char b, unsigned char c, int *out)
{
    nv_print_rate(p - 8, which, a, b, c, out);
}

void thunk_ptm(char *p, long long pts)
{
    nv_dev_on_ptm(p - 4, pts);
}

void thunk_track_ptm(char *p, int idx, long long pts, long long x)
{
    nv_dev_on_track_ptm(p - 12, idx, pts, x);
}

void thunk_end(char *p)
{
    nv_dev_on_end(p - 4);
}

void thunk_stop12(char *p)
{
    nv_dev_stop(p - 12);
}

void thunk_stop4(char *p)
{
    nv_dev_stop(p - 4);
}

void thunk_error12(char *p, int err)
{
    nv_dev_on_error(p - 12, err);
}

void thunk_error4(char *p, int err)
{
    nv_dev_on_error(p - 4, err);
}

unsigned vec_size(struct vec *v)
{
    return it_diff(vec_end(v), vec_begin(v));
}

unsigned &vec_at(struct vec *v, unsigned i)
{
    return it_deref(it_add(vec_cbegin(v), i));
}

char *nv_strchr(char *s, int c)
{
    char *r = strchr(s, c);

    return r;
}

char *nv_strrchr(char *s, int c)
{
    char *r = strrchr(s, c);

    return r;
}

void nv_delete(void *p)
{
    nv_dtor(p);
}
