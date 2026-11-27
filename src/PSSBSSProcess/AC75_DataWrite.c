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
    char pad1c[0x24 - 0x1c];
    int ch;
    char pad28[0x24c - 0x28];
    int dataMode;
};

int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, void *p) __asm__("FUN_0815b8ec");
int GPhoneSrv_WriteData(struct GPhoneSrv *d, const char *buf, unsigned int len, int ch) __asm__("FUN_0815ca70");

void AC75_DataWrite(struct AC75 *d, struct GPhoneReq *r) __asm__("FUN_0816b5d4");

void AC75_DataWrite(struct AC75 *d, struct GPhoneReq *r)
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
    case 3:
        b = r->buf;
        n = GPhoneSrv_WriteData(d->srv, b.data + b.pos, b.len - b.pos, d->ch);
        if (n > 0) {
            b.pos += n;
            if (b.pos <= b.len)
                GPhoneSrv_Complete(d->srv, r, 0);
            break;
        }
    default:
        GPhoneSrv_Dispatch(d->srv, r, 5, 0);
        break;
    }
}
