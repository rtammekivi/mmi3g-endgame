#include "scp.h"

typedef struct DelFSvc {
    void *disp;
    int a4;
    void *files;
} DelFSvc;

int CDispatcher_SendError2Router(void *d, const char *text);
int CDispatcher_SendInfo2Router(void *d, const char *text);
int StarRec_LL_search(void *ll, void **out, const char *key, int (*cmp)(const char **, const char *));
unsigned int StarRec_PAL_remove(const char *path);
int sStrCmp_Ref(const char **a, const char *b) __asm__("FUN_00027b1c") __attribute__((visibility("hidden")));
int sSCFService_BuildFilePath(DelFSvc *s, const char *dir, const char *file, char **out) __asm__("FUN_00028020");
int sSCFService_DeleteFile(DelFSvc *s, const char *file, const char *dir) __asm__("FUN_0002ad18");

int sSCFService_DeleteFile(DelFSvc *s, const char *file, const char *dir)
{
    int ret = 0;
    void *item = NULL;
    char *path = NULL;
    int rc;
    unsigned int rm;

    if (s == NULL) {
        ret = 3;
    } else if (file == NULL) {
        CDispatcher_SendError2Router(s->disp, "sSCFService_DeleteFile(): invalid parameter 'pFileName'.");
        ret = 3;
    } else if (*file == 0) {
        CDispatcher_SendError2Router(s->disp, "sSCFService_DeleteFile(): invalid parameter '(*pFileName)'.");
        ret = 3;
    } else if (dir == NULL) {
        CDispatcher_SendError2Router(s->disp, "sSCFService_DeleteFile(): invalid parameter 'pDirName'.");
        ret = 3;
    } else if (*dir == 0) {
        CDispatcher_SendError2Router(s->disp, "sSCFService_DeleteFile(): invalid parameter '(*pDirName)'.");
        ret = 3;
    } else {
        rc = StarRec_LL_search(s->files, &item, file, sStrCmp_Ref);
        if (rc != 3) {
            if (rc == 0)
                CDispatcher_SendError2Router(s->disp, "sSCFService_DeleteFileCallback(): file is already opened.");
            else
                CDispatcher_SendError2Router(s->disp, "sSCFService_DeleteFile(): StarRec_LL_search() failed.");
            ret = 1;
        } else if (sSCFService_BuildFilePath(s, dir, file, &path) != 0) {
            CDispatcher_SendError2Router(s->disp, "sSCFService_DeleteFile(): sSCFService_BuildFilePath() failed.");
            ret = 1;
        } else {
            rm = StarRec_PAL_remove(path);
            switch (rm) {
            case 3:
                CDispatcher_SendError2Router(
                    s->disp, "sSCFService_DeleteFile(): StarRec_PAL_remove() failed - file is already opened.");
                ret = 1;
                break;
            case 0:
                break;
            case 4:
                CDispatcher_SendInfo2Router(s->disp, "sSCFService_DeleteFile(): file does not exists.");
                break;
            default:
                CDispatcher_SendError2Router(s->disp, "sSCFService_DeleteFile(): StarRec_PAL_remove() failed.");
                ret = 1;
                break;
            }
            if (path != NULL) {
                internStarRec_PAL_free(path);
                path = NULL;
            }
        }
    }
    return ret;
}
