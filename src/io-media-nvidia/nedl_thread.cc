/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct nedl_msg {
    int cmd;
    int arg[18];
    void *sync;
    int *result;
};

struct nedl_obj;
struct nedl_obj_vt {
    void *pad[4];
    int (*notify)(nedl_obj *o, int id, int what);
};
struct nedl_obj {
    nedl_obj_vt *vt;
};

struct nedl_notifier {
    char pad[48];
    nedl_obj *obj;
    int id;
};

struct nedl_q {
    void **vt;
    char pad4[60];
    char queue[52];
};

struct nedl;
typedef int (nedl::*nedl_handler)(nedl_msg *m);

struct nedl {
    char pad0[88];
    nedl_q q;
    nedl_handler tbl[94];
    nedl_notifier ntf;
};

int nedl_queue_get(void *q, nedl_msg *m, int timeout) __asm__("FUN_080a1d80");
void nedl_signal(void *sync) __asm__("FUN_08165a80");

int nedl_thread(nedl *self) __asm__("FUN_080983e0");

static inline int nedl_q_get(nedl_q *o, nedl_msg *m)
{
    return nedl_queue_get(o->queue, m, -1);
}

int nedl_thread(nedl *self)
{
    nedl_msg m;
    int rc;

    m.cmd = 0;
    m.sync = 0;
    m.result = 0;
    rc = 0;
    do {
        nedl_notifier *n = &self->ntf;
        if (n->obj && n->id != -1)
            n->obj->vt->notify(n->obj, n->id, 0);
        if (nedl_q_get(&self->q, &m)) {
            rc = (self->*self->tbl[m.cmd])(&m);
            if (m.sync && rc != 1)
                nedl_signal(m.sync);
        }
    } while (rc != 2);
    return 0;
}
