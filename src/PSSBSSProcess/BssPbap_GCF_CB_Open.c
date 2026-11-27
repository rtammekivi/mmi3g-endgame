/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssMsg {
    void (*fn)(void *arg);
    void *arg;
};

struct BssPbapInst {
    struct BssPbap *self;
    int id;
    int used;
    int f0c;
    void *io;
    char pad14[0x18 - 0x14];
    void *resp;
    char pad1c[0x4c - 0x1c];
    struct BssMsg msg;
    char pad54[0xd24 - 0x54];
};

struct BssPbap {
    void *owner;
    int pad[2];
    int count;
    int pad10[1];
    struct BssPbapInst *insts;
};

extern const char msg_invalid[] __asm__("s_0837145c");
extern const char msg_type[] __asm__("s_08371488");
extern const char msg_respHeader[] __asm__("s_083714b8");
extern const char msg_queue[] __asm__("s_083714f8");
extern const char msg_noFree[] __asm__("s_0837152c");
extern const char s_result[] __asm__("s_0837139c");
extern const char s_errorNoFree[] __asm__("s_08371568");
extern const char msg_send[] __asm__("s_08371588");

int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int BSS_SendMsg(struct BssMsg *msg) __asm__("FUN_081a8dfc");
int BssPbap_SendGCFResp(struct BssPbap *self, void *gcf, const char *ident, const char *value) __asm__("FUN_081bb844");
void BssPbap_WT_CB_Open(void *arg) __asm__("FUN_081bcc78");

int BssPbap_GCF_CB_Open(struct BssPbap *p, int *req) __asm__("FUN_081bbc7c");

int BssPbap_GCF_CB_Open(struct BssPbap *p, int *req)
{
    int ret = 0;
    struct BssPbap *self = 0;
    int h;
    void *resp;

    if (p == 0)
        ret = 1;
    else if ((self = p, req == 0)) {
        CDispatcher_SendError2Router(p->owner, msg_invalid);
        ret = 1;
    } else if (*req != 1) {
        CDispatcher_SendError2Router(p->owner, msg_type);
        ret = 1;
    }
    if (ret == 0) {
        for (h = 0; self->count > h + 1 && self->insts[h].used != 0; h++)
            ;
        h++;
        if (self->insts[h - 1].used == 0) {
            self->insts[h - 1].used = 1;
            if (GCFStruct_CreateRespHeader(req, &self->insts[h - 1].resp) != 0) {
                CDispatcher_SendError2Router(self->owner, msg_respHeader);
                ret = 1;
            } else {
                struct BssMsg *msg = &self->insts[h - 1].msg;

                msg->fn = BssPbap_WT_CB_Open;
                msg->arg = &self->insts[h - 1];
                if (BSS_SendMsg(msg) == 0) {
                    CDispatcher_SendError2Router(self->owner, msg_queue);
                    ret = 1;
                }
            }
            if (ret != 0) {
                GCFStruct_FreeGCFStruct(self->insts[h - 1].resp);
                self->insts[h - 1].resp = 0;
                self->insts[h - 1].used = 0;
            }
        } else {
            int rc;

            resp = 0;
            CDispatcher_SendInfo2Router(self->owner, msg_noFree);
            if ((rc = GCFStruct_CreateRespHeader(req, &resp)) != 0) {
                CDispatcher_SendError2Router(self->owner, msg_respHeader);
                ret = 1;
            } else {
                if (BssPbap_SendGCFResp(self, resp, s_result, s_errorNoFree) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(self->owner, msg_send);
                }
                if (ret != 0)
                    GCFStruct_FreeGCFStruct(resp);
                resp = 0;
            }
        }
    }
    return ret;
}
