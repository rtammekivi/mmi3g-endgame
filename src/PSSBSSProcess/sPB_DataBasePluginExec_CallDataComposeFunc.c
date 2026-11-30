/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStrArray_GetNumOfItems(void *a, unsigned int *n) __asm__("FUN_08047580");
int GCFStruct_InitListFV(void **list, const char *name) __asm__("FUN_08048738");
int GCFStrArray_Get(void *a, unsigned int i, char **s) __asm__("FUN_08047334");
int GCFStruct_AppendStringListFV(void *list, char *s) __asm__("FUN_08046a3c");
int GCFStruct_AppendFV(void *gcf, void *list) __asm__("FUN_080471ac");

extern const char msg_invalid_param[] __asm__("s_082560a0");
extern const char key_plugin_id[] __asm__("s_082558c0");
extern const char msg_pluginId_failed[] __asm__("s_082560f4");
extern const char key_plugin_handle[] __asm__("s_0825615c");
extern const char msg_pluginHandle_failed[] __asm__("s_0825616c");
extern const char key_cmd_id[] __asm__("s_082561d8");
extern const char msg_cmdId_failed[] __asm__("s_082561e0");
extern const char msg_count_failed[] __asm__("s_08256244");
extern const char key_param_list[] __asm__("s_08255924");
extern const char msg_initList_failed[] __asm__("s_082562a8");
extern const char msg_get_failed[] __asm__("s_08256310");
extern const char msg_invalid_value[] __asm__("s_08256368");
extern const char msg_appendList_failed[] __asm__("s_082563b0");
extern const char msg_append_failed[] __asm__("s_08256414");

struct PB_pluginExecReq {
    void *owner;
    int plugin;
    int handle;
    int function;
    void *paramList;
};

int sPB_DataBasePluginExec_CallDataComposeFunc(void *pCallGCFStruct, void *pData) __asm__("FUN_0805b3e0");

int sPB_DataBasePluginExec_CallDataComposeFunc(void *pCallGCFStruct, void *pData)
{
    struct PB_pluginExecReq *pReq = pData;
    int ret = 0;
    void *list = 0;
    unsigned int n = 0;
    char *value = 0;
    unsigned int i;

    if (pReq == 0)
        ret = 2;
    else if (pCallGCFStruct == 0) {
        ret = 2;
        CDispatcher_SendError2Router(pReq->owner, msg_invalid_param);
    } else if (GCFStruct_AppendIntFV(pCallGCFStruct, key_plugin_id, pReq->plugin) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pReq->owner, msg_pluginId_failed);
    } else if (GCFStruct_AppendIntFV(pCallGCFStruct, key_plugin_handle, pReq->handle) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pReq->owner, msg_pluginHandle_failed);
    } else if (GCFStruct_AppendIntFV(pCallGCFStruct, key_cmd_id, pReq->function) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pReq->owner, msg_cmdId_failed);
    } else if (GCFStrArray_GetNumOfItems(pReq->paramList, &n) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pReq->owner, msg_count_failed);
    } else if (GCFStruct_InitListFV(&list, key_param_list) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pReq->owner, msg_initList_failed);
    } else {
        for (i = 0; i < n; i++) {
            if (GCFStrArray_Get(pReq->paramList, i, &value) != 0) {
                i = n;
                ret = 1;
                CDispatcher_SendError2Router(pReq->owner, msg_get_failed);
            } else if (value == 0) {
                i = n;
                ret = 1;
                CDispatcher_SendError2Router(pReq->owner, msg_invalid_value);
            } else if (GCFStruct_AppendStringListFV(list, value) != 0) {
                i = n;
                ret = 1;
                CDispatcher_SendError2Router(pReq->owner, msg_appendList_failed);
            }
        }
        if (GCFStruct_AppendFV(pCallGCFStruct, list) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(pReq->owner, msg_append_failed);
        }
    }
    return ret;
}
