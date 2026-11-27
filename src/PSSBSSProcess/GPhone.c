/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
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

GPhoneHandler GPhone_FindHandler(int code, struct GPhoneHandlerEntry *t)
{
    GPhoneHandler fn = 0;
    int i;

    for (i = 0; t[i].code != 0 && t[i].fn != 0; i++) {
        if (t[i].code == code) {
            fn = t[i].fn;
            break;
        }
    }
    return fn;
}

void GPhone_SendParamEvent(struct GPhone *g, struct GPhoneParam *p)
{
    struct GPhoneEvent ev;

    memset(&ev, 0, sizeof ev);
    if ((unsigned)(p->type - 1) < 32) {
        ev.id = 0;
        ev.code = 1;
        ev.status = 6;
        memcpy(&ev.param, p, sizeof ev.param);
        g->cb(g->owner, &ev);
    }
}

void GPhone_SendBlobEvent(struct GPhone *g, struct GPhoneBlob *b)
{
    struct GPhoneEvent ev;

    memset(&ev, 0, sizeof ev);
    if ((unsigned)(b->type - 1) < 20) {
        ev.id = 0;
        ev.code = 3;
        ev.status = 6;
        *(struct GPhoneBlob *)&ev.param = *b;
        g->cb(g->owner, &ev);
    }
}

void GPhone_CompleteReq(struct GPhone *g, struct GPhoneReq *req, struct GPhoneParam *p)
{
    struct GPhoneEvent ev;
    struct GPhoneBlob b;

    memset(&ev, 0, sizeof ev);
    ev.id = req->id;
    ev.status = 0;
    ev.code = req->code;
    memcpy(&ev.reqParam, &req->param, sizeof ev.reqParam);
    ev.ctx = req->ctx;
    if (p != 0)
        memcpy(&ev.param, p, sizeof ev.param);
    b.type = 19;
    b.data = &ev;
    b.len = sizeof ev;
    GPhone_SendBlobEvent(g, &b);
    if (req->id != 0) {
        g->cb(g->owner, &ev);
        if (req->code == 7)
            g->busy = 0;
        req->id = 0;
    }
}

void GPhone_FailReq(struct GPhone *g, struct GPhoneReq *req, int status, int arg)
{
    struct GPhoneEvent ev;
    struct GPhoneBlob b;

    memset(&ev, 0, sizeof ev);
    if ((unsigned)(status - 1) > 5)
        status = 5;
    ev.id = req->id;
    ev.code = req->code;
    ev.status = status;
    ev.arg = arg;
    memcpy(&ev.reqParam, &req->param, sizeof ev.reqParam);
    ev.ctx = req->ctx;
    b.type = 19;
    b.data = &ev;
    b.len = sizeof ev;
    GPhone_SendBlobEvent(g, &b);
    if (req->id != 0) {
        g->cb(g->owner, &ev);
        if (req->code == 7)
            g->busy = 0;
        req->id = 0;
    }
}

void GPhone_GetParam(struct GPhone *g, int type, struct GPhoneParam *p)
{
    StarRec_PAL_memset(p, 0, sizeof *p);
    p->type = type;
    if (type == 13)
        p->val = g->data;
    else
        p->type = 33;
}

void GPhone_NotifyParam(struct GPhone *g, int type)
{
    struct GPhoneParam p;

    GPhone_GetParam(g, type, &p);
    if ((unsigned)p.type <= 32)
        GPhone_SendParamEvent(g, &p);
}

void GPhone_ExecReject(struct GPhone *g, struct GPhoneReq *req)
{
    GPhone_FailReq(g, req, 4, 0);
}

void GPhone_ExecDisconnect(struct GPhone *g, struct GPhoneReq *req)
{
    if (!g->data) {
        GPhone_FailReq(g, req, 3, 0);
        return;
    }
    g->haveInfo = 0;
    g->data = 0;
    GPhoneSm_Disconnect(g->sm);
    GPhone_NotifyParam(g, 13);
    GPhone_CompleteReq(g, req, 0);
}

void GPhone_ExecGetParam(struct GPhone *g, struct GPhoneReq *req)
{
    struct GPhoneParam p;

    GPhone_GetParam(g, req->param.type, &p);
    if ((unsigned)p.type <= 32)
        GPhone_CompleteReq(g, req, &p);
    else
        GPhone_FailReq(g, req, 4, 0);
}

void GPhone_ExecLoad(struct GPhone *g, struct GPhoneReq *req)
{
    struct GPhoneParam p;
    int r;

    if (g->data) {
        GPhone_FailReq(g, req, 3, 0);
        return;
    }
    if (!g->loading) {
        GPhoneLoader_Start(g->loader, g->f4, g->f38, (int)g->cbArg);
        g->haveInfo = 0;
        g->loading = 1;
    }
    if (g->loading) {
        r = GPhoneLoader_Poll(g->loader, &p);
        if (r > 0) {
            if (GPhoneLoader_GetInfo(g->loader, g->info) == 0)
                g->haveInfo = 1;
            GPhoneLoader_Stop(g->loader);
            g->loading = 0;
            GPhone_CompleteReq(g, req, &p);
        } else if (r < 0) {
            GPhoneLoader_Stop(g->loader);
            g->loading = 0;
            GPhone_FailReq(g, req, 5, 0);
        }
    }
}

void GPhone_ExecConnect(struct GPhone *g, struct GPhoneReq *req)
{
    if (g->data)
        GPhoneSm_Disconnect(g->sm);
    if (GPhoneSm_Connect(g->sm, g->f4, &req->param, g->f38) == 0) {
        if (!g->data) {
            g->data = 1;
            GPhone_NotifyParam(g, 13);
        }
        GPhone_CompleteReq(g, req, 0);
    } else {
        if (g->data) {
            g->data = 0;
            GPhone_NotifyParam(g, 13);
        }
        GPhone_FailReq(g, req, 5, 0);
    }
}

void GPhone_ExecQuery(struct GPhone *g, struct GPhoneReq *req)
{
    if (GPhone_FindHandler(req->param.type, gphone_handlers) != 0)
        GPhone_CompleteReq(g, req, 0);
    else
        GPhone_FailReq(g, req, 4, 0);
}

int GPhone_SendParam(struct GPhone *g, struct GPhoneParam *p)
{
    if (g == 0)
        return -9999;
    GPhone_SendParamEvent(g, p);
    return 0;
}

int GPhone_SendBlob(struct GPhone *g, struct GPhoneBlob *b)
{
    if (g == 0)
        return -9999;
    GPhone_SendBlobEvent(g, b);
    return 0;
}

int GPhone_Dispatch(struct GPhone *g, struct GPhoneReq *req, int status, int arg)
{
    GPhoneHandler fn;

    if (g == 0)
        return -9999;
    if (status == 2) {
        fn = GPhone_FindHandler(req->code, gphone_handlers);
        if (fn != 0)
            fn(g, req);
        else
            GPhone_FailReq(g, req, 2, arg);
    } else
        GPhone_FailReq(g, req, status, arg);
    return 0;
}

int GPhone_Complete(struct GPhone *g, struct GPhoneReq *req, struct GPhoneParam *p)
{
    if (g == 0)
        return -9999;
    GPhone_CompleteReq(g, req, p);
    return 0;
}

void *GPhone_GetInfo(struct GPhone *g)
{
    if (g->haveInfo)
        return g->info;
    return 0;
}
