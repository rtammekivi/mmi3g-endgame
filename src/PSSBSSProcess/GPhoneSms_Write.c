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
    int buf;
    struct GPhonePdu *pdu;
    int stat;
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

struct GPhonePdu {
    int len;
    char pad04[0xcc - 0x04];
    int hdr;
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
void GPhoneSms_StepDone(struct GPhoneSms *s, unsigned int status) __asm__("FUN_081a7544");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GPhoneJob_Start(void *j, char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout, void (*cb)(struct GPhoneSms *s, unsigned int status), struct GPhoneSms *s) __asm__("FUN_081672e4");

extern char s_at_cmgw[] __asm__("s_0835ace8");
int GPhoneJob_Trigger(void *j) __asm__("FUN_08167388");
void GPhoneSms_Write(struct GPhoneSms *s, struct GPhoneReq *r) __asm__("FUN_081a8518");

static int GPhoneSms_Cmgw(struct GPhoneSms *s, void (*done)(struct GPhoneSms *, unsigned int), struct GPhonePdu *msg, int stat)
{
    int ret = 0;
    if (msg == 0)
        ret = -1;
    else if (GPhoneJob_GetState(s->job) == 0) {
        int n = msg->len - msg->hdr;
        StarRec_PAL_sprintf(s->cmd, s_at_cmgw, n, stat);
        if (GPhoneJob_Start(s->job, s->cmd, 100, 0, 30000, done, s) != 0)
            ret = -2;
    } else
        ret = GPhoneJob_Trigger(s->job);
    return ret;
}

void GPhoneSms_Write(struct GPhoneSms *s, struct GPhoneReq *r)
{
    int ret = 0;
    struct GPhoneBuf *b = &r->buf;
    if (GPhoneJob_GetState(s->job) == 0) {
        if (s->req == 0) {
            s->req = r;
            StarRec_PAL_memset(&s->resp, 0, sizeof s->resp);
            s->err = ret;
            s->f18 = ret;
        } else if (s->err != 0)
            GPhoneSrv_Dispatch(s->srv, r, 5, 0);
        else if (s->unexpected != 0) {
            s->f08 = ret;
            s->unexpected = ret;
        } else if (s->mem1 != r->buf.buf && s->f08 != 0 && s->f18 != 0)
            GPhoneSrv_Dispatch(s->srv, r, 3, 0);
        else if (s->mem2 != b->buf && s->f08 != 0) {
            if ((ret = GPhoneSms_SetStorage(s, GPhoneSms_StepDone, b->buf, 1, 0)) != 0)
                GPhoneSrv_Dispatch(s->srv, r, 4, 0);
            else
                s->f18 = 1;
        } else {
            if (s->f08 == 0) {
                s->f14 = 0;
                if (GPhoneSms_QueryStorage(s, GPhoneSms_StepDone, 0) != 0)
                    GPhoneSrv_Dispatch(s->srv, r, 5, 0);
            } else if (GPhoneSms_Cmgw(s, GPhoneSms_Done, b->pdu, b->stat) != 0)
                GPhoneSrv_Dispatch(s->srv, r, 5, 0);
        }
    }
    if (r->id == 0)
        s->req = 0;
}
