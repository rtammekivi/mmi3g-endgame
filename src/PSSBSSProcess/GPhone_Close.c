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

int MsgQ_Get(void *q, void *msg) __asm__("FUN_081595b4");
int GPhoneSm_Disconnect(void *sm) __asm__("FUN_0815ccb0");
int GPhoneLoader_Stop(void *l) __asm__("FUN_081628f0");
void GPhone_FailReq(struct GPhone *g, struct GPhoneReq *req, int status, int arg) __asm__("FUN_08158994");
void GPhone_NotifyParam(struct GPhone *g, int type) __asm__("FUN_08158a94");

int GPhone_Close(struct GPhone *g) __asm__("FUN_081590e4");

int GPhone_Close(struct GPhone *g)
{
    int ret = 0;

    if (g == 0)
        return -9999;
    if (!g->open)
        ret = -100;
    else {
        g->open = 0;
        g->haveInfo = 0;
        if (g->cur.id != 0)
            GPhone_FailReq(g, &g->cur, 1, 0);
        while (MsgQ_Get(g->q, &g->cur) != 0)
            GPhone_FailReq(g, &g->cur, 1, 0);
        if (g->pending.id != 0)
            GPhone_FailReq(g, &g->pending, 1, 0);
        if (g->data) {
            g->data = 0;
            GPhoneSm_Disconnect(g->sm);
            GPhone_NotifyParam(g, 13);
        }
        if (g->loading) {
            g->loading = 0;
            GPhoneLoader_Stop(g->loader);
        }
    }
    return ret;
}
