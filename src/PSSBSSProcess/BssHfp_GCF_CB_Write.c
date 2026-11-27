/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssMsg {
    void (*fn)(void *arg);
    void *arg;
};

struct BssHfpWrite {
    void *resp;
    int len;
    char *buf;
};

struct BssHfpInst {
    struct BssHfp *self;
    int id;
    int f08;
    int connected;
    void *io;
    char pad14[0xc0 - 0x14];
    struct BssHfpWrite write;
    char padcc[0xd0 - 0xcc];
    struct BssMsg msg;
    char padd8[0x118 - 0xd8];
};

struct BssHfp {
    void *owner;
    int pad[2];
    int count;
    int pad10;
    void *codecMgr;
    struct BssHfpInst *insts;
};

extern const char msg_invalid[] __asm__("s_0836d714");
extern const char msg_type[] __asm__("s_0836d740");
extern const char s_handle[] __asm__("s_0836cd50");
extern const char msg_getHandle[] __asm__("s_0836d770");
extern const char s_data[] __asm__("s_0836c7b4");
extern const char msg_getData[] __asm__("s_0836d7b0");
extern const char s_codec[] __asm__("s_0836d7ec");
extern const char msg_getCodec[] __asm__("s_0836d7f4");
extern const char msg_range[] __asm__("s_0836d834");
extern const char msg_multiple[] __asm__("s_0836d864");
extern const char msg_notOpened[] __asm__("s_0836d88c");
extern const char msg_notConnected[] __asm__("s_0836d8bc");
extern const char msg_respHeader[] __asm__("s_0836d8ec");
extern const char msg_calloc[] __asm__("s_0836d92c");
extern const char msg_decode[] __asm__("s_0836d970");
extern const char msg_queue[] __asm__("s_0836d9ac");

int GCFStruct_GetInteger(void *req, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFStruct_GetString(void *req, const char *key, const char **value) __asm__("FUN_08048268");
int GCFStruct_GetIdentifier(void *req, const char *key, const char **value) __asm__("FUN_08048620");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int StarRec_StrCodecMgrDecode(void *mgr, const char *codec, const char *str, unsigned int len, void *out, int *outLen) __asm__("FUN_08047a34");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int BSS_SendMsg(struct BssMsg *msg) __asm__("FUN_081a8dfc");
void BssHfp_WT_CB_Write(void *arg) __asm__("FUN_081b6f44");

int BssHfp_GCF_CB_Write(struct BssHfp *p, int *req) __asm__("FUN_081b63a4");

int BssHfp_GCF_CB_Write(struct BssHfp *p, int *req)
{
    int ret = 0;
    struct BssHfp *self = 0;
    int *handle = 0;
    const char *data = 0;
    const char *codec = 0;

    if (p == 0)
        ret = 1;
    else if ((self = p, req == 0)) {
        CDispatcher_SendError2Router(p->owner, msg_invalid);
        ret = 1;
    } else if (*req != 1) {
        CDispatcher_SendError2Router(p->owner, msg_type);
        ret = 1;
    } else if (GCFStruct_GetInteger(req, s_handle, &handle) != 0) {
        CDispatcher_SendError2Router(self->owner, msg_getHandle);
        ret = 1;
    } else if (GCFStruct_GetString(req, s_data, &data) != 0) {
        CDispatcher_SendError2Router(self->owner, msg_getData);
        ret = 1;
    } else if (GCFStruct_GetIdentifier(req, s_codec, &codec) != 0) {
        CDispatcher_SendError2Router(self->owner, msg_getCodec);
        ret = 1;
    } else if (*handle < 1 || *handle > self->count) {
        CDispatcher_SendError2Router(self->owner, msg_range);
        ret = 1;
    } else if (self->insts[*handle - 1].write.resp != 0) {
        CDispatcher_SendError2Router(self->owner, msg_multiple);
        ret = 1;
    } else if (self->insts[*handle - 1].io == 0) {
        CDispatcher_SendError2Router(self->owner, msg_notOpened);
        ret = 1;
    } else if (self->insts[*handle - 1].connected == 0) {
        CDispatcher_SendError2Router(self->owner, msg_notConnected);
        ret = 1;
    }
    if (ret == 0) {
        if (GCFStruct_CreateRespHeader(req, &self->insts[*handle - 1].write.resp) != 0) {
            CDispatcher_SendError2Router(self->owner, msg_respHeader);
            ret = 1;
        } else {
            struct BssMsg *msg = &self->insts[*handle - 1].msg;
            struct BssHfpWrite *w = &self->insts[*handle - 1].write;

            if (StarRec_StrCodecMgrDecode(self->codecMgr, codec, data, StarRec_PAL_strlen(data), 0, &w->len) != 0) {
                CDispatcher_SendError2Router(self->owner, msg_decode);
                ret = 1;
            } else {
                w->buf = internStarRec_PAL_calloc(w->len + 1, 1);
                if (w->buf == 0) {
                    CDispatcher_SendError2Router(self->owner, msg_calloc);
                    w->len = 0;
                    ret = 1;
                } else if (StarRec_StrCodecMgrDecode(self->codecMgr, codec, data, StarRec_PAL_strlen(data), w->buf, &w->len) != 0) {
                    CDispatcher_SendError2Router(self->owner, msg_decode);
                    ret = 1;
                } else {
                    msg->fn = BssHfp_WT_CB_Write;
                    msg->arg = &self->insts[*handle - 1];
                    if (BSS_SendMsg(msg) == 0) {
                        CDispatcher_SendError2Router(self->owner, msg_queue);
                        internStarRec_PAL_free(w->buf);
                        w->buf = 0;
                        w->len = 0;
                        ret = 1;
                    }
                }
            }
            if (ret != 0) {
                GCFStruct_FreeGCFStruct(self->insts[*handle - 1].write.resp);
                self->insts[*handle - 1].write.resp = 0;
            }
        }
    }
    return ret;
}
