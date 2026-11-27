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

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
void GPhoneSms_Done(struct GPhoneSms *s, unsigned int status) __asm__("FUN_081a74d0");
int GPhoneJob_Start(void *j, char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout, void (*cb)(struct GPhoneSms *s, unsigned int status), struct GPhoneSms *s) __asm__("FUN_081672e4");

void GPhoneSms_GetCenter(struct GPhoneSms *s, struct GPhoneReq *req) __asm__("FUN_081a6b44");

void GPhoneSms_GetCenter(struct GPhoneSms *s, struct GPhoneReq *req)
{
    char *data = req->buf.buf;
    int st;
    if (data == 0) {
        GPhoneSrv_Dispatch(s->srv, req, 4, 0);
        return;
    }
    st = GPhoneJob_GetState(s->job);
    if (st == 0) {
        s->req = req;
        StarRec_PAL_memset(s->resp, 0, sizeof s->resp);
        s->err = st;
        StarRec_PAL_memset(data, 0, 88);
        StarRec_PAL_sprintf(s->cmd, s_at_csca_q);
        if (GPhoneJob_Start(s->job, s->cmd, 100, 0, 5000, GPhoneSms_Done, s) != 0)
            GPhoneSrv_Dispatch(s->srv, req, 5, 0);
    }
}

