/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GCFStruct {
    int type;
    int pad4;
    int seq;
    void *src;
    void *dst;
};

struct sSimService {
    void *owner;
    char pad04[0x80];
    const char *codec;
    const char *srcAddr;
};

int GCFStruct_Init(struct GCFStruct **gcf) __asm__("FUN_08046fd0");
int GCFStruct_AddGCFAddr(void **field, const char *addr) __asm__("FUN_08048e00");
int sSimService_GetNextCallId(struct sSimService *s, int *id) __asm__("FUN_08154e58");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *fmt, ...) __asm__("FUN_08047b84");
int CDispatcher_SendGCFStruct2Router(void *owner, void *resp) __asm__("FUN_08048134");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");

extern const char msg_initFailed[] __asm__("s_0834f2d8");
extern const char msg_addAddrFailed[] __asm__("s_0834f310");
extern const char msg_callIdFailed[] __asm__("s_0834f350");
extern const char id_handle[] __asm__("s_0834f394");
extern const char msg_appendIntFailed[] __asm__("s_0834f39c");
extern const char id_codec[] __asm__("s_0834f3dc");
extern const char msg_appendCodecFailed[] __asm__("s_0834f3e4");
extern const char msg_sendFailed[] __asm__("s_0834f42c");

int sSimService_SendReadCall(struct sSimService *s, int handle, const char *dst) __asm__("FUN_08156350");

int sSimService_SendReadCall(struct sSimService *s, int handle, const char *dst)
{
    int ok = 0;
    struct GCFStruct *gcf = 0;

    if (GCFStruct_Init(&gcf) != 0) {
        CDispatcher_SendError2Router(s->owner, msg_initFailed);
        ok = 1;
    } else if (GCFStruct_AddGCFAddr(&gcf->dst, dst) != 0
               || GCFStruct_AddGCFAddr(&gcf->src, s->srcAddr) != 0) {
        CDispatcher_SendError2Router(s->owner, msg_addAddrFailed);
        ok = 1;
    } else if (sSimService_GetNextCallId(s, &gcf->seq) != 0) {
        CDispatcher_SendError2Router(s->owner, msg_callIdFailed);
        ok = 1;
    } else {
        gcf->type = 1;
        if (GCFStruct_AppendIntFV(gcf, id_handle, handle) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_appendIntFailed);
            ok = 1;
        } else if (GCFStruct_AppendIdentFV(gcf, id_codec, s->codec) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_appendCodecFailed);
            ok = 1;
        } else if (CDispatcher_SendGCFStruct2Router(s->owner, gcf) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_sendFailed);
            ok = 1;
        }
    }
    if (ok != 0 && gcf != 0)
        GCFStruct_FreeGCFStruct(gcf);
    return ok;
}
