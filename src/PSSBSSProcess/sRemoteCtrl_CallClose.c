/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MsgQueueStatus {
    int count;
    int pad4;
    int pad8;
};

struct RcItem {
    void *data;
};

struct GcfSrv {
    void *owner;
    char pad4[0x28 - 4];
    char *writeCallName;
    char *readCallName;
    char pad30[0x3c - 0x30];
    void *mutex;
    char pad40[0x50 - 0x40];
    char readQueue[0xa4 - 0x50];
    void *cur;
    char padA8[0xac - 0xa8];
    long handle;
    int state;
    char padB4[0xc0 - 0xb4];
    void *grc;
    char padC4[0xc8 - 0xc4];
    int pending;
    void *mq;
    char padD0[0xd8 - 0xd0];
    void *writeMutex;
    char padDc[0xec - 0xdc];
    char queue[0x348 - 0xec];
    char dnlQueue[0x5a4 - 0x348];
    long pos;
    void *writeCur;
};

struct RcMsg {
    int type;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int MsgQueue_GetStatus(void *mq, struct MsgQueueStatus *st) __asm__("FUN_08048428");
int MsgQueue_ReceiveMsg(void *mq, struct RcItem **item) __asm__("FUN_08047adc");
int MsgQ_Get(void *q, void *msg) __asm__("FUN_081595b4");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GRemote_Close(void *grc) __asm__("FUN_081071b8");
int RemoteCtrl_SendGCFResp(struct GcfSrv *c, void *gcf, const char *ident, const char *value) __asm__("FUN_080fd4f0");
int sRemoteCtrl_CallClose(void *handle, struct RcMsg *msg) __asm__("FUN_080fe078");

extern const char str_resultOk[] __asm__("s_082ecaf8");
extern const char str_resultNotOpen[] __asm__("s_082ecbdc");
extern const char str_result[] __asm__("s_082ecca4");
extern const char msg_ccInvalid[] __asm__("s_082ecb10");
extern const char msg_ccType[] __asm__("s_082ecb3c");
extern const char msg_ccRespHeader[] __asm__("s_082ecb6c");
extern const char msg_ccNotOpen[] __asm__("s_082ecbac");
extern const char msg_ccClose[] __asm__("s_082ecbf8");
extern const char msg_ccMutexWait[] __asm__("s_082ecc2c");
extern const char msg_ccMutexSignal[] __asm__("s_082ecc68");
extern const char msg_ccSendResp[] __asm__("s_082eccac");

int sRemoteCtrl_CallClose(void *handle, struct RcMsg *msg)
{
    int failed = 0;
    struct GcfSrv *c;
    struct MsgQueueStatus st;
    void *resp = 0;
    struct RcItem *item = 0;
    struct RcItem *m;
    const char *result = str_resultOk;
    int i;

    if (handle == 0) {
        failed = 1;
    } else {
        c = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(c->owner, msg_ccInvalid);
            failed = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(c->owner, msg_ccType);
            failed = 1;
        } else {
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(c->owner, msg_ccRespHeader);
                failed = 1;
            } else if (c->state != 0) {
                CDispatcher_SendError2Router(c->owner, msg_ccNotOpen);
                result = str_resultNotOpen;
            } else {
                c->state = 1;
                if (c->mq != 0) {
                    MsgQueue_GetStatus(c->mq, &st);
                    for (i = 0; i < st.count; i++) {
                        MsgQueue_ReceiveMsg(c->mq, &item);
                        if (item != 0) {
                            if (item->data != 0) {
                                internStarRec_PAL_free(item->data);
                                item->data = 0;
                            }
                            internStarRec_PAL_free(item);
                            item = 0;
                        }
                    }
                    c->pending = 0;
                }
                if (GRemote_Close(c->grc) != 0) {
                    CDispatcher_SendError2Router(c->owner, msg_ccClose);
                    failed = 1;
                } else {
                    internStarRec_PAL_free(c->writeCallName);
                    c->writeCallName = 0;
                    internStarRec_PAL_free(c->readCallName);
                    c->handle = 0;
                    c->readCallName = 0;
                    c->pos = 0;
                    c->state = 2;
                }
            }
            if (StarRec_PAL_MutexWait(c->mutex) != 0) {
                if (c != 0)
                    CDispatcher_SendError2Router(c->owner, msg_ccMutexWait);
                failed = 1;
            } else {
                m = 0;
                c->cur = 0;
                while (MsgQ_Get(c->readQueue, &m) != 0) {
                    if (m != 0) {
                        GCFStruct_FreeGCFStruct(m);
                        m = 0;
                    }
                }
                if (StarRec_PAL_MutexSignal(c->mutex) != 0) {
                    if (c != 0)
                        CDispatcher_SendError2Router(c->owner, msg_ccMutexSignal);
                    failed = 1;
                }
            }
            if (StarRec_PAL_MutexWait(c->writeMutex) != 0) {
                if (c != 0)
                    CDispatcher_SendError2Router(c->owner, msg_ccMutexWait);
                failed = 1;
            } else {
                do {
                    if (c->writeCur != 0)
                        internStarRec_PAL_free(c->writeCur);
                } while (MsgQ_Get(c->queue, &c->writeCur) != 0);
                while (MsgQ_Get(c->dnlQueue, &c->writeCur) != 0) {
                    if (c->writeCur != 0)
                        internStarRec_PAL_free(c->writeCur);
                }
                c->writeCur = 0;
                if (StarRec_PAL_MutexSignal(c->writeMutex) != 0) {
                    if (c != 0)
                        CDispatcher_SendError2Router(c->owner, msg_ccMutexSignal);
                    failed = 1;
                }
            }
            if (failed == 0) {
                if (RemoteCtrl_SendGCFResp(c, resp, str_result, result) != 0) {
                    CDispatcher_SendError2Router(c->owner, msg_ccSendResp);
                    GCFStruct_FreeGCFStruct(resp);
                    failed = 1;
                }
            } else if (resp != 0) {
                GCFStruct_FreeGCFStruct(resp);
            }
        }
    }
    return failed;
}
