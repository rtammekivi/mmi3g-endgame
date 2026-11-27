/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DialUp {
    void *owner;
    void *msgMgr;
    void *procList;
};

struct DialUpCall {
    const char *name;
    const char *args;
    const char *result;
    int (*cb)(struct DialUp *d, void *req);
};

void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
int DialUp_ProcListCreate(void **list) __asm__("FUN_08161c7c");
int GCFMsgMgr_Init(void **m, int n, const char *name, int prio) __asm__("FUN_08047350");
int DialUp_ProcListDestroy(void **list) __asm__("FUN_08161ca8");
int GCFMsgMgr_DeInit(void **m) __asm__("FUN_08046d68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int CDispatcher_AddCallMsgListener(void *owner, void *dispatcher, const char *msg, const char *a, const char *b,
                                   int (*cb)(struct DialUp *d, void *req), void *ctx) __asm__("FUN_080481c0");
int DialUp_Init(struct DialUp **pp, void *owner, void *cfg, void **dispatcher) __asm__("FUN_0816144c");

extern const char str_msgMgrThread[] __asm__("s_08351b5c");
extern const struct DialUpCall dialup_calls[] __asm__("d_08351b73+1");

int DialUp_Init(struct DialUp **pp, void *owner, void *cfg, void **dispatcher)
{
    struct DialUp *d;
    unsigned int i;
    const struct DialUpCall *c;

    if (pp == 0 || owner == 0 || cfg == 0 || dispatcher == 0)
        return 1;
    d = internStarRec_PAL_calloc(1, 12);
    if (d == 0)
        return 1;
    d->owner = owner;
    d->msgMgr = 0;
    if (DialUp_ProcListCreate(&d->procList) == 0) {
        internStarRec_PAL_free(d);
        return 1;
    }
    if (GCFMsgMgr_Init(&d->msgMgr, 10, str_msgMgrThread, 3) != 0) {
        DialUp_ProcListDestroy(&d->procList);
        internStarRec_PAL_free(d);
        return 1;
    }
    for (i = 0; i < 4; i++) {
        c = &dialup_calls[i];
        if (CDispatcher_AddCallMsgListener(owner, *dispatcher, c->name, c->args, c->result, c->cb, d) != 0) {
            DialUp_ProcListDestroy(&d->procList);
            GCFMsgMgr_DeInit(&d->msgMgr);
            internStarRec_PAL_free(d);
            return 1;
        }
    }
    *pp = d;
    return 0;
}
