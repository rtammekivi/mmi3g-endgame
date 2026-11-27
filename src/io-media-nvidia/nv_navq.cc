/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gm_E40 {
    int d[10];
};

struct gm_QListener;
struct gm_QListenerVt {
    void *r0;
    void *r1;
    void (*not_empty)(gm_QListener *l, void *q);
    void (*not_full)(gm_QListener *l, void *q);
};
struct gm_QListener {
    gm_QListenerVt *vt;
};

struct gm_Queue {
    gm_E40 *buf;
    int mutex[2];
    int free_sem[2];
    int used_sem[2];
    unsigned size;
    unsigned count;
    unsigned rd;
    unsigned wr;
    gm_QListener *listener;
};

int gm_sem_wait_to(void *s, int timeout) __asm__("FUN_08165dc0");
void gm_sem_post(void *s) __asm__("FUN_08165d60");
void gm_mutex_lock(void *m) __asm__("FUN_08165460");
void gm_mutex_unlock(void *m) __asm__("FUN_08165540");

int gm_get_0820c040(gm_Queue *q, gm_E40 *v, int timeout) __asm__("FUN_0820c040");
int gm_get_0820c040(gm_Queue *q, gm_E40 *v, int timeout)
{
    int was_full;

    if (!gm_sem_wait_to(q->used_sem, timeout))
        return 0;
    was_full = 0;
    gm_mutex_lock(q->mutex);
    *v = q->buf[q->rd];
    q->rd++;
    if (q->rd >= q->size)
        q->rd -= q->size;
    if (q->count == q->size)
        was_full = 1;
    q->count--;
    gm_sem_post(q->free_sem);
    gm_mutex_unlock(q->mutex);
    if (q->listener)
        if (was_full)
            q->listener->vt->not_full(q->listener, q);
    return 1;
}

void gm_flush_0820c140(gm_Queue *q) __asm__("FUN_0820c140");
void gm_flush_0820c140(gm_Queue *q)
{
    while (gm_sem_wait_to(q->used_sem, 0)) {
        gm_mutex_lock(q->mutex);
        q->rd++;
        if (q->rd >= q->size)
            q->rd -= q->size;
        q->count--;
        gm_sem_post(q->free_sem);
        gm_mutex_unlock(q->mutex);
    }
}

int gm_get_0820c1e0(gm_Queue *q, gm_E40 *v, int timeout) __asm__("FUN_0820c1e0");
int gm_get_0820c1e0(gm_Queue *q, gm_E40 *v, int timeout)
{
    int was_full;

    if (!gm_sem_wait_to(q->used_sem, timeout))
        return 0;
    was_full = 0;
    gm_mutex_lock(q->mutex);
    *v = q->buf[q->rd];
    q->rd++;
    if (q->rd >= q->size)
        q->rd -= q->size;
    if (q->count == q->size)
        was_full = 1;
    q->count--;
    gm_sem_post(q->free_sem);
    gm_mutex_unlock(q->mutex);
    if (q->listener)
        if (was_full)
            q->listener->vt->not_full(q->listener, q);
    return 1;
}

void gm_flush_0820c2e0(gm_Queue *q) __asm__("FUN_0820c2e0");
void gm_flush_0820c2e0(gm_Queue *q)
{
    while (gm_sem_wait_to(q->used_sem, 0)) {
        gm_mutex_lock(q->mutex);
        q->rd++;
        if (q->rd >= q->size)
            q->rd -= q->size;
        q->count--;
        gm_sem_post(q->free_sem);
        gm_mutex_unlock(q->mutex);
    }
}

int gm_put_0820c380(gm_Queue *q, const gm_E40 *v, int timeout) __asm__("FUN_0820c380");
int gm_put_0820c380(gm_Queue *q, const gm_E40 *v, int timeout)
{
    int was_empty;

    if (!gm_sem_wait_to(q->free_sem, timeout))
        return 0;
    was_empty = 0;
    gm_mutex_lock(q->mutex);
    q->buf[q->wr] = *v;
    q->wr++;
    if (q->wr >= q->size)
        q->wr -= q->size;
    if (q->count == 0)
        was_empty = 1;
    q->count++;
    gm_sem_post(q->used_sem);
    gm_mutex_unlock(q->mutex);
    if (q->listener)
        if (was_empty)
            q->listener->vt->not_empty(q->listener, q);
    return 1;
}

int gm_put_0820c460(gm_Queue *q, const gm_E40 *v, int timeout) __asm__("FUN_0820c460");
int gm_put_0820c460(gm_Queue *q, const gm_E40 *v, int timeout)
{
    int was_empty;

    if (!gm_sem_wait_to(q->free_sem, timeout))
        return 0;
    was_empty = 0;
    gm_mutex_lock(q->mutex);
    q->buf[q->wr] = *v;
    q->wr++;
    if (q->wr >= q->size)
        q->wr -= q->size;
    if (q->count == 0)
        was_empty = 1;
    q->count++;
    gm_sem_post(q->used_sem);
    gm_mutex_unlock(q->mutex);
    if (q->listener)
        if (was_empty)
            q->listener->vt->not_empty(q->listener, q);
    return 1;
}

struct gm_Msg {
    int type;
    int arg;
};

struct gm_Target {
    virtual void v0();
    virtual void v1();
    virtual int on0();
    virtual int on1(int arg);
    virtual int post(gm_Msg *m);
};

void gm_nop_0820c540(void *p) __asm__("FUN_0820c540");
void gm_nop_0820c540(void *p)
{
}

void gm_nop_0820c560(void *p) __asm__("FUN_0820c560");
void gm_nop_0820c560(void *p)
{
}

void gm_set_0820c580(int *p, int v) __asm__("FUN_0820c580");
void gm_set_0820c580(int *p, int v)
{
    *p = v;
}

void gm_set_0820c5a0(int *p, int v) __asm__("FUN_0820c5a0");
void gm_set_0820c5a0(int *p, int v)
{
    *p = v;
}

int gm_dispatch(gm_Target *t, gm_Msg *m) __asm__("FUN_0820c5c0");
int gm_dispatch(gm_Target *t, gm_Msg *m)
{
    switch (__builtin_expect(m->type, 1)) {
    case 0:
        return t->on0();
    case 1:
        return t->on1(m->arg);
    }
    return 0x8000000b;
}

int gm_post0(gm_Target *t) __asm__("FUN_0820c620");
int gm_post0(gm_Target *t)
{
    gm_Msg m;
    m.type = 0;
    return t->post(&m);
}
