/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct OppObject {
    void *ring;
    char pad04[0x88 - 0x04];
    unsigned int flags;
};

struct OppQueue {
    void *list;
    int pending;
    char pad08[0x10 - 0x08];
    int remaining;
    char pad14[0x20 - 0x14];
    void *mutex;
};

struct VCard {
    void *owner;
    char pad04[0xf0 - 0x04];
    unsigned int state;
    char padf4[0xfc - 0xf4];
    struct OppQueue opp;
};

typedef int __attribute__((__may_alias__)) ia_t;
struct VCard_recvGetDataCtx {
    struct VCard *m;
    void *req;
    int pad08;
    ia_t maxLen;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int GCFStruct_AppendStringFV(void *gcf, const char *key, const char *value) __asm__("FUN_08046764");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
int StarRec_PAL_MutexWait(void *m) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *m) __asm__("FUN_08048b7c");
void StarRec_PAL_msleep(int ms) __asm__("FUN_08046b70");
int StarRec_LL_isEmpty(void *list, long *empty) __asm__("FUN_08047628");
int StarRec_LL_getLast(void *list, void *item) __asm__("FUN_080488dc");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int RingBuf_Read(void *rb, char *buf, int n) __asm__("FUN_08051adc");
int RingBuf_GetCount(void *rb, int *count) __asm__("FUN_08051b98");
int sVCard_OppObject_Trigger(struct VCard *p) __asm__("FUN_0804d3bc");
int VcardResult_toStr(int v, const char **out) __asm__("FUN_0804fdb8");
int VcardRecvMore_toStr(int v, const char **out) __asm__("FUN_0804fe7c");
int VCard_Common_SysCallResp(struct VCard *m, void *resp, const char *name, const char *value) __asm__("FUN_08050128");

extern const char str_systemError[] __asm__("s_08242a2c");
extern const char id_result[] __asm__("s_08242bac");
extern const char str_aborted[] __asm__("s_08242c04");
extern const char str_empty[] __asm__("d_08242fa8");
extern const char key_data[] __asm__("s_08243ff8");
extern const char key_more[] __asm__("s_082440b8");
extern const char msg_notOpened[] __asm__("s_08243d48");
extern const char msg_wait[] __asm__("s_08243d8c");
extern const char msg_isEmpty[] __asm__("s_08243dd8");
extern const char msg_listEmpty[] __asm__("s_08243e20");
extern const char msg_getLast[] __asm__("s_08243e58");
extern const char msg_calloc[] __asm__("s_08243ea0");
extern const char msg_read[] __asm__("s_08243ee8");
extern const char msg_getCount[] __asm__("s_08243f30");
extern const char msg_notAllowed[] __asm__("s_08243f7c");
extern const char msg_signal[] __asm__("s_08243fa8");
extern const char msg_appendData[] __asm__("s_08244000");
extern const char msg_moreString[] __asm__("s_0824405c");
extern const char msg_appendMore[] __asm__("s_082440c0");
extern const char msg_resultString[] __asm__("s_0824411c");
extern const char msg_sysCallResp[] __asm__("s_08244174");
extern const char msg_aborted[] __asm__("s_082441cc");
extern const char msg_discarded[] __asm__("s_08244218");

static inline int sVCard_Action_RecvGetData(struct VCard *vc, int maxLen, char **pData, int *pMore)
{
    struct OppObject *obj;
    int count;
    register int k __asm__ ("r1");
    int st;
    long empty;
    int n;

    obj = 0;
    count = 0;
    k = 0xf0;
    st = 5;
    if (vc != 0) {
        int t = *(ia_t *)((char *)vc + k);
        empty = 1;
        if (!(t & 1)) {
            st = 3;
            CDispatcher_SendError2Router(vc->owner, msg_notOpened);
        } else if (StarRec_PAL_MutexWait(vc->opp.mutex) != 0)
            CDispatcher_SendError2Router(vc->owner, msg_wait);
        else {
            if (StarRec_LL_isEmpty(vc->opp.list, &empty) != 0)
                CDispatcher_SendError2Router(vc->owner, msg_isEmpty);
            else if (empty == 1)
                CDispatcher_SendError2Router(vc->owner, msg_listEmpty);
            else if (StarRec_LL_getLast(vc->opp.list, &obj) != 0)
                CDispatcher_SendError2Router(vc->owner, msg_getLast);
            else if ((obj->flags & 14) == 14) {
                if (RingBuf_GetCount(obj->ring, &count) != 0)
                    CDispatcher_SendError2Router(vc->owner, msg_getCount);
                else if (count == 0) {
                    if (obj->flags & 32) {
                        obj->flags |= 64;
                        *pMore = 0;
                    } else {
                        obj->flags &= ~64;
                        *pMore = 1;
                        StarRec_PAL_msleep(200);
                    }
                    st = 1;
                } else if (maxLen == 0) {
                    obj->flags &= ~64;
                    *pMore = 1;
                    st = 1;
                } else {
                    if (maxLen * 2 <= count)
                        n = maxLen * 2;
                    else
                        n = count;
                    if ((*pData = internStarRec_PAL_calloc(n + 1, 1)) == 0)
                        CDispatcher_SendError2Router(vc->owner, msg_calloc);
                    else {
                        StarRec_PAL_memset(*pData, 0, n + 1);
                        if (RingBuf_Read(obj->ring, *pData, n) != 0)
                            CDispatcher_SendError2Router(vc->owner, msg_read);
                        else {
                            vc->opp.remaining -= n;
                            if (RingBuf_GetCount(obj->ring, &count) != 0)
                                CDispatcher_SendError2Router(vc->owner, msg_getCount);
                            else {
                                if (count == 0 && (obj->flags & 32)) {
                                    obj->flags |= 64;
                                    *pMore = 0;
                                } else {
                                    obj->flags &= ~64;
                                    *pMore = 1;
                                }
                                st = 1;
                            }
                        }
                    }
                }
                sVCard_OppObject_Trigger(vc);
            } else
                CDispatcher_SendError2Router(vc->owner, msg_notAllowed);
            if (StarRec_PAL_MutexSignal(vc->opp.mutex) != 0)
                CDispatcher_SendError2Router(vc->owner, msg_signal);
        }
    }
    return st;
}

void VCard_GcfMsgMgr_Call_RecvGetDataCB(void *arg, int status) __asm__("FUN_0804dc58");

void VCard_GcfMsgMgr_Call_RecvGetDataCB(void *arg, int status)
{
    struct VCard_recvGetDataCtx *ctx = arg;
    const char *result = str_systemError;
    int more = 0;
    char *data = 0;
    const char *moreStr = 0;
    struct VCard *m;
    int ret;
    int rc;

    if (ctx == 0)
        return;
    if ((m = ctx->m) != 0) {
        if (status == 1) {
            ret = sVCard_Action_RecvGetData(m, ctx->maxLen, &data, &more);
            if (ret == 1 && data != 0)
                rc = GCFStruct_AppendStringFV(ctx->req, key_data, data);
            else
                rc = GCFStruct_AppendStringFV(ctx->req, key_data, str_empty);
            if (rc != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_appendData);
            if (VcardRecvMore_toStr(more, &moreStr) == 1)
                CDispatcher_SendError2Router(ctx->m->owner, msg_moreString);
            else if (GCFStruct_AppendIdentFV(ctx->req, key_more, moreStr) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_appendMore);
            if (VcardResult_toStr(ret, &result) == 1)
                CDispatcher_SendError2Router(ctx->m->owner, msg_resultString);
            if (VCard_Common_SysCallResp(ctx->m, ctx->req, id_result, result) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_sysCallResp);
            else
                ctx->req = 0;
        } else if (status == 2) {
            if (VCard_Common_SysCallResp(ctx->m, ctx->req, id_result, str_aborted) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_sysCallResp);
            else
                ctx->req = 0;
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_aborted);
        } else
            CDispatcher_SendInfo2Router(m->owner, msg_discarded);
    }
    if (data != 0)
        StarRec_PAL_MemFree(data);
    if (ctx->req != 0)
        GCFStruct_FreeGCFStruct(ctx->req);
    StarRec_PAL_MemFree(ctx);
}
