/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MediaCtrl {
    void *owner;
    char pad4[0x1c - 4];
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

struct MediaCtrl_sendData {
    struct MediaCtrl *m;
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
int MediaCtrl_SendGCFResp(struct MediaCtrl *m, void *resp, const char *name, const char *value) __asm__("FUN_081fbbc4");
void sMCtrl_SendDataDone(void) __asm__("FUN_0822a048");

extern const char msg_noCall[] __asm__("s_08389510");
extern const char msg_badType[] __asm__("s_08389558");
extern const char msg_respFailed[] __asm__("s_08389590");
extern const char msg_mallocFailed[] __asm__("s_083895e4");
extern const char str_data[] __asm__("s_08389634");
extern const char msg_copyFailed[] __asm__("s_0838963c");
extern const char msg_insertFailed[] __asm__("s_08389690");
extern const char str_error[] __asm__("s_083896d4");
extern const char str_mediaCtrlError[] __asm__("s_08388f14");
extern const char msg_sendFailed[] __asm__("s_083896dc");

static int sMCtrl_CopyFVStringList(void **list, struct gcf *call)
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

int sMCtrl_SysCallSendDataCallback(struct MediaCtrl *m, struct gcf *call) __asm__("FUN_081fc16c");

int sMCtrl_SysCallSendDataCallback(struct MediaCtrl *m, struct gcf *call)
{
    int ret = 0;
    void *resp = 0;
    struct MediaCtrl_sendData *sd;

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
            if (sMCtrl_CopyFVStringList(&sd->list, call) != 0) {
                internStarRec_PAL_free(sd);
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_copyFailed);
            } else if (GCFMsgMgr_InsertSysCall(m->gcfMsgMgr, call->id, sd, sMCtrl_SendDataDone) != 0) {
                internStarRec_PAL_free(sd);
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_insertFailed);
            }
            if (ret != 0 && MediaCtrl_SendGCFResp(m, resp, str_error, str_mediaCtrlError) != 0) {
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



