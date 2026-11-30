/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhonePbArg {
    unsigned int storage;
    unsigned int first;
    unsigned int last;
    void *buf;
    unsigned int count;
};

struct GPhoneReq {
    int id;
    unsigned int code;
    struct GPhonePbArg arg;
};

struct GPhonePb {
    unsigned int open : 1;
    unsigned int failed : 1;
    unsigned int busy : 1;
    unsigned int : 2;
    unsigned int read : 1;
    unsigned int : 1;
    unsigned int listed : 1;
    unsigned int : 24;
    void (*cb)(void *ctx);
    void *cbctx;
    void *ctx;
    void *srv;
    char job[0x34 - 0x14];
    int timeout;
    int retry;
    void *arg;
    int f40;
    int raw;
    char cmd[0x108 - 0x48];
    unsigned int storage;
    char pad10c[0x124 - 0x10c];
    struct GPhoneReq *req;
    char list[0x164 - 0x128];
};

extern const char s_at_cpbr[] __asm__("s_0835a8b0");

int GPhoneSrv_GetSignal(void *s) __asm__("FUN_0815b3de");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneSrv_Dispatch(void *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhonePb_CpbsSet(struct GPhonePb *p, void *cb, unsigned int storage) __asm__("FUN_081a41ac");
int GPhonePb_CpbsRead(struct GPhonePb *p, void *cb) __asm__("FUN_081a4264");
void GPhonePb_CpbsSetDone(struct GPhonePb *p, unsigned int res) __asm__("FUN_081a50ac");
void GPhonePb_ReadDone(struct GPhonePb *p, unsigned int res) __asm__("FUN_081a4f64");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int GPhoneJob_Start(void *j, char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout, void *cb, struct GPhonePb *p) __asm__("FUN_081672e4");
int GPhoneJob_Trigger(void *j) __asm__("FUN_08167388");

void GPhonePb_Read(struct GPhonePb *p, struct GPhoneReq *req, int a, int b, const char *cmd) __asm__("FUN_081a44f4");

static int GPhonePb_Cpbr(struct GPhonePb *p, unsigned int first, unsigned int last, const char *cmd)
{
    int ret = 0;
    if (first > last && last != 0)
        ret = -1;
    else if (GPhoneJob_GetState(p->job) == 0) {
        if (cmd != 0)
            StarRec_PAL_strncpy(p->cmd, cmd, sizeof(p->cmd) - 1);
        else
            sprintf(p->cmd, s_at_cpbr, first, last);
        if (GPhoneJob_Start(p->job, p->cmd, p->timeout, 0, p->retry, GPhonePb_ReadDone, p) != 0)
            ret = -2;
    } else
        ret = GPhoneJob_Trigger(p->job);
    return ret;
}

void GPhonePb_Read(struct GPhonePb *p, struct GPhoneReq *req, int a, int b, const char *cmd)
{
    struct GPhonePbArg *arg = &req->arg;
    int s = GPhoneSrv_GetSignal(p->srv);
    if (arg->last < arg->first || arg->buf == 0 || arg->count == 0)
        GPhoneSrv_Dispatch(p->srv, req, 4, 0);
    else if (s != 3 && s != 5)
        GPhoneSrv_Dispatch(p->srv, req, 3, 0);
    else if (GPhoneJob_GetState(p->job) == 0) {
        if (p->req == 0) {
            p->req = req;
            p->busy = 0;
            StarRec_PAL_memset(p->list, 0, sizeof p->list);
            StarRec_PAL_memset(arg->buf, 0, arg->count * 220);
            p->listed = 0;
        } else if (p->busy)
            GPhoneSrv_Dispatch(p->srv, req, 5, 0);
        else if (p->storage != req->arg.storage && p->read && p->listed)
            GPhoneSrv_Dispatch(p->srv, req, 3, 0);
        else if ((p->storage != arg->storage && p->read) || p->failed) {
            if (GPhonePb_CpbsSet(p, GPhonePb_CpbsSetDone, arg->storage) != 0)
                GPhoneSrv_Dispatch(p->srv, req, 4, 0);
            else
                p->listed = !p->listed;
        } else if (!p->read) {
            if (GPhonePb_CpbsRead(p, GPhonePb_CpbsSetDone) != 0)
                GPhoneSrv_Dispatch(p->srv, req, 5, 0);
        } else if (GPhonePb_Cpbr(p, arg->first, arg->last, cmd) != 0)
            GPhoneSrv_Dispatch(p->srv, req, 4, 0);
    }
    if (req->id == 0)
        p->req = 0;
}
