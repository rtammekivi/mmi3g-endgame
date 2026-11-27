/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneSrvLine;

struct GPhoneParam {
    unsigned int type;
    unsigned int val;
    char pad8[0x10 - 0x8];
    unsigned int max;
    char data[60 - 0x14];
};

struct GPhoneReq {
    int id;
    int code;
    void *arg;
};

struct GPhoneModel {
    int f0;
    int type;
};

union GPhoneMode {
    unsigned int raw;
    struct {
        unsigned int : 20;
        unsigned int slow : 1;
        unsigned int : 11;
    } b;
};

struct SieHfp {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x94 - 0x8];
    struct GPhoneReq req;
    char padA0[0xe0 - 0xa0];
    struct GPhoneParam param;
    char pad11c[0x354 - 0x11c];
    char job[0x374 - 0x354];
    char cmd[0x3dc - 0x374];
    unsigned int retry;
};

extern char s_AT_SDBR[] __asm__("s_08357ff4");

int GPhoneSrv_GetCalls(struct GPhoneSrv *d, struct GPhoneSrvLine **out) __asm__("FUN_0815b9e2");
unsigned int GPhoneSrv_GetMode(struct GPhoneSrv *d) __asm__("FUN_0815b300");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GPhoneJob_Start(void *j, char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout, void (*cb)(struct SieHfp *d, unsigned int status), struct SieHfp *d) __asm__("FUN_081672e4");
struct GPhoneModel *GPhoneSrv_GetModel(struct GPhoneSrv *d) __asm__("FUN_0815b360");
int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, struct GPhoneParam *p) __asm__("FUN_0815b8ec");
int GPhoneJob_Resend(void *j, unsigned int delay) __asm__("FUN_08167318");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");

void SieHfp_SdbrDone(struct SieHfp *d, unsigned int status) __asm__("FUN_08188a68");

void SieHfp_SdbrDone(struct SieHfp *d, unsigned int status)
{
    int ret = 0;
    unsigned int delay = 0;
    struct GPhoneReq *req = &d->req;
    struct GPhoneSrvLine *lines = 0;
    struct GPhoneParam *param = &d->param;
    union GPhoneMode mode;

    GPhoneSrv_GetCalls(d->srv, &lines);
    mode.raw = GPhoneSrv_GetMode(d->srv);
    if (mode.b.slow)
        delay = 10000;
    switch (status) {
    case 0:
        d->retry = 0;
        if (mode.b.slow)
            ret = GPhoneJob_Resend(d->job, delay);
        else if (param->val >= param->max) {
            GPhoneSrv_Complete(d->srv, req, param);
            return;
        } else {
            param->val++;
            StarRec_PAL_sprintf(d->cmd, s_AT_SDBR, param->val);
            ret = GPhoneJob_Start(d->job, d->cmd, 250, delay, 3000, SieHfp_SdbrDone, d);
        }
        break;
    case 1:
        if (d->retry <= 4) {
            d->retry++;
            ret = GPhoneJob_Resend(d->job, delay);
        } else if (GPhoneSrv_GetModel(d->srv)->type == 6) {
            GPhoneSrv_Complete(d->srv, req, param);
            return;
        } else {
            GPhoneSrv_Dispatch(d->srv, req, 3, 0);
            return;
        }
        break;
    case 2:
        if (d->retry <= 4) {
            d->retry++;
            ret = GPhoneJob_Resend(d->job, delay);
        } else {
            GPhoneSrv_Dispatch(d->srv, req, 5, 0);
            return;
        }
        break;
    default:
        GPhoneSrv_Dispatch(d->srv, req, 5, 0);
        return;
    }
    if (ret != 0)
        GPhoneSrv_Dispatch(d->srv, req, 5, 0);
}
