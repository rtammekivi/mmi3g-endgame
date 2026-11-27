/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneOperList {
    void *buf;
    int count;
};

struct GPhoneReq {
    int id;
    int code;
    struct GPhoneOperList list;
};

struct GPhoneParam {
    unsigned short type;
};

struct AC75 {
    char pad0[0x18];
    struct GPhoneSrv *srv;
    char pad1c[0xc0 - 0x1c];
    struct GPhoneParam param;
    char padc2[0x66c - 0xc2];
    char job[4];
};

extern char s_08355850[] __asm__("s_08355850");

int GPhoneSrv_GetState(struct GPhoneSrv *d) __asm__("FUN_0815b32c");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int FUN_081672e4(void *t, char *cmd, int a, int b, int c, void (*cb)(struct AC75 *, unsigned int), struct AC75 *d) __asm__("FUN_081672e4");
void AC75_ReqDone(struct AC75 *d, unsigned int status) __asm__("FUN_08168b74");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");

void AC75_ScanOperators(struct AC75 *d, struct GPhoneReq *r) __asm__("FUN_08169b50");

void AC75_ScanOperators(struct AC75 *d, struct GPhoneReq *r)
{
    struct GPhoneOperList *l = &r->list;
    struct GPhoneParam *p = &d->param;
    int st;

    if (l->buf == 0)
        GPhoneSrv_Dispatch(d->srv, r, 4, 0);
    else if (GPhoneSrv_GetState(d->srv) != 2)
        GPhoneSrv_Dispatch(d->srv, r, 3, 0);
    else if ((st = GPhoneJob_GetState(d->job)) == 0) {
        StarRec_PAL_memset(r->list.buf, 0, l->count * 48);
        p->type = st;
        if (FUN_081672e4(d->job, s_08355850, 10, 0, 180000, AC75_ReqDone, d) != 0)
            GPhoneSrv_Dispatch(d->srv, r, 5, 0);
    }
}
