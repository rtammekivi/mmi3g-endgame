/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneParam {
    int type;
    int val;
    char data[52];
};

struct GPhoneCtx {
    int a;
    int b;
};

struct GPhoneReq {
    int id;
    int code;
    struct GPhoneParam param;
    struct GPhoneCtx ctx;
};

typedef void (*GPhoneHandler)(void *g, struct GPhoneReq *req);

struct GPhoneHandlerEntry {
    int code;
    GPhoneHandler fn;
};

struct GPhone {
    unsigned init : 1;
    unsigned open : 1;
    unsigned data : 1;
    unsigned busy : 1;
    unsigned loading : 1;
    unsigned haveInfo : 1;
    unsigned : 26;
    char f4[0x40 - 0x4];
    char loader[0x464 - 0x40];
    char sm[0x46e4 - 0x464];
    char q[0x4710 - 0x46e4];
    char qbuf[0x4ff8 - 0x4710];
    struct GPhoneReq cur;
    struct GPhoneReq pending;
};

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int MsgQ_Get(void *q, void *msg) __asm__("FUN_081595b4");
int MsgQ_Peek(void *q, int idx, void *msg) __asm__("FUN_08159640");
int MsgQ_Remove(void *q, void *msg, int idx) __asm__("FUN_081596cc");
int MsgQ_Count(void *q) __asm__("FUN_081597d8");
int GPhoneSm_Process(void *sm, struct GPhoneReq *req) __asm__("FUN_0815cd1c");
GPhoneHandler GPhone_FindHandler(int code, struct GPhoneHandlerEntry *t) __asm__("FUN_081587e0");
void GPhone_CompleteReq(struct GPhone *g, struct GPhoneReq *req, struct GPhoneParam *p) __asm__("FUN_081588d8");
void GPhone_FailReq(struct GPhone *g, struct GPhoneReq *req, int status, int arg) __asm__("FUN_08158994");

extern struct GPhoneHandlerEntry gphone_handlers[] __asm__("d_083a0907+69837");

int GPhone_Process(struct GPhone *g) __asm__("FUN_0815925c");

static __inline__ int sGPhone_TakeByCode(void *q, int code, struct GPhoneReq *out)
{
    struct GPhoneReq *p;
    int i = 0;
    int found = 0;

    do {
        if (MsgQ_Peek(q, i, &p) == 0) {
            if (p->code == code) {
                MsgQ_Remove(q, out, i);
                found = 1;
            } else
                i++;
        } else {
            StarRec_PAL_memset(out, 0, sizeof *out);
            break;
        }
    } while (!found);
    return found;
}

static __inline__ int sGPhone_TakeById(void *q, int id, struct GPhoneReq *out)
{
    struct GPhoneReq *p;
    int i = 0;
    int found = 0;

    do {
        if (MsgQ_Peek(q, i, &p) == 0) {
            if (p->id == id) {
                MsgQ_Remove(q, out, i);
                found = 1;
            } else
                i++;
        } else {
            StarRec_PAL_memset(out, 0, sizeof *out);
            break;
        }
    } while (!found);
    return found;
}

int GPhone_Process(struct GPhone *g)
{
    struct GPhoneReq tmp;
    unsigned count = 0;
    int ret = 0;
    struct GPhoneReq *req;
    GPhoneHandler h;

    if (g == 0)
        return -9999;
    if (!g->init)
        ret = -100;
    else {
    do {
        if (g->pending.id == 0) {
            while (sGPhone_TakeByCode(g->q, 4, &g->pending) == 1) {
                if (g->cur.id == g->pending.param.type)
                    GPhone_FailReq(g, &g->cur, 1, 0);
                else if (sGPhone_TakeById(g->q, g->pending.param.type, &tmp) == 1)
                    GPhone_FailReq(g, &tmp, 1, 0);
                else
                    break;
                GPhone_CompleteReq(g, &g->pending, 0);
            }
        }
        if (g->pending.id != 0)
            req = &g->pending;
        else {
            req = &g->cur;
            if (g->cur.id == 0)
                MsgQ_Get(g->q, req);
        }
        if (g->busy) {
            if (req->id == 0)
                g->busy = 0;
            else {
                h = GPhone_FindHandler(req->code, gphone_handlers);
                if (h != 0)
                    h(g, req);
                else
                    GPhone_FailReq(g, req, 1, 0);
            }
        } else
            GPhoneSm_Process(g->sm, req);
    } while (count++ <= 9 && g->busy);
    if (req->id == 0)
        ret = MsgQ_Count(g->q);
    }
    return ret;
}
