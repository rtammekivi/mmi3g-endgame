/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct smlt;

struct smlt_note {
    int ev;
    int status;
    struct smlt *t;
    void *a;
    struct smlt_peer *b;
};

struct smlt_peer {
    int f0;
    int ready;
};

struct smlt_cb {
    void (*fn)(struct smlt_note *n);
};

struct smlt {
    void *f0;
    struct smlt_peer *peer;
    void *buf;
    void *msg;
    int f16;
    int done;
    int f24;
    int f28;
    struct smlt_cb *cb;
};

void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");

void smlt_Notify(int ev, struct smlt *t, int status) __asm__("FUN_080b3b80");

void smlt_Notify(int ev, struct smlt *t, int status)
{
    struct smlt_note n;

    n.ev = ev;
    n.status = status;
    n.t = t;
    switch (ev) {
    case 1:
        n.a = t->f0;
        n.b = t->peer;
        t->done = 0;
        t->f0 = 0;
        t->peer = 0;
        if (n.b->ready == 0 || status != 0)
            t->done = 1;
        break;
    case 2:
        if (status != 0) {
            internStarRec_PAL_free(t->buf);
            t->buf = 0;
            t->msg = 0;
        }
        n.a = t->buf;
        n.b = t->msg;
        t->done = 1;
        t->buf = 0;
        t->msg = 0;
        break;
    }
    t->cb->fn(&n);
}
