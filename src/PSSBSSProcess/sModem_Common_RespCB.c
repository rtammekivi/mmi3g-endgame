/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct ModemRx {
    int f0;
    char *buf;
    char *data;
    unsigned int len;
};

struct Modem {
    void *owner;
    char pad4[0x4c - 4];
    const char *codecName;
    void *codecMgr;
    char pad54[0];
    char readName[0x94 - 0x54];
    char writeName[0xf4 - 0x94];
    void *sema;
    int rxState;
    struct ModemRx rx;
};

struct GCFResp {
    char pad0[12];
    const char **sender;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int StarRec_StrCodecMgrDecode(void *mgr, const char *codec, const char *str, unsigned int len, void *out, unsigned int *outLen) __asm__("FUN_08047a34");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
int StarRec_PAL_SemaSignal(void *sema) __asm__("FUN_08047e24");

extern const char msg_noResp[] __asm__("s_08353ccc");
extern const char msg_busy[] __asm__("s_08353d08");
extern const char str_data[] __asm__("s_0835372c");
extern const char msg_getData[] __asm__("s_08353d2c");
extern const char str_error[] __asm__("s_08353d60");
extern const char msg_getError[] __asm__("s_08353d68");
extern const char str_readErrorNone[] __asm__("s_08353d9c");
extern const char msg_error[] __asm__("s_08353dac");
extern const char msg_calloc[] __asm__("s_08353dcc");
extern const char msg_decode[] __asm__("s_08353dfc");

int sModem_Common_RespCB(struct Modem *m, struct GCFResp *resp) __asm__("FUN_0816635c");

static __inline__ void putRx(struct Modem *m, struct ModemRx *rx, char *buf, unsigned int l)
{
    if (m->rxState == 1 && rx->len == 0) {
        rx->data = buf;
        rx->buf = buf;
        rx->len = l;
        StarRec_PAL_SemaSignal(m->sema);
    }
}

int sModem_Common_RespCB(struct Modem *m, struct GCFResp *resp)
{
    const char *error = 0;
    int ret = 0;
    const char *data;
    unsigned int len;
    char *buf;
    struct ModemRx *rx;

    if (m == 0)
        ret = 1;
    else if (resp == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noResp);
    } else if (StarRec_PAL_strcmp(m->writeName, *resp->sender) != 0 && StarRec_PAL_strcmp(m->readName, *resp->sender) == 0) {
        rx = &m->rx;
        data = 0;
        len = 0;
        if ((buf = rx->buf) != 0) {
            CDispatcher_SendError2Router(m->owner, msg_busy);
            ret = 1;
        } else if (GCFStruct_GetString(resp, str_data, &data) != 0) {
            CDispatcher_SendError2Router(m->owner, msg_getData);
            ret = 1;
        } else if (GCFStruct_GetIdentifier(resp, str_error, &error) != 0) {
            CDispatcher_SendError2Router(m->owner, msg_getError);
            ret = 1;
        } else if (StarRec_PAL_strcmp(error, str_readErrorNone) != 0) {
            CDispatcher_SendError2Router(m->owner, msg_error);
            ret = 1;
        } else if (StarRec_StrCodecMgrDecode(m->codecMgr, m->codecName, data, StarRec_PAL_strlen(data), 0, &len) != 0) {
            CDispatcher_SendError2Router(m->owner, msg_decode);
            ret = 1;
        } else if ((buf = internStarRec_PAL_calloc(len, 1)) == 0) {
            CDispatcher_SendError2Router(m->owner, msg_calloc);
            ret = 1;
        } else if (StarRec_StrCodecMgrDecode(m->codecMgr, m->codecName, data, StarRec_PAL_strlen(data), buf, &len) != 0) {
            CDispatcher_SendError2Router(m->owner, msg_decode);
            ret = 1;
        } else
            putRx(m, rx, buf, len);
    }
    return ret;
}
