/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-strict-aliasing -fno-delete-null-pointer-checks */
struct GPhoneSrvType {
    char pad0[0x8];
    int f8;
};

struct GPhoneSrv {
    char pad0[0x1bec];
    char name[0x1c04 - 0x1bec];
    int drvMajor;
    int drvMinor;
    int drvPatch;
    char pad1c10[0x4100 - 0x1c10];
    int net;
};

struct GPhoneReq {
    int id;
    int code;
    char *number;
};

struct GPhoneSsCode {
    int code;
    int mode;
};

struct Mds {
    unsigned int flags;
    struct GPhoneSrv *srv;
    char pad8[0x5c - 0x8];
    char param[0x1b4 - 0x5c];
    unsigned char features[0x1bc - 0x1b4];
    int f1bc;
    struct GPhoneSsCode ss;
    char pad1c8[0x3d8 - 0x1c8];
    char job[0x3f8 - 0x3d8];
    char cmd[0x588 - 0x3f8];
    int dialing;
};

struct MdsDbgMsg {
    int type;
    char text[0x2dc];
    int f2e0;
};

extern char s_dbg0[] __asm__("d_08357078");
extern char s_dbg0Fmt[] __asm__("s_0835707c");
extern char s_dbg01[] __asm__("d_0835709b+1");
extern char s_dbg01Fmt[] __asm__("s_083570a0");
extern char s_dbg1[] __asm__("d_083570be+2");
extern char s_dbg1Fmt[] __asm__("s_083570c4");
extern char s_dbg2[] __asm__("d_08357113+1");
extern char s_dbg2Fmt[] __asm__("s_08357118");
extern char s_dbg3[] __asm__("d_08357163+1");
extern char s_dbg3Fmt[] __asm__("s_08357168");
extern char s_dbg4[] __asm__("d_0835719c");
extern char s_dbg4Fmt[] __asm__("s_083571a0");
extern char s_bldn[] __asm__("s_083571dc");
extern char s_atd[] __asm__("s_08357070");

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
char *StarRec_PAL_strncpy(char *d, const char *s, int n) __asm__("FUN_08048c40");
int sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GPhoneSrv_DetectSimType(struct GPhoneSrv *s) __asm__("FUN_0815c904");
struct GPhoneSrvType *GPhoneSrv_GetType(struct GPhoneSrv *d) __asm__("FUN_0815b37a");
int GPhoneSrv_SendData(struct GPhoneSrv *d, int type, void **data, int len) __asm__("FUN_0815b2d0");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, void *p) __asm__("FUN_0815b8ec");
int GPhoneFlags_TestBit(const unsigned char *f, unsigned int n) __asm__("FUN_08167534");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneSs_IsCode(const char *s) __asm__("FUN_081a511c");
void GPhoneSs_Parse(const char *s, struct GPhoneSsCode *o) __asm__("FUN_081a51f8");
void Mds_SendParam(struct Mds *h, unsigned int type) __asm__("FUN_081787b4");
void Mds_DialReqDone(struct Mds *d, unsigned int status) __asm__("FUN_08179200");
int GPhoneJob_Start(void *j, char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout,
                    void (*cb)(struct Mds *d, unsigned int status), struct Mds *d) __asm__("FUN_081672e4");

void Mds_Dial(struct Mds *d, struct GPhoneReq *req) __asm__("FUN_0817bc08");

static __inline__ void Mds_DbgCmd(struct Mds *p, const char *code, char *text, unsigned int level)
{
    if (p == 0)
        return;
    if (code == 0)
        return;
    if (level != 0 && StarRec_PAL_strcmp(s_dbg0, code) == 0) {
        sprintf(text, s_dbg0Fmt, p->srv->name, p->srv->drvMajor, p->srv->drvMinor, p->srv->drvPatch);
    } else if (level > 2 && StarRec_PAL_strcmp(s_dbg01, code) == 0) {
        sprintf(text, s_dbg01Fmt, p->srv->name, p->srv->net == 1 ? '+' : '-', p->srv->net == 2 ? '+' : '-');
    } else if (level > 1 && StarRec_PAL_strcmp(s_dbg1, code) == 0) {
        sprintf(text, s_dbg1Fmt, p->srv->name,
                GPhoneFlags_TestBit(p->features, 9) ? '+' : '-',
                GPhoneFlags_TestBit(p->features, 0) ? '+' : '-',
                GPhoneFlags_TestBit(p->features, 1) ? '+' : '-',
                GPhoneFlags_TestBit(p->features, 2) ? '+' : '-',
                GPhoneFlags_TestBit(p->features, 3) ? '+' : '-',
                GPhoneFlags_TestBit(p->features, 4) ? '+' : '-',
                GPhoneFlags_TestBit(p->features, 5) ? '+' : '-',
                GPhoneFlags_TestBit(p->features, 6) ? '+' : '-',
                GPhoneFlags_TestBit(p->features, 7) ? '+' : '-',
                GPhoneFlags_TestBit(p->features, 8) ? '+' : '-');
    } else if (level > 1 && StarRec_PAL_strcmp(s_dbg2, code) == 0) {
        sprintf(text, s_dbg2Fmt, p->srv->name,
                GPhoneFlags_TestBit(p->features, 19) ? '+' : '-',
                GPhoneFlags_TestBit(p->features, 23) ? '+' : '-',
                GPhoneFlags_TestBit(p->features, 11) ? '+' : '-',
                GPhoneFlags_TestBit(p->features, 12) ? '0' : '-',
                GPhoneFlags_TestBit(p->features, 13) ? '1' : '-',
                GPhoneFlags_TestBit(p->features, 17) ? '1' : '-',
                GPhoneFlags_TestBit(p->features, 14) ? '2' : '-',
                GPhoneFlags_TestBit(p->features, 18) ? '2' : '-',
                GPhoneFlags_TestBit(p->features, 15) ? '3' : '-',
                GPhoneFlags_TestBit(p->features, 16) ? '4' : '-');
    } else if (level > 1 && StarRec_PAL_strcmp(s_dbg3, code) == 0) {
        sprintf(text, s_dbg3Fmt, p->srv->name,
                GPhoneFlags_TestBit(p->features, 10) ? '+' : '-',
                GPhoneFlags_TestBit(p->features, 20) ? '+' : '-',
                GPhoneFlags_TestBit(p->features, 21) ? '+' : '-',
                GPhoneFlags_TestBit(p->features, 22) ? '+' : '-');
    } else if (level > 1 && StarRec_PAL_strcmp(s_dbg4, code) == 0) {
        sprintf(text, s_dbg4Fmt, p->srv->name,
                GPhoneFlags_TestBit(p->features, 24) ? '+' : '-',
                GPhoneFlags_TestBit(p->features, 25) ? '+' : '-',
                GPhoneFlags_TestBit(p->features, 26) ? '+' : '-',
                GPhoneFlags_TestBit(p->features, 27) ? '+' : '-',
                GPhoneFlags_TestBit(p->features, 28) ? '+' : '-');
    } else
        p->ss.code = 0;
}

void Mds_Dial(struct Mds *d, struct GPhoneReq *req)
{
    char *number = req->number;
    struct MdsDbgMsg msg;
    void *p;
    int st = 0;
    int ret = 0;
    unsigned int level;
    struct GPhoneSrvType *t;

    memset(&msg, 0, sizeof msg);
    if (GPhoneJob_GetState(d->job) != 0)
        return;
    d->dialing = 0;
    if (GPhoneSs_IsCode(number) != 0) {
        level = GPhoneSrv_DetectSimType(d->srv);
        t = GPhoneSrv_GetType(d->srv);
        d->flags &= ~8;
        if (t->f8 != 0 && level == 0)
            d->ss.code = 0;
        else {
            sprintf(d->cmd, s_atd, number);
            GPhoneSs_Parse(number, &d->ss);
            if (d->ss.code == 28) {
                d->ss.code = 1;
                st = 3;
                Mds_DbgCmd(d, number + 5, msg.text, level);
            }
        }
        if (d->ss.code == 0)
            st = 2;
        Mds_SendParam(d, 26);
    } else {
        d->dialing = 0;
        if (number == 0)
            StarRec_PAL_strncpy(d->cmd, s_bldn, 100);
        else
            sprintf(d->cmd, s_atd, number);
    }
    switch (st) {
    case 0:
        ret = GPhoneJob_Start(d->job, d->cmd, 500, 0, 30000, Mds_DialReqDone, d);
        if (ret != 0)
            GPhoneSrv_Dispatch(d->srv, req, 5, 0);
        break;
    case 1:
        GPhoneSrv_Dispatch(d->srv, req, 3, 0);
        break;
    case 2:
        GPhoneSrv_Dispatch(d->srv, req, 4, 0);
        break;
    case 3:
        GPhoneSrv_Complete(d->srv, req, d->param);
        msg.type = 0;
        GPhoneSrv_SendData(d->srv, 9, (msg.f2e0 = 15, p = &msg, &p), sizeof msg);
        break;
    default:
        GPhoneSrv_Dispatch(d->srv, req, 5, 0);
        break;
    }
}
