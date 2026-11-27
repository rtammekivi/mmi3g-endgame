/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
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

int gh_put90(gh_Queue<gh_E90> *q, const gh_E90 *v, int timeout) __asm__("FUN_081fd6e0");
int gh_put90(gh_Queue<gh_E90> *q, const gh_E90 *v, int timeout)
{
    int was_empty;

    if (!gh_sem_wait_to(q->free_sem, timeout))
        return 0;
    was_empty = 0;
    gh_mutex_lock(q->mutex);
    q->buf[q->wr] = *v;
    q->wr++;
    if (q->wr >= q->size)
        q->wr -= q->size;
    if (q->count == 0)
        was_empty = 1;
    q->count++;
    gh_sem_post(q->used_sem);
    gh_mutex_unlock(q->mutex);
    if (q->listener)
        if (was_empty)
            q->listener->vt->not_empty(q->listener, q);
    return 1;
}

int gh_put16(gh_Queue<gh_E16> *q, const gh_E16 *v, int timeout) __asm__("FUN_081fd7c0");
int gh_put16(gh_Queue<gh_E16> *q, const gh_E16 *v, int timeout)
{
    int was_empty;

    if (!gh_sem_wait_to(q->free_sem, timeout))
        return 0;
    was_empty = 0;
    gh_mutex_lock(q->mutex);
    q->buf[q->wr] = *v;
    q->wr++;
    if (q->wr >= q->size)
        q->wr -= q->size;
    if (q->count == 0)
        was_empty = 1;
    q->count++;
    gh_sem_post(q->used_sem);
    gh_mutex_unlock(q->mutex);
    if (q->listener)
        if (was_empty)
            q->listener->vt->not_empty(q->listener, q);
    return 1;
}

void gh_flush16(gh_Queue<gh_E16> *q) __asm__("FUN_081fd8a0");
void gh_flush16(gh_Queue<gh_E16> *q)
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

int gh_put8(gh_Queue<gh_E8> *q, const gh_E8 *v, int timeout) __asm__("FUN_081fd940");
int gh_put8(gh_Queue<gh_E8> *q, const gh_E8 *v, int timeout)
{
    int was_empty;

    if (!gh_sem_wait_to(q->free_sem, timeout))
        return 0;
    was_empty = 0;
    gh_mutex_lock(q->mutex);
    q->buf[q->wr] = *v;
    q->wr++;
    if (q->wr >= q->size)
        q->wr -= q->size;
    if (q->count == 0)
        was_empty = 1;
    q->count++;
    gh_sem_post(q->used_sem);
    gh_mutex_unlock(q->mutex);
    if (q->listener)
        if (was_empty)
            q->listener->vt->not_empty(q->listener, q);
    return 1;
}

void gh_flush8(gh_Queue<gh_E8> *q) __asm__("FUN_081fda00");
void gh_flush8(gh_Queue<gh_E8> *q)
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

int gh_put40(gh_Queue<gh_E40> *q, const gh_E40 *v, int timeout) __asm__("FUN_081fdaa0");
int gh_put40(gh_Queue<gh_E40> *q, const gh_E40 *v, int timeout)
{
    int was_empty;

    if (!gh_sem_wait_to(q->free_sem, timeout))
        return 0;
    was_empty = 0;
    gh_mutex_lock(q->mutex);
    q->buf[q->wr] = *v;
    q->wr++;
    if (q->wr >= q->size)
        q->wr -= q->size;
    if (q->count == 0)
        was_empty = 1;
    q->count++;
    gh_sem_post(q->used_sem);
    gh_mutex_unlock(q->mutex);
    if (q->listener)
        if (was_empty)
            q->listener->vt->not_empty(q->listener, q);
    return 1;
}
