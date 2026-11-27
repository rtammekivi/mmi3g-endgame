/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GCFStruct {
    int type;
    int pad4;
    int seq;
    void *src;
    void *dst;
};

struct sPhoneChan {
    int handle;
    char *data;
    int len;
    int pos;
    int callId;
    int pending;
};

struct sPhone {
    void *owner;
    char pad04[0x1c - 0x04];
    const char *addr;
    struct sPhoneChan chan[8];
    int closing;
    char pade4[0xc50 - 0xe4];
    void *mutex;
    char padc54[0xc70 - 0xc54];
    void *callMgr;
    char padc74[0xedc - 0xc74];
    const char *codec;
    char padee0[0xeec - 0xee0];
    const char *dstAddr;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
int GCFStruct_Init(struct GCFStruct **gcf) __asm__("FUN_08046fd0");
int GCFStruct_AddGCFAddr(void **field, const char *addr) __asm__("FUN_08048e00");
int SysCallMgr_GetNextCallId(void *mgr, int *id) __asm__("FUN_08046fb4");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08048e38");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int sPhone_ReadFunc(void *handle, void *buf, int size, int idx) __asm__("FUN_081212d4");

extern const char msg_rdInvalid[] __asm__("s_08318420");
extern const char msg_rdMutexWait[] __asm__("s_08318448");
extern const char msg_rdInit[] __asm__("s_0831847c");
extern const char msg_rdAddAddr[] __asm__("s_083184a8");
extern const char msg_rdCallId[] __asm__("s_083184dc");
extern const char id_handle[] __asm__("s_08318514");
extern const char msg_rdHandle[] __asm__("s_0831851c");
extern const char id_codec[] __asm__("s_08318550");
extern const char msg_rdCodec[] __asm__("s_08318558");
extern const char msg_rdSend[] __asm__("s_08318594");
extern const char msg_rdCopy[] __asm__("s_083185d4");
extern const char msg_rdMutexSignal[] __asm__("s_08318600");

int sPhone_ReadFunc(void *handle, void *buf, int size, int idx)
{
    int ret = 0;
    struct GCFStruct *gcf = 0;
    struct sPhone *p;
    struct sPhoneChan *c;
    char *data;

    if (handle == 0)
        ret = -1;
    else {
        p = handle;
        c = &p->chan[idx];
        if (buf == 0) {
            CDispatcher_SendError2Router(p->owner, msg_rdInvalid);
            ret = -1;
        } else if (p->closing != 0)
            ret = -1;
        else if (StarRec_PAL_MutexWait(p->mutex) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_rdMutexWait);
            ret = -1;
        } else {
            data = c->data;
            if (data == 0) {
                if (c->pending == 0) {
                    if (GCFStruct_Init(&gcf) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_rdInit);
                        ret = -1;
                    } else if (GCFStruct_AddGCFAddr(&gcf->dst, p->addr) != 0
                               || GCFStruct_AddGCFAddr(&gcf->src, p->dstAddr) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_rdAddAddr);
                        ret = -1;
                    } else if (SysCallMgr_GetNextCallId(p->callMgr, &gcf->seq) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_rdCallId);
                        ret = -1;
                    } else {
                        gcf->type = 1;
                        c->callId = gcf->seq;
                        if (GCFStruct_AppendIntFV(gcf, id_handle, p->chan[idx].handle) != 0) {
                            CDispatcher_SendError2Router(p->owner, msg_rdHandle);
                            ret = -1;
                        } else if (GCFStruct_AppendIdentFV(gcf, id_codec, p->codec) != 0) {
                            CDispatcher_SendError2Router(p->owner, msg_rdCodec);
                            ret = -1;
                        } else if (CDispatcher_SendGCFStruct2Router(p->owner, gcf) != 0) {
                            ret = -1;
                            CDispatcher_SendError2Router(p->owner, msg_rdSend);
                            c->callId = 0;
                        } else
                            c->pending = 1;
                    }
                }
                size = 0;
                if (ret < 0 && gcf != 0)
                    GCFStruct_FreeGCFStruct(gcf);
            } else {
                if (c->pos + size > c->len)
                    size = c->len - c->pos;
                if (StarRec_PAL_memcpy(buf, data + c->pos, size) == 0) {
                    ret = -1;
                    CDispatcher_SendError2Router(p->owner, msg_rdCopy);
                } else {
                    c->pos += size;
                    if (c->pos == c->len) {
                        internStarRec_PAL_free(c->data);
                        c->data = 0;
                        c->len = 0;
                        c->pos = 0;
                        c->callId = 0;
                        c->pending = 0;
                    }
                }
            }
            if (ret == 0)
                ret = size;
            if (StarRec_PAL_MutexSignal(p->mutex) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_rdMutexSignal);
                ret = -1;
            }
        }
    }
    return ret;
}
