/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct AC75Buf {
    char *buf;
    unsigned int len;
};

struct GPhoneReq {
    int id;
    int code;
    struct AC75Buf arg;
};

struct AC75 {
    char pad0[0x18];
    struct GPhoneSrv *srv;
    char pad1c[0x28 - 0x1c];
    struct GPhoneReq req;
    char pad38[0xc0 - 0x38];
    struct AC75Buf resp;
};

extern char empty[] __asm__("d_08355796+2");
extern char s_cgsn[] __asm__("s_08355af4");

int GPhoneSrv_GetSimState(struct GPhoneSrv *d) __asm__("FUN_0815b3aa");
int GPhoneSrv_IsImeiValid(struct GPhoneSrv *d) __asm__("FUN_0815b40c");
char *GPhoneSrv_GetImei(struct GPhoneSrv *d) __asm__("FUN_0815b448");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, struct AC75Buf *p) __asm__("FUN_0815b8ec");
void AC75_SimCmd(struct AC75 *d, struct GPhoneReq *req, char *at) __asm__("FUN_08169f64") __attribute__((nothrow));

void AC75_GetImei(struct AC75 *d, struct GPhoneReq *req) __asm__("FUN_0816a834");

void AC75_GetImei(struct AC75 *d, struct GPhoneReq *req)
{
    struct AC75Buf *a = &d->req.arg;
    char *imei;

    if (GPhoneSrv_GetSimState(d->srv) != 5)
        GPhoneSrv_Dispatch(d->srv, req, 3, 0);
    else if (GPhoneSrv_IsImeiValid(d->srv) != 0) {
        struct GPhoneReq *r = &d->req;
        struct AC75Buf *resp;

        imei = GPhoneSrv_GetImei(d->srv);
        StarRec_PAL_strncpy(d->req.arg.buf, imei, a->len);
        { register int k __asm__ ("r10"); __asm__ ("" : "=r" (k)); __asm__ ("" : "+r" (r) : "r" (k)); }
        resp = &d->resp;
        resp->buf = r->arg.buf;
        resp->len = 0;
        if (StarRec_PAL_strcmp(imei, empty) == 0)
            GPhoneSrv_Dispatch(d->srv, req, 3, 0);
        else
            GPhoneSrv_Complete(d->srv, r, resp);
    } else
        AC75_SimCmd(d, req, s_cgsn);
}
