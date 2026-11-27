/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SermuxNode {
    struct SermuxNode *next;
    struct SermuxNode *prev;
};

struct SermuxXmit {
    struct SermuxNode link;
    const void *data;
    int len;
    int status;
    int port;
    int sent;
};

struct SermuxQueue {
    void *mux;
    struct SermuxNode head;
};

struct SermuxPort {
    int id;
    int open;
    char name[12];
    char pool[36];
    struct SermuxQueue *queue;
};

struct Sermux {
    char pad0[8];
    void *mux;
    struct SermuxPort port[5];
};

struct NetAccess {
    void *owner;
    char pad04[0x3d4 - 0x04];
    struct Sermux sermux;
};

void *DPoolGet(void *pool) __asm__("FUN_0815d2dc");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int Sermux_Kick(void *mux) __asm__("FUN_0815e6a0");

extern const char msg_dpoolGet[] __asm__("s_0834b464");

void sNetAccess_XmitSermuxPort(struct NetAccess *n, int port, const void *data, int len) __asm__("FUN_08150b1c");

void sNetAccess_XmitSermuxPort(struct NetAccess *n, int port, const void *data, int len)
{
    struct Sermux *sm = &n->sermux;
    struct SermuxXmit *x = DPoolGet(sm->port[port].pool);
    struct SermuxQueue *q;
    struct SermuxNode *h;
    void *m;

    if (x == 0) {
        CDispatcher_SendError2Router(n->owner, msg_dpoolGet);
        return;
    }
    q = sm->port[port].queue;
    x->status = -1;
    x->sent = 0;
    h = &q->head;
    x->link.next = h->next;
    x->link.prev = h;
    h->next->prev = &x->link;
    m = q->mux;
    x->data = data;
    x->len = len;
    x->port = port;
    h->next = &x->link;
    Sermux_Kick(m);
}
