/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssIrmc {
    void *owner;
};

struct BssIrmcCall {
    void *resp;
    void *arg;
    void *buf;
    char pad0c[0x18 - 0x0c];
};

struct BssIrmcInst {
    struct BssIrmc *self;
    char pad04[0x18 - 0x04];
    struct BssIrmcCall open;
    struct BssIrmcCall close;
    struct BssIrmcCall connect;
    struct BssIrmcCall disconnect;
    struct BssIrmcCall pull;
    struct BssIrmcCall abort;
    void *readResp;
    char padAC[0xb4 - 0xac];
    void *readBuf;
    char padB8[0xc0 - 0xb8];
    int fc0;
    char padC4[0xb30 - 0xc4];
    int fb30;
};

extern const char s_error[] __asm__("s_0836f3cc");
extern const char s_errorDefault[] __asm__("s_0836f3d4");
extern const char msg_send[] __asm__("s_0836f3ec");
extern const char s_data[] __asm__("s_0836f428");
extern const char d_0836f01a[] __asm__("d_0836f01a");
extern const char msg_append[] __asm__("s_0836f430");
extern const char s_readErrorDefault[] __asm__("s_0836f470");

int BssIrmc_SendGCFResp(struct BssIrmc *self, void *gcf, const char *ident, const char *value) __asm__("FUN_081b97f8");
int GCFStruct_AppendStringFV(void *resp, const char *ident, const char *value) __asm__("FUN_08046764");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");

void BssIrmc_RespondAllCalls(struct BssIrmcInst *inst, void *except) __asm__("FUN_081b987c");

void BssIrmc_RespondAllCalls(struct BssIrmcInst *inst, void *except)
{
    struct BssIrmc *self = inst->self;

    if (inst->open.resp != 0 && except != inst->open.resp) {
        if (BssIrmc_SendGCFResp(self, inst->open.resp, s_error, s_errorDefault) != 0) {
            CDispatcher_SendError2Router(self->owner, msg_send);
            GCFStruct_FreeGCFStruct(inst->open.resp);
        }
        inst->open.resp = 0;
        if (inst->open.buf != 0) {
            internStarRec_PAL_free(inst->open.buf);
            inst->open.buf = 0;
            inst->open.arg = 0;
        }
    }
    if (inst->close.resp != 0 && except != inst->close.resp) {
        if (BssIrmc_SendGCFResp(self, inst->close.resp, s_error, s_errorDefault) != 0) {
            CDispatcher_SendError2Router(self->owner, msg_send);
            GCFStruct_FreeGCFStruct(inst->close.resp);
        }
        inst->close.resp = 0;
        if (inst->close.buf != 0) {
            internStarRec_PAL_free(inst->close.buf);
            inst->close.buf = 0;
            inst->close.arg = 0;
        }
    }
    if (inst->connect.resp != 0 && except != inst->connect.resp) {
        if (BssIrmc_SendGCFResp(self, inst->connect.resp, s_error, s_errorDefault) != 0) {
            CDispatcher_SendError2Router(self->owner, msg_send);
            GCFStruct_FreeGCFStruct(inst->connect.resp);
        }
        inst->connect.resp = 0;
        if (inst->connect.buf != 0) {
            internStarRec_PAL_free(inst->connect.buf);
            inst->connect.buf = 0;
            inst->connect.arg = 0;
        }
    }
    if (inst->disconnect.resp != 0 && except != inst->disconnect.resp) {
        if (BssIrmc_SendGCFResp(self, inst->disconnect.resp, s_error, s_errorDefault) != 0) {
            CDispatcher_SendError2Router(self->owner, msg_send);
            GCFStruct_FreeGCFStruct(inst->disconnect.resp);
        }
        inst->disconnect.resp = 0;
        if (inst->disconnect.buf != 0) {
            internStarRec_PAL_free(inst->disconnect.buf);
            inst->disconnect.buf = 0;
            inst->disconnect.arg = 0;
        }
    }
    if (inst->pull.resp != 0 && except != inst->pull.resp) {
        if (BssIrmc_SendGCFResp(self, inst->pull.resp, s_error, s_errorDefault) != 0) {
            CDispatcher_SendError2Router(self->owner, msg_send);
            GCFStruct_FreeGCFStruct(inst->pull.resp);
        }
        inst->pull.resp = 0;
        if (inst->pull.buf != 0) {
            internStarRec_PAL_free(inst->pull.buf);
            inst->pull.buf = 0;
            inst->pull.arg = 0;
        }
    }
    if (inst->abort.resp != 0 && except != inst->abort.resp) {
        if (BssIrmc_SendGCFResp(self, inst->abort.resp, s_error, s_errorDefault) != 0) {
            CDispatcher_SendError2Router(self->owner, msg_send);
            GCFStruct_FreeGCFStruct(inst->abort.resp);
        }
        inst->abort.resp = 0;
        if (inst->abort.buf != 0) {
            internStarRec_PAL_free(inst->abort.buf);
            inst->abort.buf = 0;
            inst->abort.arg = 0;
        }
    }
    if (inst->readResp != 0 && except != inst->readResp) {
        if (GCFStruct_AppendStringFV(inst->readResp, s_data, d_0836f01a + 2) != 0) {
            CDispatcher_SendError2Router(self->owner, msg_append);
            GCFStruct_FreeGCFStruct(inst->readResp);
        } else if (BssIrmc_SendGCFResp(self, inst->readResp, s_error, s_readErrorDefault) != 0) {
            CDispatcher_SendError2Router(self->owner, msg_send);
            GCFStruct_FreeGCFStruct(inst->readResp);
        }
        inst->readResp = 0;
        internStarRec_PAL_free(inst->readBuf);
        inst->readBuf = 0;
    }
    inst->fb30 = 0;
    inst->fc0 = 0;
}
