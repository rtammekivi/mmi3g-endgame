/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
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
    union {
        char *s;
        char c;
    } arg;
};

union Hfp10ClccDbgU {
    struct {
        int on;
        int val;
    } s;
    char c[8];
};

struct GPhoneParam {
    unsigned int type;
    union Hfp10ClccDbgU dbg;
    char data[48];
};

struct Hfp10Clcc {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x58 - 0x8];
    struct GPhoneParam param;
        unsigned char features[0x24c - 0x94];
    char job[0x26c - 0x24c];
    char cmd[0x364 - 0x26c];
    int dialing;
    union Hfp10ClccDbgU dbg;
};

struct Hfp10ClccDbgMsg {
    int type;
    char text[0x2dc];
    int f2e0;
};

extern char s_dbgPrefix[] __asm__("s_08359464");
extern char s_dbg0[] __asm__("d_0835946a+2");
extern char s_dbg0Fmt[] __asm__("s_08359470");
extern char s_dbg01[] __asm__("d_0835948f+1");
extern char s_dbg01Fmt[] __asm__("s_08359494");
extern char s_dbg1[] __asm__("d_083594b2+2");
extern char s_dbg1Fmt[] __asm__("s_083594b8");
extern char s_dbg2[] __asm__("d_08359507+1");
extern char s_dbg2Fmt[] __asm__("s_0835950c");
extern char s_dbg3[] __asm__("d_08359557+1");
extern char s_dbg3Fmt[] __asm__("s_0835955c");
extern char s_dbg4[] __asm__("d_08359590");
extern char s_dbg4Fmt[] __asm__("s_08359594");
extern char s_bldn[] __asm__("s_083595d0");
extern char s_atd[] __asm__("s_083595dc");

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
char *StarRec_PAL_strncpy(char *d, const char *s, int n) __asm__("FUN_08048c40");
int sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n) __asm__("FUN_08046da0");
int GPhoneSrv_DetectSimType(struct GPhoneSrv *s) __asm__("FUN_0815c904");
int GPhoneSrv_SendData(struct GPhoneSrv *d, int type, void **data, int len) __asm__("FUN_0815b2d0");
int GPhoneSrv_SendParam(struct GPhoneSrv *s, struct GPhoneParam *p) __asm__("FUN_0815b2b0");
unsigned int GPhoneSrv_GetFeatures(struct GPhoneSrv *s) __asm__("FUN_0815b300");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, void *p) __asm__("FUN_0815b8ec");
int GPhoneFlags_TestBit(const unsigned char *f, unsigned int n) __asm__("FUN_08167534");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneSs_IsCode(const char *s) __asm__("FUN_081a511c");
void Hfp10Clcc_CallReqDone(struct Hfp10Clcc *h, unsigned int status) __asm__("FUN_081970c4");
int GPhoneJob_Start(void *j, char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout,
                    void (*cb)(struct Hfp10Clcc *h, unsigned int status), struct Hfp10Clcc *h) __asm__("FUN_081672e4");

void Hfp10Clcc_Dial(struct Hfp10Clcc *d, struct GPhoneReq *req) __asm__("FUN_081973d8");

void Hfp10Clcc_Dial(struct Hfp10Clcc *d, struct GPhoneReq *req)
{
    char *number = req->arg.s;
    struct Hfp10ClccDbgMsg msg;
    struct GPhoneParam param;
    void *p;
    int st = 0;
    unsigned int level;
    unsigned int feat;

    memset(&msg, 0, sizeof msg);
    if (GPhoneJob_GetState(d->job) != 0)
        return;
    if (GPhoneSs_IsCode(number) != 0) {
        level = GPhoneSrv_DetectSimType(d->srv);
        if (level != 0 && StarRec_PAL_strncmp(s_dbgPrefix, number, 5) == 0) {
            __asm__ ("" : : "r"(number));
            __asm__ ("" : : "r"(number));
            __asm__ ("" : : "r"(number));
            d->dbg.s.on = 1;
            st = 3;
            if (StarRec_PAL_strcmp(s_dbg0, number + 5) == 0) {
                sprintf(msg.text, s_dbg0Fmt, d->srv->name, d->srv->drvMajor, d->srv->drvMinor,
                        d->srv->drvPatch);
            } else if (level > 2 && StarRec_PAL_strcmp(s_dbg01, number + 5) == 0) {
                sprintf(msg.text, s_dbg01Fmt, d->srv->name, d->srv->net == 1 ? '+' : '-',
                        d->srv->net == 2 ? '+' : '-');
            } else if (level > 1 && StarRec_PAL_strcmp(s_dbg1, number + 5) == 0) {
                sprintf(msg.text, s_dbg1Fmt, d->srv->name,
                        GPhoneFlags_TestBit(d->features, 9) ? '+' : '-',
                        GPhoneFlags_TestBit(d->features, 0) ? '+' : '-',
                        GPhoneFlags_TestBit(d->features, 1) ? '+' : '-',
                        GPhoneFlags_TestBit(d->features, 2) ? '+' : '-',
                        GPhoneFlags_TestBit(d->features, 3) ? '+' : '-',
                        GPhoneFlags_TestBit(d->features, 4) ? '+' : '-',
                        GPhoneFlags_TestBit(d->features, 5) ? '+' : '-',
                        GPhoneFlags_TestBit(d->features, 6) ? '+' : '-',
                        GPhoneFlags_TestBit(d->features, 7) ? '+' : '-',
                        GPhoneFlags_TestBit(d->features, 8) ? '+' : '-');
            } else if (level > 1 && StarRec_PAL_strcmp(s_dbg2, number + 5) == 0) {
                sprintf(msg.text, s_dbg2Fmt, d->srv->name,
                        GPhoneFlags_TestBit(d->features, 19) ? '+' : '-',
                        GPhoneFlags_TestBit(d->features, 23) ? '+' : '-',
                        GPhoneFlags_TestBit(d->features, 11) ? '+' : '-',
                        GPhoneFlags_TestBit(d->features, 12) ? '0' : '-',
                        GPhoneFlags_TestBit(d->features, 13) ? '1' : '-',
                        GPhoneFlags_TestBit(d->features, 17) ? '1' : '-',
                        GPhoneFlags_TestBit(d->features, 14) ? '2' : '-',
                        GPhoneFlags_TestBit(d->features, 18) ? '2' : '-',
                        GPhoneFlags_TestBit(d->features, 15) ? '3' : '-',
                        GPhoneFlags_TestBit(d->features, 16) ? '4' : '-');
            } else if (level > 1 && StarRec_PAL_strcmp(s_dbg3, number + 5) == 0) {
                sprintf(msg.text, s_dbg3Fmt, d->srv->name,
                        GPhoneFlags_TestBit(d->features, 10) ? '+' : '-',
                        GPhoneFlags_TestBit(d->features, 20) ? '+' : '-',
                        GPhoneFlags_TestBit(d->features, 21) ? '+' : '-',
                        GPhoneFlags_TestBit(d->features, 22) ? '+' : '-');
            } else if (level > 1 && StarRec_PAL_strcmp(s_dbg4, number + 5) == 0) {
                sprintf(msg.text, s_dbg4Fmt, d->srv->name,
                        GPhoneFlags_TestBit(d->features, 24) ? '+' : '-',
                        GPhoneFlags_TestBit(d->features, 25) ? '+' : '-',
                        GPhoneFlags_TestBit(d->features, 26) ? '+' : '-',
                        GPhoneFlags_TestBit(d->features, 27) ? '+' : '-',
                        GPhoneFlags_TestBit(d->features, 28) ? '+' : '-');
            } else {
                d->dbg.s.on = 0;
                st = 1;
            }
        } else {
            d->dbg.s.on = 0;
            st = 1;
        }
        StarRec_PAL_memset(&param, 0, sizeof param);
        param.type = 26;
        param.dbg = d->dbg;
        GPhoneSrv_SendParam(d->srv, &param);
        if (st == 3) {
            GPhoneSrv_Complete(d->srv, req, &d->param);
            msg.type = 0;
            msg.f2e0 = 15;
            p = &msg;
            GPhoneSrv_SendData(d->srv, 9, &p, sizeof msg);
        } else
            GPhoneSrv_Dispatch(d->srv, req, 4, 0);
        return;
    }
    feat = GPhoneSrv_GetFeatures(d->srv);
    if (!GPhoneFlags_TestBit(d->features, 0) && (feat & 0x100000)) {
        GPhoneSrv_Dispatch(d->srv, req, 3, 1);
        return;
    }
    d->dialing = 0;
    if (number == 0)
        StarRec_PAL_strncpy(d->cmd, s_bldn, 100);
    else
        sprintf(d->cmd, s_atd, number);
    if (GPhoneJob_Start(d->job, d->cmd, 500, 0, 30000, Hfp10Clcc_CallReqDone, d) != 0)
        GPhoneSrv_Dispatch(d->srv, req, 5, 0);
}
