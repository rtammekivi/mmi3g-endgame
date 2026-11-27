/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct RcSlot {
    char pad0[0xcc];
    unsigned int state;
    char padd0[0xdc - 0xd0];
    unsigned int callId;
    char pade0[0xf0 - 0xe0];
};

struct RcCtrl {
    void *owner;
    char pad4[0x10 - 4];
    unsigned int slotCount;
    struct RcSlot *slots;
    void *sysCallMgr;
};

struct RcResp {
    int type;
    char pad4[0x08 - 4];
    unsigned int callId;
    const char **name;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int GapError_FromString(const char *s, int *value) __asm__("FUN_08102c20");
int SysCallMgr_RecvResp(void *mgr, void *resp) __asm__("FUN_080480e0");
int sRcCtrl_SlotSetState(struct RcCtrl *rc, struct RcSlot *slot, int state) __asm__("FUN_08104990");
int sRcCtrl_RespCommonCallback(struct RcCtrl *rc, struct RcResp *resp) __asm__("FUN_08103694");

extern const char name_serviceConnect[] __asm__("s_082f22b8");
extern const char key_error[] __asm__("s_082f22d0");
extern const char msg_rccIdent[] __asm__("s_082f22d8");
extern const char msg_rccResult[] __asm__("s_082f2318");
extern const char fmt_rccTrace[] __asm__("s_082f2358");
extern const char msg_rccRecv[] __asm__("s_082f23b0");

int sRcCtrl_RespCommonCallback(struct RcCtrl *rc, struct RcResp *resp)
{
    struct RcCtrl *self = rc;
    int failed = 0;
    char buf[200];
    const char *ident;
    int result;
    unsigned int i;
    struct RcSlot *slot;

    if (rc == 0) {
        failed = 1;
    } else if (resp != 0 && resp->type == 2) {
        if (StarRec_PAL_strcmp(*resp->name, name_serviceConnect) == 0) {
            ident = 0;
            if (GCFStruct_GetIdentifier(resp, key_error, &ident) != 0) {
                CDispatcher_SendError2Router(rc->owner, msg_rccIdent);
            } else if (GapError_FromString(ident, &result) != 0) {
                CDispatcher_SendError2Router(rc->owner, msg_rccResult);
            } else if (result != 0) {
                for (i = 0; i < self->slotCount; i++) {
                    slot = &self->slots[i];
                    StarRec_PAL_sprintf(buf, fmt_rccTrace, i, resp->callId, slot->state);
                    CDispatcher_SendInfo2Router(self->owner, buf);
                    if (slot->state == 3 && slot->callId == resp->callId)
                        sRcCtrl_SlotSetState(self, slot, 7);
                }
            }
        } else {
            int rv = SysCallMgr_RecvResp(rc->sysCallMgr, resp);
            if (rv != 0) {
                if (rv != 3) {
                    failed = 1;
                    CDispatcher_SendError2Router(rc->owner, msg_rccRecv);
                }
            }
        }
    }
    return failed;
}
