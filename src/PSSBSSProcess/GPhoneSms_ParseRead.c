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
    char pad7c[0x124 - 0x7c];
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
    union {
        unsigned short idx;
        char raw[60];
    } resp;
    char pad174[0x2a0 - 0x174];
    int mem1;
    int mem2;
    int mem3;
    int mode;
    int f2b0;
    int f2b4;
    char pad2b8[0x2cc - 0x2b8];
};

int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneParse_UInt(char **p, int *status, unsigned int *out, char c) __asm__("FUN_08163a84");
int GPhoneParse_QuotedString(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163b5c");
unsigned int GPhoneParse_SkipTo(char **p, int *status, unsigned int max, char c) __asm__("FUN_08163a2a");

void GPhoneSms_ParseRead(struct GPhoneSms *s, char **line, int *status) __asm__("FUN_081a6f0c");

void GPhoneSms_ParseRead(struct GPhoneSms *s, char **line, int *status)
{
    unsigned int stat = 0;
    unsigned int ok;
    struct GPhoneReq *r = s->req;
    struct GPhoneBuf *b;
    if (GPhoneJob_GetState(s->job) == 3 && (r->code == 56 || r->code == 54)) {
        b = &r->buf;
        GPhoneParse_UInt(line, status, &stat, ',');
        if (**line == '"')
            GPhoneParse_QuotedString(line, status, b->entries->alpha, 41, ',');
        else {
            GPhoneParse_SkipTo(line, status, 1, ',');
            b->entries->alpha[0] = 0;
        }
        GPhoneParse_UInt(line, status, &b->entries->length, 0);
        if (*status == 1) {
            if (stat <= 3) {
                b->entries->stat = stat;
                b->entries->index = (int)b->buf;
            }
        } else
            s->err = 1;
    } else if (s->job2 != 0 && GPhoneJob_GetState(s->job2) == 3 && s->req2->code == 53) {
        struct GPhoneBuf *b = &s->req2->buf;
        if (GPhoneParse_UInt(line, status, &stat, ',') != 0) {
            GPhoneParse_SkipTo(line, status, 1, ',');
            GPhoneParse_UInt(line, status, &ok, 0);
        } else
            ok = 1;
        if (ok != 0 && ((unsigned int)b->buf & (1 << stat)) != 0)
            s->f2b4 = s->f2b0;
    } else {
        s->unexpected = 1;
        *status = 2;
    }
}
