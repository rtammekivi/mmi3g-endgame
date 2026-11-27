/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __movstr_i4_even=0x0804506c */
struct fz_ev {
    int type;
    char data[0x13c8 - 4];
};

struct fz_qlistener {
    virtual void m0();
    virtual void m1();
    virtual void not_empty(void *q);
    virtual void not_full(void *q);
};

int fz_sem_wait(void *s, int timeout) __asm__("FUN_08165dc0");
void fz_sem_post(void *s) __asm__("FUN_08165d60");
void fz_mutex_lock(void *m) __asm__("FUN_08165460");
void fz_mutex_unlock(void *m) __asm__("FUN_08165540");

template <class T> struct fz_queue {
    T *buf;
    int mutex[2];
    int free_sem[2];
    int used_sem[2];
    unsigned size;
    unsigned count;
    unsigned rd;
    unsigned wr;
    fz_qlistener *listener;
    int put(T *v, int timeout);
    int get(T *v, int timeout);
};

template <class T> int fz_queue<T>::put(T *v, int timeout)
{
    fz_queue *q = this;
    int was_empty;

    if (!fz_sem_wait(q->free_sem, timeout))
        return 0;
    was_empty = 0;
    fz_mutex_lock(q->mutex);
    q->buf[q->wr] = *v;
    q->wr++;
    if (q->wr >= q->size)
        q->wr -= q->size;
    if (q->count == 0)
        was_empty = 1;
    q->count++;
    fz_sem_post(q->used_sem);
    fz_mutex_unlock(q->mutex);
    if (q->listener)
        if (was_empty)
            q->listener->not_empty(q);
    return 1;
}

template <class T> int fz_queue<T>::get(T *v, int timeout)
{
    fz_queue *q = this;
    int was_full;

    if (!fz_sem_wait(q->used_sem, timeout))
        return 0;
    was_full = 0;
    fz_mutex_lock(q->mutex);
    *v = q->buf[q->rd];
    q->rd++;
    if (q->rd >= q->size)
        q->rd -= q->size;
    if (q->count == q->size)
        was_full = 1;
    q->count--;
    fz_sem_post(q->free_sem);
    fz_mutex_unlock(q->mutex);
    if (q->listener)
        if (was_full)
            q->listener->not_full(q);
    return 1;
}

template int fz_queue<fz_ev>::put(fz_ev *v, int timeout);
template int fz_queue<fz_ev>::get(fz_ev *v, int timeout);
__asm__(".global FUN_081d4ae0\n.set FUN_081d4ae0, _ZN8fz_queueI5fz_evE3putEPS0_i\n"
        ".global FUN_081d4be0\n.set FUN_081d4be0, _ZN8fz_queueI5fz_evE3getEPS0_i");
