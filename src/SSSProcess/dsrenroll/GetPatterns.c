/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "enroll.h"

int playerIsTep(const char *name) __asm__("FUN_080654d0");
int playerIsVepFile(const char *name) __asm__("FUN_08065504");
int playerHasVepExtension(const char *name) __asm__("FUN_0806554c");
int playerHasTepExtension(const char *name) __asm__("FUN_080655a0");
int SS_GetCategoryPath(void *cdispatcher, const char *key, const char *categories, int category, const char *name,
                       char **path) __asm__("FUN_0806d3c0");
int SS_GetMemoPath(void *cdispatcher, const char *key, const char *name, char **path) __asm__("FUN_0806d624");
void SS_FreePath(char *path) __asm__("FUN_0806d7a0");
int SSVERulePatternList_FindVERuleInList(void *list, const char *rulename, const char *pattern) __asm__("FUN_0807030c");
int DSR_ReadPattern(void *handle, const char *rulename, int *size, void **data) __asm__("FUN_080af350");
void *StarRec_PAL_fopen(const char *path, const char *mode);
int StarRec_PAL_fwrite(const void *data, int size, int count, void *file);
int StarRec_PAL_fclose(void *file);
int StarRec_PAL_remove(const char *path);
const char *GetPatterns(struct SSDsrEnroll *enroll, const char *rulename, const char *pattern) __asm__("FUN_08066228");

extern char s_08136344[], s_08136490[], s_081364d4[], s_081364dc[], s_08136a94[], s_08136ab8[], s_08136af8[],
    s_08136b04[], s_08136b14[], s_08136b3c[], s_08136b74[], s_08136bb4[], s_08136bc0[], s_08136bd0[], s_08136bf8[],
    s_08136c10[], s_08136c3c[], s_08136c40[], s_08136c58[], s_08136c74[], s_08136ca4[];

const char *GetPatterns(struct SSDsrEnroll *enroll, const char *rulename, const char *pattern)
{
    int category;
    void *file;
    int rc = 0;
    char *path = 0;
    void *data = 0;
    int size = -1;

    if (enroll == 0)
        return s_081364dc;
    if (rulename == 0) {
        if (SSDsr_SetErrorMsg(enroll->dsr, s_08136490, 0) != 1) {
            CDispatcher_SendError2Router(enroll->cdispatcher, s_08136c10);
        }
        return s_081364dc;
    }
    if (pattern == 0) {
        if (SSDsr_SetErrorMsg(enroll->dsr, s_08136a94, 0) != 1) {
            CDispatcher_SendError2Router(enroll->cdispatcher, s_08136c10);
        }
        return s_081364dc;
    }
    category = playerIsTep(rulename);
    if (category != 0) {
        if (playerHasVepExtension(pattern) != 1) {
            if (SSDsr_SetErrorMsg(enroll->dsr, s_08136ab8, 0) != 1) {
                CDispatcher_SendError2Router(enroll->cdispatcher, s_08136c10);
            }
            return s_081364dc;
        }
        if (SS_GetCategoryPath(enroll->cdispatcher, s_08136af8, s_08136b04, category, pattern, &path) == 0 &&
            SS_GetMemoPath(enroll->cdispatcher, s_08136af8, pattern, &path) == 0) {
            if (SSDsr_SetErrorMsg(enroll->dsr, s_08136b14, 0) != 1) {
                CDispatcher_SendError2Router(enroll->cdispatcher, s_08136c10);
            }
            SS_FreePath(path);
            return s_081364dc;
        }
        if (SSVERulePatternList_FindVERuleInList(enroll->patternList, rulename, pattern) != 0) {
            if (SSDsr_SetErrorMsg(enroll->dsr, s_08136b3c, 0) != 1) {
                CDispatcher_SendError2Router(enroll->cdispatcher, s_08136c10);
            }
            SS_FreePath(path);
            return s_081364dc;
        }
    } else {
        category = playerIsVepFile(rulename);
        if (category != 0) {
        if (playerHasTepExtension(pattern) != 1) {
            if (SSDsr_SetErrorMsg(enroll->dsr, s_08136b74, 0) != 1) {
                CDispatcher_SendError2Router(enroll->cdispatcher, s_08136c10);
            }
            return s_081364dc;
        }
        if (SS_GetCategoryPath(enroll->cdispatcher, s_08136bb4, s_08136bc0, category, pattern, &path) == 0 &&
            SS_GetMemoPath(enroll->cdispatcher, s_08136bb4, pattern, &path) == 0) {
            if (SSDsr_SetErrorMsg(enroll->dsr, s_08136bd0, 0) != 1) {
                CDispatcher_SendError2Router(enroll->cdispatcher, s_08136c10);
            }
            SS_FreePath(path);
            return s_081364dc;
        }
        } else {
            if (SSDsr_SetErrorMsg(enroll->dsr, s_08136bf8, 0) != 1) {
                CDispatcher_SendError2Router(enroll->cdispatcher, s_08136c10);
            }
            return s_081364dc;
        }
    }
    if (DSR_ReadPattern(SSDsr_GetF12(enroll->dsr), rulename, &size, &data) != 0) {
        if (SSDsr_SetErrorMsg(enroll->dsr, s_08136344, DSR_GetErrorText(SSDsr_GetF12(enroll->dsr))) != 1) {
            CDispatcher_SendError2Router(enroll->cdispatcher, s_08136c10);
        }
        SS_FreePath(path);
        return s_081364dc;
    }
    if (data != 0) {
        file = StarRec_PAL_fopen(path, s_08136c3c);
        if (file == 0) {
            if (SSDsr_SetErrorMsg(enroll->dsr, s_08136c40, path) != 1) {
                CDispatcher_SendError2Router(enroll->cdispatcher, s_08136c10);
            }
            SS_FreePath(path);
            return s_081364dc;
        }
        if (StarRec_PAL_fwrite(data, size, 1, file) != 1 && size > 0) {
            if (SSDsr_SetErrorMsg(enroll->dsr, s_08136c58, path) != 1) {
                CDispatcher_SendError2Router(enroll->cdispatcher, s_08136c10);
            }
            SS_FreePath(path);
            if (StarRec_PAL_fclose(file) != 0) {
                CDispatcher_SendError2Router(enroll->cdispatcher, s_08136c74);
            }
            return s_081364dc;
        }
        if (StarRec_PAL_fclose(file) != 0) {
            CDispatcher_SendError2Router(enroll->cdispatcher, s_08136c74);
        }
    } else {
        rc = StarRec_PAL_remove(path);
        if (rc != 0 && rc != 4) {
            if (SSDsr_SetErrorMsg(enroll->dsr, s_08136ca4, path) != 1) {
                CDispatcher_SendError2Router(enroll->cdispatcher, s_08136c10);
            }
            SS_FreePath(path);
            return s_081364dc;
        }
    }
    SS_FreePath(path);
    return s_081364d4;
}
