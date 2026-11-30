/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssHfpSlot {
    char pad[0x10];
    void *io;
    char pad14[0x118 - 0x14];
};

struct BssHfp {
    void *owner;
    int pad[5];
    struct BssHfpSlot *slots;
};

struct BssHfpWrite {
    void *f00;
    void *resp;
    int len;
    char *buf;
};

struct BssHfpOut {
    char pad[0x14];
    char *buf;
    int len;
};

struct BssHfpInst {
    struct BssHfp *self;
    int id;
    char pad08[0xbc - 0x08];
    struct BssHfpWrite write;
    char padcc[0xfc - 0xcc];
    struct BssHfpOut out;
};

struct BssHfpMsg {
    int type;
    int len;
    char *buf;
};

extern const char s_error[] __asm__("s_0836c7f8");
extern const char s_writeErrorNone[] __asm__("s_0836c83c");
extern const char s_writeErrorDefault[] __asm__("s_0836c894");
extern const char msg_sent[] __asm__("s_0836c850");
extern const char msg_write[] __asm__("s_0836c8a8");

int io_write(void *h, void *msg, int flags) __asm__("FUN_081d80c0");
int BssHfp_SendGCFResp(struct BssHfp *self, void *gcf, const char *ident, const char *value) __asm__("FUN_081b51b8");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");

void BssHfp_DoWrite(struct BssHfpInst *inst) __asm__("FUN_081b52e8");

void BssHfp_DoWrite(struct BssHfpInst *inst)
{
    int n = 0;
    struct BssHfp *self = inst->self;
    int id = inst->id;
    struct BssHfpMsg msg;

    if (inst->out.len > 0) {
        msg.buf = inst->out.buf;
        msg.len = inst->out.len;
        msg.type = n;
        n = io_write(self->slots[id - 1].io, &msg, 0);
    } else {
        if (BssHfp_SendGCFResp(self, inst->write.resp, s_error, s_writeErrorNone) != 0) {
            CDispatcher_SendError2Router(self->owner, msg_sent);
            GCFStruct_FreeGCFStruct(inst->write.resp);
        }
        inst->write.resp = 0;
        internStarRec_PAL_free(inst->write.buf);
        inst->write.buf = 0;
        inst->write.len = 0;
        inst->out.len = 0;
    }
    if (n < 0) {
        if (BssHfp_SendGCFResp(self, inst->write.resp, s_error, s_writeErrorDefault) != 0) {
            CDispatcher_SendError2Router(self->owner, msg_write);
            GCFStruct_FreeGCFStruct(inst->write.resp);
        }
        inst->write.resp = 0;
        internStarRec_PAL_free(inst->write.buf);
        inst->write.buf = 0;
        inst->write.len = 0;
    } else {
        inst->out.len -= n;
        inst->out.buf += n;
    }
}
