/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhonePbEntry {
    unsigned int index;
    char text[0xa1];
    char number[0xd0 - 0xa5];
    unsigned int type;
    int fd4;
    unsigned int storage;
};

struct GPhoneReq {
    int id;
    unsigned int code;
    struct GPhonePbEntry *entry;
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

extern const char s_empty[] __asm__("d_0835a79c");
extern const char s_fmt_d[] __asm__("d_0835a79c+292");
extern const char s_at_cpbw[] __asm__("d_0835a79c+296");

int GPhoneSrv_GetSignal(void *s) __asm__("FUN_0815b3de");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneSrv_Dispatch(void *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhonePb_CpbsSet(struct GPhonePb *p, void *cb, unsigned int storage) __asm__("FUN_081a41ac");
int GPhonePb_CpbsRead(struct GPhonePb *p, void *cb) __asm__("FUN_081a4264");
void GPhonePb_CpbsSetDone(struct GPhonePb *p, unsigned int res) __asm__("FUN_081a50ac");
void GPhonePb_SelectDone(struct GPhonePb *p, unsigned int res) __asm__("FUN_081a4ee4");
void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
int sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int GPhoneJob_Start(void *j, char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout, void *cb, struct GPhonePb *p) __asm__("FUN_081672e4");
int GPhoneJob_Trigger(void *j) __asm__("FUN_08167388");

void GPhonePb_Write(struct GPhonePb *p, struct GPhoneReq *req, int a, int b, int (*conv)(const char *in, char *out, int n), const char *cmd) __asm__("FUN_081a4704");

static int GPhonePb_Cpbw(struct GPhonePb *p, unsigned int index, const char *number, unsigned int type, const char *text, const char *cmd)
{
    int ret = 0;
    char idx[12];
    char typ[12];

    if (GPhoneJob_GetState(p->job) == 0) {
        if (cmd != 0)
            StarRec_PAL_strncpy(p->cmd, cmd, sizeof(p->cmd) - 1);
        else {
            if (index != 0)
                sprintf(idx, s_fmt_d, index);
            else
                idx[0] = 0;
            if (type != 0)
                sprintf(typ, s_fmt_d, type);
            else
                typ[0] = 0;
            sprintf(p->cmd, s_at_cpbw, idx, number, typ, text);
        }
        if (GPhoneJob_Start(p->job, p->cmd, p->timeout, 0, p->retry, GPhonePb_SelectDone, p) != 0)
            ret = -2;
    } else
        ret = GPhoneJob_Trigger(p->job);
    return ret;
}

void GPhonePb_Write(struct GPhonePb *p, struct GPhoneReq *req, int a, int b, int (*conv)(const char *in, char *out, int n), const char *cmd)
{
    char text[0xa1];
    struct GPhonePbEntry *e;
    int s;

    e = req->entry;
    text[0] = s_empty[0];
    memset(text + 1, 0, sizeof text - 1);
    s = GPhoneSrv_GetSignal(p->srv);
    if (e == 0)
        GPhoneSrv_Dispatch(p->srv, req, 4, 0);
    else if (s != 3 && s != 5)
        GPhoneSrv_Dispatch(p->srv, req, 3, 0);
    else if (GPhoneJob_GetState(p->job) == 0) {
        if (p->req == 0) {
            p->req = req;
            p->busy = 0;
            p->listed = 0;
        } else if (p->busy)
            GPhoneSrv_Dispatch(p->srv, req, 5, 0);
        else if (p->storage != e->storage && p->read && p->listed)
            GPhoneSrv_Dispatch(p->srv, req, 3, 0);
        else if ((p->storage != e->storage && p->read) || p->failed) {
            if (GPhonePb_CpbsSet(p, GPhonePb_CpbsSetDone, e->storage) != 0)
                GPhoneSrv_Dispatch(p->srv, req, 4, 0);
            else
                p->listed = !p->listed;
        } else if (!p->read) {
            if (GPhonePb_CpbsRead(p, GPhonePb_CpbsSetDone) != 0)
                GPhoneSrv_Dispatch(p->srv, req, 5, 0);
        } else {
            if (conv != 0) {
                if (conv(e->text, text, sizeof text) != 0) {
                    GPhoneSrv_Dispatch(p->srv, req, 4, 0);
                    return;
                }
            } else
                StarRec_PAL_strncpy(text, e->text, sizeof text);
            if (GPhonePb_Cpbw(p, e->index, e->number, e->type, text, cmd) != 0)
                GPhoneSrv_Dispatch(p->srv, req, 4, 0);
        }
    }
    if (req->id == 0)
        p->req = 0;
}
