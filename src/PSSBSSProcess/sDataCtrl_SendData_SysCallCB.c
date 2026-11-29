/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DataCtrl {
    void *owner;
    char pad4[0x4c - 4];
    struct gcfMsgMgr *gcfMsgMgr;
};

struct RcssNode {
    struct RcssNode *next;
    char pad4[0x14 - 4];
    void *value;
};

struct DataCtrl_sendData {
    struct DataCtrl *m;
    void *resp;
    void *list;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFMsgMgr_InsertSysCall(void *mgr, int id, void *ctx, void (*cb)(void)) __asm__("FUN_080472a8");
int DataCtrl_Common_SysCallResp(struct DataCtrl *m, void *resp, const char *name, const char *value) __asm__("FUN_08060dc8");
int GCFStruct_GetNextFV4Name(struct RcssNode *root, const char *name, struct RcssNode **node) __asm__("FUN_08047660");
int GCFStruct_CountListElements(struct RcssNode *node, int *count) __asm__("FUN_080492d0");
int GCFStruct_InitListFV(void **list, const char *name) __asm__("FUN_08048738");
int StringList_Append(void *list, void *s) __asm__("FUN_08046a3c");
int StringList_Destroy(void *list) __asm__("FUN_080484b4");
void DCtrl_GcfMsgMgr_Call_SendDataCB(void) __asm__("FUN_080b4f0c");

extern const char msg_noCall[] __asm__("s_08261d78");
extern const char msg_badType[] __asm__("s_08261dbc");
extern const char msg_respFailed[] __asm__("s_08261df4");
extern const char msg_mallocFailed[] __asm__("s_08261e48");
extern const char str_data[] __asm__("s_08261e94");
extern const char msg_copyFailed[] __asm__("s_08261e9c");
extern const char msg_insertFailed[] __asm__("s_08261ef0");
extern const char str_error[] __asm__("s_08261f30");
extern const char str_dataCtrlError[] __asm__("s_08261b6c");
extern const char msg_sendFailed[] __asm__("s_08261f38");

int sDataCtrl_SendData_SysCallCB(struct DataCtrl *m, int *call) __asm__("FUN_080610d0");

static int sDataCtrl_CopyFVStringList(int *call, void **list)
{
    struct RcssNode *fv = 0;
    int ret = 0;
    int count = 0;
    struct RcssNode *n;

    if (list == 0)
        ret = 1;
    else {
        *list = 0;
        if (GCFStruct_GetNextFV4Name((struct RcssNode *)call[6], str_data, &fv) != 0)
            ret = 1;
        else if (GCFStruct_CountListElements(fv, &count) != 0)
            ret = 1;
        else if (GCFStruct_InitListFV(list, str_data) != 0)
            ret = 1;
        else if (count > 0) {
            n = fv->value;
            while (n != 0) {
                if (StringList_Append(*list, n->value) != 0) {
                    StringList_Destroy(*list);
                    *list = n = 0;
                    ret = 1;
                } else
                    n = n->next;
            }
        }
    }
    return ret;
}

int sDataCtrl_SendData_SysCallCB(struct DataCtrl *m, int *call)
{
    int ret = 0;
    void *resp = 0;
    struct DataCtrl_sendData *sc;

    if (m == 0)
        ret = 1;
    else if (call == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noCall);
    } else if (call[0] != 1) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badType);
    } else if (GCFStruct_CreateRespHeader(call, &resp) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_respFailed);
    } else {
        sc = internStarRec_PAL_malloc(sizeof(*sc));
        if (sc == 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_mallocFailed);
        } else {
            sc->list = 0;
            sc->m = m;
            sc->resp = resp;
            if (sDataCtrl_CopyFVStringList(call, &sc->list) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_copyFailed);
            } else if (GCFMsgMgr_InsertSysCall(m->gcfMsgMgr, call[2], sc, DCtrl_GcfMsgMgr_Call_SendDataCB) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_insertFailed);
            } else
                sc = 0;
            if (ret == 1) {
                if (DataCtrl_Common_SysCallResp(m, resp, str_error, str_dataCtrlError) == 1) {
                    GCFStruct_FreeGCFStruct(resp);
                    CDispatcher_SendError2Router(m->owner, msg_sendFailed);
                }
            }
            if (sc != 0) {
                if (sc->list != 0)
                    internStarRec_PAL_free(sc->list);
                internStarRec_PAL_free(sc);
            }
        }
    }
    return ret;
}
