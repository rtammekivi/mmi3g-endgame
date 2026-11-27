/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    int arg;
};

struct SieHfp {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x354 - 0x8];
    char job[0x374 - 0x354];
    char cmd[0x3dc - 0x374];
    int f3dc;
};

extern char s_AT_SDBR_test[] __asm__("s_08358190");

int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int FUN_081672e4(void *t, char *cmd, int a, int b, int c, void (*cb)(struct SieHfp *, unsigned int), struct SieHfp *d) __asm__("FUN_081672e4");
void SieHfp_SdbrDone(struct SieHfp *d, unsigned int status) __asm__("FUN_08188a68");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");

void SieHfp_QuerySdbr(struct SieHfp *d, struct GPhoneReq *req) __asm__("FUN_081893d8");

void SieHfp_QuerySdbr(struct SieHfp *d, struct GPhoneReq *req)
{
    if (req->arg != 1)
        GPhoneSrv_Dispatch(d->srv, req, 2, 0);
    else if (GPhoneJob_GetState(d->job) == 0) {
        d->f3dc = 0;
        StarRec_PAL_sprintf(d->cmd, s_AT_SDBR_test);
        if (FUN_081672e4(d->job, d->cmd, 500, 0, 3000, SieHfp_SdbrDone, d) != 0)
            GPhoneSrv_Dispatch(d->srv, req, 5, 0);
    }
}
