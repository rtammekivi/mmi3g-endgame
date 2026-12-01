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
    char *buf;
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
    int f08;
    int f0c;
    int unexpected;
    int f14;
    int f18;
    struct GPhoneSrv *srv;
    struct GPhoneTaskList tl;
    void *job;
    void *job2;
    char ownJob[32];
    int f64;
    char cmd[100];
    char cmd2[100];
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
    unsigned int count;
    unsigned int max;
    int f2c0;
    void (*cb)(void *ctx);
    void *ctx;
};

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
void GPhoneSms_Done(struct GPhoneSms *s, unsigned int status) __asm__("FUN_081a74d0");

int GPhoneSms_SetStorage(struct GPhoneSms *s, void (*cb)(struct GPhoneSms *s, unsigned int status), unsigned int mem, unsigned int which, int alt) __asm__("FUN_081a7748");
int GPhoneSms_QueryStorage(struct GPhoneSms *s, void (*cb)(struct GPhoneSms *s, unsigned int status), int alt) __asm__("FUN_081a7874");
void GPhoneSms_Delete(struct GPhoneSms *s, struct GPhoneReq *req) __asm__("FUN_081a7910");
void GPhoneSms_StepDone(struct GPhoneSms *s, unsigned int status) __asm__("FUN_081a7544");

void GPhoneSms_Delete(struct GPhoneSms *s, struct GPhoneReq *req)
{
    int zero = 0;
    __asm__ ("" : "+r"(zero));
    unsigned int *mem = (unsigned int *)&req->buf.buf;
    void (*cb)(struct GPhoneSms *s, unsigned int status);
    if (GPhoneJob_GetState(s->job) != 0)
        goto out;
    if (s->req == 0) {
        s->req = req;
        StarRec_PAL_memset(&s->resp, 0, sizeof s->resp);
        s->err = zero;
        s->f18 = zero;
        goto out;
    }
    if (s->err != 0)
        goto fail;
    if (s->unexpected != 0) {
        s->f08 = zero;
        s->unexpected = zero;
        goto out;
    }
    if (s->mem1 != (int)req->buf.buf && s->f08 != 0 && s->f18 != 0) {
        GPhoneSrv_Dispatch(s->srv, req, 3, 0);
        goto out;
    }
    if (s->mem1 != *mem && s->f08 != 0) {
        if (GPhoneSms_SetStorage(s, GPhoneSms_StepDone, *mem, 0, 0) != 0) {
            GPhoneSrv_Dispatch(s->srv, req, 4, 0);
            goto out;
        }
        s->f18 = 1;
        goto out;
    }
    if (s->f08 == 0) {
        s->f14 = 0;
        if (GPhoneSms_QueryStorage(s, GPhoneSms_StepDone, 0) == 0)
            goto out;
    } else {
        s->f14 = 1;
        if (GPhoneSms_QueryStorage(s, GPhoneSms_Done, 0) == 0)
            goto out;
    }
fail:
    GPhoneSrv_Dispatch(s->srv, req, 5, 0);
out:
    if (req->id == 0)
        s->req = 0;
}
