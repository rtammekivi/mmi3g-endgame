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
    char pad0c[0x4c - 0x0c];
};

struct GPhoneSsCode {
    unsigned int code;
    unsigned int mode;
};

struct AC75 {
    unsigned int open : 1;
    unsigned int wait : 1;
    unsigned int vr : 1;
    unsigned int : 1;
    unsigned int dial : 1;
    unsigned int : 27;
    char swA[10];
    char swB[10];
    struct GPhoneSrv *srv;
    int ch;
    int ch2;
    int ch3;
    struct GPhoneReq req;
    struct GPhoneReq req2;
    int param;
    char padc4[0x10c - 0xc4];
    int req3;
    char pad110[0x250 - 0x110];
    unsigned char features[0x258 - 0x250];
    int temp;
    char pad25c[0x268 - 0x25c];
    struct GPhoneSsCode ss;
    char pad270[0x66c - 0x270];
    char job[0x6ac - 0x66c];
    char cmd[0xb98 - 0x6ac];
    int dialing;
    char padb9c[0xbdc - 0xb9c];
    int t[4];
};

struct AC75DbgMsg {
    int type;
    char text[0x2dc];
    int f2e0;
};

extern char s_atd[] __asm__("s_083558ac");
extern char s_atdl[] __asm__("s_08355aec");
extern char s_cgsn[] __asm__("s_083558b4");
extern char s_clirq[] __asm__("s_083558c0");
extern char s_clir1[] __asm__("s_083558cc");
extern char s_clir2[] __asm__("s_083558d8");
extern char s_colpq[] __asm__("s_083558e4");
extern char s_dbg0[] __asm__("s_083558f0");
extern char s_dbg0Fmt[] __asm__("s_083558f4");
extern char s_dbg00[] __asm__("s_08355928");
extern char s_dbg00Fmt[] __asm__("s_0835592c");
extern char s_dbg01[] __asm__("s_08355940");
extern char s_dbg01Fmt[] __asm__("s_08355944");
extern char s_dbg001[] __asm__("s_08355964");
extern char s_dbg001Fmt[] __asm__("s_0835596c");
extern char s_dbg002[] __asm__("s_083559a4");
extern char s_dbg002Fmt[] __asm__("s_083559ac");
extern char s_dbg1[] __asm__("s_083559d0");
extern char s_dbg1Fmt[] __asm__("s_083559d4");
extern char s_dbg2[] __asm__("s_08355a24");
extern char s_dbg2Fmt[] __asm__("s_08355a28");
extern char s_dbg3[] __asm__("s_08355a74");
extern char s_dbg3Fmt[] __asm__("s_08355a78");
extern char s_dbg4[] __asm__("s_08355aac");
extern char s_dbg4Fmt[] __asm__("s_08355ab0");

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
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
void AC75_SendParam(struct AC75 *d, unsigned int type) __asm__("FUN_081681f0");
void AC75_HangupDone(struct AC75 *d, unsigned int status) __asm__("FUN_0816892c");
int GPhoneJob_Start(void *j, char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout,
                    void (*cb)(struct AC75 *d, unsigned int status), struct AC75 *d) __asm__("FUN_081672e4");

void AC75_Dial(struct AC75 *d, struct GPhoneReq *req) __asm__("FUN_0816a03c");

static __inline__ void AC75_DbgCmd(struct AC75 *p, const char *code, unsigned int level, char *text)
{
    if (p == 0)
        return;
    if (code == 0)
        return;
    if (level != 0 && StarRec_PAL_strcmp(s_dbg0, code) == 0) {
        p->swA[9] = 0;
        p->swB[9] = 0;
        sprintf(text, s_dbg0Fmt, p->srv->name, p->srv->drvMajor, p->srv->drvMinor, p->srv->drvPatch,
                p->swA, p->swB);
    } else if (level > 2 && StarRec_PAL_strcmp(s_dbg00, code) == 0) {
        sprintf(text, s_dbg00Fmt, p->srv->name, p->temp);
    } else if (level > 2 && StarRec_PAL_strcmp(s_dbg01, code) == 0) {
        sprintf(text, s_dbg01Fmt, p->srv->name, p->srv->net == 1 ? '+' : '-', p->srv->net == 2 ? '+' : '-');
    } else if (level > 3 && StarRec_PAL_strcmp(s_dbg001, code) == 0) {
        sprintf(text, s_dbg001Fmt, p->srv->name, p->open ? '+' : '-', p->wait ? '+' : '-', p->vr ? '+' : '-',
                p->t[0], p->t[1], p->t[2], p->t[3]);
    } else if (level > 3 && StarRec_PAL_strcmp(s_dbg002, code) == 0) {
        sprintf(text, s_dbg002Fmt, p->srv->name, p->req.id != 0 ? '+' : '-', p->req2.id != 0 ? '+' : '-',
                p->param != 0 ? '+' : '-', p->req3 != 0 ? '+' : '-');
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

void AC75_Dial(struct AC75 *d, struct GPhoneReq *req)
{
    char *number = req->number;
    struct AC75DbgMsg msg;
    void *p;
    int st;
    int ret;
    unsigned int timeout;
    unsigned int level;
    struct GPhoneSrvType *t;

    st = 0;
    ret = 0;
    timeout = 30000;

    memset(&msg, 0, sizeof msg);
    if (GPhoneJob_GetState(d->job) != 0)
        return;
    d->dialing = 0;
    if (GPhoneSs_IsCode(number) != 0) {
        level = GPhoneSrv_DetectSimType(d->srv);
        t = GPhoneSrv_GetType(d->srv);
        d->dial = 0;
        if (t->f8 != 0 && level == 0)
            d->ss.code = 0;
        else {
            sprintf(d->cmd, s_atd, number);
            GPhoneSs_Parse(number, &d->ss);
            switch (d->ss.code) {
            case 3:
                timeout = 120000;
                break;
            case 2:
                sprintf(d->cmd, s_cgsn);
                break;
            case 10:
                switch (d->ss.mode) {
                case 2:
                    sprintf(d->cmd, s_clirq);
                    break;
                case 6:
                    sprintf(d->cmd, s_clir1);
                    break;
                case 5:
                    sprintf(d->cmd, s_clir2);
                    break;
                }
                break;
            case 12:
                sprintf(d->cmd, s_colpq);
                break;
            case 28:
                d->ss.code = 1;
                st = 3;
                AC75_DbgCmd(d, number + 5, level, msg.text);
                break;
            }
        }
        if (d->ss.code == 0)
            st = 2;
        AC75_SendParam(d, 26);
    } else if (number == 0)
        sprintf(d->cmd, s_atdl);
    else
        sprintf(d->cmd, s_atd, number);
    switch (st) {
    case 0:
        ret = GPhoneJob_Start(d->job, d->cmd, 500, 0, timeout, AC75_HangupDone, d);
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
        GPhoneSrv_Complete(d->srv, req, &d->param);
        msg.type = 0;
        GPhoneSrv_SendData(d->srv, 9, (msg.f2e0 = 15, p = &msg, &p), sizeof msg);
        break;
    default:
        GPhoneSrv_Dispatch(d->srv, req, 5, 0);
        break;
    }
}
