/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneTask {
    int id;
    unsigned int arg;
    unsigned int arg2;
    unsigned int timeout;
    unsigned int deadline;
};

struct GPhoneTaskList {
    struct GPhoneTask *tasks;
    int count;
    int current;
    int (*getState)(int id, int *state);
    int (*notify)(int id, int event);
    unsigned int deadline;
    int pending;
};

struct GPhoneSmsEntry {
    int index;
    int stat;
    char alpha[0x7c - 0x08];
    unsigned int length;
};

struct GPhoneBuf {
    void *buf;
    unsigned int len;
    struct GPhoneSmsEntry *entries;
};

struct GPhoneReq {
    int id;
    int code;
    struct GPhoneBuf buf;
};

union GPhoneSmsResp {
    unsigned short idx;
    unsigned int val;
    char raw[60];
};

struct GPhoneSmsMsg {
    int valid;
    int f4;
    char alpha[0x34 - 0x08];
    char pdu[0x124 - 0x34];
    unsigned int length;
};

struct GPhoneSms {
    int open;
    int err;
    char pad08[0x10 - 0x08];
    int unexpected;
    char pad14[0x1c - 0x14];
    struct GPhoneSrv *srv;
    struct GPhoneTaskList tl;
    void *job;
    void *job2;
    char ownJob[32];
    int f64;
    char cmd[100];
    char padcc[0x130 - 0xcc];
    struct GPhoneReq *req;
    struct GPhoneReq *req2;
    union GPhoneSmsResp resp;
    char pad174[0x178 - 0x174];
    struct GPhoneSmsMsg msg;
    int mem1;
    int mem2;
    int mem3;
    int mode;
    int f2b0;
    int f2b4;
    int f2b8;
    char pad2bc[0x2c4 - 0x2bc];
    void (*cb)(void *ctx);
    void *ctx;
};

int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
void GPhoneSms_SendDone(struct GPhoneSms *s, unsigned int status) __asm__("FUN_081a7498");
void GPhoneSms_Done(struct GPhoneSms *s, unsigned int status) __asm__("FUN_081a74d0");
int GPhoneSms_Cmgs(struct GPhoneSms *s, void (*done)(struct GPhoneSms *, unsigned int), void *msg)
    __asm__("FUN_081a8690");

void GPhoneSms_Send(struct GPhoneSms *s, struct GPhoneReq *r, void (*cb)(void *ctx), void *ctx) __asm__("FUN_081a8720");

void GPhoneSms_Send(struct GPhoneSms *s, struct GPhoneReq *r, void (*cb)(void *ctx), void *ctx)
{
    void *msg = r->buf.buf;
    int ret;

    s->cb = cb;
    s->ctx = ctx;
    if (GPhoneJob_GetState(s->job) == 0) {
        s->req = r;
        StarRec_PAL_memset(&s->resp, 0, sizeof s->resp);
        if (s->cb != 0)
            ret = GPhoneSms_Cmgs(s, GPhoneSms_SendDone, msg);
        else
            ret = GPhoneSms_Cmgs(s, GPhoneSms_Done, msg);
        if (ret != 0)
            GPhoneSrv_Dispatch(s->srv, r, 5, 0);
    }
    if (r->id == 0)
        s->req = 0;
}
