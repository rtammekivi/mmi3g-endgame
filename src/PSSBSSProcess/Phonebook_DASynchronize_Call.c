/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PB {
    void *owner;
    char pad4[4];
    void *sysCallMgr;
    char pad0c[0x20 - 0x0c];
    char router[0x60 - 0x20];
    char daPrefix[0xb8 - 0x60];
    char bdAddr[1];
};

void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_GetNextCallId(void *mgr, int *id) __asm__("FUN_08046fb4");
int GCFStruct_CreateCallHeader(const char *router, const char *name, int callId, void **gcf) __asm__("FUN_0804752c");
int PbType_toStr(int type, const char **str) __asm__("FUN_0805c570");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");

extern const char d_0825abb3[] __asm__("d_0825abb3");
extern const char msg_badCallId[] __asm__("s_0825f984");
extern const char str_sysCall[] __asm__("s_0825e910");
extern const char msg_tooLong[] __asm__("s_0825f9c4");
extern const char msg_callIdFailed[] __asm__("s_0825fa20");
extern const char msg_headerFailed[] __asm__("s_0825fa74");
extern const char msg_typeFailed[] __asm__("s_0825fac8");
extern const char key_phonebookType[] __asm__("s_0825e470");
extern const char msg_typeAppendFailed[] __asm__("s_0825fb0c");
extern const char key_bdAddr[] __asm__("s_0825fb5c");
extern const char msg_bdAddrFailed[] __asm__("s_0825fb64");
extern const char msg_sendFailed[] __asm__("s_0825fbb0");

int Phonebook_DASynchronize_Call(struct PB *m, int type, int *pCallId) __asm__("FUN_0805f8f4");

int Phonebook_DASynchronize_Call(struct PB *m, int type, int *pCallId)
{
    int ret = 1;
    char name[64];
    void *gcf = 0;
    const char *typeStr;

    name[0] = d_0825abb3[1];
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
            else if (PbType_toStr(type, &typeStr) != 0) {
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
