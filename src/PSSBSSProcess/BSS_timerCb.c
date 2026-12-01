/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssMsg {
    void *fn;
    void *arg;
};

struct BssTimer {
    void (*cb)(void *ctx);
    void *ctx;
    int id;
    struct BssMsg msg;
    struct BssTimer *next;
};

struct Bss {
    void *owner;
    void *bdm;
    void *mutex;
    void *queue;
    int f10;
    void *timerCtx;
    struct BssTimer *timers;
    int f1c;
    int f20;
    int state;
    int prev;
};

extern struct Bss bss __asm__("d_083b7f28");

extern const char s_timer_null[] __asm__("s_0835aff0");
extern const char s_timer_send[] __asm__("s_0835b018");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int BSS_timerCb(int id, struct BssTimer *t) __asm__("FUN_081a90cc");
void BSS_workerCb(struct BssMsg *m) __asm__("FUN_081a907c");
int BSS_SendMsg(struct BssMsg *msg) __asm__("FUN_081a8dfc");

int BSS_timerCb(int id, struct BssTimer *t0)
{
    int rc;
    if (id == 0 || t0 == 0)
        CDispatcher_SendError2Router(bss.owner, s_timer_null);
    else {
        register struct BssTimer *t __asm__("r8") = t0;
        register void *fn __asm__("r1") = (void *)BSS_workerCb;
        __asm__ ("" : "+r"(t) : "r"(fn));
        register char *p4 __asm__("r4") = (char *)t0;
        t->msg.arg = t0;
        __asm__ ("" : "+r"(p4) : "m"(t->msg.arg));
        p4 += 12;
        __asm__ ("" : "+r"(fn) : "r"(p4));
        t0->msg.fn = fn;
        rc = BSS_SendMsg((struct BssMsg *)p4);
        if (rc == 0) {
            CDispatcher_SendError2Router(bss.owner, s_timer_send);
            t->cb = 0;
            t->ctx = 0;
            t->msg.fn = 0;
            t->msg.arg = 0;
        }
    }
    return -1;
}
