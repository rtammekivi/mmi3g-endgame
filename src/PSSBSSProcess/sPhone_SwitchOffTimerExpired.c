/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GCFStruct {
    int type;
    int pad4;
    int seq;
    void *src;
    void *dst;
};

struct sPhone {
    void *owner;
    char pad04[0xc70 - 0x04];
    void *callMgr;
    char padc74[0xeec - 0xc74];
    const char *dstAddr;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_Init(struct GCFStruct **gcf) __asm__("FUN_08046fd0");
int GCFStruct_AddGCFAddr(void **field, const char *addr) __asm__("FUN_08048e00");
int SysCallMgr_GetNextCallId(void *mgr, int *id) __asm__("FUN_08046fb4");
int GCFStruct_InitListFV(void **list, const char *ident) __asm__("FUN_08047a6c");
int GCFStruct_setFVValueIdentifier(void *list, const char *value) __asm__("FUN_0804886c");
int GCFStruct_AppendFV(void *gcf, void *list) __asm__("FUN_080471ac");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int sPhone_SwitchOffTimerExpired(void *timer, void *handle) __asm__("FUN_0813ebc8");

extern const char msg_soInit[] __asm__("s_083342b8");
extern const char call_setPhonePower[] __asm__("s_083342f4");
extern const char msg_soAddAddr[] __asm__("s_0833430c");
extern const char msg_soCallId[] __asm__("s_0833434c");
extern const char id_powerState[] __asm__("s_0831cc68");
extern const char msg_soListFV[] __asm__("s_08334390");
extern const char power_off[] __asm__("d_08317e88+4");
extern const char msg_soSetFV[] __asm__("s_083343d0");
extern const char msg_soSend[] __asm__("s_0833441c");

int sPhone_SwitchOffTimerExpired(void *timer, void *handle)
{
    int err = 0;
    struct GCFStruct *gcf;
    void *list;
    struct sPhone *p = 0;

    list = 0;
    gcf = 0;
    if (handle == 0)
        err = 1;
    else {
        p = handle;
        if (GCFStruct_Init(&gcf) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_soInit);
            err = 1;
        } else if (GCFStruct_AddGCFAddr(&gcf->dst, call_setPhonePower) != 0
                   || GCFStruct_AddGCFAddr(&gcf->src, p->dstAddr) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_soAddAddr);
            err = 1;
        } else if (SysCallMgr_GetNextCallId(p->callMgr, &gcf->seq) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_soCallId);
            err = 1;
        } else if (GCFStruct_InitListFV(&list, id_powerState) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_soListFV);
            err = 1;
        } else if (GCFStruct_setFVValueIdentifier(list, power_off) != 0 || GCFStruct_AppendFV(gcf, list) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_soSetFV);
            err = 1;
        } else {
            gcf->type = 1;
            if (CDispatcher_SendGCFStruct2Router(p->owner, gcf) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_soSend);
                err = 1;
            }
        }
        if (err != 0 && gcf != 0) {
            internStarRec_PAL_free(gcf);
            gcf = 0;
        }
    }
    return -1;
}
