/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssMsg {
    void (*fn)(void *arg);
    void *arg;
};

struct BssSppcrdReject {
    void *resp;
    unsigned int len;
    char *buf;
};

struct BssSppcrdInst {
    struct BssSppcrd *self;
    int id;
    int used;
    int f0c;
    void *io;
    char pad14[0x78 - 0x14];
    struct BssSppcrdReject rej;
    char pad84[0x88 - 0x84];
    struct BssMsg msg;
    char pad90[0x128 - 0x90];
};

struct BssSppcrd {
    void *owner;
    int pad[2];
    int count;
    int pad10[2];
    struct BssSppcrdInst *insts;
};

extern const char msg_invalid[] __asm__("s_08375b68");
extern const char msg_type[] __asm__("s_08375b9c");
extern const char s_address[] __asm__("s_08375bd4");
extern const char msg_getAddress[] __asm__("s_08375bdc");
extern const char msg_respHeader[] __asm__("s_08375c24");
extern const char msg_calloc[] __asm__("s_08375c6c");
extern const char msg_queue[] __asm__("s_08375cb8");
extern const char msg_noFree[] __asm__("s_08375cf4");
extern const char s_result[] __asm__("s_08375d38");
extern const char s_errorNoFree[] __asm__("s_08375b04");
extern const char msg_send[] __asm__("s_08375d40");

int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int BSS_SendMsg(struct BssMsg *msg) __asm__("FUN_081a8dfc");
int BssSppcrd_SendGCFResp(struct BssSppcrd *self, void *gcf, const char *ident, const char *value) __asm__("FUN_081c0cdc");
void BssSppcrd_WT_CB_Reject(void *arg) __asm__("FUN_081c2cb4");

int BssSppcrd_GCF_CB_Reject(struct BssSppcrd *p, int *req) __asm__("FUN_081c12ac");

int BssSppcrd_GCF_CB_Reject(struct BssSppcrd *p, int *req)
{
    int ret = 0;
    const char *address = 0;
    struct BssSppcrd *self = 0;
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
    } else if (GCFStruct_GetString(req, s_address, &address) != 0) {
        CDispatcher_SendError2Router(self->owner, msg_getAddress);
        ret = 1;
    }
    if (ret == 0) {
        for (h = 0; self->count > h + 1 && self->insts[h].used != 0; h++)
            ;
        h++;
        if (self->insts[h - 1].used == 0) {
            self->insts[h - 1].used = 1;
            if (GCFStruct_CreateRespHeader(req, &self->insts[h - 1].rej.resp) != 0) {
                CDispatcher_SendError2Router(self->owner, msg_respHeader);
                ret = 1;
            } else {
                struct BssMsg *msg = &self->insts[h - 1].msg;
                struct BssSppcrdReject *r = &self->insts[h - 1].rej;

                r->len = StarRec_PAL_strlen(address);
                r->buf = internStarRec_PAL_calloc(r->len + 1, 1);
                if (r->buf == 0) {
                    CDispatcher_SendError2Router(self->owner, msg_calloc);
                    r->len = 0;
                    ret = 1;
                } else {
                    StarRec_PAL_strncpy(r->buf, address, r->len);
                    msg->fn = BssSppcrd_WT_CB_Reject;
                    msg->arg = &self->insts[h - 1];
                    if (BSS_SendMsg(msg) == 0) {
                        CDispatcher_SendError2Router(self->owner, msg_queue);
                        internStarRec_PAL_free(r->buf);
                        r->buf = 0;
                        r->len = 0;
                        ret = 1;
                    }
                }
            }
            if (ret != 0) {
                GCFStruct_FreeGCFStruct(self->insts[h - 1].rej.resp);
                self->insts[h - 1].rej.resp = 0;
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
                if (BssSppcrd_SendGCFResp(self, resp, s_result, s_errorNoFree) != 0) {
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
