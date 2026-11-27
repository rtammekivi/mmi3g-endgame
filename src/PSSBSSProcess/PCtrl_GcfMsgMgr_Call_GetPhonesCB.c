/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GCFStruct;

struct PCtrl_Phone {
    int used;
    char name[0x40];
    int type;
    int disposition;
    char pad4c[0x14c - 0x4c];
};

struct PCtrl {
    void *owner;
    char pad4[0x14 - 4];
    unsigned int nPhones;
    struct PCtrl_Phone *phones;
};

struct PCtrlGetPhonesData {
    struct PCtrl *pc;
    struct GCFStruct *gcf;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int CDispatcher_SendGCFStruct2Router(void *owner, struct GCFStruct *gcf) __asm__("FUN_08048134");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFStruct_FreeGCFStruct(struct GCFStruct *gcf) __asm__("FUN_08047c2c");
int GCFStruct_InitListFV(void **list, const char *name) __asm__("FUN_08048738");
int StringList_Append(void *list, const char *s) __asm__("FUN_08046a3c");
int StringList_Destroy(void *list) __asm__("FUN_080484b4");
int GCFStruct_AppendFV(struct GCFStruct *gcf, void *list) __asm__("FUN_080471ac");
int GCFStruct_AppendIdentListFV(void *list, const char *ident) __asm__("FUN_08047388");
int GCFStruct_AppendIdentFV(struct GCFStruct *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int PCtrl_GetPhoneTypeString(int value, const char **s) __asm__("FUN_08149614");
int PCtrl_GetPhoneDispositionString(int value, const char **s) __asm__("FUN_0814964c");
int PCtrl_SendGCFResp(struct PCtrl *pc, struct GCFStruct *gcf, const char *name, const char *value) __asm__("FUN_08149a3c");
void PCtrl_GcfMsgMgr_Call_GetPhonesCB(void *pv, int cmd) __asm__("FUN_08140d64");

extern const char str_pcOk[] __asm__("s_0833638c");
extern const char str_pcError[] __asm__("s_0833625c");
extern const char str_result[] __asm__("s_08336490");
extern const char str_phoneName[] __asm__("s_083368d8");
extern const char msg_gpInitName[] __asm__("s_083368e4");
extern const char msg_gpAppendStringList[] __asm__("s_0833693c");
extern const char msg_gpAppendFV[] __asm__("s_08336998");
extern const char str_phoneType[] __asm__("s_083369e8");
extern const char msg_gpInitType[] __asm__("s_083369f4");
extern const char msg_gpTypeString[] __asm__("s_08336a4c");
extern const char msg_gpAppendIdentList[] __asm__("s_08336aa0");
extern const char msg_gpAppendFV2[] __asm__("s_08336af8");
extern const char str_phoneDisposition[] __asm__("s_08336b48");
extern const char msg_gpInitDisposition[] __asm__("s_08336b5c");
extern const char msg_gpDispositionString[] __asm__("s_08336bbc");
extern const char msg_gpAppendIdentList2[] __asm__("s_08336c18");
extern const char msg_gpAppendIdent[] __asm__("s_08336c70");
extern const char msg_gpSendGCF[] __asm__("s_08336ccc");
extern const char msg_gpSendResp[] __asm__("s_08336d28");
extern const char msg_gpAborted[] __asm__("s_08336d78");
extern const char msg_gpDiscarded[] __asm__("s_08336dc8");

void PCtrl_GcfMsgMgr_Call_GetPhonesCB(void *pv, int cmd)
{
    struct PCtrlGetPhonesData *pData = pv;
    int ret = 0;
    void *names = 0;
    void *types = 0;
    const char *str;
    void *disps = 0;
    const char *result = str_pcOk;
    unsigned int i;

    str = 0;

    if (pv == 0)
        return;
    if (pData->pc != 0) {
        if (cmd == 1) {
            if (GCFStruct_InitListFV(&names, str_phoneName) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(pData->pc->owner, msg_gpInitName);
            } else {
                for (i = 0; i < pData->pc->nPhones; i++) {
                    if (pData->pc->phones[i].used == 0) {
                        if (StringList_Append(names, pData->pc->phones[i].name) != 0) {
                            ret = 1;
                            i = pData->pc->nPhones;
                            CDispatcher_SendError2Router(pData->pc->owner, msg_gpAppendStringList);
                        }
                    }
                }
                if (ret == 0) {
                    if (GCFStruct_AppendFV(pData->gcf, names) != 0) {
                        ret = 1;
                        StringList_Destroy(names);
                        CDispatcher_SendError2Router(pData->pc->owner, msg_gpAppendFV);
                    }
                } else
                    StringList_Destroy(names);
            }
            if (ret == 0) {
                if (GCFStruct_InitListFV(&types, str_phoneType) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(pData->pc->owner, msg_gpInitType);
                } else {
                    for (i = 0; i < pData->pc->nPhones; i++) {
                        if (pData->pc->phones[i].used == 0) {
                            if (PCtrl_GetPhoneTypeString(pData->pc->phones[i].type, &str) != 0) {
                                ret = 1;
                                CDispatcher_SendError2Router(pData->pc->owner, msg_gpTypeString);
                            } else if (GCFStruct_AppendIdentListFV(types, str) != 0) {
                                ret = 1;
                                i = pData->pc->nPhones;
                                CDispatcher_SendError2Router(pData->pc->owner, msg_gpAppendIdentList);
                            }
                        }
                    }
                    if (ret == 0) {
                        if (GCFStruct_AppendFV(pData->gcf, types) != 0) {
                            ret = 1;
                            StringList_Destroy(types);
                            CDispatcher_SendError2Router(pData->pc->owner, msg_gpAppendFV2);
                        }
                    } else
                        StringList_Destroy(types);
                }
            }
            if (ret == 0) {
                if (GCFStruct_InitListFV(&disps, str_phoneDisposition) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(pData->pc->owner, msg_gpInitDisposition);
                } else {
                    for (i = 0; i < pData->pc->nPhones; i++) {
                        if (pData->pc->phones[i].used == 0) {
                            if (PCtrl_GetPhoneDispositionString(pData->pc->phones[i].disposition, &str) != 0) {
                                ret = 1;
                                CDispatcher_SendError2Router(pData->pc->owner, msg_gpDispositionString);
                            } else if (GCFStruct_AppendIdentListFV(disps, str) != 0) {
                                ret = 1;
                                i = pData->pc->nPhones;
                                CDispatcher_SendError2Router(pData->pc->owner, msg_gpAppendIdentList2);
                            }
                        }
                    }
                    if (ret == 0) {
                        if (GCFStruct_AppendFV(pData->gcf, disps) != 0) {
                            ret = 1;
                            StringList_Destroy(disps);
                            CDispatcher_SendError2Router(pData->pc->owner, msg_gpAppendFV);
                        }
                    } else
                        StringList_Destroy(disps);
                }
            }
            if (ret != 0)
                result = str_pcError;
            if (GCFStruct_AppendIdentFV(pData->gcf, str_result, result) != 0)
                CDispatcher_SendError2Router(pData->pc->owner, msg_gpAppendIdent);
            else if (CDispatcher_SendGCFStruct2Router(pData->pc->owner, pData->gcf) != 0)
                CDispatcher_SendError2Router(pData->pc->owner, msg_gpSendGCF);
            else
                pData->gcf = 0;
        } else if (cmd == 2) {
            if (PCtrl_SendGCFResp(pData->pc, pData->gcf, str_result, str_pcError) != 0)
                CDispatcher_SendError2Router(pData->pc->owner, msg_gpSendResp);
            else
                pData->gcf = 0;
            CDispatcher_SendInfo2Router(pData->pc->owner, msg_gpAborted);
        } else
            CDispatcher_SendInfo2Router(pData->pc->owner, msg_gpDiscarded);
    }
    if (pData->gcf != 0)
        GCFStruct_FreeGCFStruct(pData->gcf);
    internStarRec_PAL_free(pData);
}
