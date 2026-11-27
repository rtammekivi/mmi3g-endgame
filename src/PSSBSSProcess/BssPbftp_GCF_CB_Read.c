/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssMsg {
    void (*fn)(void *arg);
    void *arg;
};

struct BssPbftpRead {
    void *resp;
    void *f04;
    void *f08;
    char *buf;
};

struct BssPbftpInst {
    struct BssPbftp *self;
    int id;
    int f08;
    int connected;
    void *io;
    char pad14[0xa8 - 0x14];
    struct BssPbftpRead read;
    struct BssMsg msg;
    char padc0[0xb38 - 0xc0];
};

struct BssPbftp {
    void *owner;
    int pad[2];
    int count;
    int pad10[1];
    struct BssPbftpInst *insts;
};

extern const char msg_invalid[] __asm__("s_083741b4");
extern const char msg_type[] __asm__("s_083741e0");
extern const char s_handle[] __asm__("s_0837379c");
extern const char msg_getHandle[] __asm__("s_08374210");
extern const char s_codec[] __asm__("s_08374250");
extern const char msg_getCodec[] __asm__("s_08374258");
extern const char msg_range[] __asm__("s_08374298");
extern const char msg_multiple[] __asm__("s_083742c8");
extern const char msg_notOpened[] __asm__("s_083742f0");
extern const char msg_notConnected[] __asm__("s_08374320");
extern const char msg_respHeader[] __asm__("s_08374354");
extern const char msg_calloc[] __asm__("s_08374394");
extern const char msg_queue[] __asm__("s_083743d4");

int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int BSS_SendMsg(struct BssMsg *msg) __asm__("FUN_081a8dfc");
void BssPbftp_WT_CB_Read(void *arg) __asm__("FUN_081c0114");

int BssPbftp_GCF_CB_Read(struct BssPbftp *p, int *req) __asm__("FUN_081bf9e8");

int BssPbftp_GCF_CB_Read(struct BssPbftp *p, int *req)
{
    int ret = 0;
    int *handle = 0;
    const char *codec = 0;
    struct BssPbftp *self = 0;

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
    } else if (GCFStruct_GetIdentifier(req, s_codec, &codec) != 0) {
        CDispatcher_SendError2Router(self->owner, msg_getCodec);
        ret = 1;
    } else if (*handle < 1 || *handle > self->count) {
        CDispatcher_SendError2Router(self->owner, msg_range);
        ret = 1;
    } else if (self->insts[*handle - 1].read.resp != 0) {
        CDispatcher_SendError2Router(self->owner, msg_multiple);
        ret = 1;
    } else if (self->insts[*handle - 1].io == 0) {
        CDispatcher_SendError2Router(self->owner, msg_notOpened);
        ret = 1;
    } else if (self->insts[*handle - 1].connected == 0) {
        CDispatcher_SendError2Router(self->owner, msg_notConnected);
        ret = 1;
    }
    if (ret == 0) {
        if (GCFStruct_CreateRespHeader(req, &self->insts[*handle - 1].read.resp) != 0) {
            CDispatcher_SendError2Router(self->owner, msg_respHeader);
            ret = 1;
        } else {
            struct BssMsg *msg = &self->insts[*handle - 1].msg;
            struct BssPbftpRead *r = &self->insts[*handle - 1].read;

            r->buf = internStarRec_PAL_calloc(StarRec_PAL_strlen(codec) + 1, 1);
            if (r->buf == 0) {
                CDispatcher_SendError2Router(self->owner, msg_calloc);
                ret = 1;
            } else {
                StarRec_PAL_strcpy(r->buf, codec);
                msg->fn = BssPbftp_WT_CB_Read;
                msg->arg = &self->insts[*handle - 1];
                if (BSS_SendMsg(msg) == 0) {
                    CDispatcher_SendError2Router(self->owner, msg_queue);
                    internStarRec_PAL_free(r->buf);
                    r->buf = 0;
                    ret = 1;
                }
            }
            if (ret != 0) {
                GCFStruct_FreeGCFStruct(self->insts[*handle - 1].read.resp);
                self->insts[*handle - 1].read.resp = 0;
            }
        }
    }
    return ret;
}
