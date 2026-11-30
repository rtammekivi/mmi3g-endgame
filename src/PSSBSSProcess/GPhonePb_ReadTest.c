/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhonePbArg {
    unsigned int storage;
    unsigned int index;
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
    unsigned int f3 : 1;
    unsigned int : 1;
    unsigned int read : 1;
    unsigned int f6 : 1;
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

extern const char s_at_cpbr_test[] __asm__("s_0835a8a4");

int GPhoneSrv_GetSignal(void *s) __asm__("FUN_0815b3de");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneSrv_Dispatch(void *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhonePb_CpbsSet(struct GPhonePb *p, void *cb, unsigned int storage) __asm__("FUN_081a41ac");
int GPhonePb_CpbsRead(struct GPhonePb *p, void *cb) __asm__("FUN_081a4264");
void GPhonePb_CpbsSetDone(struct GPhonePb *p, unsigned int res) __asm__("FUN_081a50ac");
void GPhonePb_CpbrTestDone(struct GPhonePb *p, unsigned int res) __asm__("FUN_081a5018");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
void *memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08047040");
int GPhoneSrv_Complete(void *d, struct GPhoneReq *req, void *p) __asm__("FUN_0815b8ec");
int sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int GPhoneJob_Start(void *j, char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout, void *cb, struct GPhonePb *p) __asm__("FUN_081672e4");
int GPhoneJob_Trigger(void *j) __asm__("FUN_08167388");

void GPhonePb_ReadTest(struct GPhonePb *p, struct GPhoneReq *req, int a, int b, const char *cmd) __asm__("FUN_081a42f0");

static int GPhonePb_CpbrTest(struct GPhonePb *p, const char *cmd)
{
    int ret = 0;
    if (GPhoneJob_GetState(p->job) == 0) {
        if (cmd != 0)
            StarRec_PAL_strncpy(p->cmd, cmd, sizeof(p->cmd) - 1);
        else
            sprintf(p->cmd, s_at_cpbr_test);
        if (GPhoneJob_Start(p->job, p->cmd, p->timeout, 0, p->retry, GPhonePb_CpbrTestDone, p) != 0)
            ret = -2;
        else
            p->f3 = 0;
    } else
        ret = GPhoneJob_Trigger(p->job);
    return ret;
}

void GPhonePb_ReadTest(struct GPhonePb *p, struct GPhoneReq *req, int a, int b, const char *cmd)
{
    int s = GPhoneSrv_GetSignal(p->srv);
    if (s != 3 && s != 5)
        GPhoneSrv_Dispatch(p->srv, req, 3, 0);
    else if (GPhoneJob_GetState(p->job) == 0) {
        if (p->req == 0) {
            p->req = req;
            p->busy = 0;
            StarRec_PAL_memset(p->list, 0, sizeof p->list);
            p->listed = 0;
            p->f6 = 0;
            p->f3 = 0;
        } else if (p->busy)
            GPhoneSrv_Dispatch(p->srv, req, 5, 0);
        else if (p->storage != req->arg.storage && p->read && p->listed)
            GPhoneSrv_Dispatch(p->srv, req, 3, 0);
        else if ((p->storage != req->arg.storage && p->read) || p->failed) {
            if (GPhonePb_CpbsSet(p, GPhonePb_CpbsSetDone, req->arg.storage) != 0)
                GPhoneSrv_Dispatch(p->srv, req, 4, 0);
            else
                p->listed = !p->listed;
        } else if (!p->read || !p->f6) {
            if (GPhonePb_CpbsRead(p, GPhonePb_CpbsSetDone) != 0)
                GPhoneSrv_Dispatch(p->srv, req, 5, 0);
        } else if (!p->f3) {
            if (GPhonePb_CpbrTest(p, cmd) != 0)
                GPhoneSrv_Dispatch(p->srv, req, 5, 0);
        } else {
            memcpy(p->list, &p->storage, 28);
            GPhoneSrv_Complete(p->srv, req, p->list);
        }
    }
    if (req->id == 0)
        p->req = 0;
}
