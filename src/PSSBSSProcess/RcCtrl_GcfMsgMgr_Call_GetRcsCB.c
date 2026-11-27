/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GCFStruct;

struct RcData {
    char name[0x40];
    int disposition;
    char pad44[0xf0 - 0x44];
};

struct RcCtrl {
    void *owner;
    char pad4[0x10 - 4];
    unsigned int nRcData;
    struct RcData *rcData;
};

struct RcGetRcsData {
    struct RcCtrl *rc;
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
int RcDispos_ToString(int value, const char **s) __asm__("FUN_08102bcc");
int RcCtrl_SendGCFResp(struct RcCtrl *rc, struct GCFStruct *gcf, const char *name, const char *value) __asm__("FUN_08102de0");
void RcCtrl_GcfMsgMgr_Call_GetRcsCB(void *pv, int cmd) __asm__("FUN_0811c410");

extern const char str_rcCtrlOk[] __asm__("s_08308874");
extern const char str_rcCtrlError[] __asm__("s_08308480");
extern const char str_result[] __asm__("s_083088cc");
extern const char str_rcName[] __asm__("s_08308f78");
extern const char msg_grInitFV[] __asm__("s_08308f88");
extern const char msg_grAppendStringList[] __asm__("s_08308fd4");
extern const char msg_grAppendFV[] __asm__("s_0830902c");
extern const char str_rcDisposition[] __asm__("s_0830907c");
extern const char msg_grDisposition[] __asm__("s_08309094");
extern const char msg_grAppendIdentList[] __asm__("s_083090ec");
extern const char msg_grAppendIdent[] __asm__("s_08309144");
extern const char msg_grSendGCF[] __asm__("s_08309198");
extern const char msg_grSendResp[] __asm__("s_083091f4");
extern const char msg_grAborted[] __asm__("s_08309244");
extern const char msg_grDiscarded[] __asm__("s_08309294");

void RcCtrl_GcfMsgMgr_Call_GetRcsCB(void *pv, int cmd)
{
    struct RcGetRcsData *pData = pv;
    int ret = 0;
    void *names = 0;
    void *disps = 0;
    const char *disp = 0;
    const char *result = str_rcCtrlOk;
    unsigned int i;

    if (pv == 0)
        return;
    if (pData->rc != 0) {
        if (cmd == 1) {
            if (GCFStruct_InitListFV(&names, str_rcName) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(pData->rc->owner, msg_grInitFV);
            } else {
                for (i = 0; i < pData->rc->nRcData; i++) {
                    if (StringList_Append(names, pData->rc->rcData[i].name) != 0) {
                        ret = 1;
                        i = pData->rc->nRcData;
                        CDispatcher_SendError2Router(pData->rc->owner, msg_grAppendStringList);
                    }
                }
                if (ret == 0) {
                    if (GCFStruct_AppendFV(pData->gcf, names) != 0) {
                        ret = 1;
                        StringList_Destroy(names);
                        CDispatcher_SendError2Router(pData->rc->owner, msg_grAppendFV);
                    }
                } else
                    StringList_Destroy(names);
            }
            if (ret == 0) {
                if (GCFStruct_InitListFV(&disps, str_rcDisposition) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(pData->rc->owner, msg_grInitFV);
                } else {
                    for (i = 0; i < pData->rc->nRcData; i++) {
                        if (RcDispos_ToString(pData->rc->rcData[i].disposition, &disp) != 0) {
                            ret = 1;
                            CDispatcher_SendError2Router(pData->rc->owner, msg_grDisposition);
                        } else if (GCFStruct_AppendIdentListFV(disps, disp) != 0) {
                            ret = 1;
                            i = pData->rc->nRcData;
                            CDispatcher_SendError2Router(pData->rc->owner, msg_grAppendIdentList);
                        }
                    }
                    if (ret == 0) {
                        if (GCFStruct_AppendFV(pData->gcf, disps) != 0) {
                            ret = 1;
                            StringList_Destroy(disps);
                            CDispatcher_SendError2Router(pData->rc->owner, msg_grAppendFV);
                        }
                    } else
                        StringList_Destroy(disps);
                }
            }
            if (ret != 0)
                result = str_rcCtrlError;
            if (GCFStruct_AppendIdentFV(pData->gcf, str_result, result) != 0) {
                GCFStruct_FreeGCFStruct(pData->gcf);
                CDispatcher_SendError2Router(pData->rc->owner, msg_grAppendIdent);
            } else if (CDispatcher_SendGCFStruct2Router(pData->rc->owner, pData->gcf) != 0)
                CDispatcher_SendError2Router(pData->rc->owner, msg_grSendGCF);
            else
                pData->gcf = 0;
        } else if (cmd == 2) {
            if (RcCtrl_SendGCFResp(pData->rc, pData->gcf, str_result, str_rcCtrlError) != 0)
                CDispatcher_SendError2Router(pData->rc->owner, msg_grSendResp);
            else
                pData->gcf = 0;
            CDispatcher_SendInfo2Router(pData->rc->owner, msg_grAborted);
        } else
            CDispatcher_SendInfo2Router(pData->rc->owner, msg_grDiscarded);
    }
    if (pData->gcf != 0)
        GCFStruct_FreeGCFStruct(pData->gcf);
    internStarRec_PAL_free(pData);
}
