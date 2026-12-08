/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv {
    char pad0[0x1bec];
    char name[0x1c04 - 0x1bec];
    int drvMajor;
    int drvMinor;
    int drvPatch;
};

struct GPhoneReq {
    int id;
    int code;
    char *number;
};

struct Ecall {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x60 - 0x8];
    char param[0x1b8 - 0x60];
    unsigned char features[0x39c - 0x1b8];
    char job[0x3bc - 0x39c];
    char cmd[0x684 - 0x3bc];
    int dialing;
};

struct EcallDbgMsg {
    int type;
    char text[0x2dc];
    int f2e0;
};

extern char s_dbgPrefix[] __asm__("s_08359fa8");
extern char s_dbg0[] __asm__("d_08359fae+2");
extern char s_dbg0Fmt[] __asm__("s_08359fb4");
extern char s_dbg1[] __asm__("d_08359fd3+1");
extern char s_dbg1Fmt[] __asm__("s_08359fd8");
extern char s_dbg2[] __asm__("d_0835a027+1");
extern char s_dbg2Fmt[] __asm__("s_0835a02c");
extern char s_dbg3[] __asm__("d_0835a077+1");
extern char s_dbg3Fmt[] __asm__("s_0835a07c");
extern char s_dbg4[] __asm__("d_0835a0b0");
extern char s_dbg4Fmt[] __asm__("s_0835a0b4");
extern char s_atdl[] __asm__("s_0835a0f0");
extern char s_atd[] __asm__("s_0835a0f8");

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
int sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n) __asm__("FUN_08046da0");
int GPhoneSrv_DetectSimType(struct GPhoneSrv *s) __asm__("FUN_0815c904");
int GPhoneSrv_SendData(struct GPhoneSrv *d, int type, void **data, int len) __asm__("FUN_0815b2d0");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, void *p) __asm__("FUN_0815b8ec");
int GPhoneFlags_TestBit(const unsigned char *f, unsigned int n) __asm__("FUN_08167534");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneSs_IsCode(const char *s) __asm__("FUN_081a511c");
void Ecall_DialReqDone(struct Ecall *d, unsigned int status) __asm__("FUN_0819f420");
int GPhoneJob_Start(void *j, char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout,
                    void (*cb)(struct Ecall *d, unsigned int status), struct Ecall *d) __asm__("FUN_081672e4");

void Ecall_Dial(struct Ecall *d, struct GPhoneReq *req) __asm__("FUN_0819fabc");

void Ecall_Dial(struct Ecall *d, struct GPhoneReq *req)
{
    char *number = req->number;
    struct EcallDbgMsg msg;
    void *p;
    int st;
    unsigned int level;
    char *code;

    st = 0;
    memset(&msg, 0, sizeof msg);
    if (GPhoneJob_GetState(d->job) != 0)
        return;
    d->dialing = st;
    if (GPhoneSs_IsCode(number) != 0) {
        level = GPhoneSrv_DetectSimType(d->srv);
        if (level != 0 && StarRec_PAL_strncmp(s_dbgPrefix, number, 5) == 0) {
            code = number + 5;
            st = 3;
            if (StarRec_PAL_strcmp(s_dbg0, code) == 0) {
                sprintf(msg.text, s_dbg0Fmt, d->srv->name, d->srv->drvMajor, d->srv->drvMinor,
                        d->srv->drvPatch);
            } else if (level > 1 && StarRec_PAL_strcmp(s_dbg1, code) == 0) {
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
            } else
                st = 1;
        }
        if (st == 3) {
            GPhoneSrv_Complete(d->srv, req, d->param);
            msg.type = 0;
            msg.f2e0 = 15;
            p = &msg;
            GPhoneSrv_SendData(d->srv, 9, &p, sizeof msg);
        } else
            GPhoneSrv_Dispatch(d->srv, req, 4, 0);
        return;
    }
    if (number == 0)
        sprintf(d->cmd, s_atdl);
    else
        sprintf(d->cmd, s_atd, number);
    if (GPhoneJob_Start(d->job, d->cmd, 500, 0, 30000, Ecall_DialReqDone, d) != 0)
        GPhoneSrv_Dispatch(d->srv, req, 5, 0);
}
