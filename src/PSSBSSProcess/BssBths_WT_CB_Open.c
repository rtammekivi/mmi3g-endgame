/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfHeader {
    char *name;
};

struct Gcf {
    int f00[4];
    struct GcfHeader *hdr;
};

struct BssBthsInst {
    struct BssBths *self;
    int id;
    int used;
    int f0c;
    void *io;
    char *name;
    struct Gcf *resp;
    char pad1c[0x128 - 0x1c];
};

struct BssBths {
    void *owner;
    int pad[5];
    struct BssBthsInst *insts;
};

struct BssBthsCtx {
    void *f00;
    struct BssBthsInst *inst;
};

struct BssBthsIoConfig {
    void (*callback)(void *);
    void *ctx;
};

extern const char s_devPath[] __asm__("s_083781b0");
extern const char s_handle[] __asm__("s_08375dec");
extern const char s_error[] __asm__("s_08375904");
extern const char s_errorDefault[] __asm__("s_0837590c");
extern const char msg_calloc[] __asm__("s_083781f8");
extern const char msg_append[] __asm__("s_08378238");
extern const char s_ok[] __asm__("s_08378270");
extern const char msg_send[] __asm__("s_08378284");
extern const char msg_send0[] __asm__("s_083781c0");

void *io_open(const char *path, void *config) __asm__("FUN_081d8018");
void BssBths_Callback(void *ctx) __asm__("FUN_081c4620");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int BssBths_SendGCFResp(struct BssBths *self, void *gcf, const char *ident, const char *value) __asm__("FUN_081c0cdc");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");

void BssBths_WT_CB_Open(struct BssBthsCtx *ctx) __asm__("FUN_081c3d8c");

void BssBths_WT_CB_Open(struct BssBthsCtx *ctx)
{
    int fail = 0;
    struct BssBthsInst *inst = ctx->inst;

    if (inst != 0) {
        struct BssBths *self = inst->self;
        int id = inst->id;
        struct BssBthsIoConfig cfg;

        cfg.callback = BssBths_Callback;
        cfg.ctx = inst;
        inst->io = io_open(s_devPath, &cfg);
        if (inst->io == 0) {
            inst->used = 0;
            if (GCFStruct_AppendIntFV(self->insts[id - 1].resp, s_handle, 0) != 0) {
                CDispatcher_SendError2Router(self->owner, msg_append);
                fail = 1;
            } else if (BssBths_SendGCFResp(self, self->insts[id - 1].resp, s_error, s_errorDefault) != 0) {
                CDispatcher_SendError2Router(self->owner, msg_send0);
                fail = 1;
            }
        } else {
            char *name = inst->resp->hdr->name;
            unsigned int len = StarRec_PAL_strlen(name);

            inst->name = internStarRec_PAL_calloc(len + 1, 1);
            if (inst->name == 0) {
                fail = 1;
                CDispatcher_SendError2Router(self->owner, msg_calloc);
            } else
                StarRec_PAL_strncpy(inst->name, name, len);
            if (GCFStruct_AppendIntFV(self->insts[id - 1].resp, s_handle, id) != 0) {
                CDispatcher_SendError2Router(self->owner, msg_append);
                fail = 1;
            } else if (BssBths_SendGCFResp(self, self->insts[id - 1].resp, s_error, s_ok) != 0) {
                CDispatcher_SendError2Router(self->owner, msg_send);
                fail = 1;
            }
        }
        if (fail)
            GCFStruct_FreeGCFStruct(self->insts[id - 1].resp);
        self->insts[id - 1].resp = 0;
    }
}
