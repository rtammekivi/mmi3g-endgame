/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GCFStruct {
    int type;
    int pad4;
    int seq;
    void *f0c;
    void *f10;
};

struct GcfSrv {
    void *owner;
    char pad4[0x24 - 4];
    const char *name;
    const char *addr;
    char pad2c[0xac - 0x2c];
    int handle;
    char padB0[0xb4 - 0xb0];
    void *codecMgr;
    const char *codec;
    char padBc[0xd8 - 0xbc];
    void *writeMutex;
    int seq;
    char timer[0x5a4 - 0xe0];
    int pending;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendGCFStruct2Router(void *owner, struct GCFStruct *gcf) __asm__("FUN_08048134");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFStruct_Init(struct GCFStruct **gcf) __asm__("FUN_08046fd0");
int GCFStruct_AddGCFAddr(void **field, const char *addr) __asm__("FUN_08048e00");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *fmt, ...) __asm__("FUN_08047b84");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int StarRec_StrCodecMgrEncode(void *mgr, const char *codec, const void *data, int len, char *out, int *outLen) __asm__("FUN_08049244");
int Timer_Running(void *timer) __asm__("FUN_08104e80");
int Timer_Start(void *timer, unsigned short ms) __asm__("FUN_08104e08");
unsigned int sRemoteCtrl_ReadMsgs(struct GcfSrv *s, char *buf) __asm__("FUN_080fef88");
int sRemoteCtrl_SendWriteCall(struct GcfSrv *c) __asm__("FUN_080ff074");

extern const char str_handle[] __asm__("s_082ed0dc");
extern const char str_codec[] __asm__("s_082ed120");
extern const char str_error[] __asm__("s_082ede08");
extern const char str_writeErrorNone[] __asm__("s_082ede10");
extern const char str_data[] __asm__("s_082edfb4");
extern const char msg_swMutexWait[] __asm__("s_082edd10");
extern const char msg_swTimeout[] __asm__("s_082edd50");
extern const char msg_swInit[] __asm__("s_082edd94");
extern const char msg_swAddAddr[] __asm__("s_082eddcc");
extern const char msg_swAppendError[] __asm__("s_082ede24");
extern const char msg_swSend[] __asm__("s_082ede68");
extern const char msg_swCalloc[] __asm__("s_082edeb0");
extern const char msg_swEncode[] __asm__("s_082edeec");
extern const char msg_swAppendInt[] __asm__("s_082edf30");
extern const char msg_swAppendCodec[] __asm__("s_082edf70");
extern const char msg_swAppendData[] __asm__("s_082edfbc");
extern const char msg_swMutexSignal[] __asm__("s_082ee000");

int sRemoteCtrl_SendWriteCall(struct GcfSrv *c)
{
    int ret = 1;
    int failed = 0;
    int outLen = 0;
    char *out = 0;
    struct GCFStruct *gcf = 0;
    unsigned int n;
    int rc;
    char buf[0x294];
    char tmp[256];

    if (c == 0)
        return 0;
    if (StarRec_PAL_MutexWait(c->writeMutex) != 0) {
        CDispatcher_SendError2Router(c->owner, msg_swMutexWait);
        failed = 1;
    } else {
        if (c->pending != 0) {
            if (Timer_Running(c->timer) == 0) {
                StarRec_PAL_sprintf(tmp, msg_swTimeout, c->seq);
                CDispatcher_SendError2Router(c->owner, tmp);
                if (GCFStruct_Init(&gcf) != 0) {
                    CDispatcher_SendError2Router(c->owner, msg_swInit);
                    failed = 1;
                } else if (GCFStruct_AddGCFAddr(&gcf->f0c, c->addr) != 0) {
                    CDispatcher_SendError2Router(c->owner, msg_swAddAddr);
                    failed = 1;
                } else if (GCFStruct_AddGCFAddr(&gcf->f10, c->name) != 0) {
                    CDispatcher_SendError2Router(c->owner, msg_swAddAddr);
                    failed = 1;
                } else if (GCFStruct_AppendIdentFV(gcf, str_error, str_writeErrorNone) != 0) {
                    CDispatcher_SendError2Router(c->owner, msg_swAppendError);
                    failed = 1;
                } else {
                    gcf->type = 2;
                    gcf->seq = c->seq;
                    if (CDispatcher_SendGCFStruct2Router(c->owner, gcf) != 0) {
                        CDispatcher_SendError2Router(c->owner, msg_swSend);
                        failed = 1;
                    }
                }
            }
        } else {
            n = sRemoteCtrl_ReadMsgs(c, buf);
            if (n != 0) {
                c->pending = 1;
                if (StarRec_StrCodecMgrEncode(c->codecMgr, c->codec, buf, n, out, &outLen) != 0) {
                    CDispatcher_SendError2Router(c->owner, msg_swEncode);
                    failed = 1;
                } else {
                    out = internStarRec_PAL_calloc(outLen, 1);
                    if (out == 0) {
                        CDispatcher_SendError2Router(c->owner, msg_swCalloc);
                        failed = 1;
                    } else if (StarRec_StrCodecMgrEncode(c->codecMgr, c->codec, buf, n, out, &outLen) != 0) {
                        CDispatcher_SendError2Router(c->owner, msg_swEncode);
                        failed = 1;
                    } else if (GCFStruct_Init(&gcf) != 0) {
                        CDispatcher_SendError2Router(c->owner, msg_swInit);
                        failed = 1;
                    } else if (GCFStruct_AddGCFAddr(&gcf->f10, c->addr) != 0
                               || GCFStruct_AddGCFAddr(&gcf->f0c, c->name) != 0) {
                        CDispatcher_SendError2Router(c->owner, msg_swAddAddr);
                        failed = 1;
                    } else if (GCFStruct_AppendIntFV(gcf, str_handle, c->handle) != 0) {
                        CDispatcher_SendError2Router(c->owner, msg_swAppendInt);
                        failed = 1;
                    } else if (GCFStruct_AppendIdentFV(gcf, str_codec, c->codec) != 0) {
                        if (c != 0)
                            CDispatcher_SendError2Router(c->owner, msg_swAppendCodec);
                        failed = 1;
                    } else if ((rc = GCFStruct_AppendStringFV(gcf, str_data, out)) != 0) {
                        if (c != 0)
                            CDispatcher_SendError2Router(c->owner, msg_swAppendData);
                        failed = 1;
                    } else {
                        gcf->type = 1;
                        c->seq++;
                        gcf->seq = c->seq;
                        if (CDispatcher_SendGCFStruct2Router(c->owner, gcf) != 0) {
                            c->pending = rc;
                            CDispatcher_SendError2Router(c->owner, msg_swSend);
                            failed = 1;
                        } else {
                            Timer_Start(c->timer, 3000);
                        }
                    }
                }
            }
        }
        if (StarRec_PAL_MutexSignal(c->writeMutex) != 0) {
            if (c != 0)
                CDispatcher_SendError2Router(c->owner, msg_swMutexSignal);
            failed = 1;
        }
    }
    if (failed != 0) {
        ret = 0;
        if (gcf != 0)
            GCFStruct_FreeGCFStruct(gcf);
    }
    if (out != 0)
        internStarRec_PAL_free(out);
    return ret;
}
