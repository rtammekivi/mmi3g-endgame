/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PDIParserInfo {
    char pad00[16];
    int (*getStatistics)(void *parser, void *stats);
    char pad14[44 - 20];
    void *parser;
};

struct PDIStatistics {
    int pad0;
    int pad4;
    int count;
    char pad0c[24 - 12];
};

struct VCard {
    void *owner;
    char pad04[24 - 4];
    void *oacore;
    char pad1c[32 - 28];
    struct PDIParserInfo *parserInfo;
    char pad24[40 - 36];
    unsigned int flags;
    char service[64 - 44];
    int handle;
    char pad44[72 - 68];
    int importA;
    char pad4c[80 - 76];
    int objectId;
    char pad54[104 - 84];
    int count;
    int importB;
};

struct VCard_callCtx {
    struct VCard *m;
    void *req;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int ObjectAccessCore_Object_Delete(void *db, int id) __asm__("FUN_080760c4");
int ObjectAccessCore_Commit(void *db, const char *name) __asm__("FUN_08079f1c");
int ObjectAccessCore_Rollback(void *db, const char *name) __asm__("FUN_08079f9c");
int sVCardDyn_ParserDeInit(struct VCard *vc) __asm__("FUN_0809bb4c");
int sVCardDyn_ClearMsgQueue(struct VCard *vc) __asm__("FUN_0809c200");
int VCardDyn_DAClose_Call(struct VCard *vc) __asm__("FUN_0809eec8");
int VCardDyn_ImportCompleted_Event(struct VCard *vc, int a, int b, int c) __asm__("FUN_0809f2d0");
int VCardDyn_BssOppClientDisconnect_Call(struct VCard *vc, const char *address, int handle) __asm__("FUN_0809f638");
int VCardDyn_BssOppServerDisconnect_Call(struct VCard *vc, int handle) __asm__("FUN_080a0538");
int VcardResult_toStr(int v, const char **out) __asm__("FUN_080a0784");
int VCardDyn_Common_SysCallResp(struct VCard *m, void *resp, const char *name, const char *value) __asm__("FUN_080a0cc8");

extern const char str_systemError[] __asm__("s_082b468c");
extern const char trans_import[] __asm__("s_082b47f8");
extern const char id_result[] __asm__("s_082b48f4");
extern const char str_aborted[] __asm__("s_082b4954");
extern const char msg_lateDeinit[] __asm__("s_082b7684");
extern const char msg_noParserInfo[] __asm__("s_082b76b8");
extern const char msg_statistics[] __asm__("s_082b76f0");
extern const char msg_serverDisconnect[] __asm__("s_082b7730");
extern const char msg_deleteFailed[] __asm__("s_082b777c");
extern const char msg_deleted[] __asm__("s_082b77d4");
extern const char msg_nothingToDelete[] __asm__("s_082b7818");
extern const char msg_committed[] __asm__("s_082b7860");
extern const char msg_commitFailed[] __asm__("s_082b7894");
extern const char msg_rollback[] __asm__("s_082b78e0");
extern const char msg_badState[] __asm__("s_082b7914");
extern const char msg_resultString[] __asm__("s_082b7938");
extern const char msg_respFailed[] __asm__("s_082b7990");
extern const char msg_abortRespFailed[] __asm__("s_082b79e8");
extern const char msg_aborted[] __asm__("s_082b7a40");
extern const char msg_discarded[] __asm__("s_082b7a8c");

void VCardDyn_GcfMsgMgr_Call_CloseCB(void *arg, int status) __asm__("FUN_0809dae0");

static void sVCardDyn_deleteCurrentObject(struct VCard *vc)
{
    if (vc == 0)
        return;
    if (vc->objectId != 0) {
        if (ObjectAccessCore_Object_Delete(vc->oacore, vc->objectId) != 1)
            CDispatcher_SendError2Router(vc->owner, msg_deleteFailed);
        else
            CDispatcher_SendInfo2Router(vc->owner, msg_deleted);
    } else
        CDispatcher_SendInfo2Router(vc->owner, msg_nothingToDelete);
}

static int sVCardDyn_Close(struct VCard *vc)
{
    int state = 1;
    struct PDIStatistics stats;
    unsigned int mask;

    do {
        switch (state) {
        case 1:
            if ((vc->flags & (mask = 0x200)) != 0) {
                CDispatcher_SendInfo2Router(vc->owner, msg_lateDeinit);
                if (vc->parserInfo == 0) {
                    CDispatcher_SendError2Router(vc->owner, msg_noParserInfo);
                    state = 2;
                    break;
                }
                if (vc->parserInfo->getStatistics(vc->parserInfo->parser, &stats) != 0)
                    CDispatcher_SendError2Router(vc->owner, msg_statistics);
                else
                    vc->count += stats.count;
                if (sVCardDyn_ParserDeInit(vc) == 1)
                    vc->flags &= ~0x200;
            }
            state = 2;
            break;
        case 2:
            if ((vc->flags & 0x1900) == 0) {
                if (VCardDyn_BssOppServerDisconnect_Call(vc, vc->handle) != 0)
                    CDispatcher_SendError2Router(vc->owner, msg_serverDisconnect);
            }
            if ((vc->flags & 32) != 0) {
                if ((vc->flags & 16) == 0) {
                    sVCardDyn_deleteCurrentObject(vc);
                    if (ObjectAccessCore_Commit(vc->oacore, trans_import) == 1) {
                        CDispatcher_SendInfo2Router(vc->owner, msg_committed);
                        if ((vc->flags & 0x4800) != 0)
                            VCardDyn_ImportCompleted_Event(vc, 2, vc->importA, vc->importB);
                        else if ((vc->flags & 128) != 0)
                            VCardDyn_ImportCompleted_Event(vc, 1, vc->importA, vc->importB);
                        else
                            VCardDyn_ImportCompleted_Event(vc, 0, vc->importA, vc->importB);
                    } else {
                        CDispatcher_SendError2Router(vc->owner, msg_commitFailed);
                        VCardDyn_ImportCompleted_Event(vc, 2, 0, 0);
                    }
                } else {
                    if (ObjectAccessCore_Rollback(vc->oacore, trans_import) == 1)
                        CDispatcher_SendInfo2Router(vc->owner, msg_rollback);
                    VCardDyn_ImportCompleted_Event(vc, 2, 0, 0);
                }
                vc->flags &= ~32;
            }
            if ((vc->flags & (mask = 0x100)) != 0) {
                VCardDyn_BssOppClientDisconnect_Call(vc, vc->service, vc->handle);
                vc->flags &= ~0x100;
                vc->handle = -1;
            }
            if ((vc->flags & 2) != 0) {
                VCardDyn_DAClose_Call(vc);
                vc->flags &= ~2;
            }
            sVCardDyn_ClearMsgQueue(vc);
            vc->flags &= ~1;
            state = 0;
            break;
        default:
            CDispatcher_SendError2Router(vc->owner, msg_badState);
            state = 0;
            break;
        }
    } while (state != 0);
    return 1;
}

void VCardDyn_GcfMsgMgr_Call_CloseCB(void *arg, int status)
{
    struct VCard_callCtx *ctx = arg;
    const char *result = str_systemError;

    if (ctx == 0)
        return;
    if (ctx->m != 0) {
        if (status == 1) {
            if (VcardResult_toStr(sVCardDyn_Close(ctx->m), &result) == 1)
                CDispatcher_SendError2Router(ctx->m->owner, msg_resultString);
            if (VCardDyn_Common_SysCallResp(ctx->m, ctx->req, id_result, result) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_respFailed);
            else
                ctx->req = 0;
        } else if (status == 2) {
            if (VCardDyn_Common_SysCallResp(ctx->m, ctx->req, id_result, str_aborted) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_abortRespFailed);
            else
                ctx->req = 0;
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_aborted);
        } else
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_discarded);
    }
    if (ctx->req != 0)
        GCFStruct_FreeGCFStruct(ctx->req);
    internStarRec_PAL_free(ctx);
}
