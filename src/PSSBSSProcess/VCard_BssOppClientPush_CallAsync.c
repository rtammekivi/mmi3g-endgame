/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCard {
    void *owner;
    char pad4[4];
    void *sysCallMgr;
    char pad0c[0x18 - 0x0c];
    char router[0x128 - 0x18];
    int pushCallId;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_GetNextCallId(void *mgr, int *id) __asm__("FUN_08046fb4");
int GCFStruct_CreateCallHeader(const char *router, const char *name, int callId, void **gcf) __asm__("FUN_0804752c");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");

extern const char msg_badName[] __asm__("s_08249fec");
extern const char msg_badType[] __asm__("s_0824a02c");
extern const char msg_callIdFailed[] __asm__("s_0824a06c");
extern const char str_sysCall[] __asm__("s_082499d4");
extern const char msg_headerFailed[] __asm__("s_0824a0c4");
extern const char key_handle[] __asm__("s_08248880");
extern const char msg_handleFailed[] __asm__("s_0824a11c");
extern const char key_name[] __asm__("s_082487c4");
extern const char msg_nameFailed[] __asm__("s_0824a17c");
extern const char key_length[] __asm__("s_08248820");
extern const char msg_lengthFailed[] __asm__("s_0824a1e0");
extern const char key_type[] __asm__("s_0824a240");
extern const char msg_typeFailed[] __asm__("s_0824a248");
extern const char msg_sendFailed[] __asm__("s_0824a2ac");

int VCard_BssOppClientPush_CallAsync(struct VCard *v, int handle, const char *pName, int length, const char *pType)
    __asm__("FUN_08051484");

int VCard_BssOppClientPush_CallAsync(struct VCard *v, int handle, const char *pName, int length, const char *pType)
{
    int ret = 1;
    int callId = 0;
    void *gcf = 0;

    if (v != 0) {
        if (pName == 0)
            CDispatcher_SendError2Router(v->owner, msg_badName);
        else if (pType == 0)
            CDispatcher_SendError2Router(v->owner, msg_badType);
        else if (SysCallMgr_GetNextCallId(v->sysCallMgr, &callId) != 0)
            CDispatcher_SendError2Router(v->owner, msg_callIdFailed);
        else if (GCFStruct_CreateCallHeader(v->router, str_sysCall, callId, &gcf) != 0)
            CDispatcher_SendError2Router(v->owner, msg_headerFailed);
        else if (GCFStruct_AppendIntFV(gcf, key_handle, handle) != 0) {
            GCFStruct_FreeGCFStruct(gcf);
            CDispatcher_SendError2Router(v->owner, msg_handleFailed);
        } else if (GCFStruct_AppendStringFV(gcf, key_name, pName) != 0) {
            GCFStruct_FreeGCFStruct(gcf);
            CDispatcher_SendError2Router(v->owner, msg_nameFailed);
        } else if (GCFStruct_AppendIntFV(gcf, key_length, length) != 0) {
            GCFStruct_FreeGCFStruct(gcf);
            CDispatcher_SendError2Router(v->owner, msg_lengthFailed);
        } else if (GCFStruct_AppendStringFV(gcf, key_type, pType) != 0) {
            GCFStruct_FreeGCFStruct(gcf);
            CDispatcher_SendError2Router(v->owner, msg_typeFailed);
        } else if (CDispatcher_SendGCFStruct2Router(v->owner, gcf) != 0) {
            GCFStruct_FreeGCFStruct(gcf);
            CDispatcher_SendError2Router(v->owner, msg_sendFailed);
        } else {
            v->pushCallId = callId;
            ret = 0;
        }
    }
    return ret;
}
