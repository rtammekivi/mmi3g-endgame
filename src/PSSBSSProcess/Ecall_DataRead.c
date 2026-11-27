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

struct Ecall {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x664 - 0x8];
    char job3[4];
};

int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneJob_Start(void *j, char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout, void (*cb)(struct Ecall *d, unsigned int status), struct Ecall *d) __asm__("FUN_081672e4");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
void Ecall_DataReadDone(struct Ecall *d, unsigned int status) __asm__("FUN_0819f674");

void Ecall_DataRead(struct Ecall *d, struct GPhoneReq *r) __asm__("FUN_081a0400");

void Ecall_DataRead(struct Ecall *d, struct GPhoneReq *r)
{
    struct GPhoneBuf *b = &r->buf;

    if (GPhoneJob_GetState(d->job3) != 0)
        return;
    StarRec_PAL_memset(b->data, 0, r->buf.len);
    b->pos = 0;
    if (GPhoneJob_Start(d->job3, 0, 100, 0, 30000, Ecall_DataReadDone, d) != 0)
        GPhoneSrv_Dispatch(d->srv, r, 5, 0);
}
