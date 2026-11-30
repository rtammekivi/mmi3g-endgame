/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PB {
    void *owner;
    char pad4[4];
    void *sysCallMgr;
    char pad0c[0x20 - 0x0c];
    char router[0x2b8 - 0x20];
    char phonePrefix[1];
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
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");

extern const char d_0825abb3[] __asm__("d_0825abb3");
extern const char str_sysCall[] __asm__("s_0825dd34");
extern const char msg_tooLong[] __asm__("s_0825dd48");
extern const char msg_callIdFailed[] __asm__("s_0825dda4");
extern const char msg_headerFailed[] __asm__("s_0825ddf8");
extern const char msg_typeFailed[] __asm__("s_0825de50");
extern const char key_phonebook[] __asm__("s_0825de9c");
extern const char msg_appendFailed[] __asm__("s_0825dea8");
extern const char msg_sendFailed[] __asm__("s_0825defc");

int PB_PhoneDownloadPhonebook_Call(struct PB *m, int type) __asm__("FUN_0805e824");

int PB_PhoneDownloadPhonebook_Call(struct PB *m, int type)
{
    int ret = 1;
    char name[128];
    void *gcf = 0;
    int callId = 0;
    const char *typeStr;

    name[0] = d_0825abb3[1];
    memset(name + 1, 0, sizeof(name) - 1);
    typeStr = 0;
    if (m != 0) {
        if (StarRec_PAL_strlen(m->phonePrefix) + StarRec_PAL_strlen(str_sysCall) > 127)
            CDispatcher_SendError2Router(m->owner, msg_tooLong);
        else if (SysCallMgr_GetNextCallId(m->sysCallMgr, &callId) != 0)
            CDispatcher_SendError2Router(m->owner, msg_callIdFailed);
        else {
            StarRec_PAL_strcpy(name, m->phonePrefix);
            StarRec_PAL_strcat(name, str_sysCall);
            if (GCFStruct_CreateCallHeader(m->router, name, callId, &gcf) != 0)
                CDispatcher_SendError2Router(m->owner, msg_headerFailed);
            else if (PbType_toStr(type, &typeStr) != 0) {
                GCFStruct_FreeGCFStruct(gcf);
                CDispatcher_SendError2Router(m->owner, msg_typeFailed);
            } else if (GCFStruct_AppendIdentFV(gcf, key_phonebook, typeStr) != 0) {
                GCFStruct_FreeGCFStruct(gcf);
                CDispatcher_SendError2Router(m->owner, msg_appendFailed);
            } else if (CDispatcher_SendGCFStruct2Router(m->owner, gcf) != 0) {
                GCFStruct_FreeGCFStruct(gcf);
                CDispatcher_SendError2Router(m->owner, msg_sendFailed);
            } else
                ret = 0;
        }
    }
    return ret;
}
