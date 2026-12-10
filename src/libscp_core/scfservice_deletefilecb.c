#include "scp.h"

typedef struct DelCall {
    int messageType;
} DelCall;

typedef struct DelSvc {
    void *disp;
} DelSvc;

extern const char scfOk[] __asm__("d_0004a644") __attribute__((visibility("hidden")));
extern const char scfInvalidValue[] __asm__("d_0004a7a8") __attribute__((visibility("hidden")));
extern const char scfError[] __asm__("d_0004a5e8") __attribute__((visibility("hidden")));
extern const char fileNameKey[] __asm__("d_0004a79c") __attribute__((visibility("hidden")));
extern const char scfDirKey[] __asm__("d_0004cc80") __attribute__((visibility("hidden")));

int CDispatcher_SendError2Router(void *d, const char *text);
int GCFStruct_GetString(void *gcf, const char *key, char **out);
int sSCFService_DeleteFile(DelSvc *s, const char *file, const char *dir) __asm__("FUN_0002ad18");
int sSCFService_SendGCFResp(DelSvc *s, DelCall *call, const char *key, const char *value, int a) __asm__("FUN_000257c8");
int sSCFService_DeleteFileCallback(DelSvc *s, DelCall *call) __asm__("FUN_0002aff8");

int sSCFService_DeleteFileCallback(DelSvc *s, DelCall *call)
{
    int ret = 0;
    char *file = NULL;
    const char *result = scfOk;

    if (s == NULL) {
        ret = 1;
    } else if (call == NULL) {
        CDispatcher_SendError2Router(
            s->disp, "sSCFService_DeleteFileCallback(): invalid parameter 'pCallGCFStruct'.");
        ret = 1;
    } else if (call->messageType != 1) {
        CDispatcher_SendError2Router(s->disp, "sSCFService_DeleteFileCallback(): invalid message type.");
        ret = 1;
    } else {
        if (GCFStruct_GetString(call, fileNameKey, &file) != 0) {
            CDispatcher_SendError2Router(
                s->disp, "sSCFService_DeleteFileCallback(): GCFStruct_GetIdentifier('file_name') failed.");
            result = scfInvalidValue;
        } else if (sSCFService_DeleteFile(s, file, scfDirKey) != 0) {
            CDispatcher_SendError2Router(
                s->disp, "sSCFService_DeleteFileCallback(): sSCFService_DeleteFile() failed.");
            result = scfError;
        }
        if (sSCFService_SendGCFResp(s, call, "delete_file_error", result, 0) != 0) {
            CDispatcher_SendError2Router(
                s->disp, "sSCFService_DeleteFileCallback(): sSCFService_SendGCFResp() failed.");
            ret = 1;
        }
    }
    return ret;
}
