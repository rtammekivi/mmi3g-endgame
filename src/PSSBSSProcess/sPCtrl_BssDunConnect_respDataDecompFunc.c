/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssDunConnect_resp {
    void *owner;
    int handle;
    int maxRead;
    int maxWrite;
    int error;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int PCtrl_GetBssDunResultID(const char *s, int *out) __asm__("FUN_0814980c");
int sPCtrl_BssDunConnect_respDataDecompFunc(void *gcf, struct BssDunConnect_resp *resp) __asm__("FUN_08147e9c");

extern const char msg_badGcf[] __asm__("s_0833fbdc");
extern const char id_error[] __asm__("s_0833a9b4");
extern const char msg_errorFailed[] __asm__("s_0833fc2c");
extern const char msg_resultIdFailed[] __asm__("s_0833fc8c");
extern const char id_handle[] __asm__("s_0833aa74");
extern const char msg_handleFailed[] __asm__("s_0833fce8");
extern const char id_max_read[] __asm__("s_0833ee08");
extern const char msg_maxReadFailed[] __asm__("s_0833fd48");
extern const char id_max_write[] __asm__("s_0833ee14");
extern const char msg_maxWriteFailed[] __asm__("s_0833fda8");

int sPCtrl_BssDunConnect_respDataDecompFunc(void *gcf, struct BssDunConnect_resp *resp)
{
    int busy;
    int ret = 0;
    const char *ident;
    int *handle;
    int *maxRead;
    int *maxWrite;

    maxRead = 0;
    maxWrite = 0;
    ident = 0;
    handle = 0;
    asm ("" : "=r" (busy));
    if (resp == 0 || resp->owner == 0)
        ret = 2;
    else if (gcf == 0) {
        ret = 2;
        CDispatcher_SendError2Router(resp->owner, msg_badGcf);
    } else if (GCFStruct_GetIdentifier(gcf, id_error, &ident) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_errorFailed);
    } else if (PCtrl_GetBssDunResultID(ident, &resp->error) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_resultIdFailed);
    } else if (resp->error == 0) {
        if (GCFStruct_GetInteger(gcf, id_handle, &handle) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(resp->owner, msg_handleFailed);
        } else if (GCFStruct_GetInteger(gcf, id_max_read, &maxRead) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(resp->owner, msg_maxReadFailed);
        } else if (GCFStruct_GetInteger(gcf, id_max_write, &maxWrite) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(resp->owner, msg_maxWriteFailed);
        } else {
            resp->handle = *handle;
            resp->maxRead = *maxRead;
            resp->maxWrite = *maxWrite;
            asm volatile ("" : : "r" (busy));
        }
    }
    return ret;
}
