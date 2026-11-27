/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneParam {
    int type;
    int val;
    char data[52];
};

struct GPhoneBlob {
    int type;
    void *data;
    int len;
};

struct GPhoneCtx {
    int a;
    int b;
};

struct GPhoneEvent {
    int id;
    int code;
    int status;
    int arg;
    struct GPhoneParam param;
    struct GPhoneParam reqParam;
    struct GPhoneCtx ctx;
};

struct GPhoneReq {
    int id;
    int code;
    struct GPhoneParam param;
    struct GPhoneCtx ctx;
};

typedef void (*GPhoneCb)(void *owner, struct GPhoneEvent *ev);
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
    char f4[0x38 - 0x4];
    char f38[0x40 - 0x38];
    char loader[0x464 - 0x40];
    char sm[0x46e4 - 0x464];
    char q[0x4710 - 0x46e4];
    char qbuf[0x4ff8 - 0x4710];
    int p;
    char pad4ffc[0x5044 - 0x4ffc];
    int a;
    char pad5048[0x5094 - 0x5048];
    char info[0x50fc - 0x5094];
    char pad50fc[0x5120 - 0x50fc];
    void *cbArg;
    GPhoneCb cb;
    void *owner;
};

void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
void *memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08047040");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int MsgQ_Init(void *q, int size, int count, void *buf) __asm__("FUN_08159474");
int MsgQ_DeInit(void *q) __asm__("FUN_081594e0");
int GPhoneSm_Init(void *sm, struct GPhone *g, void *arg) __asm__("FUN_0815caec");
int GPhoneSm_Connect(void *sm, void *a, struct GPhoneParam *p, void *b) __asm__("FUN_0815cba8");
int GPhoneSm_DeInit(void *sm) __asm__("FUN_0815cb54");
int GPhoneSm_Disconnect(void *sm) __asm__("FUN_0815ccb0");
int GPhoneLoader_Start(void *l, void *a, void *b, int c) __asm__("FUN_0816265c");
int GPhoneLoader_Poll(void *l, struct GPhoneParam *p) __asm__("FUN_08162d2c");
int GPhoneLoader_GetInfo(void *l, void *info) __asm__("FUN_08162854");
int GPhoneLoader_Stop(void *l) __asm__("FUN_081628f0");

extern struct GPhoneHandlerEntry gphone_handlers[] __asm__("d_083a0907+69837");
extern char gphone_state[] __asm__("d_083b7075+3343");
extern const char s_06X[] __asm__("s_083508f8");

GPhoneHandler GPhone_FindHandler(int code, struct GPhoneHandlerEntry *t) __asm__("FUN_081587e0");
void GPhone_SendParamEvent(struct GPhone *g, struct GPhoneParam *p) __asm__("FUN_0815880c");
void GPhone_SendBlobEvent(struct GPhone *g, struct GPhoneBlob *b) __asm__("FUN_08158874");
void GPhone_CompleteReq(struct GPhone *g, struct GPhoneReq *req, struct GPhoneParam *p) __asm__("FUN_081588d8");
void GPhone_FailReq(struct GPhone *g, struct GPhoneReq *req, int status, int arg) __asm__("FUN_08158994");
void GPhone_GetParam(struct GPhone *g, int type, struct GPhoneParam *p) __asm__("FUN_08158a50");
void GPhone_NotifyParam(struct GPhone *g, int type) __asm__("FUN_08158a94");
void GPhone_ExecReject(struct GPhone *g, struct GPhoneReq *req) __asm__("FUN_08158acc");
void GPhone_ExecDisconnect(struct GPhone *g, struct GPhoneReq *req) __asm__("FUN_08158ae4");
void GPhone_ExecGetParam(struct GPhone *g, struct GPhoneReq *req) __asm__("FUN_08158b50");
void GPhone_ExecLoad(struct GPhone *g, struct GPhoneReq *req) __asm__("FUN_08158ba4");
void GPhone_ExecConnect(struct GPhone *g, struct GPhoneReq *req) __asm__("FUN_08158c88");
void GPhone_ExecQuery(struct GPhone *g, struct GPhoneReq *req) __asm__("FUN_08158d38");
int GPhone_SendParam(struct GPhone *g, struct GPhoneParam *p) __asm__("FUN_08158d8c");
int GPhone_SendBlob(struct GPhone *g, struct GPhoneBlob *b) __asm__("FUN_08158db0");
int GPhone_Dispatch(struct GPhone *g, struct GPhoneReq *req, int status, int arg) __asm__("FUN_08158dd4");
int GPhone_Complete(struct GPhone *g, struct GPhoneReq *req, struct GPhoneParam *p) __asm__("FUN_08158e34");
void *GPhone_GetInfo(struct GPhone *g) __asm__("FUN_08158e58");
int GPhone_Init(struct GPhone *g, void *owner, GPhoneCb cb, void *arg) __asm__("FUN_08158e7c");
int GPhone_DeInit(struct GPhone *g) __asm__("FUN_08158f30");

int GPhone_Init(struct GPhone *g, void *owner, GPhoneCb cb, void *arg)
{
    int ret;

    if (g == 0)
        return -9999;
    ret = -1001;
    if (cb != 0) {
        ret = -1002;
        if (arg != 0) {
            ret = -100;
            if (!g->init) {
    StarRec_PAL_memset(g, 0, sizeof *g);
    g->cb = cb;
    g->cbArg = arg;
    g->owner = owner;
    ret = MsgQ_Init(g->q, 30, 76, g->qbuf);
    if (ret == 0) {
        ret = GPhoneSm_Init(g->sm, g, arg);
        if (ret == 0)
            g->init = 1;
        else
            MsgQ_DeInit(g->q);
    }
            }
        }
    }
    return ret;
}

static char *sGPhone_State(struct GPhone *g)
{
    char *s = gphone_state + 7;

    StarRec_PAL_sprintf(gphone_state, s_06X, g);
    *s++ = g->init ? 'I' : '-';
    *s++ = g->open ? 'O' : '-';
    *s++ = g->p ? 'p' : '-';
    *s++ = g->a ? 'a' : '-';
    *s++ = g->loading ? 'L' : '-';
    *s++ = g->data ? 'D' : '-';
    *s++ = g->haveInfo ? 'H' : '-';
    *s++ = g->busy ? '!' : '-';
    *s++ = ' ';
    *s = 0;
    return gphone_state;
}

int GPhone_DeInit(struct GPhone *g)
{
    int ret;

    sGPhone_State(g);
    ret = -100;
    if (g->init) {
        g->init = 0;
        ret = GPhoneSm_DeInit(g->sm);
        MsgQ_DeInit(g->q);
    }
    return ret;
}
