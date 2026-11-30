/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PB_gcf {
    char pad00[24];
    void *fields;
};

struct PB_execResp {
    void *owner;
    void *list;
    int result;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int DbResult_fromStr(const char *s, int *out) __asm__("FUN_0805c5c4");
int GCFStruct_GetNextFV4Name(void *fields, const char *name, void **fv) __asm__("FUN_08047660");
int GCFStrArray_AddGcfFvStringList(void *list, void *fv) __asm__("FUN_08048a80");

extern const char msg_badGcf[] __asm__("s_08256470");
extern const char key_result[] __asm__("s_082526d4");
extern const char msg_result[] __asm__("s_082564c4");
extern const char msg_resultId[] __asm__("s_0825651c");
extern const char msg_callFailed[] __asm__("s_08256568");
extern const char key_list[] __asm__("s_082565b0");
extern const char msg_nextFv[] __asm__("s_082565bc");
extern const char msg_addList[] __asm__("s_08256628");

int sPB_DataBasePluginExec_respDataDecompFunc(struct PB_gcf *gcf, struct PB_execResp *resp) __asm__("FUN_0805b54c");

int sPB_DataBasePluginExec_respDataDecompFunc(struct PB_gcf *gcf, struct PB_execResp *resp)
{
    int ret = 0;
    int busy;
    void *fv = 0;
    const char *ident = 0;

    asm ("" : "=r" (busy));
    if (resp == 0)
        ret = 2;
    else if (gcf == 0) {
        ret = 2;
        CDispatcher_SendError2Router(resp->owner, msg_badGcf);
    } else if (GCFStruct_GetIdentifier(gcf, key_result, &ident) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_result);
    } else if (DbResult_fromStr(ident, &resp->result) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_resultId);
    } else if (resp->result != 1) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_callFailed);
    } else if (GCFStruct_GetNextFV4Name(gcf->fields, key_list, &fv) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_nextFv);
    } else if (GCFStrArray_AddGcfFvStringList(resp->list, fv) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_addList);
    }
    asm volatile ("" : : "r" (busy));
    return ret;
}
