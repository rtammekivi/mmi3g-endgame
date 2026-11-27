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

extern char s_at_cpms_1[] __asm__("s_0835ac60");
extern char s_at_cpms_2[] __asm__("s_0835ac70");
extern char s_at_cpms_3[] __asm__("s_0835ac84");

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneJob_Trigger(void *j) __asm__("FUN_08167388");
int GPhoneJob_Start(void *j, char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout, void (*cb)(struct GPhoneSms *s, unsigned int status), struct GPhoneSms *s) __asm__("FUN_081672e4");

const char *GPhoneSms_MemName(unsigned int mem) __asm__("FUN_081a76e4");
int GPhoneSms_SetStorage(struct GPhoneSms *s, void (*cb)(struct GPhoneSms *s, unsigned int status), unsigned int mem, unsigned int which, int alt) __asm__("FUN_081a7748");

int GPhoneSms_SetStorage(struct GPhoneSms *s, void (*cb)(struct GPhoneSms *s, unsigned int status), unsigned int mem, unsigned int which, int alt)
{
    int ret = 0;
    char *cmd;
    const char *m1;
    const char *m2;
    void *job;
    const char *m3;
    if (alt != 0) {
        job = s->job2;
        cmd = s->cmd2;
    } else {
        job = s->job;
        cmd = s->cmd;
    }
    m1 = GPhoneSms_MemName(s->mem1);
    m2 = GPhoneSms_MemName(s->mem2);
    m3 = GPhoneSms_MemName(mem);
    if (*m3 == 0)
        ret = -1;
    else if (GPhoneJob_GetState(job) == 0) {
        switch (which) {
        case 0:
            StarRec_PAL_sprintf(cmd, s_at_cpms_1, m3);
            break;
        case 1:
            StarRec_PAL_sprintf(cmd, s_at_cpms_2, m1, m3);
            break;
        case 2:
            StarRec_PAL_sprintf(cmd, s_at_cpms_3, m1, m2, m3);
            break;
        default:
            ret = -1;
            break;
        }
        if (ret == 0) {
            if (GPhoneJob_Start(job, cmd, 100, 0, 5000, cb, s) != 0)
                ret = -2;
            else {
                s->f0c = ret;
                s->f08 = ret;
                s->mem1 = 6;
                s->mem2 = 6;
                s->mem3 = 6;
            }
        }
    } else
        ret = GPhoneJob_Trigger(s->job);
    return ret;
}
