/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct EcallBuf {
    char *buf;
    unsigned int len;
};

struct GPhoneReq {
    int id;
    int code;
    struct EcallBuf arg;
};

struct Ecall {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x14 - 0x8];
    struct GPhoneReq req;
    char pad24[0x60 - 0x24];
    struct EcallBuf resp;
};

extern char empty[] __asm__("d_08359f9f+1");
extern char s_cgsn[] __asm__("s_0835a108");

int GPhoneSrv_GetSimState(struct GPhoneSrv *d) __asm__("FUN_0815b3aa");
int GPhoneSrv_IsImeiValid(struct GPhoneSrv *d) __asm__("FUN_0815b40c");
char *GPhoneSrv_GetImei(struct GPhoneSrv *d) __asm__("FUN_0815b448");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, struct EcallBuf *p) __asm__("FUN_0815b8ec");
void Ecall_SimCmd(struct Ecall *d, struct GPhoneReq *req, char *at) __asm__("FUN_0819fff8") __attribute__((nothrow));

void Ecall_GetImei(struct Ecall *d, struct GPhoneReq *req) __asm__("FUN_081a00d0");

void Ecall_GetImei(struct Ecall *d, struct GPhoneReq *req)
{
    struct EcallBuf *a = &d->req.arg;
    char *imei;

    if (GPhoneSrv_GetSimState(d->srv) != 5)
        GPhoneSrv_Dispatch(d->srv, req, 3, 0);
    else if (GPhoneSrv_IsImeiValid(d->srv) != 0) {
        imei = GPhoneSrv_GetImei(d->srv);
        StarRec_PAL_strncpy(d->req.arg.buf, imei, a->len);
        d->resp = d->req.arg;
        d->resp.len = 0;
        if (StarRec_PAL_strcmp(imei, empty) == 0)
            GPhoneSrv_Dispatch(d->srv, req, 3, 0);
        else
            GPhoneSrv_Complete(d->srv, &d->req, &d->resp);
    } else
        Ecall_SimCmd(d, req, s_cgsn);
}
