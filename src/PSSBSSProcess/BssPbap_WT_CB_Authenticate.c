/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssPbapSlot {
    char pad[0x10];
    void *io;
    char pad14[0xd24 - 0x14];
};

struct BssPbap {
    void *owner;
    int pad[4];
    void *slots;
};

struct BssPbapInst {
    struct BssPbap *self;
    int id;
    char pad08[0x270 - 0x08];
    void *authResp;
    char pad274[0x29c - 0x274];
    void *authUser;
    void *authPassword;
};

struct BssPbapCtx {
    void *f00;
    struct BssPbapInst *inst;
};

struct BssPbapMsg {
    int type;
    void *user;
    void *password;
    int pad[6];
};

extern const char s_result[] __asm__("s_0837139c");
extern const char s_errorDefault[] __asm__("s_083713a4");
extern const char msg_send[] __asm__("s_08372684");

int io_write(void *h, void *msg, int flags) __asm__("FUN_081d80c0");
int BssPbap_SendGCFResp(struct BssPbap *self, void *gcf, const char *ident, const char *value) __asm__("FUN_081bb844");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");

void BssPbap_WT_CB_Authenticate(struct BssPbapCtx *ctx) __asm__("FUN_081bd684");

void BssPbap_WT_CB_Authenticate(struct BssPbapCtx *ctx)
{
    int fail = 0;
    struct BssPbapInst *inst = ctx->inst;

    if (inst != 0) {
        struct BssPbap *self = inst->self;
        __asm__ ("" : "+r" (inst));
        struct BssPbapMsg msg;
        struct BssPbapSlot *slots;
        void *io;
        int id;

        msg.type = 11;
        id = inst->id;
        msg.user = inst->authUser;
        msg.password = inst->authPassword;
        slots = (struct BssPbapSlot *)self->slots;
        io = slots[id - 1].io;
        if (io_write(io, &msg, 0) != 1) {
            if (BssPbap_SendGCFResp(self, inst->authResp, s_result, s_errorDefault) != 0) {
                fail = 1;
                CDispatcher_SendError2Router(self->owner, msg_send);
            }
            if (fail)
                GCFStruct_FreeGCFStruct(inst->authResp);
            inst->authResp = 0;
        }
        internStarRec_PAL_free(inst->authUser);
        inst->authUser = 0;
        internStarRec_PAL_free(inst->authPassword);
        inst->authPassword = 0;
    }
}
