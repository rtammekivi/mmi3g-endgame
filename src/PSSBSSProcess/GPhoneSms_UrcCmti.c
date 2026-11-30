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
    union {
        struct {
            unsigned int idx : 11;
            unsigned int mem : 5;
        } f;
        int w;
    } newMsg;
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

struct GPhoneParam {
    unsigned int type;
    int val;
    char data[52];
};

extern char empty[] __asm__("d_0835ab94");

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int GPhoneParse_QuotedString(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163b5c");
int GPhoneParse_UInt(char **p, int *status, unsigned int *out, char c) __asm__("FUN_08163a84");
int GPhoneSrv_SendParam(struct GPhoneSrv *s, struct GPhoneParam *p) __asm__("FUN_0815b2b0");
int GPhoneSms_MemFromName(const char *name, unsigned int *mem) __asm__("FUN_081a87b4");

void GPhoneSms_UrcCmti(struct GPhoneSms *s, char **p, int *status) __asm__("FUN_081a8a84");

void GPhoneSms_UrcCmti(struct GPhoneSms *s, char **p, int *status)
{
    char name[10];
    struct GPhoneParam prm;
    unsigned int idx = 0;
    unsigned int mem;

    name[0] = empty[0];
    memset(name + 1, 0, 9);
    GPhoneParse_QuotedString(p, status, name, 10, ',');
    GPhoneParse_UInt(p, status, &idx, 0);
    if (*status == 1) {
        if (GPhoneSms_MemFromName(name, &mem) == 0) {
            s->newMsg.f.idx = idx;
            s->newMsg.f.mem = mem;
            StarRec_PAL_memset(&prm, 0, sizeof prm);
            prm.type = 20;
            prm.val = s->newMsg.w;
            GPhoneSrv_SendParam(s->srv, &prm);
        }
    } else
        s->err = 1;
}
