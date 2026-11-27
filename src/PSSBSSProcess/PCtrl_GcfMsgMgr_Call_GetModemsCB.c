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

struct PCtrlGetModemsData {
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
int PCtrl_GetModemTypeString(int value, const char **s) __asm__("FUN_081497b8");
int PCtrl_GetModemDispositionString(int value, const char **s) __asm__("FUN_081497f0");
int PCtrl_SendGCFResp(struct PCtrl *pc, struct GCFStruct *gcf, const char *name, const char *value) __asm__("FUN_08149a3c");
void PCtrl_GcfMsgMgr_Call_GetModemsCB(void *pv, int cmd) __asm__("FUN_08141188");

extern const char str_pcOk[] __asm__("s_0833638c");
extern const char str_pcError[] __asm__("s_0833625c");
extern const char str_result[] __asm__("s_08336490");
extern const char str_modemName[] __asm__("s_08336ef8");
extern const char msg_gmInitName[] __asm__("s_08336f04");
extern const char msg_gmAppendStringList[] __asm__("s_08336f5c");
extern const char msg_gmAppendFV[] __asm__("s_08336fb8");
extern const char str_modemType[] __asm__("s_08337008");
extern const char msg_gmInitType[] __asm__("s_08337014");
extern const char msg_gmTypeString[] __asm__("s_0833706c");
extern const char msg_gmAppendIdentList[] __asm__("s_083370c0");
extern const char msg_gmAppendFV2[] __asm__("s_08337118");
extern const char str_modemDisposition[] __asm__("s_08337168");
extern const char msg_gmInitDisposition[] __asm__("s_0833717c");
extern const char msg_gmDispositionString[] __asm__("s_083371dc");
extern const char msg_gmAppendIdentList2[] __asm__("s_08337238");
extern const char msg_gmAppendIdent[] __asm__("s_08337290");
extern const char msg_gmSendGCF[] __asm__("s_083372ec");
extern const char msg_gmSendResp[] __asm__("s_08337348");
extern const char msg_gmAborted[] __asm__("s_08337398");
extern const char msg_gmDiscarded[] __asm__("s_083373e8");

void PCtrl_GcfMsgMgr_Call_GetModemsCB(void *pv, int cmd)
{
    struct PCtrlGetModemsData *pData = pv;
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
            if (GCFStruct_InitListFV(&names, str_modemName) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(pData->pc->owner, msg_gmInitName);
            } else {
                for (i = 0; i < pData->pc->nPhones; i++) {
                    if (pData->pc->phones[i].used == 1) {
                        if (StringList_Append(names, pData->pc->phones[i].name) != 0) {
                            ret = 1;
                            i = pData->pc->nPhones;
                            CDispatcher_SendError2Router(pData->pc->owner, msg_gmAppendStringList);
                        }
                    }
                }
                if (ret == 0) {
                    if (GCFStruct_AppendFV(pData->gcf, names) != 0) {
                        ret = 1;
                        StringList_Destroy(names);
                        CDispatcher_SendError2Router(pData->pc->owner, msg_gmAppendFV);
                    }
                } else
                    StringList_Destroy(names);
            }
            if (ret == 0) {
                if (GCFStruct_InitListFV(&types, str_modemType) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(pData->pc->owner, msg_gmInitType);
                } else {
                    for (i = 0; i < pData->pc->nPhones; i++) {
                        if (pData->pc->phones[i].used == 1) {
                            if (PCtrl_GetModemTypeString(pData->pc->phones[i].type, &str) != 0) {
                                ret = 1;
                                CDispatcher_SendError2Router(pData->pc->owner, msg_gmTypeString);
                            } else if (GCFStruct_AppendIdentListFV(types, str) != 0) {
                                ret = 1;
                                i = pData->pc->nPhones;
                                CDispatcher_SendError2Router(pData->pc->owner, msg_gmAppendIdentList);
                            }
                        }
                    }
                    if (ret == 0) {
                        if (GCFStruct_AppendFV(pData->gcf, types) != 0) {
                            ret = 1;
                            StringList_Destroy(types);
                            CDispatcher_SendError2Router(pData->pc->owner, msg_gmAppendFV2);
                        }
                    } else
                        StringList_Destroy(types);
                }
            }
            if (ret == 0) {
                if (GCFStruct_InitListFV(&disps, str_modemDisposition) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(pData->pc->owner, msg_gmInitDisposition);
                } else {
                    for (i = 0; i < pData->pc->nPhones; i++) {
                        if (pData->pc->phones[i].used == 1) {
                            if (PCtrl_GetModemDispositionString(pData->pc->phones[i].disposition, &str) != 0) {
                                ret = 1;
                                CDispatcher_SendError2Router(pData->pc->owner, msg_gmDispositionString);
                            } else if (GCFStruct_AppendIdentListFV(disps, str) != 0) {
                                ret = 1;
                                i = pData->pc->nPhones;
                                CDispatcher_SendError2Router(pData->pc->owner, msg_gmAppendIdentList2);
                            }
                        }
                    }
                    if (ret == 0) {
                        if (GCFStruct_AppendFV(pData->gcf, disps) != 0) {
                            ret = 1;
                            StringList_Destroy(disps);
                            CDispatcher_SendError2Router(pData->pc->owner, msg_gmAppendFV);
                        }
                    } else
                        StringList_Destroy(disps);
                }
            }
            if (ret != 0)
                result = str_pcError;
            if (GCFStruct_AppendIdentFV(pData->gcf, str_result, result) != 0)
                CDispatcher_SendError2Router(pData->pc->owner, msg_gmAppendIdent);
            else if (CDispatcher_SendGCFStruct2Router(pData->pc->owner, pData->gcf) != 0)
                CDispatcher_SendError2Router(pData->pc->owner, msg_gmSendGCF);
            else
                pData->gcf = 0;
        } else if (cmd == 2) {
            if (PCtrl_SendGCFResp(pData->pc, pData->gcf, str_result, str_pcError) != 0)
                CDispatcher_SendError2Router(pData->pc->owner, msg_gmSendResp);
            else
                pData->gcf = 0;
            CDispatcher_SendInfo2Router(pData->pc->owner, msg_gmAborted);
        } else
            CDispatcher_SendInfo2Router(pData->pc->owner, msg_gmDiscarded);
    }
    if (pData->gcf != 0)
        GCFStruct_FreeGCFStruct(pData->gcf);
    internStarRec_PAL_free(pData);
}
