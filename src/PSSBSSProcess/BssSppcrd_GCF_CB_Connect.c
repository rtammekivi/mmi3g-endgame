/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfHeader {
    char *name;
};

struct BssReq {
    int type;
    int pad[3];
    struct GcfHeader *hdr;
};

struct BssMsg {
    void (*fn)(void *arg);
    void *arg;
};

struct BssSppcrdConn {
    void *resp;
    unsigned int len;
    char *buf;
};

struct BssSppcrdInst {
    struct BssSppcrd *self;
    int id;
    int f08;
    int f0c;
    void *io;
    char pad14[0x48 - 0x14];
    struct BssSppcrdConn conn;
    char pad54[0x58 - 0x54];
    struct BssMsg msg;
    char pad60[0x128 - 0x60];
};

struct BssSppcrd {
    void *owner;
    int pad[2];
    int count;
    int pad10[2];
    struct BssSppcrdInst *insts;
};

extern const char msg_invalid[] __asm__("s_08375f50");
extern const char msg_type[] __asm__("s_08375f84");
extern const char s_handle[] __asm__("s_08375dec");
extern const char msg_getHandle[] __asm__("s_08375fbc");
extern const char s_address[] __asm__("s_08375bd4");
extern const char msg_getAddress[] __asm__("s_08376004");
extern const char msg_range[] __asm__("s_0837604c");
extern const char msg_multiple[] __asm__("s_08376084");
extern const char msg_notOpened[] __asm__("s_083760b4");
extern const char msg_respHeader[] __asm__("s_083760ec");
extern const char msg_calloc[] __asm__("s_08376134");
extern const char s_bthsConnect[] __asm__("s_08375584");
extern const char msg_queue[] __asm__("s_08376180");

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
void BssBths_WT_CB_Connect(void *arg) __asm__("FUN_081c3f90");
void BssSppcrd_WT_CB_Connect(void *arg) __asm__("FUN_081c2e38");
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n) __asm__("FUN_08046da0");

int BssSppcrd_GCF_CB_Connect(struct BssSppcrd *p, struct BssReq *req) __asm__("FUN_081c1664");

int BssSppcrd_GCF_CB_Connect(struct BssSppcrd *p, struct BssReq *req)
{
    int ret = 0;
    int *handle = 0;
    const char *address = 0;
    struct BssSppcrd *self = 0;

    if (p == 0)
        ret = 1;
    else if ((self = p, req == 0)) {
        CDispatcher_SendError2Router(p->owner, msg_invalid);
        ret = 1;
    } else if (req->type != 1) {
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
    } else if (self->insts[*handle - 1].conn.resp != 0) {
        CDispatcher_SendError2Router(self->owner, msg_multiple);
        ret = 1;
    } else if (self->insts[*handle - 1].io == 0) {
        CDispatcher_SendError2Router(self->owner, msg_notOpened);
        ret = 1;
    }
    if (ret == 0) {
        if (GCFStruct_CreateRespHeader(req, &self->insts[*handle - 1].conn.resp) != 0) {
            CDispatcher_SendError2Router(self->owner, msg_respHeader);
            ret = 1;
        } else {
            struct BssMsg *msg = &self->insts[*handle - 1].msg;
            struct BssSppcrdConn *c = &self->insts[*handle - 1].conn;

            c->len = StarRec_PAL_strlen(address);
            c->buf = internStarRec_PAL_calloc(c->len + 1, 1);
            if (c->buf == 0) {
                CDispatcher_SendError2Router(self->owner, msg_calloc);
                c->len = 0;
                ret = 1;
            } else {
                StarRec_PAL_strncpy(c->buf, address, c->len);
                if (StarRec_PAL_strncmp(s_bthsConnect, req->hdr->name, StarRec_PAL_strlen(s_bthsConnect)) == 0)
                    msg->fn = BssBths_WT_CB_Connect;
                else
                    msg->fn = BssSppcrd_WT_CB_Connect;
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
                GCFStruct_FreeGCFStruct(self->insts[*handle - 1].conn.resp);
                self->insts[*handle - 1].conn.resp = 0;
            }
        }
    }
    return ret;
}
