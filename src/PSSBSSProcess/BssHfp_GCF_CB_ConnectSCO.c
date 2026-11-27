/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssMsg {
    void (*fn)(void *arg);
    void *arg;
};

struct BssHfpInst {
    struct BssHfp *self;
    int id;
    int f08;
    int slc;
    void *io;
    char pad14[0x90 - 0x14];
    void *resp;
    char pad94[0xa0 - 0x94];
    struct BssMsg msg;
    char pada8[0x118 - 0xa8];
};

struct BssHfp {
    void *owner;
    int pad[2];
    int count;
    int pad10[2];
    struct BssHfpInst *insts;
};

extern const char msg_invalid[] __asm__("s_0836d300");
extern const char msg_type[] __asm__("s_0836d330");
extern const char s_handle[] __asm__("s_0836cd50");
extern const char msg_getHandle[] __asm__("s_0836d364");
extern const char msg_range[] __asm__("s_0836d3a8");
extern const char msg_multiple[] __asm__("s_0836d3dc");
extern const char msg_notOpened[] __asm__("s_0836d408");
extern const char msg_respHeader[] __asm__("s_0836d43c");
extern const char msg_noSlc[] __asm__("s_0836d480");
extern const char s_error[] __asm__("s_0836c7f8");
extern const char s_errorNoSlc[] __asm__("s_0836d4ac");
extern const char msg_send[] __asm__("s_0836d4c4");
extern const char msg_queue[] __asm__("s_0836d500");

int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int BSS_SendMsg(struct BssMsg *msg) __asm__("FUN_081a8dfc");
int BssHfp_SendGCFResp(struct BssHfp *self, void *gcf, const char *ident, const char *value) __asm__("FUN_081b51b8");
void BssHfp_WT_CB_ConnectSCO(void *arg) __asm__("FUN_081b6e1c");

int BssHfp_GCF_CB_ConnectSCO(struct BssHfp *p, int *req) __asm__("FUN_081b6084");

int BssHfp_GCF_CB_ConnectSCO(struct BssHfp *p, int *req)
{
    int ret = 0;
    int *handle = 0;
    struct BssHfp *self;

    if (p == 0)
        ret = 1;
    else {
        self = p;
        if (req == 0) {
            CDispatcher_SendError2Router(p->owner, msg_invalid);
            ret = 1;
        } else if (*req != 1) {
            CDispatcher_SendError2Router(p->owner, msg_type);
            ret = 1;
        } else if (GCFStruct_GetInteger(req, s_handle, &handle) != 0) {
            CDispatcher_SendError2Router(self->owner, msg_getHandle);
            ret = 1;
        } else if (*handle < 1 || *handle > self->count) {
            CDispatcher_SendError2Router(self->owner, msg_range);
            ret = 1;
        } else if (self->insts[*handle - 1].resp != 0) {
            CDispatcher_SendError2Router(self->owner, msg_multiple);
            ret = 1;
        } else if (self->insts[*handle - 1].io == 0) {
            CDispatcher_SendError2Router(self->owner, msg_notOpened);
            ret = 1;
        }
        if (ret == 0) {
            if (GCFStruct_CreateRespHeader(req, &self->insts[*handle - 1].resp) != 0) {
                CDispatcher_SendError2Router(self->owner, msg_respHeader);
                ret = 1;
            } else {
                if (self->insts[*handle - 1].slc == 0) {
                    CDispatcher_SendInfo2Router(self->owner, msg_noSlc);
                    if (BssHfp_SendGCFResp(self, self->insts[*handle - 1].resp, s_error, s_errorNoSlc) != 0) {
                        CDispatcher_SendError2Router(self->owner, msg_send);
                        ret = 1;
                    }
                } else {
                    struct BssMsg *msg = &self->insts[*handle - 1].msg;

                    msg->fn = BssHfp_WT_CB_ConnectSCO;
                    msg->arg = &self->insts[*handle - 1];
                    if (BSS_SendMsg(msg) == 0) {
                        CDispatcher_SendError2Router(self->owner, msg_queue);
                        ret = 1;
                    }
                }
                if (ret != 0) {
                    GCFStruct_FreeGCFStruct(self->insts[*handle - 1].resp);
                    self->insts[*handle - 1].resp = 0;
                }
            }
        }
    }
    return ret;
}
