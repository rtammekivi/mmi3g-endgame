/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct RcCtrl {
    void *owner;
    char pad4[0x18 - 4];
    void *sysCallMgr;
};

struct RcProfile {
    int profile;
};

struct RcSlot {
    char name[0x88];
    struct RcProfile *profile;
    char pad8c[0xb4 - 0x8c];
    char address[0xdc - 0xb4];
    int callId;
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
int Profile_ToString(int value, const char **s) __asm__("FUN_08102c04");
int RcCtrl_RcSwdl_Connection(struct RcCtrl *rc, struct RcSlot *slot, int connect) __asm__("FUN_0810471c");

extern const char addr_rcCtrl[] __asm__("s_082f3b98");
extern const char key_address[] __asm__("s_082f3bfc");
extern const char msg_scInit[] __asm__("s_082f3cd8");
extern const char addr_serviceConnect[] __asm__("s_082f3d0c");
extern const char addr_serviceDisconnect[] __asm__("s_082f3d24");
extern const char msg_scAddr[] __asm__("s_082f3d40");
extern const char key_device[] __asm__("s_082f3d7c");
extern const char msg_scDevice[] __asm__("s_082f3d84");
extern const char key_instance[] __asm__("s_082f3dc8");
extern const char msg_scInstance[] __asm__("s_082f3dd4");
extern const char msg_scAddress[] __asm__("s_082f3e1c");
extern const char key_service[] __asm__("s_082f3e60");
extern const char svc_swdl[] __asm__("s_082f3e68");
extern const char msg_scService[] __asm__("s_082f3e70");
extern const char msg_scCallId[] __asm__("s_082f3eb4");
extern const char msg_scSend[] __asm__("s_082f3ef0");

int RcCtrl_RcSwdl_Connection(struct RcCtrl *rc, struct RcSlot *slot, int connect)
{
    int failed = 1;
    struct GCFStruct *gcf = 0;
    const char *service;
    int rv;

    if (slot == 0)
        return 1;
    if (rc == 0)
        return 1;
    if (GCFStruct_Init(&gcf) != 0) {
        CDispatcher_SendError2Router(rc->owner, msg_scInit);
    } else if (GCFStruct_AddGCFAddr(&gcf->src, addr_rcCtrl) != 0) {
        CDispatcher_SendError2Router(rc->owner, msg_scAddr);
    } else {
        if (connect)
            rv = GCFStruct_AddGCFAddr(&gcf->dst, addr_serviceConnect);
        else
            rv = GCFStruct_AddGCFAddr(&gcf->dst, addr_serviceDisconnect);
        if (rv != 0) {
            CDispatcher_SendError2Router(rc->owner, msg_scAddr);
        } else if (GCFStruct_AppendStringFV(gcf, key_device, addr_rcCtrl) != 0) {
            CDispatcher_SendError2Router(rc->owner, msg_scDevice);
        } else if (GCFStruct_AppendStringFV(gcf, key_instance, slot->name) != 0) {
            CDispatcher_SendError2Router(rc->owner, msg_scInstance);
        } else if (GCFStruct_AppendStringFV(gcf, key_address, slot->address) != 0) {
            CDispatcher_SendError2Router(rc->owner, msg_scAddress);
        } else {
            if (connect) {
                rv = GCFStruct_AppendStringFV(gcf, key_service, svc_swdl);
            } else {
                service = 0;
                rv = 1;
                if (Profile_ToString(slot->profile->profile, &service) == 0)
                    rv = GCFStruct_AppendStringFV(gcf, key_service, service);
            }
            if (rv != 0) {
                CDispatcher_SendError2Router(rc->owner, msg_scService);
            } else {
                gcf->type = 1;
                if (SysCallMgr_GetNextCallId(rc->sysCallMgr, &slot->callId) != 0) {
                    CDispatcher_SendError2Router(rc->owner, msg_scCallId);
                    slot->callId = 42;
                }
                gcf->seq = slot->callId;
                if (CDispatcher_SendGCFStruct2Router(rc->owner, gcf) != 0) {
                    CDispatcher_SendError2Router(rc->owner, msg_scSend);
                    if (gcf != 0) {
                        GCFStruct_FreeGCFStruct(gcf);
                        gcf = 0;
                    }
                } else {
                    failed = 0;
                }
            }
        }
    }
    return failed;
}
