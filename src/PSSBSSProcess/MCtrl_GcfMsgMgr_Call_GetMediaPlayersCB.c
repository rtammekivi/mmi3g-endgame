/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GCFStruct;

struct MCtrl_inst {
    int busy;
    char name[0x40];
    int type;
    char pad48[0x1a0 - 0x48];
};

struct MCtrl {
    void *owner;
    char pad4[0x10 - 4];
    unsigned int count;
    struct MCtrl_inst *inst;
};

struct MCtrl_sysCallData {
    struct MCtrl *m;
    struct GCFStruct *gcf;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendWarning2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int CDispatcher_SendGCFStruct2Router(void *owner, struct GCFStruct *gcf) __asm__("FUN_08048134");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFStruct_FreeGCFStruct(struct GCFStruct *gcf) __asm__("FUN_08047c2c");
int GCFStruct_InitListFV(void **list, const char *name) __asm__("FUN_08048738");
int StringList_Append(void *list, const char *s) __asm__("FUN_08046a3c");
int StringList_Destroy(void *list) __asm__("FUN_080484b4");
int GCFStruct_AppendFV(struct GCFStruct *gcf, void *list) __asm__("FUN_080471ac");
int GCFStruct_AppendIdentListFV(void *list, const char *ident) __asm__("FUN_08047388");
int GCFStruct_AppendIdentFV(struct GCFStruct *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int MCtrl_GetMediaTypeString(int value, const char **s) __asm__("FUN_081fb924");
int MCtrl_SendGCFResp(struct MCtrl *m, struct GCFStruct *gcf, const char *name, const char *value) __asm__("FUN_081fbbc4");
void MCtrl_GcfMsgMgr_Call_GetMediaPlayersCB(void *pv, int cmd) __asm__("FUN_0822a2e0");

extern const char str_mediaCtrlOk[] __asm__("s_083913f0");
extern const char str_mediaCtrlError[] __asm__("s_083916a0");
extern const char str_result[] __asm__("s_083916b4");
extern const char str_mediaName[] __asm__("s_08391400");
extern const char msg_InitFV[] __asm__("s_0839140c");
extern const char msg_AppendStringList[] __asm__("s_0839146c");
extern const char msg_AppendFV[] __asm__("s_083914cc");
extern const char msg_InitFV2[] __asm__("s_08391530");
extern const char msg_AppendFV2[] __asm__("s_0839164c");
extern const char str_mediaType[] __asm__("s_08391524");
extern const char msg_MediaType[] __asm__("s_08391590");
extern const char msg_AppendIdentList[] __asm__("s_083915ec");
extern const char msg_AppendIdent[] __asm__("s_083916bc");
extern const char msg_SendGCF[] __asm__("s_0839171c");
extern const char msg_SendResp[] __asm__("s_08391780");
extern const char msg_Aborted[] __asm__("s_083917d4");
extern const char msg_Discarded[] __asm__("s_08391830");

void MCtrl_GcfMsgMgr_Call_GetMediaPlayersCB(void *pv, int cmd)
{
    struct MCtrl_sysCallData *pData = pv;
    int ret = 0;
    void *names = 0;
    void *types = 0;
    const char *typeStr = 0;
    const char *result = str_mediaCtrlOk;
    unsigned int i;

    if (pv == 0)
        return;
    if (pData->m != 0) {
        if (cmd == 1) {
            if (GCFStruct_InitListFV(&names, str_mediaName) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(pData->m->owner, msg_InitFV);
            } else {
                for (i = 0; i < pData->m->count; i++) {
                    if (pData->m->inst[i].busy == 0 && StringList_Append(names, pData->m->inst[i].name) != 0) {
                        ret = 1;
                        i = pData->m->count;
                        CDispatcher_SendError2Router(pData->m->owner, msg_AppendStringList);
                    }
                }
                if (ret == 0) {
                    if (GCFStruct_AppendFV(pData->gcf, names) != 0) {
                        ret = 1;
                        StringList_Destroy(names);
                        CDispatcher_SendError2Router(pData->m->owner, msg_AppendFV);
                    }
                } else
                    StringList_Destroy(names);
            }
            if (ret == 0) {
                if (GCFStruct_InitListFV(&types, str_mediaType) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(pData->m->owner, msg_InitFV2);
                } else {
                    for (i = 0; i < pData->m->count; i++) {
                        if (pData->m->inst[i].busy != 0)
                            ;
                        else if (MCtrl_GetMediaTypeString(pData->m->inst[i].type, &typeStr) != 0) {
                            ret = 1;
                            CDispatcher_SendError2Router(pData->m->owner, msg_MediaType);
                        } else if (GCFStruct_AppendIdentListFV(types, typeStr) != 0) {
                            ret = 1;
                            i = pData->m->count;
                            CDispatcher_SendError2Router(pData->m->owner, msg_AppendIdentList);
                        }
                    }
                    if (ret == 0) {
                        if (GCFStruct_AppendFV(pData->gcf, types) != 0) {
                            ret = 1;
                            StringList_Destroy(types);
                            CDispatcher_SendError2Router(pData->m->owner, msg_AppendFV2);
                        }
                    } else
                        StringList_Destroy(types);
                }
            }
            if (ret != 0)
                result = str_mediaCtrlError;
            if (GCFStruct_AppendIdentFV(pData->gcf, str_result, result) != 0) {
                CDispatcher_SendError2Router(pData->m->owner, msg_AppendIdent);
            } else if (CDispatcher_SendGCFStruct2Router(pData->m->owner, pData->gcf) != 0)
                CDispatcher_SendError2Router(pData->m->owner, msg_SendGCF);
            else
                pData->gcf = 0;
        } else if (cmd == 2) {
            if (MCtrl_SendGCFResp(pData->m, pData->gcf, str_result, str_mediaCtrlError) != 0)
                CDispatcher_SendError2Router(pData->m->owner, msg_SendResp);
            else
                pData->gcf = 0;
            CDispatcher_SendWarning2Router(pData->m->owner, msg_Aborted);
        } else
            CDispatcher_SendWarning2Router(pData->m->owner, msg_Discarded);
    }
    if (pData->gcf != 0)
        GCFStruct_FreeGCFStruct(pData->gcf);
    internStarRec_PAL_free(pData);
}
