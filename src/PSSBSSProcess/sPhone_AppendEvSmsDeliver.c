/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Sms {
    char pad00[0x04];
    int status;
    char name[0x34 - 0x08];
    int pduLen;
    char pdu[1];
};

struct PhoneEvent {
    char pad00[0x14];
    struct Sms *sms;
};

struct sPhone {
    char pad00[0xc64];
    void *codecMgr;
};

struct PhoneEventCtx {
    struct sPhone *p;
    struct PhoneEvent *ev;
};

int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int StarRec_StrCodecMgrEncode(void *mgr, const char *codec, const void *data, int len, char *out, int *outLen) __asm__("FUN_08049244");
int sPhone_AppendEvSmsDeliver(void *gcf, struct PhoneEventCtx *ctx) __asm__("FUN_08137568");

extern const char id_name[] __asm__("s_0831dcd4");
extern const char st_unread[] __asm__("s_083208ec");
extern const char st_read[] __asm__("s_08325cf4");
extern const char st_sent[] __asm__("s_08325d14");
extern const char st_unsent[] __asm__("s_08325d30");
extern const char id_status[] __asm__("s_08320578");
extern const char codec_hex[] __asm__("s_0830d680");
void *memset(void *d, int c, unsigned int n);
extern const char empty_str[] __asm__("d_08324fd3+1");
extern const char d_0832314d[] __asm__("d_0832314d");

int sPhone_AppendEvSmsDeliver(void *gcf, struct PhoneEventCtx *ctx)
{
    int ret = 0;
    int len = 0;
    char pdu[0x2c1];
    struct Sms *sms;
    struct sPhone *p;
    const char *v;

    pdu[0] = empty_str[0];
    memset(pdu + 1, 0, sizeof(pdu) - 1);
    if (gcf == 0)
        ret = 2;
    else if (ctx == 0)
        ret = 2;
    else if (ctx->ev == 0)
        ret = 2;
    else if (ctx->p == 0)
        ret = 2;
    else {
        p = ctx->p;
        sms = ctx->ev->sms;
        if (GCFStruct_AppendStringFV(gcf, id_name, sms->name) != 0)
            ret = 1;
        switch (sms->status) {
        case 1:
            v = st_read;
            break;
        case 0:
            v = st_unread;
            break;
        case 3:
            v = st_sent;
            break;
        case 2:
            v = st_unsent;
            break;
        default:
            v = st_unread;
        }
        if (GCFStruct_AppendIdentFV(gcf, id_status, v) != 0)
            ret = 1;
        len = sizeof(pdu);
        if (StarRec_StrCodecMgrEncode(p->codecMgr, codec_hex, sms->pdu, sms->pduLen, pdu, &len) != 0
            || GCFStruct_AppendStringFV(gcf, d_0832314d + 3, pdu) != 0)
            ret = 1;
    }
    return ret;
}
