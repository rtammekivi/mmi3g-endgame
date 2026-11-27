/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfMsg {
    int type;
};

struct sSimService {
    void *owner;
};

int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_InitListFV(void **list, const char *name) __asm__("FUN_08048738");
int GCFStruct_AppendStringListFV(void *list, const char *s) __asm__("FUN_08046a3c");
int GCFStruct_AppendListFV(void *list, void *sub) __asm__("FUN_08048834");
int GCFStruct_AppendFV(void *gcf, void *list) __asm__("FUN_080471ac");
int GCFStruct_FreeFV(void *list) __asm__("FUN_080484b4");
int sSimService_SendGCFResp(struct sSimService *s, void *resp, const char *name, const char *value) __asm__("FUN_08154c9c");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");

extern const char msg_invalidMsg[] __asm__("s_0834efb0");
extern const char msg_invalidType[] __asm__("s_0834efe0");
extern const char msg_createFailed[] __asm__("s_0834f018");
extern const char id_defVersionList[] __asm__("s_0834f05c");
extern const char msg_initListFailed[] __asm__("s_0834f070");
extern const char str_idSms[] __asm__("s_0834f0b0");
extern const char str_version[] __asm__("s_0834f0b8");
extern const char msg_appendStringFailed[] __asm__("s_0834f0c0");
extern const char id_needVersionList[] __asm__("s_0834f108");
extern const char msg_appendListFailed[] __asm__("s_0834f11c");
extern const char msg_appendFailed[] __asm__("s_0834f15c");
extern const char id_getVersionError[] __asm__("s_0834f198");
extern const char str_resultOk[] __asm__("s_0834db38");
extern const char msg_sendRespFailed[] __asm__("s_0834f1ac");

int sSimService_GetVersCallback(struct sSimService *handle, struct GcfMsg *msg) __asm__("FUN_08156104");

int sSimService_GetVersCallback(struct sSimService *handle, struct GcfMsg *msg)
{
    struct sSimService *s;
    int ok = 0;
    void *resp = 0;
    void *list = 0;
    void *versions = 0;

    if (handle == 0)
        ok = 1;
    else if (s = handle, msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_invalidMsg);
        ok = 1;
    } else if (msg->type != 1) {
        CDispatcher_SendError2Router(s->owner, msg_invalidType);
        ok = 1;
    } else {
        if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_createFailed);
            ok = 1;
        } else if (GCFStruct_InitListFV(&list, id_defVersionList) != 0
                   || GCFStruct_InitListFV(&versions, 0) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_initListFailed);
            ok = 1;
        } else if (GCFStruct_AppendStringListFV(versions, str_idSms) != 0
                   || GCFStruct_AppendStringListFV(versions, str_version) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_appendStringFailed);
            ok = 1;
        }
        if (GCFStruct_AppendListFV(list, versions) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_appendListFailed);
            ok = 1;
        } else if (GCFStruct_AppendFV(resp, list) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_appendFailed);
            ok = 1;
        } else {
            list = 0;
            versions = 0;
            if (GCFStruct_InitListFV(&list, id_needVersionList) != 0
                || GCFStruct_InitListFV(&versions, 0) != 0) {
                ok = 1;
                CDispatcher_SendError2Router(s->owner, msg_initListFailed);
            }
            if (GCFStruct_AppendListFV(list, versions) != 0) {
                CDispatcher_SendError2Router(s->owner, msg_appendListFailed);
                ok = 1;
            } else if (GCFStruct_AppendFV(resp, list) != 0) {
                CDispatcher_SendError2Router(s->owner, msg_appendFailed);
                ok = 1;
            } else if (sSimService_SendGCFResp(s, resp, id_getVersionError, str_resultOk) != 0) {
                CDispatcher_SendError2Router(s->owner, msg_sendRespFailed);
                ok = 1;
            }
        }
        if (ok != 0) {
            if (versions != 0)
                GCFStruct_FreeFV(versions);
            if (list != 0)
                GCFStruct_FreeFV(list);
            if (resp != 0)
                GCFStruct_FreeGCFStruct(resp);
        }
    }
    return ok;
}
