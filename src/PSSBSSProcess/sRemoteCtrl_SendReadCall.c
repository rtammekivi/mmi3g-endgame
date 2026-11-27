/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GCFStruct {
    long type;
    int pad4;
    int seq;
    void *src;
    void *dst;
};

struct MsgQueueStatus {
    int count;
    int pad4;
    int pad8;
};

struct GcfSrv {
    void *owner;
    char pad4[0x24 - 4];
    const char *addr;
    int pad28;
    const char *dstAddr;
    char pad30[0xac - 0x30];
    int handle;
    char padb0[0xb8 - 0xb0];
    const char *codec;
    char padbc[0xc8 - 0xbc];
    int seq;
    void *mq;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendGCFStruct2Router(void *owner, struct GCFStruct *gcf) __asm__("FUN_08048134");
int GCFStruct_Init(struct GCFStruct **gcf) __asm__("FUN_08046fd0");
int GCFStruct_AddGCFAddr(void **field, const char *addr) __asm__("FUN_08048e00");
int GCFStruct_AppendIntFV(struct GCFStruct *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendIdentFV(struct GCFStruct *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_FreeGCFStruct(struct GCFStruct *gcf) __asm__("FUN_08047c2c");
int MsgQueue_GetStatus(void *mq, struct MsgQueueStatus *st) __asm__("FUN_08048428");
int sRemoteCtrl_SendReadCall(void *handle) __asm__("FUN_080fe5c8");

extern const char str_handle[] __asm__("s_082ed0dc");
extern const char str_codec[] __asm__("s_082ed120");
extern const char msg_srcGetStatus[] __asm__("s_082ed02c");
extern const char msg_srcInit[] __asm__("s_082ed068");
extern const char msg_srcAddAddr[] __asm__("s_082ed0a0");
extern const char msg_srcAppendInt[] __asm__("s_082ed0e4");
extern const char msg_srcAppendCodec[] __asm__("s_082ed128");
extern const char msg_srcSend[] __asm__("s_082ed16c");

int sRemoteCtrl_SendReadCall(void *handle)
{
    int failed = 0;
    struct GcfSrv *c = 0;
    struct GCFStruct *gcf = 0;
    struct MsgQueueStatus st;

    if (handle == 0) {
        failed = 1;
    } else {
        c = handle;
        if (MsgQueue_GetStatus(c->mq, &st) != 0) {
            failed = 1;
            CDispatcher_SendError2Router(c->owner, msg_srcGetStatus);
        }
        if (GCFStruct_Init(&gcf) != 0) {
            CDispatcher_SendError2Router(c->owner, msg_srcInit);
            failed = 1;
        } else if (GCFStruct_AddGCFAddr(&gcf->dst, c->dstAddr) != 0 || GCFStruct_AddGCFAddr(&gcf->src, c->addr) != 0) {
            CDispatcher_SendError2Router(c->owner, msg_srcAddAddr);
            failed = 1;
        } else {
            gcf->seq = c->seq++;
            gcf->type = 1;
            if (GCFStruct_AppendIntFV(gcf, str_handle, c->handle) != 0) {
                CDispatcher_SendError2Router(c->owner, msg_srcAppendInt);
                failed = 1;
            } else if (GCFStruct_AppendIdentFV(gcf, str_codec, c->codec) != 0) {
                CDispatcher_SendError2Router(c->owner, msg_srcAppendCodec);
                failed = 1;
            } else if (CDispatcher_SendGCFStruct2Router(c->owner, gcf) != 0) {
                CDispatcher_SendError2Router(c->owner, msg_srcSend);
                failed = 1;
            }
        }
        if (failed != 0 && gcf != 0)
            GCFStruct_FreeGCFStruct(gcf);
    }
    return failed;
}
