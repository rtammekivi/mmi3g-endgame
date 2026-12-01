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

extern char s_at_cmgd[] __asm__("s_0835ac2c");
extern char s_at_smgr[] __asm__("s_0835ac38");

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, void *p) __asm__("FUN_0815b8ec");
int GPhoneJob_Start(void *j, char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout, void (*cb)(struct GPhoneSms *s, unsigned int status), struct GPhoneSms *s) __asm__("FUN_081672e4");

void GPhoneSms_DeleteStep(struct GPhoneSms *s, unsigned int status) __asm__("FUN_081a75a8");

void GPhoneSms_DeleteStep(struct GPhoneSms *s, unsigned int status)
{
    int z = 0;
    struct GPhoneReq *req = s->req2;
    __asm__ ("" : "+r" (z));
    if (status != 0) {
        GPhoneSrv_Dispatch(s->srv, req, 5, 0);
        return;
    }
    if (s->f2b4 != 0) {
        StarRec_PAL_sprintf(s->cmd2, s_at_cmgd, s->f2b4);
        s->f2b4 = z;
        if (GPhoneJob_Start(s->job2, s->cmd2, 250, 0, 8000, GPhoneSms_DeleteStep, s) != 0) {
            GPhoneSrv_Dispatch(s->srv, req, 5, 0);
            s->req2 = 0;
        }
    } else if (s->f2c0 == 0 || s->max <= s->count) {
        GPhoneSrv_Complete(s->srv, req, 0);
        s->req2 = 0;
    } else {
        s->f2b0++;
        StarRec_PAL_sprintf(s->cmd2, s_at_smgr, s->f2b0);
        if (GPhoneJob_Start(s->job2, s->cmd2, 250, 0, 5000, GPhoneSms_DeleteStep, s) != 0) {
            GPhoneSrv_Dispatch(s->srv, req, 5, 0);
            s->req2 = 0;
        }
    }
}
