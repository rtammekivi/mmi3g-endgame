/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DD {
    void *owner;
    char pad4[4];
    void *sysCallMgr;
    char pad0c[0x90 - 0x0c];
    char bdAddr[0x5b0 - 0x90];
    char router[0x5f0 - 0x5b0];
    char daPrefix[1];
};

void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_GetNextCallId(void *mgr, int *id) __asm__("FUN_08046fb4");
int GCFStruct_CreateCallHeader(const char *router, const char *name, int callId, void **gcf) __asm__("FUN_0804752c");
int DdType_toStr(int type, const char **str) __asm__("FUN_08089bc4");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");

extern const char d_0829dfba[] __asm__("d_0829dfba");
extern const char msg_badCallId[] __asm__("s_0829fb20");
extern const char str_sysCall[] __asm__("s_0829ed24");
extern const char msg_tooLong[] __asm__("s_0829fb64");
extern const char msg_callIdFailed[] __asm__("s_0829fbc4");
extern const char msg_headerFailed[] __asm__("s_0829fc1c");
extern const char msg_typeFailed[] __asm__("s_0829fc78");
extern const char key_phonebookType[] __asm__("s_0829e7ec");
extern const char msg_typeAppendFailed[] __asm__("s_0829fcc0");
extern const char key_bdAddr[] __asm__("s_0829fd18");
extern const char msg_bdAddrFailed[] __asm__("s_0829fd20");
extern const char msg_sendFailed[] __asm__("s_0829fd70");

int DeviceData_DASynchronize_AsyncCall(struct DD *m, int type, int *pCallId) __asm__("FUN_0808c6a4");

int DeviceData_DASynchronize_AsyncCall(struct DD *m, int type, int *pCallId)
{
    int ret = 1;
    char name[64];
    void *gcf = 0;
    const char *typeStr;

    name[0] = d_0829dfba[2];
    memset(name + 1, 0, sizeof(name) - 1);
    typeStr = 0;
    if (m != 0) {
        if (pCallId == 0)
            CDispatcher_SendError2Router(m->owner, msg_badCallId);
        else if (StarRec_PAL_strlen(m->daPrefix) + StarRec_PAL_strlen(str_sysCall) > 63)
            CDispatcher_SendError2Router(m->owner, msg_tooLong);
        else if (SysCallMgr_GetNextCallId(m->sysCallMgr, pCallId) != 0)
            CDispatcher_SendError2Router(m->owner, msg_callIdFailed);
        else {
            StarRec_PAL_strcpy(name, m->daPrefix);
            StarRec_PAL_strcat(name, str_sysCall);
            if (GCFStruct_CreateCallHeader(m->router, name, *pCallId, &gcf) != 0)
                CDispatcher_SendError2Router(m->owner, msg_headerFailed);
            else if (DdType_toStr(type, &typeStr) != 0) {
                GCFStruct_FreeGCFStruct(gcf);
                CDispatcher_SendError2Router(m->owner, msg_typeFailed);
            } else if (GCFStruct_AppendIdentFV(gcf, key_phonebookType, typeStr) != 0) {
                GCFStruct_FreeGCFStruct(gcf);
                CDispatcher_SendError2Router(m->owner, msg_typeAppendFailed);
            } else if (GCFStruct_AppendStringFV(gcf, key_bdAddr, m->bdAddr) != 0) {
                GCFStruct_FreeGCFStruct(gcf);
                CDispatcher_SendError2Router(m->owner, msg_bdAddrFailed);
            } else if (CDispatcher_SendGCFStruct2Router(m->owner, gcf) != 0) {
                GCFStruct_FreeGCFStruct(gcf);
                CDispatcher_SendError2Router(m->owner, msg_sendFailed);
            } else
                ret = 0;
        }
    }
    return ret;
}
