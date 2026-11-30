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

struct BssModeParams {
    int f00;
    int mode;
};

struct BssSppcrdInst {
    struct BssSppcrd *self;
    int id;
    int f08;
    int f0c;
    void *io;
    char pad14[0x48 - 0x14];
    struct BssSppcrdConn conn;
    char pad54[0x108 - 0x54];
    struct BssSppcrdConn mode;
    char pad114[0x118 - 0x114];
    struct BssMsg modeMsg;
    char pad120[0x128 - 0x120];
};

struct BssSppcrd {
    int owner;
    int pad[2];
    int count;
    int pad10[2];
    struct BssSppcrdInst *insts;
};

extern const char msg_invalid[] __asm__("s_08375f50");
extern const char msg_type[] __asm__("s_08375f84");
extern const char s_handle[] __asm__("s_08375dec");
extern const char msg_getHandle[] __asm__("s_08375fbc");
extern const char msg_range[] __asm__("s_0837604c");
extern const char msg_multiple[] __asm__("s_08376084");
extern const char msg_notOpened[] __asm__("s_083760b4");
extern const char s_mode[] __asm__("s_08376fb8");
extern const char msg_getMode[] __asm__("s_08376fc0");
extern const char msg_respHeader[] __asm__("s_083760ec");
extern const char msg_calloc[] __asm__("s_08376134");
extern const char s_bthsChangeMode[] __asm__("s_083756f8");
extern const char s_bthsActive[] __asm__("s_0837700c");
extern const char s_bthsSniff[] __asm__("s_08377024");
extern const char s_bthsPark[] __asm__("s_08377038");
extern const char s_bthsHold[] __asm__("s_0837704c");
extern const char msg_notImplemented[] __asm__("s_08377060");
extern const char s_sppActive[] __asm__("s_083770a0");
extern const char s_sppSniff[] __asm__("s_083770b8");
extern const char s_sppPark[] __asm__("s_083770d0");
extern const char s_sppHold[] __asm__("s_083770e8");
extern const char msg_wrongValue[] __asm__("s_08377100");
extern const char msg_queue[] __asm__("s_08376180");

int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int CDispatcher_SendError2Router(int owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int BSS_SendMsg(struct BssMsg *msg) __asm__("FUN_081a8dfc");
void BssBths_WT_CB_ChangeMode(void *arg) __asm__("FUN_081c4574");
void BssSppcrd_WT_CB_ChangeMode(void *arg) __asm__("FUN_081c341c");
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n) __asm__("FUN_08046da0");

int BssSppcrd_GCF_CB_ChangeMode(struct BssSppcrd *p, struct BssReq *req) __asm__("FUN_081c267c");

int BssSppcrd_GCF_CB_ChangeMode(struct BssSppcrd *p, struct BssReq *req)
{
    int ret = 0;
    int *handle = 0;
    const char *mode = 0;
    struct BssSppcrd *self = 0;    if (p == 0)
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
    } else if (*handle < 1 || *handle > self->count) {
        CDispatcher_SendError2Router(self->owner, msg_range);
        ret = 1;
    } else if (self->insts[*handle - 1].mode.resp != 0) {
        CDispatcher_SendError2Router(self->owner, msg_multiple);
        ret = 1;
    } else if (self->insts[*handle - 1].io == 0) {
        CDispatcher_SendError2Router(self->owner, msg_notOpened);
        ret = 1;
    } else if (GCFStruct_GetIdentifier(req, s_mode, &mode) != 0) {
        CDispatcher_SendError2Router(self->owner, msg_getMode);
        ret = 1;
    }
    if (ret == 0) {
        if (GCFStruct_CreateRespHeader(req, &self->insts[*handle - 1].mode.resp) != 0) {
            CDispatcher_SendError2Router(self->owner, msg_respHeader);
            ret = 1;
        } else {
            struct BssSppcrdConn *c;
            struct BssMsg *msg = &self->insts[*handle - 1].modeMsg;
            struct BssModeParams *mp;

            c = &self->insts[*handle - 1].mode;
            c->len = 28;
            c->buf = internStarRec_PAL_calloc(c->len + 1, 1);
            mp = (struct BssModeParams *)c->buf;
            if (c->buf == 0) {
                CDispatcher_SendError2Router(self->owner, msg_calloc);
                c->len = 0;
                ret = 1;
            } else {
                if (StarRec_PAL_strncmp(s_bthsChangeMode, req->hdr->name, StarRec_PAL_strlen(s_bthsChangeMode)) == 0) {
                    msg->fn = BssBths_WT_CB_ChangeMode;
                    if (StarRec_PAL_strncmp(s_bthsActive, mode, StarRec_PAL_strlen(s_bthsActive)) == 0)
                        mp->mode = 0;
                    else if (StarRec_PAL_strncmp(s_bthsSniff, mode, StarRec_PAL_strlen(s_bthsSniff)) == 0)
                        mp->mode = 1;
                    else if (StarRec_PAL_strncmp(s_bthsPark, mode, StarRec_PAL_strlen(s_bthsPark)) == 0) {
                        mp->mode = 2;
                        CDispatcher_SendError2Router(self->owner, msg_notImplemented);
                    } else if (StarRec_PAL_strncmp(s_bthsHold, mode, StarRec_PAL_strlen(s_bthsHold)) == 0) {
                        mp->mode = 3;
                        CDispatcher_SendError2Router(self->owner, msg_notImplemented);
                    } else {
                        ret = 1;
                        CDispatcher_SendError2Router(self->owner, msg_wrongValue);
                    }
                } else {
                    msg->fn = BssSppcrd_WT_CB_ChangeMode;
                    if (StarRec_PAL_strncmp(s_sppActive, mode, StarRec_PAL_strlen(s_sppActive)) == 0)
                        mp->mode = 0;
                    else if (StarRec_PAL_strncmp(s_sppSniff, mode, StarRec_PAL_strlen(s_sppSniff)) == 0)
                        mp->mode = 1;
                    else if (StarRec_PAL_strncmp(s_sppPark, mode, StarRec_PAL_strlen(s_sppPark)) == 0) {
                        mp->mode = 2;
                        CDispatcher_SendError2Router(self->owner, msg_notImplemented);
                    } else if (StarRec_PAL_strncmp(s_sppHold, mode, StarRec_PAL_strlen(s_sppHold)) == 0) {
                        mp->mode = 3;
                        CDispatcher_SendError2Router(self->owner, msg_notImplemented);
                    } else {
                        ret = 1;
                        CDispatcher_SendError2Router(self->owner, msg_wrongValue);
                    }
                }
                msg->arg = &self->insts[*handle - 1];
                if (BSS_SendMsg(msg) == 0) {
                    CDispatcher_SendError2Router(self->owner, msg_queue);
                    internStarRec_PAL_free(c->buf);
                    c->buf = 0;
                    c->len = 0;
                    ret = 1;                }
            }
            if (ret != 0) {
                GCFStruct_FreeGCFStruct(self->insts[*handle - 1].mode.resp);
                self->insts[*handle - 1].conn.resp = 0;
            }
        }
    }
    return ret;
}
