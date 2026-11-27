/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct nedl_msg {
    int cmd;
    int arg[18];
    void *sync;
    int *result;
};

struct nedl_obj {
    void **vt;
    char pad4[60];
    char queue[52];
};

struct nedl {
    char pad0[88];
    struct nedl_obj obj;
};

int nedl_queue_put(void *q, struct nedl_msg *m, int timeout) __asm__("FUN_080a3020");

int nedl_post(struct nedl *self, struct nedl_msg *m) __asm__("FUN_080984c0");

int nedl_post(struct nedl *self, struct nedl_msg *m)
{
    m->sync = 0;
    m->result = 0;
    struct nedl_obj *o = &self->obj;
    if (__builtin_expect(nedl_queue_put(o->queue, m, -1) != 0, 0)) {
        ((void (*)(void *))o->vt[4])(o);
        return 0;
    }
    return 0x8000000a;
}
