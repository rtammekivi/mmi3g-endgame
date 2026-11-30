/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssMsg {
    void (*fn)(void *arg);
    void *arg;
};

struct BssPbapAuth {
    void *resp;
    unsigned int len;
    char *buf;
    char pad0c[0x2c - 0xc];
    char *pin;
    char *userid;
    struct BssMsg msg;
};

struct BssPbapInst {
    struct BssPbap *self;
    int id;
    int f08;
    int connected;
    void *io;
    char pad14[0x270 - 0x14];
    struct BssPbapAuth auth;
    char pad2ac[0xd24 - 0x2ac];
};

struct BssPbap {
    void *owner;
    int pad[2];
    int count;
    int pad10[1];
    struct BssPbapInst *insts;
};

extern const char msg_invalid[] __asm__("s_08372008");
extern const char msg_type[] __asm__("s_0837203c");
extern const char s_handle[] __asm__("s_0837161c");
extern const char msg_getHandle[] __asm__("s_08372074");
extern const char s_pin[] __asm__("d_083720b9+3");
extern const char msg_getPin[] __asm__("s_083720c0");
extern const char s_userid[] __asm__("s_08372104");
extern const char msg_getUserid[] __asm__("s_0837210c");
extern const char msg_range[] __asm__("s_08372150");
extern const char msg_multiple[] __asm__("s_08372188");
extern const char msg_notOpened[] __asm__("s_083721b8");
extern const char msg_respHeader[] __asm__("s_083721f0");
extern const char msg_calloc[] __asm__("s_08372238");
extern const char msg_queue[] __asm__("s_08372278");

int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int BSS_SendMsg(struct BssMsg *msg) __asm__("FUN_081a8dfc");
void BssPbap_WT_CB_Authenticate(void *arg) __asm__("FUN_081bd684");

int BssPbap_GCF_CB_Authenticate(struct BssPbap *p, int *req) __asm__("FUN_081bca1c");

int BssPbap_GCF_CB_Authenticate(struct BssPbap *p, int *req)
{
    int ret = 0;
    int *handle = 0;
    const char *pin = 0;
    const char *userid = 0;
    struct BssPbap *self = 0;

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
    } else if (GCFStruct_GetString(req, s_pin, &pin) != 0) {
        CDispatcher_SendError2Router(self->owner, msg_getPin);
        ret = 1;
    } else if (GCFStruct_GetString(req, s_userid, &userid) != 0) {
        CDispatcher_SendError2Router(self->owner, msg_getUserid);
        ret = 1;
    } else if (*handle < 1 || *handle > self->count) {
        CDispatcher_SendError2Router(self->owner, msg_range);
        ret = 1;
    } else if (self->insts[*handle - 1].auth.resp != 0) {
        CDispatcher_SendError2Router(self->owner, msg_multiple);
        ret = 1;
    } else if (self->insts[*handle - 1].io == 0) {
        CDispatcher_SendError2Router(self->owner, msg_notOpened);
        ret = 1;
    }
    if (ret == 0) {
        if (GCFStruct_CreateRespHeader(req, &self->insts[*handle - 1].auth.resp) != 0) {
            CDispatcher_SendError2Router(self->owner, msg_respHeader);
            ret = 1;
        } else {
            struct BssMsg *msg = &self->insts[*handle - 1].auth.msg;
            struct BssPbapAuth *a = &self->insts[*handle - 1].auth;

            a->pin = internStarRec_PAL_calloc(StarRec_PAL_strlen(pin) + 1, 1);
            a->userid = internStarRec_PAL_calloc(StarRec_PAL_strlen(userid) + 1, 1);
            if (a->pin == 0 || a->userid == 0) {
                CDispatcher_SendError2Router(self->owner, msg_calloc);
                ret = 1;
                if (a->pin != 0) {
                    internStarRec_PAL_free(a->pin);
                    a->pin = 0;
                }
                if (a->userid != 0) {
                    internStarRec_PAL_free(a->userid);
                    a->userid = 0;
                }
            } else {
                StarRec_PAL_strcpy(a->pin, pin);
                StarRec_PAL_strcpy(a->userid, userid);
                msg->fn = BssPbap_WT_CB_Authenticate;
                msg->arg = &self->insts[*handle - 1];
                if (BSS_SendMsg(msg) == 0) {
                    CDispatcher_SendError2Router(self->owner, msg_queue);
                    internStarRec_PAL_free(a->buf);
                    a->buf = 0;
                    a->len = 0;
                    ret = 1;
                }
            }
            if (ret != 0) {
                GCFStruct_FreeGCFStruct(self->insts[*handle - 1].auth.resp);
                self->insts[*handle - 1].auth.resp = 0;
            }
        }
    }
    return ret;
}
