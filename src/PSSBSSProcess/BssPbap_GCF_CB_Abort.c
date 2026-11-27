/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssMsg {
    void (*fn)(void *arg);
    void *arg;
};

struct BssPbapAbort {
    void *resp;
    void *f04[9];
    void *buf;
};

struct BssPbapInst {
    struct BssPbap *self;
    int id;
    int f08;
    int connected;
    void *io;
    char pad14[0x108 - 0x14];
    struct BssPbapAbort abort;
    char pad134[0x13c - 0x134];
    struct BssMsg msg;
    char pad144[0xd24 - 0x144];
};

struct BssPbap {
    void *owner;
    int pad[2];
    int count;
    int pad10[1];
    struct BssPbapInst *insts;
};

extern const char msg_invalid[] __asm__("s_08371be8");
extern const char msg_type[] __asm__("s_08371c14");
extern const char s_handle[] __asm__("s_0837161c");
extern const char msg_getHandle[] __asm__("s_08371c44");
extern const char msg_range[] __asm__("s_08371c84");
extern const char msg_multiple[] __asm__("s_08371cb4");
extern const char msg_notOpened[] __asm__("s_08371cdc");
extern const char msg_notConnected[] __asm__("s_08371d0c");
extern const char msg_respHeader[] __asm__("s_08371d40");
extern const char msg_queue[] __asm__("s_08371d80");

int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int BSS_SendMsg(struct BssMsg *msg) __asm__("FUN_081a8dfc");
void BssPbap_WT_CB_Abort(void *arg) __asm__("FUN_081bd238");

int BssPbap_GCF_CB_Abort(struct BssPbap *p, int *req) __asm__("FUN_081bc674");

int BssPbap_GCF_CB_Abort(struct BssPbap *p, int *req)
{
    int ret = 0;
    int *handle = 0;
    struct BssPbap *self = 0;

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
    } else if (self->insts[*handle - 1].abort.resp != 0) {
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
        if (GCFStruct_CreateRespHeader(req, &self->insts[*handle - 1].abort.resp) != 0) {
            CDispatcher_SendError2Router(self->owner, msg_respHeader);
            ret = 1;
        } else {
            struct BssMsg *msg = &self->insts[*handle - 1].msg;
            struct BssPbapAbort *a = &self->insts[*handle - 1].abort;

            msg->fn = BssPbap_WT_CB_Abort;
            msg->arg = &self->insts[*handle - 1];
            if (BSS_SendMsg(msg) == 0) {
                CDispatcher_SendError2Router(self->owner, msg_queue);
                internStarRec_PAL_free(a->buf);
                a->buf = 0;
                ret = 1;
            }
            if (ret != 0) {
                GCFStruct_FreeGCFStruct(self->insts[*handle - 1].abort.resp);
                self->insts[*handle - 1].abort.resp = 0;
            }
        }
    }
    return ret;
}
