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
    char pad2b8[0x2cc - 0x2b8];
};

int GPhoneParse_UInt(char **p, int *status, unsigned int *out, char c) __asm__("FUN_08163a84");

void GPhoneSms_ParseCmss(struct GPhoneSms *s, char **line, int *status) __asm__("FUN_081a7128");

void GPhoneSms_ParseCmss(struct GPhoneSms *s, char **line, int *status)
{
    union GPhoneSmsResp *rsp = &s->resp;
    struct GPhoneReq *r = s->req;
    unsigned int v = 0;
    if (r == 0 || r->code != 62) {
        s->unexpected = 1;
        *status = 2;
    } else {
        GPhoneParse_UInt(line, status, &v, ',');
        if (*status == 1)
            rsp->val = v;
        else
            s->err = 1;
    }
}

