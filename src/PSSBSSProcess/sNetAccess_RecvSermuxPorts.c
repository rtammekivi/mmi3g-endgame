/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MsgQueueStatus {
    int count;
    int f4;
    int max;
};

struct SermuxNode {
    struct SermuxNode *next;
    struct SermuxNode *prev;
};

struct SermuxXmit {
    struct SermuxNode link;
    void *data;
    unsigned int len;
    int status;
    int port;
    int sent;
};

struct SermuxRxInfo {
    int f0;
    int f4;
    unsigned int avail;
};

struct SermuxQueue {
    void *mux;
    int f4;
    int f8;
    struct SermuxNode head;
    char pad14[0x38 - 0x14];
    struct SermuxRxInfo info;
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

struct RxBuf {
    int f0;
    unsigned int used;
    unsigned char buf[132];
};

struct NetAccess {
    void *owner;
    char pad04[0x3d4 - 0x04];
    struct Sermux sermux;
    char pad50c[0x510 - 0x50c];
    unsigned int nports;
    char pad514[0x564 - 0x514];
    void *rxq[4];
    struct RxBuf rxb[4];
};

int MsgQueue_GetStatus(void *q, struct MsgQueueStatus *st) __asm__("FUN_08048428");
void *DPoolGet(void *pool) __asm__("FUN_0815d2dc");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void Sermux_RecvKick(struct SermuxQueue *q) __asm__("FUN_0815d5c0");

extern const char msg_dpoolGet[] __asm__("s_0834ba10");

void sNetAccess_RecvSermuxPorts(struct NetAccess *n) __asm__("FUN_08151234");

void sNetAccess_RecvSermuxPorts(struct NetAccess *n)
{
    struct MsgQueueStatus st;
    unsigned int i;
    struct Sermux *s = &n->sermux;

    for (i = 0; i < n->nports; i++) {
        MsgQueue_GetStatus(n->rxq[i], &st);
        if (st.count < st.max) {
            struct RxBuf *rb = &n->rxb[i];
            int port = i + 1;
            struct SermuxRxInfo *ri = &s->port[port].queue->info;
            unsigned int len = ri->avail;

            if (len != 0) {
                struct SermuxXmit *x;
                if (128 - rb->used < len)
                    len = 128 - rb->used;
                x = DPoolGet(s->port[port].pool);
                if (x == 0) {
                    CDispatcher_SendError2Router(n->owner, msg_dpoolGet);
                } else {
                    struct SermuxQueue *q;
                    struct SermuxNode *h;
                    x->data = rb->buf + rb->used;
                    x->len = len;
                    x->status = -1;
                    x->sent = 1;
                    x->port = port;
                    q = s->port[port].queue;
                    h = &q->head;
                    x->link.next = h->next;
                    x->link.prev = h;
                    h->next->prev = &x->link;
                    h->next = &x->link;
                    Sermux_RecvKick(q);
                    len = x->len;
                    rb->used += len;
                }
            }
        }
    }
}
