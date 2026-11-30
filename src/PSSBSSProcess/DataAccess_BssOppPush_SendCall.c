/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DataAccess {
    void *owner;
    char pad04[144 - 4];
    void *sysCallMgr;
    char pad94[152 - 148];
    const char *router;
    char pad9c[0xd8 - 0x9c];
    int handle;
};

struct DA_vcExport {
    char pad0000[0x4154];
    int fileIndex;
    char pad4158[0x4160 - 0x4158];
    int callId;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_CreateCallHeader(const char *router, const char *name, int callId, void **gcf) __asm__("FUN_0804752c");
int SysCallMgr_GetNextCallId(void *mgr, int *id) __asm__("FUN_08046fb4");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");

extern const char d_underscore[] __asm__("d_082dc7c5");
extern const char id_handle[] __asm__("s_082d9f10");
extern const char id_name[] __asm__("s_082da92c");
extern const char id_type[] __asm__("s_082dbbf4");
extern const char id_length[] __asm__("s_082dbca4");
extern const char msg_noOppObject[] __asm__("s_082dc680");
extern const char msg_noParser[] __asm__("s_082dc6bc");
extern const char msg_callId[] __asm__("s_082dc6fc");
extern const char msg_callHeader[] __asm__("s_082dc750");
extern const char str_vcf[] __asm__("s_082dc7a8");
extern const char fmt_name[] __asm__("s_082dc7b0");
extern const char str_vcExport[] __asm__("s_082dc7bc");
extern const char str_mimeVCard[] __asm__("s_082dc7cc");
extern const char msg_appendMime[] __asm__("s_082dc7dc");
extern const char msg_appendName[] __asm__("s_082dc82c");
extern const char msg_appendHandle[] __asm__("s_082dc878");
extern const char msg_sendFailed[] __asm__("s_082dc8c0");

int DataAccess_BssOppPush_SendCall(struct DataAccess *m, void *opp, struct DA_vcExport *vce, const char *callName)
    __asm__("FUN_080bc080");

int DataAccess_BssOppPush_SendCall(struct DataAccess *m, void *opp, struct DA_vcExport *vce, const char *callName)
{
    int ret = 0;
    void *gcf = 0;
    int callId = 0;
    char name[32];
    int handle;

    if (m == 0)
        ret = 1;
    else if (callName == 0)
        ret = 1;
    else if (m->owner == 0)
        ret = 1;
    else if (opp == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noOppObject);
    } else if (vce == 0) {
        CDispatcher_SendError2Router(m->owner, msg_noParser);
        ret = 1;
    } else if (SysCallMgr_GetNextCallId(m->sysCallMgr, &callId) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_callId);
    } else if (GCFStruct_CreateCallHeader(m->router, callName, callId, &gcf) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_callHeader);
    } else {
        vce->callId = callId;
        handle = m->handle;
        StarRec_PAL_memset(name, 0, sizeof(name));
        StarRec_PAL_sprintf(name, fmt_name, str_vcExport, d_underscore + 3, vce->fileIndex, str_vcf);
        if (GCFStruct_AppendIntFV(gcf, id_handle, handle) != 0)
            CDispatcher_SendError2Router(m->owner, msg_appendHandle);
        else if (GCFStruct_AppendStringFV(gcf, id_type, str_mimeVCard) != 0)
            CDispatcher_SendError2Router(m->owner, msg_appendMime);
        else if (GCFStruct_AppendStringFV(gcf, id_name, name) != 0)
            CDispatcher_SendError2Router(m->owner, msg_appendName);
        else if (GCFStruct_AppendIntFV(gcf, id_length, -1) != 0)
            CDispatcher_SendError2Router(m->owner, msg_appendHandle);
        ret = 0;
        if (CDispatcher_SendGCFStruct2Router(m->owner, gcf) != 0) {
            ret = 1;
            GCFStruct_FreeGCFStruct(gcf);
            CDispatcher_SendError2Router(m->owner, msg_sendFailed);
        }
    }
    return ret;
}
