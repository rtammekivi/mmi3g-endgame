/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStrArray_GetNumOfItems(void *a, unsigned int *n) __asm__("FUN_08047580");
int GCFStruct_InitListFV(void **list, const char *name) __asm__("FUN_08048738");
int GCFStrArray_Get(void *a, unsigned int i, char **s) __asm__("FUN_08047334");
int GCFStruct_AppendStringListFV(void *list, char *s) __asm__("FUN_08046a3c");
int GCFStruct_AppendFV(void *gcf, void *list) __asm__("FUN_080471ac");

extern const char msg_invalid_param[] __asm__("s_08257744");
extern const char msg_count_failed[] __asm__("s_08257798");
extern const char key_event_list[] __asm__("s_082577fc");
extern const char msg_initList_failed[] __asm__("s_08257808");
extern const char msg_get_failed[] __asm__("s_08257870");
extern const char msg_invalid_name[] __asm__("s_082578c8");
extern const char msg_appendList_failed[] __asm__("s_0825790c");
extern const char msg_append_failed[] __asm__("s_08257970");

struct PB {
    void *owner;
};

struct PBReq {
    struct PB *m;
    void *events;
};

int sPB_PhoneRegisterEvents_callDataComposeFunc(void *pCallGCFStruct, void *pData) __asm__("FUN_0805c240");

int sPB_PhoneRegisterEvents_callDataComposeFunc(void *pCallGCFStruct, void *pData)
{
    struct PBReq *pReq = pData;
    int ret = 0;
    unsigned int n = 0;
    char *name = 0;
    void *list = 0;
    unsigned int i;

    if (pReq == 0)
        ret = 2;
    else if (pReq->m == 0)
        ret = 2;
    else if (pCallGCFStruct == 0) {
        ret = 2;
        CDispatcher_SendError2Router(pReq->m->owner, msg_invalid_param);
    } else if (GCFStrArray_GetNumOfItems(pReq->events, &n) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pReq->m->owner, msg_count_failed);
    } else if (GCFStruct_InitListFV(&list, key_event_list) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pReq->m->owner, msg_initList_failed);
    } else {
        for (i = 0; i < n; i++) {
            if (GCFStrArray_Get(pReq->events, i, &name) != 0) {
                ret = 1;
                i = n;
                CDispatcher_SendError2Router(pReq->m->owner, msg_get_failed);
            } else if (name == 0) {
                ret = 1;
                i = n;
                CDispatcher_SendError2Router(pReq->m->owner, msg_invalid_name);
            } else if (GCFStruct_AppendStringListFV(list, name) != 0) {
                ret = 1;
                i = n;
                CDispatcher_SendError2Router(pReq->m->owner, msg_appendList_failed);
            }
        }
        if (GCFStruct_AppendFV(pCallGCFStruct, list) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(pReq->m->owner, msg_append_failed);
        }
    }
    return ret;
}
