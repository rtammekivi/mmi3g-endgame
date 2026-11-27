/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Dun {
    void *owner;
    char pad4[0x4c - 4];
    const char *codecName;
    void *codecMgr;
};

struct DunChannel {
    char name[0x88];
    int readId;
    char pad8c[8];
    char *rxBuf;
    int rxLen;
};

struct GCFResp {
    char pad0[8];
    int id;
    const char **sender;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int StarRec_StrCodecMgrDecode(void *mgr, const char *codec, const char *str, unsigned int len, void *out, int *outLen) __asm__("FUN_08047a34");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");

extern const char msg_noResp[] __asm__("s_08354718");
extern const char msg_inconsistent[] __asm__("s_0835474c");
extern const char str_data[] __asm__("s_0835477c");
extern const char msg_getData[] __asm__("s_08354784");
extern const char str_error[] __asm__("s_083546a8");
extern const char msg_getError[] __asm__("s_083547b0");
extern const char str_readErrorNone[] __asm__("s_083547e4");
extern const char msg_error[] __asm__("s_083546f8");
extern const char msg_calloc[] __asm__("s_083547f4");
extern const char msg_decode[] __asm__("s_08354820");

int get_resp_data(struct GCFResp *resp, struct Dun *m, struct DunChannel *c) __asm__("FUN_08166ab0");

int get_resp_data(struct GCFResp *resp, struct Dun *m, struct DunChannel *c)
{
    const char *data;
    const char *error;
    int len;
    int ret = -1;
    char *buf;

    if (m != 0) {
        if (resp == 0)
            CDispatcher_SendError2Router(m->owner, msg_noResp);
        else if (StarRec_PAL_strcmp(c->name, *resp->sender) == 0) {
            data = 0;
            error = 0;
            len = 0;
            if (c->readId != resp->id)
                CDispatcher_SendError2Router(m->owner, msg_inconsistent);
            else if (GCFStruct_GetString(resp, str_data, &data) != 0)
                CDispatcher_SendError2Router(m->owner, msg_getData);
            else if (GCFStruct_GetIdentifier(resp, str_error, &error) != 0)
                CDispatcher_SendError2Router(m->owner, msg_getError);
            else if (StarRec_PAL_strcmp(error, str_readErrorNone) != 0)
                CDispatcher_SendInfo2Router(m->owner, msg_error);
            else if (StarRec_StrCodecMgrDecode(m->codecMgr, m->codecName, data, StarRec_PAL_strlen(data), 0, &len) != 0)
                CDispatcher_SendError2Router(m->owner, msg_decode);
            else if ((buf = internStarRec_PAL_calloc(len, 1)) == 0)
                CDispatcher_SendError2Router(m->owner, msg_calloc);
            else if (StarRec_StrCodecMgrDecode(m->codecMgr, m->codecName, data, StarRec_PAL_strlen(data), buf, &len) != 0) {
                internStarRec_PAL_free(buf);
                CDispatcher_SendError2Router(m->owner, msg_decode);
            } else {
                c->rxBuf = buf;
                c->rxLen = len;
                ret = len;
            }
        }
    }
    return ret;
}
