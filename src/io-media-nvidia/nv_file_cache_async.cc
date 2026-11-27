/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct hc_Msg {
    int cmd;
    void *arg;
};

struct hc_Queue {
    int d[12];
};

int hc_queue_put(hc_Queue *q, hc_Msg *v, int timeout) __asm__("FUN_0824b040");

struct hc_Cache {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    char pad[60];
    hc_Queue q;
};

int hc_cache_stop(hc_Cache *c) __asm__("FUN_0824ac40");
int hc_cache_stop(hc_Cache *c)
{
    hc_Msg m;
    m.arg = 0;
    m.cmd = 1;
    if (hc_queue_put(&c->q, &m, -1))
        c->v4();
    return 0;
}
