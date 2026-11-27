/* asmtree-cflags: -O0 -fomit-frame-pointer */
struct nv_unknown {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void release();
};

struct nv_pair {
    int a;
    int b;
};

struct dp_nav;

#define ATOMIC_MUTEX ((void *)0x083806c8)
#define NV_STDERR ((void *)0x08380678)
#define NV_ASSERT(x, line, s) \
    (x) || (fprintf(NV_STDERR, msg_assert, nvptr_file, line, s) && --*(volatile int *)0)

extern const char msg_assert[] __asm__("s_0829fd9c");
extern const char nvptr_file[] __asm__("s_0829fdbc");
extern const char str_not_m_pt[] __asm__("s_0829fe24");
extern const char str_m_pt[] __asm__("s_0829fe2c");
extern char vt_dp_a[] __asm__("d_082b2b70");

extern "C" {
int pthread_create(void *t, void *a, void *(*f)(void *), void *arg) __attribute__((weak));
int pthread_mutex_lock(void *m);
int pthread_mutex_unlock(void *m);
int fprintf(void *f, const char *fmt, ...);
}
int dp_on_dvd_menu(struct dp_nav *n) __asm__("FUN_08067d58");
int dp_on_drive_read_err(struct dp_nav *n, int media, unsigned char sk, unsigned char asc, unsigned char ascq, int *action) __asm__("FUN_08067e7c");
void dp_nav_dtor_a(struct dp_nav *n) __asm__("FUN_08068878");
void dp_nav_dtor_b(struct dp_nav *n) __asm__("FUN_08068a7c");
void dp_ptr_release(void **p) __asm__("FUN_08077cf8");

int exchange_and_add(volatile int *mem, int val) __asm__("FUN_08077500");
int gthread_mutex_lock(void *m) __asm__("FUN_08077548");
int gthread_mutex_unlock(void *m) __asm__("FUN_0807757c");
void atomic_add(volatile int *mem, int val) __asm__("FUN_080775b0");
int gthread_active_p(void) __asm__("FUN_080775d0");
int thunk_dvd_menu(char *p) __asm__("FUN_080775e4");
int thunk_drive_read_err(char *p, int media, unsigned char sk, unsigned char asc, unsigned char ascq, int *action) __asm__("FUN_08077604");
void thunk_dtor_a8(char *p) __asm__("FUN_0807766c");
void thunk_dtor_a4(char *p) __asm__("FUN_0807768c");
void thunk_dtor_b8(char *p) __asm__("FUN_080776ac");
void thunk_dtor_b4(char *p) __asm__("FUN_080776cc");
void *nvptr_deref(void **p) __asm__("FUN_080776ec");
void *nvptr_get(void **p) __asm__("FUN_0807774c");
void dp_ptr_dtor(void **p) __asm__("FUN_0807775c");
void nvptr_init(void **p) __asm__("FUN_08077778");
int nvptr_null(void **p) __asm__("FUN_08077788");
void **nvptr_addr(void **p) __asm__("FUN_0807779c");
void nvptr_reset(nv_unknown **pp) __asm__("FUN_080777f8");
nv_unknown *nvptr_assign(nv_unknown **pp, nv_unknown *q) __asm__("FUN_0807782a");
void nv_pair_init(struct nv_pair *p) __asm__("FUN_0807786e");
void set_vt_dp_a(void **p) __asm__("FUN_08077884");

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

int thunk_dvd_menu(char *p)
{
    return dp_on_dvd_menu((struct dp_nav *)(p - 4));
}

int thunk_drive_read_err(char *p, int media, unsigned char sk, unsigned char asc, unsigned char ascq, int *action)
{
    return dp_on_drive_read_err((struct dp_nav *)(p - 8), media, sk, asc, ascq, action);
}

void thunk_dtor_a8(char *p)
{
    dp_nav_dtor_a((struct dp_nav *)(p - 8));
}

void thunk_dtor_a4(char *p)
{
    dp_nav_dtor_a((struct dp_nav *)(p - 4));
}

void thunk_dtor_b8(char *p)
{
    dp_nav_dtor_b((struct dp_nav *)(p - 8));
}

void thunk_dtor_b4(char *p)
{
    dp_nav_dtor_b((struct dp_nav *)(p - 4));
}

void *nvptr_deref(void **p)
{
    NV_ASSERT(*p, 133, str_m_pt);
    return *p;
}

void *nvptr_get(void **p)
{
    return *p;
}

void dp_ptr_dtor(void **p)
{
    dp_ptr_release(p);
}

void nvptr_init(void **p)
{
    *p = 0;
}

int nvptr_null(void **p)
{
    return *p == 0;
}

void **nvptr_addr(void **p)
{
    NV_ASSERT(!*p, 106, str_not_m_pt);
    return p;
}

void nvptr_reset(nv_unknown **pp)
{
    if (*pp)
        (*pp)->release();
    *pp = 0;
}

nv_unknown *nvptr_assign(nv_unknown **pp, nv_unknown *q)
{
    if (q != *pp) {
        if (*pp)
            (*pp)->release();
        *pp = q;
    }
    return *pp;
}

void nv_pair_init(struct nv_pair *p)
{
    p->a = 0;
    p->b = 0;
}

void set_vt_dp_a(void **p)
{
    *p = vt_dp_a;
}
