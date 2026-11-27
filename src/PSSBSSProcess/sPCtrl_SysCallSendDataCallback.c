/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PhoneCtrl {
    void *owner;
    char pad4[0x20 - 4];
    void *gcfMsgMgr;
};

struct gcf_node {
    struct gcf_node *next;
    int pad[3];
    int type;
    void *value;
};

struct gcf {
    int type;
    int pad4;
    int id;
    int padc[3];
    struct gcf_node *root;
};

struct PhoneCtrl_sendData {
    struct PhoneCtrl *m;
    void *resp;
    void *list;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
int GCFStruct_GetNextFV4Name(struct gcf_node *root, const char *name, struct gcf_node **node) __asm__("FUN_08047660");
int GCFStruct_CountListElements(struct gcf_node *node, int *count) __asm__("FUN_080492d0");
int StringList_Create(void **list, const char *name) __asm__("FUN_08048738");
int StringList_Append(void *list, void *s) __asm__("FUN_08046a3c");
int StringList_Destroy(void *list) __asm__("FUN_080484b4");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFMsgMgr_InsertSysCall(void *mgr, int id, void *ctx, void (*cb)(void)) __asm__("FUN_080472a8");
int PhoneCtrl_SendGCFResp(struct PhoneCtrl *m, void *resp, const char *name, const char *value) __asm__("FUN_08149a3c");
void PCtrl_GcfMsgMgr_Call_SendDataCB(void) __asm__("FUN_08140b30");

extern const char msg_noCall[] __asm__("s_08343de4");
extern const char msg_badType[] __asm__("s_08343e2c");
extern const char msg_respFailed[] __asm__("s_08343e64");
extern const char msg_mallocFailed[] __asm__("s_08343eb8");
extern const char str_data[] __asm__("s_08343f08");
extern const char msg_copyFailed[] __asm__("s_08343f10");
extern const char msg_insertFailed[] __asm__("s_08343f64");
extern const char str_error[] __asm__("s_08343fa8");
extern const char str_phoneCtrlError[] __asm__("s_083437ec");
extern const char msg_sendFailed[] __asm__("s_08343fb0");

static int sPCtrl_CopyFVStringList(void **list, struct gcf *call)
{
    int err = 0;
    struct gcf_node *node = 0;
    int count = 0;
    struct gcf_node *n;

    if (list == 0)
        err = 1;
    else {
        *list = 0;
        if (GCFStruct_GetNextFV4Name(call->root, str_data, &node) != 0)
            err = 1;
        else if (GCFStruct_CountListElements(node, &count) != 0)
            err = 1;
        else if (StringList_Create(list, str_data) != 0)
            err = 1;
        else if (count > 0) {
            n = node->value;
            while (n != 0) {
                if (StringList_Append(*list, n->value) != 0) {
                    StringList_Destroy(*list);
                    *list = n = 0;
                    err = 1;
                } else
                    n = n->next;
            }
        }
    }
    return err;
}

int sPCtrl_SysCallSendDataCallback(struct PhoneCtrl *m, struct gcf *call) __asm__("FUN_08149fe4");

int sPCtrl_SysCallSendDataCallback(struct PhoneCtrl *m, struct gcf *call)
{
    int ret = 0;
    void *resp = 0;
    struct PhoneCtrl_sendData *sd;

    if (m == 0)
        ret = 1;
    else if (call == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noCall);
    } else if (call->type != 1) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badType);
    } else if (GCFStruct_CreateRespHeader(call, &resp) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_respFailed);
    } else {
        sd = internStarRec_PAL_malloc(sizeof(*sd));
        if (sd == 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_mallocFailed);
        } else {
            sd->list = 0;
            sd->resp = resp;
            sd->m = m;
            if (sPCtrl_CopyFVStringList(&sd->list, call) != 0) {
                internStarRec_PAL_free(sd);
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_copyFailed);
            } else if (GCFMsgMgr_InsertSysCall(m->gcfMsgMgr, call->id, sd, PCtrl_GcfMsgMgr_Call_SendDataCB) != 0) {
                internStarRec_PAL_free(sd);
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_insertFailed);
            }
            if (ret != 0 && PhoneCtrl_SendGCFResp(m, resp, str_error, str_phoneCtrlError) != 0) {
                ret = 1;
                StringList_Destroy(sd->list);
                internStarRec_PAL_free(sd);
                GCFStruct_FreeGCFStruct(resp);
                CDispatcher_SendError2Router(m->owner, msg_sendFailed);
            }
        }
    }
    return ret;
}



