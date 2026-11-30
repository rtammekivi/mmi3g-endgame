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
    unsigned int len;
    void *entries;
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

extern char s_at_cmgs[] __asm__("s_0835acf8");
int GPhoneJob_Trigger(void *j) __asm__("FUN_08167388");
int GPhoneSms_Cmgs(struct GPhoneSms *s, void (*done)(struct GPhoneSms *, unsigned int), struct GPhonePdu *msg) __asm__("FUN_081a8690");

int GPhoneSms_Cmgs(struct GPhoneSms *s, void (*done)(struct GPhoneSms *, unsigned int), struct GPhonePdu *msg)
{
    int ret = 0;
    if (msg == 0)
        ret = -1;
    else if (GPhoneJob_GetState(s->job) == 0) {
        int n = msg->len - msg->hdr;
        StarRec_PAL_sprintf(s->cmd, s_at_cmgs, n);
        if (GPhoneJob_Start(s->job, s->cmd, 100, 0, 30000, done, s) != 0)
            ret = -2;
    } else
        ret = GPhoneJob_Trigger(s->job);
    return ret;
}
