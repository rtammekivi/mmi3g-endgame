/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DD {
    void *owner;
    char pad4[4];
    void *sysCallMgr;
    char pad0c[0x34 - 0x0c];
    char prefix[0x5b0 - 0x34];
    char router[1];
};

void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_GetNextCallId(void *mgr, int *id) __asm__("FUN_08046fb4");
int GCFStruct_CreateCallHeader(const char *router, const char *name, int callId, void **gcf) __asm__("FUN_0804752c");
int PbType_toStr(int storage, const char **out) __asm__("FUN_08089bc4");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");

extern const char d_0829dfba[] __asm__("d_0829dfba");
extern const char str_sysCall[] __asm__("s_0829e03c");
extern const char msg_tooLong[] __asm__("s_0829e050");
extern const char msg_callIdFailed[] __asm__("s_0829e0b0");
extern const char msg_headerFailed[] __asm__("s_0829e104");
extern const char msg_typeFailed[] __asm__("s_0829e15c");
extern const char id_phonebook[] __asm__("s_0829e1a8");
extern const char msg_appendFailed[] __asm__("s_0829e1b4");
extern const char msg_sendFailed[] __asm__("s_0829e20c");

int DD_PhoneDownloadDeviceData_Call(struct DD *m, int storage) __asm__("FUN_0808b7a8");

int DD_PhoneDownloadDeviceData_Call(struct DD *m, int storage)
{
    char name[128];
    void *gcf = 0;
    int callId = 0;
    const char *str;
    int ret = 1;

    name[0] = d_0829dfba[2];
    memset(name + 1, 0, sizeof(name) - 1);
    str = 0;
    if (m != 0) {
        if (StarRec_PAL_strlen(m->prefix) + StarRec_PAL_strlen(str_sysCall) > 127)
            CDispatcher_SendError2Router(m->owner, msg_tooLong);
        else if (SysCallMgr_GetNextCallId(m->sysCallMgr, &callId) != 0)
            CDispatcher_SendError2Router(m->owner, msg_callIdFailed);
        else {
            StarRec_PAL_strcpy(name, m->prefix);
            StarRec_PAL_strcat(name, str_sysCall);
            if (GCFStruct_CreateCallHeader(m->router, name, callId, &gcf) != 0)
                CDispatcher_SendError2Router(m->owner, msg_headerFailed);
            else if (PbType_toStr(storage, &str) != 0) {
                GCFStruct_FreeGCFStruct(gcf);
                CDispatcher_SendError2Router(m->owner, msg_typeFailed);
            } else if (GCFStruct_AppendIdentFV(gcf, id_phonebook, *&str) != 0) {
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
