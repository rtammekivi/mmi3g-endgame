/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct RcCtrl {
    void *owner;
    char pad4[0x18 - 4];
    void *sysCallMgr;
};

struct RcSlot {
    char pad0[0xb4];
    char address[1];
};

struct GCFStruct {
    int type;
    int pad4;
    int seq;
    void *src;
    void *dst;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendGCFStruct2Router(void *owner, void *resp) __asm__("FUN_08048134");
int GCFStruct_Init(struct GCFStruct **gcf) __asm__("FUN_08046fd0");
int GCFStruct_AddGCFAddr(void **field, const char *addr) __asm__("FUN_08048e00");
int GCFStruct_AppendStringFV(void *resp, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int SysCallMgr_GetNextCallId(void *mgr, int *id) __asm__("FUN_08046fb4");
int RcCtrl_RcSwdl_DeviceDisconnect(struct RcCtrl *rc, struct RcSlot *slot) __asm__("FUN_08104610");

extern const char msg_ddInit[] __asm__("s_082f3b5c");
extern const char addr_rcCtrl[] __asm__("s_082f3b98");
extern const char addr_deviceDisconnect[] __asm__("s_082f3ba0");
extern const char msg_ddAddr[] __asm__("s_082f3bbc");
extern const char key_address[] __asm__("s_082f3bfc");
extern const char msg_ddAppend[] __asm__("s_082f3c04");
extern const char msg_ddCallId[] __asm__("s_082f3c48");
extern const char msg_ddSend[] __asm__("s_082f3c8c");

int RcCtrl_RcSwdl_DeviceDisconnect(struct RcCtrl *rc, struct RcSlot *slot)
{
    int failed = 1;
    struct GCFStruct *gcf = 0;
    int callId;
    int rv;

    if (slot == 0)
        return 1;
    if (rc == 0)
        return 1;
    if (GCFStruct_Init(&gcf) != 0) {
        CDispatcher_SendError2Router(rc->owner, msg_ddInit);
    } else if (GCFStruct_AddGCFAddr(&gcf->src, addr_rcCtrl) != 0
               || GCFStruct_AddGCFAddr(&gcf->dst, addr_deviceDisconnect) != 0) {
        CDispatcher_SendError2Router(rc->owner, msg_ddAddr);
    } else if ((rv = GCFStruct_AppendStringFV(gcf, key_address, slot->address)) != 0) {
        CDispatcher_SendError2Router(rc->owner, msg_ddAppend);
    } else {
        gcf->type = 1;
        if (SysCallMgr_GetNextCallId(rc->sysCallMgr, &callId) != 0)
            CDispatcher_SendError2Router(rc->owner, msg_ddCallId);
        gcf->seq = callId;
        if (CDispatcher_SendGCFStruct2Router(rc->owner, gcf) != 0) {
            CDispatcher_SendError2Router(rc->owner, msg_ddSend);
            if (gcf != 0) {
                GCFStruct_FreeGCFStruct(gcf);
                gcf = 0;
            }
        } else {
            failed = 0;
        }
    }
    return failed;
}
