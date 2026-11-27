/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneBuf {
    unsigned int len;
    unsigned int pos;
    char *data;
};

struct GPhoneReq {
    int id;
    int code;
    struct GPhoneBuf buf;
};

struct AC75 {
    char pad0[0x18];
    struct GPhoneSrv *srv;
    char pad1c[0xb78 - 0x1c];
    char auxJob[4];
};

int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int FUN_081672e4(void *t, char *cmd, int a, int b, int c, void (*cb)(struct AC75 *, unsigned int), struct AC75 *d) __asm__("FUN_081672e4");
void AC75_AuxReqDone(struct AC75 *d, unsigned int status) __asm__("FUN_08168d44");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");

void AC75_DataRead(struct AC75 *d, struct GPhoneReq *r) __asm__("FUN_0816b66c");

void AC75_DataRead(struct AC75 *d, struct GPhoneReq *r)
{
    struct GPhoneBuf *b = &r->buf;
    void *job = d->auxJob;
    int st;

    st = GPhoneJob_GetState(job);
    if (st == 0) {
        StarRec_PAL_memset(b->data, 0, r->buf.len);
        b->pos = st;
        if (FUN_081672e4(job, 0, 100, 0, 30000, AC75_AuxReqDone, d) != 0)
            GPhoneSrv_Dispatch(d->srv, r, 5, 0);
    }
}
