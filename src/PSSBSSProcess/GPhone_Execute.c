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

struct GPhoneReq {
    int id;
    int code;
    struct GPhoneParam param;
    struct GPhoneCtx ctx;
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
    int seq;
};

int MsgQ_Put(void *q, const void *msg) __asm__("FUN_08159514");
void GPhone_SendBlobEvent(struct GPhone *g, struct GPhoneBlob *b) __asm__("FUN_08158874");

int GPhone_Execute(struct GPhone *g, struct GPhoneReq *req, int *id) __asm__("FUN_081591c8");

int GPhone_Execute(struct GPhone *g, struct GPhoneReq *req, int *id)
{
    struct GPhoneBlob blob;
    int ret;

    if (g == 0)
        return -9999;
    if (req == 0)
        ret = -1001;
    else if (!g->open)
        ret = -100;
    else {
        if (++g->seq == 0)
            g->seq = 1;
        req->id = g->seq;
        if (id != 0)
            *id = req->id;
        blob.type = 18;
        blob.data = req;
        blob.len = sizeof *req;
        GPhone_SendBlobEvent(g, &blob);
        ret = MsgQ_Put(g->q, req);
        if (ret == 0 && req->code == 7)
            g->busy = 1;
    }
    return ret;
}
