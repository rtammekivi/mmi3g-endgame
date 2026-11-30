/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct dproto_call {
    int f0;
    int f4;
    void (*fn)(void *, int);
    int arg;
    int val;
};

struct dproto_msg {
    int f0;
    int val;
};

void dproto_Dispatch(struct dproto_call *c, struct dproto_msg *m) __asm__("FUN_080ae6c6");

void dproto_Dispatch(struct dproto_call *c, struct dproto_msg *m)
{
    m->val = c->val;
    c->fn(m, c->arg);
}
