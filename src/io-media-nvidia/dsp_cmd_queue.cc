/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 _ZdlPv=0x08045420 */
extern "C" void _ZdlPv(void *p);
struct DspCmd {
    void *d[5];
};

struct QListener;
struct QListenerVt {
    void *r0;
    void *r1;
    void (*not_empty)(QListener *l, void *q);
    void (*not_full)(QListener *l, void *q);
};
struct QListener {
    QListenerVt *vt;
};

struct DspCmdQueue {
    DspCmd *buf;
    int mutex[2];
    int free_sem[2];
    int used_sem[2];
    unsigned size;
    unsigned count;
    unsigned rd;
    unsigned wr;
    QListener *listener;
};

struct RbNode {
    int color;
    RbNode *parent;
    RbNode *left;
    RbNode *right;
    int value;
};

int sem_wait_to(void *s, int timeout) __asm__("FUN_08165dc0");
void sem_post(void *s) __asm__("FUN_08165d60");
void mutex_lock(void *m) __asm__("FUN_08165460");
void mutex_unlock(void *m) __asm__("FUN_08165540");
void node_free(void *p, unsigned n) __asm__("_ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj");

void rb_erase(void *t, RbNode *x) __asm__("FUN_08142bc0");
void rb_erase(void *t, RbNode *x)
{
    while (x != 0) {
        rb_erase(t, x->right);
        RbNode *y = x->left;
        node_free(x, sizeof(RbNode));
        x = y;
    }
}

int dsp_cmd_queue_put(DspCmdQueue *q, const DspCmd *v, int timeout) __asm__("FUN_08142c20");
int dsp_cmd_queue_put(DspCmdQueue *q, const DspCmd *v, int timeout)
{
    int was_empty;

    if (!sem_wait_to(q->free_sem, timeout))
        return 0;
    was_empty = 0;
    mutex_lock(q->mutex);
    q->buf[q->wr] = *v;
    q->wr++;
    if (q->wr >= q->size)
        q->wr -= q->size;
    if (q->count == 0)
        was_empty = 1;
    q->count++;
    sem_post(q->used_sem);
    mutex_unlock(q->mutex);
    if (q->listener)
        if (was_empty)
            q->listener->vt->not_empty(q->listener, q);
    return 1;
}

void listener_dtor(void **p) __asm__("FUN_08142d00");
void listener_dtor(void **p)
{
    *p = (void *)0x082b3764;
}

void listener_ddtor(void **p) __asm__("FUN_08142d20");
void listener_ddtor(void **p)
{
    *p = (void *)0x082b3764;
    _ZdlPv(p);
}
