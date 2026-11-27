/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: pthread_create=0x08045090 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZdaPv=0x08045984 */
extern "C" {
int pthread_create(void *t, void *a, void *(*f)(void *), void *arg) __attribute__((weak));
int pthread_mutex_lock(void *m);
int pthread_mutex_unlock(void *m);
void _ZdaPv(void *p);
}

struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_mutex_obj __asm__("d_08380ee0");
void nv_mutex_destroy(void *m) __asm__("FUN_08165400");

struct NvRefObj;
struct NvRefObjVt {
    void *v[3];
    void (*del)(NvRefObj *o);
};
struct NvRefObj {
    NvRefObjVt *vt;
    unsigned long count;
};

static inline int ha_gthread_active_p(void)
{
    return &pthread_create != 0;
}

int ha_gthread_mutex_lock(void *m) __asm__("FUN_08244960");
int ha_gthread_mutex_lock(void *m)
{
    if (ha_gthread_active_p())
        return pthread_mutex_lock(m);
    else
        return 0;
}

int ha_gthread_mutex_unlock(void *m) __asm__("FUN_082449a0");
int ha_gthread_mutex_unlock(void *m)
{
    if (ha_gthread_active_p())
        return pthread_mutex_unlock(m);
    else
        return 0;
}

void ha_trace_tcf(void) __asm__("FUN_082449e0");
void ha_trace_tcf(void)
{
    if (nv_trace_obj.buf)
        _ZdaPv(nv_trace_obj.buf);
}

void ha_mutex_tcf(void)
{
    nv_mutex_destroy(&nv_mutex_obj);
}

unsigned long ha_addref(NvRefObj *o)
{
    return ++o->count;
}

unsigned long ha_th_addref(char *p)
{
    return ha_addref((NvRefObj *)(p + *(int *)(*(char **)p - 12)));
}

unsigned long ha_release(NvRefObj *o) __asm__("FUN_08244a80");
unsigned long ha_release(NvRefObj *o)
{
    unsigned long r = --o->count;
    if (r == 0)
        if (o)
            o->vt->del(o);
    return r;
}

unsigned long ha_th_release(char *p)
{
    return ha_release((NvRefObj *)(p + *(int *)(*(char **)p - 16)));
}

int ha_f_082325c0(void *p) __asm__("FUN_082325c0");
int ha_f_082327c0(void *p) __asm__("FUN_082327c0");
int ha_f_082330c0(void *p) __asm__("FUN_082330c0");
int ha_f_08233ac0(void *p) __asm__("FUN_08233ac0");
int ha_f_082344c0(void *p) __asm__("FUN_082344c0");
int ha_f_08234ec0(void *p) __asm__("FUN_08234ec0");
int ha_f_08235880(void *p) __asm__("FUN_08235880");
int ha_f_08235b80(void *p) __asm__("FUN_08235b80");
int ha_f_08236540(void *p) __asm__("FUN_08236540");
int ha_f_08236840(void *p) __asm__("FUN_08236840");
int ha_f_08237200(void *p) __asm__("FUN_08237200");
int ha_f_08238aa0(void *p) __asm__("FUN_08238aa0");
int ha_f_08239080(void *p) __asm__("FUN_08239080");
int ha_f_0823ab00(void *p) __asm__("FUN_0823ab00");
int ha_f_0823b4c0(void *p) __asm__("FUN_0823b4c0");
int ha_f_0823d040(void *p) __asm__("FUN_0823d040");
int ha_f_0823daa0(void *p) __asm__("FUN_0823daa0");
int ha_f_0823e500(void *p) __asm__("FUN_0823e500");
int ha_f_0823faa0(void *p) __asm__("FUN_0823faa0");
int ha_f_08240660(void *p) __asm__("FUN_08240660");
int ha_f_082414e0(void *p) __asm__("FUN_082414e0");
int ha_f_08241be0(void *p) __asm__("FUN_08241be0");
int ha_f_08243e40(void *p) __asm__("FUN_08243e40");

int ha_th_082325c0(char *p)
{
    return ha_f_082325c0(p + *(int *)(*(char **)p - 20));
}

int ha_th_082327c0(char *p)
{
    return ha_f_082327c0(p + *(int *)(*(char **)p - 20));
}

int ha_th_082330c0(char *p)
{
    return ha_f_082330c0(p + *(int *)(*(char **)p - 24));
}

int ha_th_08233ac0(char *p)
{
    return ha_f_08233ac0(p + *(int *)(*(char **)p - 28));
}

int ha_th_082344c0(char *p)
{
    return ha_f_082344c0(p + *(int *)(*(char **)p - 32));
}

int ha_th_08234ec0(char *p)
{
    return ha_f_08234ec0(p + *(int *)(*(char **)p - 36));
}

int ha_th_08235880(char *p)
{
    return ha_f_08235880(p + *(int *)(*(char **)p - 40));
}

int ha_th_08235b80(char *p)
{
    return ha_f_08235b80(p + *(int *)(*(char **)p - 44));
}

int ha_th_08236540(char *p)
{
    return ha_f_08236540(p + *(int *)(*(char **)p - 48));
}

int ha_th_08236840(char *p)
{
    return ha_f_08236840(p + *(int *)(*(char **)p - 52));
}

int ha_th_08237200(char *p)
{
    return ha_f_08237200(p + *(int *)(*(char **)p - 56));
}

int ha_th_08238aa0(char *p)
{
    return ha_f_08238aa0(p + *(int *)(*(char **)p - 60));
}

int ha_th_08239080(char *p)
{
    return ha_f_08239080(p + *(int *)(*(char **)p - 72));
}

int ha_th_0823ab00(char *p)
{
    return ha_f_0823ab00(p + *(int *)(*(char **)p - 76));
}

int ha_th_0823b4c0(char *p)
{
    return ha_f_0823b4c0(p + *(int *)(*(char **)p - 80));
}

int ha_th_0823d040(char *p)
{
    return ha_f_0823d040(p + *(int *)(*(char **)p - 84));
}

int ha_th_0823daa0(char *p)
{
    return ha_f_0823daa0(p + *(int *)(*(char **)p - 88));
}

int ha_th_0823e500(char *p)
{
    return ha_f_0823e500(p + *(int *)(*(char **)p - 92));
}

int ha_th_0823faa0(char *p)
{
    return ha_f_0823faa0(p + *(int *)(*(char **)p - 96));
}

int ha_th_08240660(char *p)
{
    return ha_f_08240660(p + *(int *)(*(char **)p - 64));
}

int ha_th_082414e0(char *p)
{
    return ha_f_082414e0(p + *(int *)(*(char **)p - 68));
}

int ha_th_08241be0(char *p)
{
    return ha_f_08241be0(p + *(int *)(*(char **)p - 100));
}

int ha_th_08243e40(char *p)
{
    return ha_f_08243e40(p + *(int *)(*(char **)p - 104));
}
