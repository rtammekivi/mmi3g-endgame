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

struct BssSniffParams {
    int f00;
    int exitPolicy;
    int sendInterval;
};

struct BssSppcrdInst {
    struct BssSppcrd *self;
    int id;
    int f08;
    int f0c;
    void *io;
    char pad14[0x48 - 0x14];
    struct BssSppcrdConn conn;
    char pad54[0xf0 - 0x54];
    struct BssSppcrdConn sniff;
    char padfc[0x100 - 0xfc];
    struct BssMsg sniffMsg;
    char pad108[0x128 - 0x108];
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
extern const char s_exitPolicy[] __asm__("s_08376e84");
extern const char s_sendInterval[] __asm__("s_08376e90");
extern const char msg_range[] __asm__("s_0837604c");
extern const char msg_multiple[] __asm__("s_08376084");
extern const char msg_notOpened[] __asm__("s_083760b4");
extern const char msg_respHeader[] __asm__("s_083760ec");
extern const char msg_calloc[] __asm__("s_08376134");
extern const char s_bthsSniff[] __asm__("s_0837564c");
extern const char s_bthsSendAudio[] __asm__("s_08376ea0");
extern const char s_bthsAudio[] __asm__("s_08376ebc");
extern const char s_bthsSend[] __asm__("s_08376ed4");
extern const char s_bthsNone[] __asm__("s_08376eec");
extern const char s_sppAudio[] __asm__("s_08376f04");
extern const char s_sppSendAudio[] __asm__("s_08376f20");
extern const char s_sppSend[] __asm__("s_08376f40");
extern const char s_sppNone[] __asm__("s_08376f58");
extern const char msg_queue[] __asm__("s_08376f70");

int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int BSS_SendMsg(struct BssMsg *msg) __asm__("FUN_081a8dfc");
void BssBths_WT_CB_SetSniffModeParams(void *arg) __asm__("FUN_081c44ac");
void BssSppcrd_WT_CB_SetSniffModeParams(void *arg) __asm__("FUN_081c3354");
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n) __asm__("FUN_08046da0");

int BssSppcrd_GCF_CB_SetSniffModeParams(struct BssSppcrd *p, struct BssReq *req) __asm__("FUN_081c2358");

int BssSppcrd_GCF_CB_SetSniffModeParams(struct BssSppcrd *p, struct BssReq *req)
{
    int ret = 0;
    int *handle;
    const char *policy;
    int *interval;
    struct BssSppcrd *self = 0;

    handle = 0;
    interval = 0;
    policy = 0;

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
    } else if (*handle < 1 || *handle > self->count) {
        CDispatcher_SendError2Router(self->owner, msg_range);
        ret = 1;
    } else if (self->insts[*handle - 1].conn.resp != 0) {
        CDispatcher_SendError2Router(self->owner, msg_multiple);
        ret = 1;
    } else if (self->insts[*handle - 1].io == 0) {
        CDispatcher_SendError2Router(self->owner, msg_notOpened);
        ret = 1;
    } else if (GCFStruct_GetIdentifier(req, s_exitPolicy, &policy) != 0) {
        CDispatcher_SendError2Router(self->owner, msg_getHandle);
        ret = 1;
    } else if (GCFStruct_GetInteger(req, s_sendInterval, &interval) != 0) {
        CDispatcher_SendError2Router(self->owner, msg_getHandle);
        ret = 1;
    }
    if (ret == 0) {
        if (GCFStruct_CreateRespHeader(req, &self->insts[*handle - 1].sniff.resp) != 0) {
            CDispatcher_SendError2Router(self->owner, msg_respHeader);
            ret = 1;
        } else {
            struct BssSppcrdConn *c;
            struct BssMsg *msg = &self->insts[*handle - 1].sniffMsg;

            c = &self->insts[*handle - 1].sniff;

            c->len = 28;
            c->buf = internStarRec_PAL_calloc(c->len + 1, 1);
            if (c->buf == 0) {
                CDispatcher_SendError2Router(self->owner, msg_calloc);
                c->len = 0;
                ret = 1;
            } else {
                struct BssSniffParams *sp;

                if (StarRec_PAL_strncmp(s_bthsSniff, req->hdr->name, StarRec_PAL_strlen(s_bthsSniff)) == 0) {
                                        sp = (struct BssSniffParams *)c->buf;
msg->fn = BssBths_WT_CB_SetSniffModeParams;
                    if (StarRec_PAL_strncmp(s_bthsSendAudio, policy, StarRec_PAL_strlen(s_bthsSendAudio)) == 0) {
                        sp->exitPolicy = 2;
                        sp->sendInterval = *interval;
                    } else if (StarRec_PAL_strncmp(s_bthsAudio, policy, StarRec_PAL_strlen(s_bthsAudio)) == 0) {
                        sp->exitPolicy = 1;
                        sp->sendInterval = *interval;
                    } else if (StarRec_PAL_strncmp(s_bthsSend, policy, StarRec_PAL_strlen(s_bthsSend)) == 0) {
                        sp->exitPolicy = 3;
                        sp->sendInterval = *interval;
                    } else if (StarRec_PAL_strncmp(s_bthsNone, policy, StarRec_PAL_strlen(s_bthsNone)) == 0) {
                        sp->exitPolicy = 0;
                        sp->sendInterval = *interval;
                    }
                } else {
                                        sp = (struct BssSniffParams *)c->buf;
msg->fn = BssSppcrd_WT_CB_SetSniffModeParams;
                    if (StarRec_PAL_strncmp(s_sppAudio, policy, StarRec_PAL_strlen(s_sppAudio)) == 0) {
                        sp->exitPolicy = 1;
                        sp->sendInterval = *interval;
                    } else if (StarRec_PAL_strncmp(s_sppSendAudio, policy, StarRec_PAL_strlen(s_sppSendAudio)) == 0) {
                        sp->exitPolicy = 2;
                        sp->sendInterval = *interval;
                    } else if (StarRec_PAL_strncmp(s_sppSend, policy, StarRec_PAL_strlen(s_sppSend)) == 0) {
                        sp->exitPolicy = 3;
                        sp->sendInterval = *interval;
                    } else if (StarRec_PAL_strncmp(s_sppNone, policy, StarRec_PAL_strlen(s_sppNone)) == 0) {
                        sp->exitPolicy = 0;
                        sp->sendInterval = *interval;
                    }
                }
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
