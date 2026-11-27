/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZdlPv=0x08045420 */
void operator delete(void *p) throw();

struct gh_E90 {
    int d[36];
    gh_E90 &operator=(const gh_E90 &o) __asm__("FUN_081f1ee0");
};

struct gh_E40 {
    int d[10];
};

struct gh_E16 {
    int d[4];
};

struct gh_E8 {
    int d[2];
};

struct gh_QListener;
struct gh_QListenerVt {
    void *r0;
    void *r1;
    void (*not_empty)(gh_QListener *l, void *q);
    void (*not_full)(gh_QListener *l, void *q);
};
struct gh_QListener {
    gh_QListenerVt *vt;
};

template <class T> struct gh_Queue {
    T *buf;
    int mutex[2];
    int free_sem[2];
    int used_sem[2];
    unsigned size;
    unsigned count;
    unsigned rd;
    unsigned wr;
    gh_QListener *listener;
};

int gh_sem_wait_to(void *s, int timeout) __asm__("FUN_08165dc0");
void gh_sem_post(void *s) __asm__("FUN_08165d60");
void gh_mutex_lock(void *m) __asm__("FUN_08165460");
void gh_mutex_unlock(void *m) __asm__("FUN_08165540");

int gh_get90(gh_Queue<gh_E90> *q, gh_E90 *v, int timeout) __asm__("FUN_081fc960");
int gh_get90(gh_Queue<gh_E90> *q, gh_E90 *v, int timeout)
{
    int was_full;

    if (!gh_sem_wait_to(q->used_sem, timeout))
        return 0;
    was_full = 0;
    gh_mutex_lock(q->mutex);
    *v = q->buf[q->rd];
    q->rd++;
    if (q->rd >= q->size)
        q->rd -= q->size;
    if (q->count == q->size)
        was_full = 1;
    q->count--;
    gh_sem_post(q->free_sem);
    gh_mutex_unlock(q->mutex);
    if (q->listener)
        if (was_full)
            q->listener->vt->not_full(q->listener, q);
    return 1;
}

int gh_get40(gh_Queue<gh_E40> *q, gh_E40 *v, int timeout) __asm__("FUN_081fca40");
int gh_get40(gh_Queue<gh_E40> *q, gh_E40 *v, int timeout)
{
    int was_full;

    if (!gh_sem_wait_to(q->used_sem, timeout))
        return 0;
    was_full = 0;
    gh_mutex_lock(q->mutex);
    *v = q->buf[q->rd];
    q->rd++;
    if (q->rd >= q->size)
        q->rd -= q->size;
    if (q->count == q->size)
        was_full = 1;
    q->count--;
    gh_sem_post(q->free_sem);
    gh_mutex_unlock(q->mutex);
    if (q->listener)
        if (was_full)
            q->listener->vt->not_full(q->listener, q);
    return 1;
}

int gh_get16(gh_Queue<gh_E16> *q, gh_E16 *v, int timeout) __asm__("FUN_081fcb40");
int gh_get16(gh_Queue<gh_E16> *q, gh_E16 *v, int timeout)
{
    int was_full;

    if (!gh_sem_wait_to(q->used_sem, timeout))
        return 0;
    was_full = 0;
    gh_mutex_lock(q->mutex);
    *v = q->buf[q->rd];
    q->rd++;
    if (q->rd >= q->size)
        q->rd -= q->size;
    if (q->count == q->size)
        was_full = 1;
    q->count--;
    gh_sem_post(q->free_sem);
    gh_mutex_unlock(q->mutex);
    if (q->listener)
        if (was_full)
            q->listener->vt->not_full(q->listener, q);
    return 1;
}

int gh_get8(gh_Queue<gh_E8> *q, gh_E8 *v, int timeout) __asm__("FUN_081fcc40");
int gh_get8(gh_Queue<gh_E8> *q, gh_E8 *v, int timeout)
{
    int was_full;

    if (!gh_sem_wait_to(q->used_sem, timeout))
        return 0;
    was_full = 0;
    gh_mutex_lock(q->mutex);
    *v = q->buf[q->rd];
    q->rd++;
    if (q->rd >= q->size)
        q->rd -= q->size;
    if (q->count == q->size)
        was_full = 1;
    q->count--;
    gh_sem_post(q->free_sem);
    gh_mutex_unlock(q->mutex);
    if (q->listener)
        if (was_full)
            q->listener->vt->not_full(q->listener, q);
    return 1;
}

void gh_flush40(gh_Queue<gh_E40> *q) __asm__("FUN_081fcd20");
void gh_flush40(gh_Queue<gh_E40> *q)
{
    while (gh_sem_wait_to(q->used_sem, 0)) {
        gh_mutex_lock(q->mutex);
        q->rd++;
        if (q->rd >= q->size)
            q->rd -= q->size;
        q->count--;
        gh_sem_post(q->free_sem);
        gh_mutex_unlock(q->mutex);
    }
}

struct gh_VtObj {
    void *vt;
};

__asm__(".set gh_vt_b7a8, 0x082bb7a8");
__asm__(".set gh_vt_b744, 0x082bb744");
__asm__(".set gh_vt_b72c, 0x082bb72c");
__asm__(".set gh_vt_b6a4, 0x082bb6a4");
extern char gh_vt_b7a8[];
extern char gh_vt_b744[];
extern char gh_vt_b72c[];
extern char gh_vt_b6a4[];

void gh_dtor_b7a8(gh_VtObj *p)
{
    p->vt = gh_vt_b7a8;
}

void gh_ddtor_b7a8(gh_VtObj *p)
{
    p->vt = gh_vt_b7a8;
    operator delete(p);
}

void gh_dtor_b744(gh_VtObj *p)
{
    p->vt = gh_vt_b744;
}

void gh_ddtor_b744(gh_VtObj *p)
{
    p->vt = gh_vt_b744;
    operator delete(p);
}

void gh_dtor_b72c(gh_VtObj *p)
{
    p->vt = gh_vt_b72c;
}

void gh_ddtor_b72c(gh_VtObj *p)
{
    p->vt = gh_vt_b72c;
    operator delete(p);
}

struct gh_Pair {
    void *vt;
    int v;
};

int gh_get_v1(gh_Pair *p)
{
    return p->v;
}

int gh_get_v2(gh_Pair *p)
{
    return p->v;
}

void gh_dtor_b6a4(gh_VtObj *p)
{
    p->vt = gh_vt_b6a4;
}

void gh_ddtor_b6a4(gh_VtObj *p)
{
    p->vt = gh_vt_b6a4;
    operator delete(p);
}
