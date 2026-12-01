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

struct GPhoneReq {
    int id;
    int code;
    struct GPhoneBuf buf;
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
    char pad134[0x138 - 0x134];
    char resp[60];
    char pad174[0x2a0 - 0x174];
    int mem1;
    int mem2;
    int mem3;
    int mode;
    char pad2b0[0x2cc - 0x2b0];
};

extern char s_at_csca_q[] __asm__("s_0835ab88");
extern const char sms_num_empty[] __asm__("d_0835ab92+2");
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

void GPhoneSms_SetCenter(struct GPhoneSms *s, struct GPhoneReq *req)
{
    struct GPhoneSmsCenter *c = (struct GPhoneSmsCenter *)req->buf.buf;
    int rc = 0;
    char num[81];
    num[0] = sms_num_empty[0];
    memset(num + 1, 0, sizeof num - 1);
    __asm__ ("" : "+r" (rc));
    if (GPhoneJob_GetState(s->job) == 0) {
        s->req = req;
        StarRec_PAL_memset(s->resp, 0, sizeof s->resp);
        s->err = rc;
        if (c == 0)
            StarRec_PAL_strcpy(s->cmd, s_at_csca_e);
        else {
            if (s->mode == 1) {
                if (FUN_08048444(c->num, num, sizeof num) != 0) {
                    GPhoneSrv_Dispatch(s->srv, req, 4, 0);
                    return;
                }
            } else if (s->mode == 2)
                StarRec_PAL_strcpy(num, c->num);
            else if (FUN_080479c4(c->num, num, sizeof num, '_') != 0) {
                GPhoneSrv_Dispatch(s->srv, req, 4, 0);
                return;
            }
            if (c->type != 0)
                StarRec_PAL_sprintf(s->cmd, s_at_csca_st, num, c->type);
            else
                StarRec_PAL_sprintf(s->cmd, s_at_csca_s, num);
        }
        if (GPhoneJob_Start(s->job, s->cmd, 100, 0, 5000, GPhoneSms_Done, s) != 0)
            GPhoneSrv_Dispatch(s->srv, req, 5, 0);
    }
}
