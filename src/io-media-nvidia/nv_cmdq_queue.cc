/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 _ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj=0x08044fa0 __movstr_i4_odd=0x0804527c __movstr_i4_even=0x0804506c */
#include <list>

struct fsq_item {
    char name[256];
    unsigned x100;
    unsigned x104;
};

typedef std::list<fsq_item> fsq_list;

struct fsq_msg {
    int type;
    char name[256];
    int a;
    int b;
    int *res;
    unsigned ev;
};

struct fsq_qlistener {
    virtual void m0();
    virtual void m1();
    virtual void not_empty(void *q);
    virtual void not_full(void *q);
};

int fsq_sem_wait(void *s, int timeout) __asm__("FUN_08165dc0");
void fsq_sem_post(void *s) __asm__("FUN_08165d60");
void fsq_mutex_lock(void *m) __asm__("FUN_08165460");
void fsq_mutex_unlock(void *m) __asm__("FUN_08165540");

template <class T> struct fsq_queue {
    T *buf;
    int mutex[2];
    int free_sem[2];
    int used_sem[2];
    unsigned size;
    unsigned count;
    unsigned rd;
    unsigned wr;
    fsq_qlistener *listener;
    int get(T *v, int timeout);
    int put(T *v, int timeout);
};

template <class T> int fsq_queue<T>::get(T *v, int timeout)
{
    fsq_queue *q = this;
    int was_full;

    if (!fsq_sem_wait(q->used_sem, timeout))
        return 0;
    was_full = 0;
    fsq_mutex_lock(q->mutex);
    *v = q->buf[q->rd];
    q->rd++;
    if (q->rd >= q->size)
        q->rd -= q->size;
    if (q->count == q->size)
        was_full = 1;
    q->count--;
    fsq_sem_post(q->free_sem);
    fsq_mutex_unlock(q->mutex);
    if (q->listener)
        if (was_full)
            q->listener->not_full(q);
    return 1;
}

template <class T> int fsq_queue<T>::put(T *v, int timeout)
{
    fsq_queue *q = this;
    int was_empty;

    if (!fsq_sem_wait(q->free_sem, timeout))
        return 0;
    was_empty = 0;
    fsq_mutex_lock(q->mutex);
    q->buf[q->wr] = *v;
    q->wr++;
    if (q->wr >= q->size)
        q->wr -= q->size;
    if (q->count == 0)
        was_empty = 1;
    q->count++;
    fsq_sem_post(q->used_sem);
    fsq_mutex_unlock(q->mutex);
    if (q->listener)
        if (was_empty)
            q->listener->not_empty(q);
    return 1;
}

template int fsq_queue<fsq_msg>::get(fsq_msg *v, int timeout);
template fsq_list::iterator fsq_list::insert(iterator pos, const fsq_item &x);
template fsq_list::iterator fsq_list::erase(iterator pos);
__asm__(".global FUN_081a2680\n.set FUN_081a2680, _ZNSt4listI8fsq_itemSaIS0_EE6insertESt14_List_iteratorIS0_RS0_PS0_ERKS0_\n"
        ".global FUN_081a26c0\n.set FUN_081a26c0, _ZNSt4listI8fsq_itemSaIS0_EE5eraseESt14_List_iteratorIS0_RS0_PS0_E");

template int fsq_queue<fsq_msg>::put(fsq_msg *v, int timeout);
__asm__(".global FUN_081a25a0\n.set FUN_081a25a0, _ZN9fsq_queueI7fsq_msgE3getEPS0_i\n"
        ".global FUN_081a2700\n.set FUN_081a2700, _ZN9fsq_queueI7fsq_msgE3putEPS0_i");
