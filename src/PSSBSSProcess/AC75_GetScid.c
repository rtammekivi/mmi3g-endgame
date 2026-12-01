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
extern char s_scid[] __asm__("s_08355b14");

int GPhoneSrv_GetState(struct GPhoneSrv *d) __asm__("FUN_0815b32c");
int GPhoneSrv_IsScidValid(struct GPhoneSrv *d) __asm__("FUN_0815b420");
char *GPhoneSrv_GetScid(struct GPhoneSrv *d) __asm__("FUN_0815b45c");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, struct AC75Buf *p) __asm__("FUN_0815b8ec");
void AC75_SimCmd(struct AC75 *d, struct GPhoneReq *req, char *at) __asm__("FUN_08169f64") __attribute__((nothrow));

void AC75_GetScid(struct AC75 *d, struct GPhoneReq *req) __asm__("FUN_0816aa1c");

void AC75_GetScid(struct AC75 *d, struct GPhoneReq *req)
{
    struct AC75Buf *a = &d->req.arg;
    char *scid;

    if (GPhoneSrv_GetState(d->srv) == 0 || GPhoneSrv_GetState(d->srv) == 9)
        GPhoneSrv_Dispatch(d->srv, req, 3, 0);
    else if (GPhoneSrv_IsScidValid(d->srv) != 0) {
        struct GPhoneReq *r = &d->req;
        struct AC75Buf *resp;

        scid = GPhoneSrv_GetScid(d->srv);
        StarRec_PAL_strncpy(d->req.arg.buf, scid, a->len);
        { register int k __asm__ ("r10"); __asm__ ("" : "=r" (k)); __asm__ ("" : "+r" (r) : "r" (k)); }
        resp = &d->resp;
        resp->buf = r->arg.buf;
        resp->len = 0;
        if (StarRec_PAL_strcmp(scid, empty) == 0)
            GPhoneSrv_Dispatch(d->srv, req, 3, 0);
        else
            GPhoneSrv_Complete(d->srv, r, resp);
    } else
        AC75_SimCmd(d, req, s_scid);
}
