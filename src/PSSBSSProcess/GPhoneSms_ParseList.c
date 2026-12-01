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

struct GPhoneBuf {
    char *buf;
    unsigned int len;
};

struct GPhoneSmsEntry {
    int index;
    int stat;
    char alpha[0x7c - 0x08];
    char pad7c[0x124 - 0x7c];
    unsigned int length;
};

struct GPhoneReq {
    int id;
    int code;
    struct GPhoneBuf buf;
    struct GPhoneSmsEntry *entries;
};

struct GPhoneSmsCenter {
    int type;
    char num[84];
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

extern char s_at_csca_q[] __asm__("s_0835ab88");
extern char s_at_csca_e[] __asm__("s_0835abe8");
extern char s_at_csca_st[] __asm__("s_0835abf4");
extern char s_at_csca_s[] __asm__("s_0835ac08");
extern char s_at_cpms_t[] __asm__("s_0835ac18");

void *memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08047040");
void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
int FUN_08048444(const char *in, char *out, int n) __asm__("FUN_08048444");
int FUN_080479c4(const char *in, char *out, int n, int c) __asm__("FUN_080479c4");
int GPhoneJob_Init(void *j, void *list) __asm__("FUN_081672c0");
int GPhoneJob_DeInit(void *j) __asm__("FUN_081672d2");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneJob_Restart(void *j) __asm__("FUN_081673c4");
int GPhoneParse_UInt(char **p, int *status, unsigned int *out, char c) __asm__("FUN_08163a84");
int GPhoneParse_QuotedString(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163b5c");
unsigned int GPhoneParse_SkipTo(char **p, int *status, unsigned int max, char c) __asm__("FUN_08163a2a");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, void *p) __asm__("FUN_0815b8ec");
void GPhoneSms_Done(struct GPhoneSms *s, unsigned int status) __asm__("FUN_081a74d0");
int GPhoneJob_Start(void *j, char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout, void (*cb)(struct GPhoneSms *s, unsigned int status), struct GPhoneSms *s) __asm__("FUN_081672e4");

int GPhoneSms_Init(struct GPhoneSms *s, struct GPhoneSrv *srv, void *job, void *job2, struct GPhoneTaskList tl, int f64, int mode) __asm__("FUN_081a6a84");
int GPhoneSms_DeInit(struct GPhoneSms *s) __asm__("FUN_081a6b18");
void GPhoneSms_GetCenter(struct GPhoneSms *s, struct GPhoneReq *req) __asm__("FUN_081a6b44");
void GPhoneSms_SetCenter(struct GPhoneSms *s, struct GPhoneReq *req) __asm__("FUN_081a6c08");
void GPhoneSms_GetStorageProp(struct GPhoneSms *s, struct GPhoneReq *req) __asm__("FUN_081a6d44");
void GPhoneSms_Complete(struct GPhoneSms *s, struct GPhoneReq *req) __asm__("FUN_081a6de4");
void GPhoneSms_ParseList(struct GPhoneSms *s, char **line, int *status) __asm__("FUN_081a6e04");
void GPhoneSms_ParseRead(struct GPhoneSms *s, char **line, int *status) __asm__("FUN_081a6f0c");

void GPhoneSms_ParseList(struct GPhoneSms *s, char **line, int *status)
{
    struct GPhoneReq *r = s->req;
    unsigned short *idx = &s->resp.idx;
    unsigned short esz = sizeof(struct GPhoneSmsEntry);
    unsigned int index = 0;
    unsigned int stat = 0;
    struct GPhoneSmsEntry *e;
    if (r == 0 || (r->code != 57 && r->code != 55)) {
        s->unexpected = 1;
        *status = 2;
        return;
    }
    e = (struct GPhoneSmsEntry *)((char *)r->entries + *idx * esz);
    GPhoneParse_UInt(line, status, &index, ',');
    GPhoneParse_UInt(line, status, &stat, ',');
    {
        register int k __asm__ ("r8");
        __asm__ ("" : "=r" (k));
        __asm__ ("" : : "r" (k));
    }
    if (**line == '"')
        GPhoneParse_QuotedString(line, status, e->alpha, 41, ',');
    else {
        GPhoneParse_SkipTo(line, status, 1, ',');
        e->alpha[0] = 0;
    }
    GPhoneParse_UInt(line, status, &e->length, 0);
    if (*status == 1) {
        if (stat > 3) {
            stat = 5;
            index = 0;
            e->alpha[0] = 0;
        }
        e->stat = stat;
        e->index = index;
    } else
        s->err = 1;
    GPhoneJob_Restart(s->job);
}

