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

struct Mds {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0xc - 0x8];
    int ch;
    char pad10[0xe8 - 0x10];
    char resp[0x1b0 - 0xe8];
    int dataMode;
    char pad1b4[0x45c - 0x1b4];
    char job2[0x20];
    char line[0x68];
    unsigned int lineLen;
};

void Mds_DataWriteDone(struct Mds *d, unsigned int status) __asm__("FUN_08178dd0");

int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, void *p) __asm__("FUN_0815b8ec");
int GPhoneSrv_WriteData(struct GPhoneSrv *d, const char *buf, unsigned int len, int ch) __asm__("FUN_0815ca70");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneJob_Start(void *j, char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout, void (*cb)(struct Mds *d, unsigned int status), struct Mds *d) __asm__("FUN_081672e4");

void Mds_DataWrite(struct Mds *d, struct GPhoneReq *r) __asm__("FUN_0817a518");

void Mds_DataWrite(struct Mds *d, struct GPhoneReq *r)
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
    case 2: {
        int err = 0;
        char c = 0;

        if (GPhoneJob_GetState(d->job2) != 0)
            break;
        while (r->buf.pos < r->buf.len) {
            c = r->buf.data[r->buf.pos++];
            d->line[d->lineLen++] = c;
            if (d->lineLen > 100) {
                err = -1;
                break;
            }
            if (c == '\r')
                break;
        }
        if (err == 0) {
            if (c == '\r') {
                d->line[d->lineLen] = 0;
                err = GPhoneJob_Start(d->job2, d->line, 100, 0, 20000, Mds_DataWriteDone, d);
            } else
                GPhoneSrv_Complete(d->srv, r, d->resp);
            if (err == 0)
                break;
        }
        d->lineLen = 0;
        goto fail;
    }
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
    fail:
        GPhoneSrv_Dispatch(d->srv, r, 5, 0);
        break;
    }
}
