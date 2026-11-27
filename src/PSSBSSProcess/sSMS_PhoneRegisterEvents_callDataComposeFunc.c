/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_InitListFV(void **list, const char *name) __asm__("FUN_08048738");
int GCFStruct_AppendStringListFV(void *list, char *s) __asm__("FUN_08046a3c");
int GCFStruct_AppendFV(void *gcf, void *list) __asm__("FUN_080471ac");

extern const char msg_invalid_param[] __asm__("s_082ab444");
extern const char key_event_list[] __asm__("s_082ab498");
extern const char msg_initList_failed[] __asm__("s_082ab4a4");
extern const char msg_append_failed[] __asm__("s_082ab500");
extern const char msg_appendList_failed[] __asm__("s_082ab558");

struct SMS {
    void *owner;
};

struct SMSReq {
    struct SMS *m;
    char **events;
    unsigned int count;
};

int sSMS_PhoneRegisterEvents_callDataComposeFunc(void *pCallGCFStruct, void *pData) __asm__("FUN_08095c1c");

int sSMS_PhoneRegisterEvents_callDataComposeFunc(void *pCallGCFStruct, void *pData)
{
    struct SMSReq *pReq = pData;
    void *list = 0;
    int ret = 0;
    unsigned int i;

    if (pReq == 0)
        ret = 2;
    else if (pReq->m == 0)
        ret = 2;
    else if (pCallGCFStruct == 0) {
        ret = 2;
        CDispatcher_SendError2Router(pReq->m->owner, msg_invalid_param);
    } else if (GCFStruct_InitListFV(&list, key_event_list) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pReq->m->owner, msg_initList_failed);
    } else if (GCFStruct_AppendFV(pCallGCFStruct, list) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pReq->m->owner, msg_append_failed);
    } else {
        for (i = 0; i < pReq->count; i++) {
            if (GCFStruct_AppendStringListFV(list, pReq->events[i]) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(pReq->m->owner, msg_appendList_failed);
            }
        }
    }
    return ret;
}
