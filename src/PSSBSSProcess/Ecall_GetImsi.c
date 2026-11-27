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
extern char s_cimi[] __asm__("s_0835a110");

int GPhoneSrv_GetState(struct GPhoneSrv *d) __asm__("FUN_0815b32c");
int GPhoneSrv_IsImsiValid(struct GPhoneSrv *d) __asm__("FUN_0815b3f8");
char *GPhoneSrv_GetImsi(struct GPhoneSrv *d) __asm__("FUN_0815b434");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, struct EcallBuf *p) __asm__("FUN_0815b8ec");
void Ecall_SimCmd(struct Ecall *d, struct GPhoneReq *req, char *at) __asm__("FUN_0819fff8") __attribute__((nothrow));

void Ecall_GetImsi(struct Ecall *d, struct GPhoneReq *req) __asm__("FUN_081a019c");

void Ecall_GetImsi(struct Ecall *d, struct GPhoneReq *req)
{
    struct EcallBuf *a = &d->req.arg;
    char *imsi;

    if (GPhoneSrv_GetState(d->srv) == 0 || GPhoneSrv_GetState(d->srv) == 9)
        GPhoneSrv_Dispatch(d->srv, req, 3, 0);
    else if (GPhoneSrv_IsImsiValid(d->srv) != 0) {
        imsi = GPhoneSrv_GetImsi(d->srv);
        StarRec_PAL_strncpy(d->req.arg.buf, imsi, a->len);
        d->resp = d->req.arg;
        d->resp.len = 0;
        if (StarRec_PAL_strcmp(imsi, empty) == 0)
            GPhoneSrv_Dispatch(d->srv, req, 3, 0);
        else
            GPhoneSrv_Complete(d->srv, &d->req, &d->resp);
    } else
        Ecall_SimCmd(d, req, s_cimi);
}
