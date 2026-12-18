#include "scp.h"

typedef struct UlCall {
    int messageType;
} UlCall;

typedef struct UlSvc {
    void *disp;
    int a4;
    void *files;
} UlSvc;

extern const char scfOk[] __asm__("d_0004a644") __attribute__((visibility("hidden")));
extern const char scfInvalidValue[] __asm__("d_0004a7a8") __attribute__((visibility("hidden")));
extern const char scfInvalidFile[] __asm__("d_0004a7c4") __attribute__((visibility("hidden")));
extern const char scfError[] __asm__("d_0004a5e8") __attribute__((visibility("hidden")));
extern const char fileNameKey[] __asm__("d_0004a79c") __attribute__((visibility("hidden")));
extern const char errUnloadSearch[] __asm__("d_0004b9fc") __attribute__((visibility("hidden")));

int CDispatcher_SendError2Router(void *d, const char *text);
int GCFStruct_GetString(void *gcf, const char *key, char **out);
int StarRec_LL_search(void *ll, void **out, const char *key, int (*cmp)(const char **, const char *));
int StarRec_LL_remove(void *ll, void *item);
int sStrCmp_Ref(const char **a, const char *b) __asm__("FUN_00027b1c") __attribute__((visibility("hidden")));
int sSCFService_FreeFile(void *item) __asm__("FUN_00027cc8");
int sSCFService_SendGCFResp(UlSvc *s, UlCall *call, const char *key, const char *value, int a) __asm__("FUN_000257c8");
int sSCFService_UnloadFileCallback(UlSvc *s, UlCall *call) __asm__("FUN_00027ebc");

int sSCFService_UnloadFileCallback(UlSvc *s, UlCall *call)
{
    int ret = 0;
    char *file = NULL;
    const char *result = scfOk;
    void *item = NULL;
    int rc;
    register UlSvc *c __asm__ ("r8");

    if (s == NULL) {
        ret = 1;
    } else if (c = s, call == NULL) {
        CDispatcher_SendError2Router(s->disp, "sSCFService_UnloadFileCallback(): invalid message.");
        ret = 1;
    } else if (call->messageType != 1) {
        CDispatcher_SendError2Router(s->disp, "sSCFService_UnloadFileCallback(): invalid message type.");
        ret = 1;
    } else {
        if (GCFStruct_GetString(call, fileNameKey, &file) != 0) {
            result = scfInvalidValue;
        } else {
            rc = StarRec_LL_search(c->files, &item, file, sStrCmp_Ref);
            if (rc != 0) {
                if (rc == 3) {
                    result = scfInvalidFile;
                } else {
                    CDispatcher_SendError2Router(c->disp, errUnloadSearch);
                    ret = 1;
                }
            } else {
                if (StarRec_LL_remove(c->files, item) != 0) {
                    CDispatcher_SendError2Router(c->disp,
                                             "sSCFService_UnloadFileCallback(): StarRec_LL_remove() failed.");
                    ret = 1;
                } else {
                    sSCFService_FreeFile(item);
                    item = NULL;
                }
            }
            if (ret != 0) {
                result = scfError;
            }
        }
        if (sSCFService_SendGCFResp(c, call, "unload_file_error", result, 0) != 0) {
            CDispatcher_SendError2Router(c->disp,
                                         "sSCFService_UnloadFileCallback(): sSCFService_SendGCFResp() failed.");
            ret = 1;
        }
    }
    return ret;
}
