/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCard {
    void *owner;
    char pad4[4];
    void *sysCallMgr;
    char pad0c[0x18 - 0x0c];
    char router[1];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_GetNextCallId(void *mgr, int *id) __asm__("FUN_08046fb4");
int GCFStruct_CreateCallHeader(const char *router, const char *name, int callId, void **gcf) __asm__("FUN_0804752c");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");

extern const char msg_badMore[] __asm__("s_08249ad0");
extern const char msg_badData[] __asm__("s_08249b10");
extern const char msg_callIdFailed[] __asm__("s_08249b50");
extern const char str_sysCall[] __asm__("s_08249ba8");
extern const char msg_headerFailed[] __asm__("s_08249bbc");
extern const char key_handle[] __asm__("s_08248880");
extern const char msg_handleFailed[] __asm__("s_08249c14");
extern const char key_more[] __asm__("s_08249c70");
extern const char msg_moreFailed[] __asm__("s_08249c78");
extern const char key_codec[] __asm__("s_08249014");
extern const char str_codecHex[] __asm__("s_08249cd4");
extern const char msg_codecFailed[] __asm__("s_08249ce0");
extern const char key_data[] __asm__("s_08249d3c");
extern const char msg_dataFailed[] __asm__("s_08249d44");
extern const char msg_sendFailed[] __asm__("s_08249da0");

int VCard_BssOppClientWrite_CallAsync(struct VCard *v, int handle, const char *pMore, const char *pData)
    __asm__("FUN_080511dc");

int VCard_BssOppClientWrite_CallAsync(struct VCard *v, int handle, const char *pMore, const char *pData)
{
    int ret = 1;
    int callId = 0;
    void *gcf = 0;

    if (v != 0) {
        if (pMore == 0)
            CDispatcher_SendError2Router(v->owner, msg_badMore);
        else if (pData == 0)
            CDispatcher_SendError2Router(v->owner, msg_badData);
        else if (SysCallMgr_GetNextCallId(v->sysCallMgr, &callId) != 0)
            CDispatcher_SendError2Router(v->owner, msg_callIdFailed);
        else if (GCFStruct_CreateCallHeader(v->router, str_sysCall, callId, &gcf) != 0)
            CDispatcher_SendError2Router(v->owner, msg_headerFailed);
        else if (GCFStruct_AppendIntFV(gcf, key_handle, handle) != 0)
            CDispatcher_SendError2Router(v->owner, msg_handleFailed);
        else if (GCFStruct_AppendIdentFV(gcf, key_more, pMore) != 0)
            CDispatcher_SendError2Router(v->owner, msg_moreFailed);
        else if (GCFStruct_AppendIdentFV(gcf, key_codec, str_codecHex) != 0)
            CDispatcher_SendError2Router(v->owner, msg_codecFailed);
        else if (GCFStruct_AppendStringFV(gcf, key_data, pData) != 0)
            CDispatcher_SendError2Router(v->owner, msg_dataFailed);
        else if (CDispatcher_SendGCFStruct2Router(v->owner, gcf) != 0) {
            GCFStruct_FreeGCFStruct(gcf);
            CDispatcher_SendError2Router(v->owner, msg_sendFailed);
        } else
            ret = 0;
    }
    return ret;
}
