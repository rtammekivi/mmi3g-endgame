/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssMsg {
    void (*fn)(void *arg);
    void *arg;
};

struct BssPbftpInst {
    struct BssPbftp *self;
    int id;
    int used;
    int f0c;
    void *io;
    char pad14[0x18 - 0x14];
    void *resp;
    char pad1c[0x28 - 0x1c];
    struct BssMsg msg;
    char pad30[0xb38 - 0x30];
};

struct BssPbftp {
    void *owner;
    int pad[2];
    int count;
    int pad10[1];
    struct BssPbftpInst *insts;
};

extern const char msg_invalid[] __asm__("s_083735d0");
extern const char msg_type[] __asm__("s_083735fc");
extern const char msg_respHeader[] __asm__("s_0837362c");
extern const char msg_queue[] __asm__("s_0837366c");
extern const char msg_noFree[] __asm__("s_083736a4");
extern const char s_error[] __asm__("s_08373514");
extern const char s_errorNoFree[] __asm__("s_083736e0");
extern const char msg_send[] __asm__("s_08373704");

int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int BSS_SendMsg(struct BssMsg *msg) __asm__("FUN_081a8dfc");
int BssPbftp_SendGCFResp(struct BssPbftp *self, void *gcf, const char *ident, const char *value) __asm__("FUN_081bebfc");
void BssPbftp_WT_CB_Open(void *arg) __asm__("FUN_081bfbf0");

int BssPbftp_GCF_CB_Open(struct BssPbftp *p, int *req) __asm__("FUN_081bef64");

int BssPbftp_GCF_CB_Open(struct BssPbftp *p, int *req)
{
    int ret = 0;
    struct BssPbftp *self = 0;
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

                msg->fn = BssPbftp_WT_CB_Open;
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
                if (BssPbftp_SendGCFResp(self, resp, s_error, s_errorNoFree) != 0) {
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
