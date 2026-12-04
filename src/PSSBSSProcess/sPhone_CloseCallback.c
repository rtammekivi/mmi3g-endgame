/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfMsg {
    int type;
};

struct MsgQueueStatus {
    int count;
    int pad4;
    int pad8;
};

struct PhoneItem {
    void *data;
};

struct sPhoneChan {
    int handle;
    char pad04[0x14 - 0x04];
    int pending;
};

struct sPhone {
    void *owner;
    char pad04[0x0c - 0x04];
    void *dev;
    char pad10[0x18 - 0x10];
    char *buf18;
    char *addr;
    struct sPhoneChan chan[8];
    long notOpen;
    char pade4[0xc74 - 0xe4];
    void *mq;
    char padc78[0xea4 - 0xc78];
    char region[0xef4 - 0xea4];
    int diag;
    char padef8[0xefc - 0xef8];
    int diagArg;
    char padf00[0xf3c - 0xf00];
    void *padf3c;
    char *bufF40;
    char *bufF44;
    char padf48[0xf90 - 0xf48];
    void *eventMgr;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GPhone_Close(void *dev) __asm__("FUN_081590e4");
int MsgQueue_GetStatus(void *mq, struct MsgQueueStatus *st) __asm__("FUN_08048428");
int MsgQueue_ReceiveMsg(void *mq, struct PhoneItem **item) __asm__("FUN_08047adc");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int EventMgr_DeRegisterEvent(void *mgr, const char *ev, const char *dest) __asm__("FUN_08047e40");
int sPhone_SetAudioMode(struct sPhone *p, const char *mode) __asm__("FUN_081291c4");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int EventMgr_Send(void *mgr, const char *name, void *data, void *cb) __asm__("FUN_080483b8");
int sPhone_SendGCFResp(void *p, void *gcf, const char *ident, const char *value) __asm__("FUN_081211c8");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int sPhone_CloseCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_08129280");

extern const char res_ok[] __asm__("s_08318f6c");
extern const char msg_clInvalid[] __asm__("s_08321878");
extern const char msg_clType[] __asm__("s_083218a4");
extern const char msg_clRespHeader[] __asm__("s_083218d4");
extern const char msg_clNotOpen[] __asm__("s_08321914");
extern const char res_notOpen[] __asm__("s_083190a0");
extern const char msg_clClose[] __asm__("s_08321940");
extern const char ev_driverError[] __asm__("s_08321970");
extern const char ev_lineState[] __asm__("s_08321988");
extern const char ev_nadPower[] __asm__("s_0832199c");
extern const char ev_simap[] __asm__("s_083219b0");
extern const char dest_sim[] __asm__("s_083219c0");
extern const char msg_clDeReg[] __asm__("s_083219cc");
extern const char audio_off[] __asm__("s_083179b0");
extern const char ev_diagClosed[] __asm__("s_08321a08");
extern const char msg_clDiag[] __asm__("s_08321a20");
extern const char id_result[] __asm__("s_08318674");
extern const char msg_clResp[] __asm__("s_08321a50");

int sPhone_CloseCallback(void *handle, struct GcfMsg *msg)
{
    int err = 0;
    const char *result = res_ok;
    void *resp = 0;
    struct PhoneItem *item = 0;
    struct MsgQueueStatus st;
    struct sPhone *p;
    int i;
    int r;

    if (handle == 0)
        err = 1;
    else {
        p = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(p->owner, msg_clInvalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_clType);
            err = 1;
        } else {
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_clRespHeader);
                err = 1;
            } else if (p->notOpen != 0) {
                CDispatcher_SendError2Router(p->owner, msg_clNotOpen);
                result = res_notOpen;
            } else {
                p->notOpen = 1;
                if (GPhone_Close(p->dev) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_clClose);
                    err = 1;
                } else {
                    MsgQueue_GetStatus(p->mq, &st);
                    for (i = 0; i < st.count; i++) {
                        item = 0;
                        MsgQueue_ReceiveMsg(p->mq, &item);
                        if (item != 0) {
                            if (item->data != 0) {
                                internStarRec_PAL_free(item->data);
                                item->data = 0;
                            }
                            internStarRec_PAL_free(item);
                            item = 0;
                        }
                    }
                    if (EventMgr_DeRegisterEvent(p->eventMgr, ev_driverError, p->bufF40) != 0
                        || EventMgr_DeRegisterEvent(p->eventMgr, ev_lineState, p->bufF40) != 0
                        || EventMgr_DeRegisterEvent(p->eventMgr, ev_nadPower, p->bufF40) != 0
                        || (r = EventMgr_DeRegisterEvent(p->eventMgr, ev_simap, dest_sim)) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_clDeReg);
                        err = 1;
                    } else {
                        sPhone_SetAudioMode(p, audio_off);
                        internStarRec_PAL_free(p->buf18);
                        p->buf18 = 0;
                        internStarRec_PAL_free(p->addr);
                        p->addr = 0;
                        internStarRec_PAL_free(p->bufF44);
                        p->bufF44 = 0;
                        internStarRec_PAL_free(p->bufF40);
                        p->bufF40 = 0;
                        StarRec_PAL_memset(p->region, 0, 52);
                        for (i = 0; i < 8; i++) {
                            p->chan[i].handle = 0;
                            p->chan[i].pending = 0;
                        }
                        p->notOpen = 2;
                        if (p->diag != 0) {
                            r = EventMgr_Send(p->eventMgr, ev_diagClosed, 0, 0);
                            if (r != 0 && r != 3) {
                                err = 1;
                                CDispatcher_SendError2Router(p->owner, msg_clDiag);
                            }
                            p->diag = 0;
                            p->diagArg = 0;
                        }
                    }
                }
            }
            if (err == 0) {
                if (sPhone_SendGCFResp(p, resp, id_result, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_clResp);
                    GCFStruct_FreeGCFStruct(resp);
                    err = 1;
                }
            } else if (resp != 0)
                GCFStruct_FreeGCFStruct(resp);
        }
    }
    return err;
}
