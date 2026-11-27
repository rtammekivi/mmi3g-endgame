/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssMsg {
    void (*fn)(void *arg);
    void *arg;
};

struct BssIrmcDisc {
    void *resp;
    unsigned int len;
    char *buf;
};

struct BssIrmcInst {
    struct BssIrmc *self;
    int id;
    int f08;
    int f0c;
    void *io;
    char pad14[0x60 - 0x14];
    struct BssIrmcDisc disc;
    char pad6c[0x70 - 0x6c];
    struct BssMsg msg;
    char pad78[0xb38 - 0x78];
};

struct BssIrmc {
    void *owner;
    int pad[2];
    int count;
    int pad10[1];
    struct BssIrmcInst *insts;
};

extern const char msg_invalid[] __asm__("s_0836f9bc");
extern const char msg_type[] __asm__("s_0836f9ec");
extern const char s_handle[] __asm__("s_0836f644");
extern const char msg_getHandle[] __asm__("s_0836fa20");
extern const char s_address[] __asm__("s_0836f82c");
extern const char msg_getAddress[] __asm__("s_0836fa64");
extern const char msg_range[] __asm__("s_0836faa8");
extern const char msg_multiple[] __asm__("s_0836fadc");
extern const char msg_notOpened[] __asm__("s_0836fb0c");
extern const char msg_respHeader[] __asm__("s_0836fb40");
extern const char msg_calloc[] __asm__("s_0836fb84");
extern const char msg_queue[] __asm__("s_0836fbcc");

int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int BSS_SendMsg(struct BssMsg *msg) __asm__("FUN_081a8dfc");
void BssIrmc_WT_CB_Disconnect(void *arg) __asm__("FUN_081baa84");

int BssIrmc_GCF_CB_Disconnect(struct BssIrmc *p, int *req) __asm__("FUN_081ba044");

int BssIrmc_GCF_CB_Disconnect(struct BssIrmc *p, int *req)
{
    int ret = 0;
    int *handle = 0;
    const char *address = 0;
    struct BssIrmc *self = 0;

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
    } else if (GCFStruct_GetString(req, s_address, &address) != 0) {
        CDispatcher_SendError2Router(self->owner, msg_getAddress);
        ret = 1;
    } else if (*handle < 1 || *handle > self->count) {
        CDispatcher_SendError2Router(self->owner, msg_range);
        ret = 1;
    } else if (self->insts[*handle - 1].disc.resp != 0) {
        CDispatcher_SendError2Router(self->owner, msg_multiple);
        ret = 1;
    } else if (self->insts[*handle - 1].io == 0) {
        CDispatcher_SendError2Router(self->owner, msg_notOpened);
        ret = 1;
    }
    if (ret == 0) {
        if (GCFStruct_CreateRespHeader(req, &self->insts[*handle - 1].disc.resp) != 0) {
            CDispatcher_SendError2Router(self->owner, msg_respHeader);
            ret = 1;
        } else {
            struct BssMsg *msg = &self->insts[*handle - 1].msg;
            struct BssIrmcDisc *c = &self->insts[*handle - 1].disc;

            c->len = StarRec_PAL_strlen(address);
            c->buf = internStarRec_PAL_calloc(c->len + 1, 1);
            if (c->buf == 0) {
                CDispatcher_SendError2Router(self->owner, msg_calloc);
                c->len = 0;
                ret = 1;
            } else {
                StarRec_PAL_strncpy(c->buf, address, c->len);
                msg->fn = BssIrmc_WT_CB_Disconnect;
                msg->arg = &self->insts[*handle - 1];
                if (BSS_SendMsg(msg) == 0) {
                    CDispatcher_SendError2Router(self->owner, msg_queue);
                    internStarRec_PAL_free(c->buf);
                    c->buf = 0;
                    c->len = 0;
                    ret = 1;
                }
            }
            if (ret != 0) {
                GCFStruct_FreeGCFStruct(self->insts[*handle - 1].disc.resp);
                self->insts[*handle - 1].disc.resp = 0;
            }
        }
    }
    return ret;
}
