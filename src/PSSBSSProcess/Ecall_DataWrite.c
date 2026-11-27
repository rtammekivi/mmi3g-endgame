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
    char pad8[0xc - 0x8];
    int ch;
    int ch2;
    char pad14[0x1b0 - 0x14];
    int dataMode;
};

extern const char s_escape[] __asm__("d_0835a12e+2");

int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, void *p) __asm__("FUN_0815b8ec");
int GPhoneSrv_WriteData(struct GPhoneSrv *d, const char *buf, unsigned int len, int ch) __asm__("FUN_0815ca70");

void Ecall_DataWrite(struct Ecall *d, struct GPhoneReq *r) __asm__("FUN_081a0314");

void Ecall_DataWrite(struct Ecall *d, struct GPhoneReq *r)
{
    struct GPhoneBuf b;
    int n;

    switch (d->dataMode) {
    case 1:
        GPhoneSrv_Dispatch(d->srv, r, 2, 0);
        break;
    case 0:
        GPhoneSrv_Dispatch(d->srv, r, 3, 0);
        break;
    case 2:
        b = r->buf;
        n = GPhoneSrv_WriteData(d->srv, b.data + b.pos, b.len - b.pos, d->ch);
        if (n > 0) {
            b.pos += n;
            if (b.pos <= b.len)
                GPhoneSrv_Complete(d->srv, r, 0);
            break;
        }
        GPhoneSrv_Dispatch(d->srv, r, 5, 0);
        break;
    case 3:
        b = r->buf;
        n = GPhoneSrv_WriteData(d->srv, b.data + b.pos, b.len - b.pos, d->ch2);
        if (n > 0) {
            b.pos += n;
            if (b.pos <= b.len) {
                if (n == 3 && b.pos == 3 && StarRec_PAL_strcmp(b.data, s_escape) == 0)
                    d->dataMode = 2;
                GPhoneSrv_Complete(d->srv, r, 0);
            }
            break;
        }
    default:
        GPhoneSrv_Dispatch(d->srv, r, 5, 0);
        break;
    }
}
