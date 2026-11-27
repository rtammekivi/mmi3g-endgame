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
    char pad8[0x2d0 - 0x8];
    char job[0x2f0 - 0x2d0];
    char cmd[0x828 - 0x2f0];
    char pb[4];
};

extern char s_AT_SDBR_test[] __asm__("s_08358190");

int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int FUN_081672e4(void *t, char *cmd, int a, int b, int c, void (*cb)(struct SieHfp *, unsigned int), struct SieHfp *d) __asm__("FUN_081672e4");
void SieHfp_AtReqDone(struct SieHfp *d, unsigned int status) __asm__("FUN_081885f0");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
void GPhonePb_ReadTest(void *pb, struct GPhoneReq *req, int a, int b, int c) __asm__("FUN_081a42f0");

void SieHfp_PbReadTest(struct SieHfp *d, struct GPhoneReq *req) __asm__("FUN_08189480");

void SieHfp_PbReadTest(struct SieHfp *d, struct GPhoneReq *req)
{
    int ret = 0;

    if (req->arg == 1) {
        if (GPhoneJob_GetState(d->job) == 0) {
            StarRec_PAL_sprintf(d->cmd, s_AT_SDBR_test);
            ret = FUN_081672e4(d->job, d->cmd, 250, 0, 5000, SieHfp_AtReqDone, d);
            if (ret != 0)
                GPhoneSrv_Dispatch(d->srv, req, 5, 0);
        }
    } else
        GPhonePb_ReadTest(d->pb, req, 0, 0, ret);
}
