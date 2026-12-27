/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct RingBuf;

struct OppObject {
    struct RingBuf *ring;
    int id;
    char name[0x88 - 0x08];
    int flags;
};

struct OppQueue {
    void *list;
    int disconnected;
    int notified;
    char pad0c[0x10 - 0x0c];
    unsigned int size;
    char pad14[0x18 - 0x14];
    void *msgQueue;
    unsigned int limit;
    void *mutex;
};

struct VCard {
    void *owner;
    char pad04[0xdc - 0x04];
    char service[0xf8 - 0xdc];
    int handle;
    struct OppQueue opp;
};

struct VCardMsg {
    int cmd;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int StarRec_PAL_MsgQueueReceive(void *q, struct VCardMsg **msg) __asm__("FUN_08047adc");
int StarRec_PAL_MutexWait(void *m) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *m) __asm__("FUN_08048b7c");
void StarRec_PAL_msleep(unsigned int ms) __asm__("FUN_08046b70");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int StarRec_LL_isEmpty(void *list, int *empty) __asm__("FUN_08047628");
int StarRec_LL_getFirst(void *list, struct OppObject **item) __asm__("FUN_080480fc");
int StarRec_LL_getLast(void *list, struct OppObject **item) __asm__("FUN_080488dc");
int StarRec_LL_removeLast(void *list) __asm__("FUN_08047d98");
int RingBuf_Write(struct RingBuf *r, const char *src, unsigned int n) __asm__("FUN_08051bb8");
int RingBuf_Reset(struct RingBuf *r) __asm__("FUN_08051b7c");
int RingBuf_GetCount(struct RingBuf *r, int *count) __asm__("FUN_08051b98");
int RingBuf_Destroy(struct RingBuf **pp) __asm__("FUN_08051a00");
int VCard_BssOppRead_Call(struct VCard *vc, int handle, const char *codec, int *order, char **data) __asm__("FUN_0804f3bc");
int VCard_ServiceDisconnect_Event(struct VCard *vc, const char *service) __asm__("FUN_0804f0cc");
int VCard_SendEvntRecvStatus(struct VCard *vc, const char *name, int id, int status, int last) __asm__("FUN_0804ee9c");
int sVCard_OppObject_Trigger(struct VCard *vc) __asm__("FUN_0804d3bc");
int VCard_ProcessThread(struct VCard *vc) __asm__("FUN_0804d7cc");

extern const char msg_receive[] __asm__("s_082437e4");
extern const char msg_mutexWait[] __asm__("s_08243828");
extern const char msg_isEmpty[] __asm__("s_08243870");
extern const char msg_rdIsEmpty[] __asm__("s_082438b4");
extern const char msg_rdSignal[] __asm__("s_08243918");
extern const char str_codec[] __asm__("s_08243968");
extern const char msg_rdRead[] __asm__("s_08243974");
extern const char msg_rdWait[] __asm__("s_082439c0");
extern const char msg_rdGetFirst[] __asm__("s_08243a0c");
extern const char msg_rdWrite[] __asm__("s_08243a58");
extern const char msg_rdNoObject[] __asm__("s_08243aa4");
extern const char msg_getLast[] __asm__("s_08243af8");
extern const char msg_getCount[] __asm__("s_08243b3c");
extern const char msg_reset[] __asm__("s_08243b84");
extern const char msg_dlGetLast[] __asm__("s_08243bc8");
extern const char msg_dlNull[] __asm__("s_08243c14");
extern const char msg_dlRemove[] __asm__("s_08243c48");
extern const char msg_dlDestroy[] __asm__("s_08243c98");
extern const char msg_dlDeleted[] __asm__("s_08243ce4");
extern const char msg_mutexSignal[] __asm__("s_08243d00");

static __inline__ int sVCard_OppObject_ReadData(struct VCard *const vc)
{
    int empty = 1;
    int ret = 1;
    struct OppObject *obj = 0;
    char *data = 0;
    int order = 0;
    unsigned int len;

    if (vc == 0)
        ret = 5;
    else if (StarRec_LL_isEmpty(vc->opp.list, &empty) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(vc->owner, msg_rdIsEmpty);
    } else if (empty == 0) {
        if (StarRec_PAL_MutexSignal(vc->opp.mutex) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(vc->owner, msg_rdSignal);
        } else {
            if (VCard_BssOppRead_Call(vc, vc->handle, str_codec, &order, &data) == 1) {
                ret = 5;
                CDispatcher_SendError2Router(vc->owner, msg_rdRead);
            }
            if (StarRec_PAL_MutexWait(vc->opp.mutex) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(vc->owner, msg_rdWait);
            }
        }
        if (ret == 1) {
            if (StarRec_LL_getFirst(vc->opp.list, &obj) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(vc->owner, msg_rdGetFirst);
            } else {
                len = StarRec_PAL_strlen(data);
                if (len != 0) {
                    if (RingBuf_Write(obj->ring, data, len) != 0)
                        CDispatcher_SendError2Router(vc->owner, msg_rdWrite);
                    else
                        vc->opp.size += len;
                } else
                    StarRec_PAL_msleep(100);
                ret = 1;
            }
        }
        if (data != 0)
            internStarRec_PAL_free(data);
    } else {
        ret = 5;
        CDispatcher_SendError2Router(vc->owner, msg_rdNoObject);
    }
    return ret;
}

static __inline__ void sVCard_OppObject_DeleteLast(struct VCard *const vc)
{
    struct OppObject *obj = 0;

    if (vc != 0) {
        if (StarRec_LL_getLast(vc->opp.list, &obj) != 0)
            CDispatcher_SendError2Router(vc->owner, msg_dlGetLast);
        else if (obj == 0)
            CDispatcher_SendError2Router(vc->owner, msg_dlNull);
        else if (StarRec_LL_removeLast(vc->opp.list) != 0)
            CDispatcher_SendError2Router(vc->owner, msg_dlRemove);
        else {
            if (RingBuf_Destroy(&obj->ring) != 0)
                CDispatcher_SendError2Router(vc->owner, msg_dlDestroy);
            internStarRec_PAL_free(obj);
            obj = 0;
            CDispatcher_SendInfo2Router(vc->owner, msg_dlDeleted);
        }
    }
}

int VCard_ProcessThread(struct VCard *const vc)
{
    struct VCardMsg *msg = 0;
    int empty = 0;
    struct OppObject *obj = 0;
    int run = 1;
    int count = 0;
    int cmd = 0;
    int trigger;
    int del;

    if (vc != 0) {
        do {
            if (StarRec_PAL_MsgQueueReceive(vc->opp.msgQueue, &msg) != 0)
                CDispatcher_SendError2Router(vc->owner, msg_receive);
            else if (msg == 0)
                run = 0;
            else {
                switch (cmd = msg->cmd) {
                case 1:
                if (StarRec_PAL_MutexWait(vc->opp.mutex) != 0)
                    CDispatcher_SendError2Router(vc->owner, msg_mutexWait);
                else {
                    if (StarRec_LL_isEmpty(vc->opp.list, &empty) != 0)
                        CDispatcher_SendError2Router(vc->owner, msg_isEmpty);
                    else if (empty == 1) {
                        if (vc->opp.disconnected == 1 && vc->opp.notified == 0) {
                            VCard_ServiceDisconnect_Event(vc, vc->service);
                            vc->opp.notified = 1;
                        }
                    } else {
                        trigger = 0;
                        del = 0;
                        obj = 0;
                        if (vc->opp.disconnected == 0 && vc->opp.size < vc->opp.limit) {
                            if (sVCard_OppObject_ReadData(vc) != 1) {
                                if (vc->opp.notified == 0) {
                                    VCard_ServiceDisconnect_Event(vc, vc->service);
                                    vc->opp.notified = 1;
                                }
                            } else
                                trigger = 1;
                        }
                        if (StarRec_LL_getLast(vc->opp.list, &obj) != 0)
                            CDispatcher_SendError2Router(vc->owner, msg_getLast);
                        else if (RingBuf_GetCount(obj->ring, &count) != 0)
                            CDispatcher_SendError2Router(vc->owner, msg_getCount);
                        else {
                            if ((obj->flags & 31) == 2) {
                                VCard_SendEvntRecvStatus(vc, obj->name, obj->id, 1, 1);
                                obj->flags |= 1;
                            }
                            if ((obj->flags & 31) == 15 && count != 0) {
                                VCard_SendEvntRecvStatus(vc, obj->name, obj->id, 2, 1);
                                obj->flags |= 16;
                            }
                            if ((obj->flags & 31) == 7 && count != 0) {
                                if (RingBuf_Reset(obj->ring) != 0)
                                    CDispatcher_SendError2Router(vc->owner, msg_reset);
                                else {
                                    vc->opp.size -= count;
                                    trigger = 1;
                                }
                            }
                            if ((obj->flags & 127) == 127 && count == 0) {
                                trigger = 1;
                                del = 1;
                            }
                            if ((obj->flags & 63) == 39) {
                                trigger = 1;
                                del = 1;
                            }
                        }
                        if (vc->opp.disconnected == 0 && vc->opp.size < vc->opp.limit)
                            trigger = 1;
                        if (del == 1)
                            sVCard_OppObject_DeleteLast(vc);
                        if (trigger == 1)
                            sVCard_OppObject_Trigger(vc);
                    }
                    if (StarRec_PAL_MutexSignal(vc->opp.mutex) != 0)
                        CDispatcher_SendError2Router(vc->owner, msg_mutexSignal);
                }
                    break;
                case 0:
                    run = 0;
                    break;
                }
            }
            if (msg != 0) {
                internStarRec_PAL_free(msg);
                msg = 0;
            }
        } while (run == 1);
    }
    return 0;
}
