/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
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

int gh_put4(gh_Queue<void *> *q, void *const *v, int timeout) __asm__("FUN_0812ba40");
int gh_put4(gh_Queue<void *> *q, void *const *v, int timeout)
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
