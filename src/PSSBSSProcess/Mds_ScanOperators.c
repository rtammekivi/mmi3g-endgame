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

struct Mds {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x5c - 0x8];
    struct GPhoneParam param;
    char pad5e[0x3d8 - 0x5e];
    char job[4];
};

extern char s_08356e90[] __asm__("s_08356e90");

int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int FUN_081672e4(void *t, char *cmd, int a, int b, int c, void (*cb)(struct Mds *, unsigned int), struct Mds *d) __asm__("FUN_081672e4");
void Mds_AtReqDone(struct Mds *d, unsigned int status) __asm__("FUN_08178cf4");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");

void Mds_ScanOperators(struct Mds *d, struct GPhoneReq *r) __asm__("FUN_08179be4");

void Mds_ScanOperators(struct Mds *d, struct GPhoneReq *r)
{
    struct GPhoneOperList *l = &r->list;
    struct GPhoneParam *p = &d->param;
    int st;

    if (l->buf == 0)
        GPhoneSrv_Dispatch(d->srv, r, 4, 0);
    else if ((st = GPhoneJob_GetState(d->job)) == 0) {
        StarRec_PAL_memset(r->list.buf, 0, l->count * 48);
        p->type = st;
        if (FUN_081672e4(d->job, s_08356e90, 10, 0, 180000, Mds_AtReqDone, d) != 0)
            GPhoneSrv_Dispatch(d->srv, r, 5, 0);
    }
}
