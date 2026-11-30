/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssPbapPullArgs {
    int f[7];
};

struct BssPbapPull {
    void *resp;
    int len;
    void *buf;
    struct BssPbapPullArgs args;
    char pad28[0x3c - 0x28];
};

struct BssPbapInst {
    void *self;
    int pad04[3];
    void *io;
    char pad14[0x180 - 0x14];
    struct BssPbapPull pull[4];
    char pad270[0xd20 - 0x270];
    int pending;
};

struct BssPbapCtx {
    void *f00;
    struct BssPbapInst *inst;
};

struct BssPbapMsg {
    int type;
    void *buf;
    struct BssPbapPullArgs args;
};

extern const char s_result[] __asm__("s_0837139c");
extern const char s_errorDefault[] __asm__("s_083713a4");

int io_write(void *h, void *msg, int flags) __asm__("FUN_081d80c0");
int BssPbap_SendGCFResp2(void *self, void *gcf, const char *ident, const char *value) __asm__("FUN_081bc46c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");

void BssPbap_WT_CB_SetPhoneBook(struct BssPbapCtx *ctx) __asm__("FUN_081bd1b4");

void BssPbap_WT_CB_SetPhoneBook(struct BssPbapCtx *ctx)
{
    void *p;
    struct BssPbapInst *inst;
    void *self;
    struct BssPbapMsg msg;

    if (ctx != 0 && (p = ctx->inst) != 0) {
        inst = p;
        msg.type = 10;
        self = inst->self;
        msg.buf = inst->pull[3].buf;
        if (io_write(inst->io, &msg, 0) != 1) {
            BssPbap_SendGCFResp2(self, inst->pull[3].resp, s_result, s_errorDefault);
            inst->pull[3].resp = 0;
        }
        internStarRec_PAL_free(inst->pull[3].buf);
        inst->pull[3].buf = 0;
        inst->pull[3].len = 0;
    }
}
