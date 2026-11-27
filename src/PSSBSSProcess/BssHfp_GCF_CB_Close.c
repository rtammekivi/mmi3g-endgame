/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssMsg {
    void (*fn)(void *arg);
    void *arg;
};

struct BssHfpInst {
    struct BssHfp *self;
    int id;
    int f08;
    int f0c;
    void *io;
    char pad14[0x30 - 0x14];
    void *resp;
    char pad34[0x40 - 0x34];
    struct BssMsg msg;
    char pad48[0x118 - 0x48];
};

struct BssHfp {
    void *owner;
    int pad[2];
    int count;
    int pad10[2];
    struct BssHfpInst *insts;
};

extern const char msg_invalid[] __asm__("s_0836ccf4");
extern const char msg_type[] __asm__("s_0836cd20");
extern const char s_handle[] __asm__("s_0836cd50");
extern const char msg_getHandle[] __asm__("s_0836cd58");
extern const char msg_range[] __asm__("s_0836cd98");
extern const char msg_multiple[] __asm__("s_0836cdc8");
extern const char msg_notOpened[] __asm__("s_0836cdf0");
extern const char msg_respHeader[] __asm__("s_0836ce20");
extern const char msg_queue[] __asm__("s_0836ce60");

int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int BSS_SendMsg(struct BssMsg *msg) __asm__("FUN_081a8dfc");
void BssHfp_WT_CB_Close(void *arg) __asm__("FUN_081b6c30");

int BssHfp_GCF_CB_Close(struct BssHfp *p, int *req) __asm__("FUN_081b5b24");

int BssHfp_GCF_CB_Close(struct BssHfp *p, int *req)
{
    int ret = 0;
    int *handle = 0;
    struct BssHfp *self = 0;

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
            struct BssMsg *msg = &self->insts[*handle - 1].msg;

            msg->fn = BssHfp_WT_CB_Close;
            msg->arg = &self->insts[*handle - 1];
            if (BSS_SendMsg(msg) == 0) {
                CDispatcher_SendError2Router(self->owner, msg_queue);
                ret = 1;
            }
            if (ret != 0) {
                GCFStruct_FreeGCFStruct(self->insts[*handle - 1].resp);
                self->insts[*handle - 1].resp = 0;
            }
        }
    }
    return ret;
}
