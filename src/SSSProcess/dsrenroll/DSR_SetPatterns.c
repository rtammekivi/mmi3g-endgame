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
int SSVERulePatternList_SetVERulePatternInList(void *list, const char *rulename, const char *pattern)
    __asm__("FUN_0807015c");
int DSR_WritePatterns(void *handle, const char *rulename, const void *data) __asm__("FUN_080af244");
int SendCall2VERulePatternListSvcComp(struct SSDsrEnroll *enroll, const char *callname, const char *rulename,
                                      const char *patternfile) __asm__("FUN_08066618");
void *StarRec_PAL_fopen(const char *path, const char *mode);
int StarRec_PAL_fread(void *data, int size, int count, void *file);
int StarRec_PAL_fseek(void *file, int off, int whence);
int StarRec_PAL_ftell(void *file);
int StarRec_PAL_fclose(void *file);
int StarRec_PAL_remove(const char *path);
void *internStarRec_PAL_malloc(unsigned int size);

extern char s_08136344[], s_0813644c[], s_08136490[], s_081364d4[], s_081364dc[], s_08136a94[], s_08136ab8[],
    s_08136af8[], s_08136b04[], s_08136b14[], s_08136b74[], s_08136bb4[], s_08136bc0[], s_08136bd0[], s_08136bf8[],
    s_08136d7c[], s_08137090[], s_081370c0[], s_081370ec[], s_08137114[], s_08137144[], s_08137180[], s_08137190[],
    s_081371d0[], s_08137204[], s_08137238[], s_08137254[], s_08137284[], s_08137288[], s_081372c4[], s_081372f4[],
    s_08137330[], s_08137364[], s_08137388[], s_081373b0[], s_081373d0[], s_081373f0[], s_08137420[], s_08137458[],
    s_08137478[], s_081374b8[], s_081374e8[];

static inline const char *SetPatterns(struct SSDsrEnroll *enroll, const char *rulename, const char *pattern)
{
    char *path = 0;
    void *file;
    void *data;
    int category;
    int size;
    int rc;

    if (rulename == 0) {
        if (SSDsr_SetErrorMsg(enroll->dsr, s_08136490, 0) != 1) {
            CDispatcher_SendError2Router(enroll->cdispatcher, s_081370c0);
        }
        return s_081364dc;
    }
    if (pattern == 0) {
        if (SSDsr_SetErrorMsg(enroll->dsr, s_08136a94, 0) != 1) {
            CDispatcher_SendError2Router(enroll->cdispatcher, s_081370c0);
        }
        return s_081364dc;
    }
    if ((int)SSDsr_GetF12(enroll->dsr) < 0) {
        if (SSDsr_SetErrorMsg(enroll->dsr, s_08137238, 0) != 1) {
            CDispatcher_SendError2Router(enroll->cdispatcher, s_081370c0);
        }
        return s_081364dc;
    }
    category = playerIsTep(rulename);
    if (category != 0) {
        if (playerHasVepExtension(pattern) != 1) {
            if (SSDsr_SetErrorMsg(enroll->dsr, s_08136ab8, 0) != 1) {
                CDispatcher_SendError2Router(enroll->cdispatcher, s_081370c0);
            }
            return s_081364dc;
        }
        if (SS_GetCategoryPath(enroll->cdispatcher, s_08136af8, s_08136b04, category, pattern, &path) == 0 &&
            SS_GetMemoPath(enroll->cdispatcher, s_08136af8, pattern, &path) == 0) {
            if (SSDsr_SetErrorMsg(enroll->dsr, s_08136b14, 0) != 1) {
                CDispatcher_SendError2Router(enroll->cdispatcher, s_081370c0);
            }
            SS_FreePath(path);
            return s_081364dc;
        }
    } else {
        category = playerIsVepFile(rulename);
        if (category != 0) {
        if (playerHasTepExtension(pattern) != 1) {
            if (SSDsr_SetErrorMsg(enroll->dsr, s_08136b74, 0) != 1) {
                CDispatcher_SendError2Router(enroll->cdispatcher, s_081370c0);
            }
            return s_081364dc;
        }
        if (SS_GetCategoryPath(enroll->cdispatcher, s_08136bb4, s_08136bc0, category, pattern, &path) == 0 &&
            SS_GetMemoPath(enroll->cdispatcher, s_08136bb4, pattern, &path) == 0) {
            CDispatcher_SendError2Router(enroll->cdispatcher, s_08137254);
            if (SSDsr_SetErrorMsg(enroll->dsr, s_08136bd0, 0) != 1) {
                CDispatcher_SendError2Router(enroll->cdispatcher, s_081370c0);
            }
            SS_FreePath(path);
            return s_081364dc;
        }
        } else {
            if (SSDsr_SetErrorMsg(enroll->dsr, s_08136bf8, 0) != 1) {
                CDispatcher_SendError2Router(enroll->cdispatcher, s_081370c0);
            }
            SS_FreePath(path);
            return s_081364dc;
        }
    }
    file = StarRec_PAL_fopen(path, s_08137284);
    if (file == 0) {
        StarRec_PAL_remove(path);
        if (playerIsTep(rulename) != 0) {
            if (SSVERulePatternList_FindVERuleInList(enroll->patternList, rulename, pattern) != 0 &&
                SSVERulePatternList_SetVERulePatternInList(enroll->patternList, rulename, pattern) != 0) {
                CDispatcher_SendError2Router(enroll->cdispatcher, s_08137288);
                if (SSDsr_SetErrorMsg(enroll->dsr, s_081372c4, 0) != 1) {
                    CDispatcher_SendError2Router(enroll->cdispatcher, s_081370c0);
                }
                if (path != 0)
                    SS_FreePath(path);
                return s_081364dc;
            }
            if (enroll->config->callname != 0) {
                if (SendCall2VERulePatternListSvcComp(enroll, enroll->config->callname, rulename, pattern) != 1) {
                    CDispatcher_SendError2Router(enroll->cdispatcher, s_081372f4);
                    if (SSDsr_SetErrorMsg(enroll->dsr, s_08137330, 0) != 1) {
                        CDispatcher_SendError2Router(enroll->cdispatcher, s_081370c0);
                    }
                    if (path != 0)
                        SS_FreePath(path);
                    return s_081364dc;
                }
            }
        }
        if (path != 0)
            SS_FreePath(path);
        return s_081364d4;
    }
    if (StarRec_PAL_fseek(file, 0, 2) != 0) {
        if (SSDsr_SetErrorMsg(enroll->dsr, s_08137388, 0) != 1) {
            CDispatcher_SendError2Router(enroll->cdispatcher, s_081370c0);
        }
        if (StarRec_PAL_fclose(file) != 0) {
            CDispatcher_SendError2Router(enroll->cdispatcher, s_081373f0);
        }
        if (path != 0)
            SS_FreePath(path);
        return s_081364dc;
    }
    size = StarRec_PAL_ftell(file);
    if (size != 0) {
        if (size < 0) {
            if (SSDsr_SetErrorMsg(enroll->dsr, s_08137364, 0) != 1) {
                CDispatcher_SendError2Router(enroll->cdispatcher, s_081370c0);
            }
            if (StarRec_PAL_fclose(file) != 0) {
                CDispatcher_SendError2Router(enroll->cdispatcher, s_081373f0);
            }
            if (path != 0)
                SS_FreePath(path);
            return s_081364dc;
        }
        if (StarRec_PAL_fseek(file, 0, 0) != 0) {
            if (SSDsr_SetErrorMsg(enroll->dsr, s_08137388, 0) != 1) {
                CDispatcher_SendError2Router(enroll->cdispatcher, s_081370c0);
            }
            if (StarRec_PAL_fclose(file) != 0) {
                CDispatcher_SendError2Router(enroll->cdispatcher, s_081373f0);
            }
            if (path != 0)
                SS_FreePath(path);
            return s_081364dc;
        }
        data = internStarRec_PAL_malloc(size);
        if (data == 0) {
            if (SSDsr_SetErrorMsg(enroll->dsr, s_081373b0, 0) != 1) {
                CDispatcher_SendError2Router(enroll->cdispatcher, s_081370c0);
            }
            if (StarRec_PAL_fclose(file) != 0) {
                CDispatcher_SendError2Router(enroll->cdispatcher, s_081373f0);
            }
            if (path != 0)
                SS_FreePath(path);
            return s_081364dc;
        }
        if (StarRec_PAL_fread(data, size, 1, file) != 1) {
            internStarRec_PAL_free(data);
            if (SSDsr_SetErrorMsg(enroll->dsr, s_081373d0, 0) != 1) {
                CDispatcher_SendError2Router(enroll->cdispatcher, s_081370c0);
            }
            if (StarRec_PAL_fclose(file) != 0) {
                CDispatcher_SendError2Router(enroll->cdispatcher, s_081373f0);
            }
            if (path != 0)
                SS_FreePath(path);
            return s_081364dc;
        }
        rc = DSR_WritePatterns(SSDsr_GetF12(enroll->dsr), rulename, data);
        if (rc != 0) {
            internStarRec_PAL_free(data);
            if (SSDsr_SetErrorMsg(enroll->dsr, s_08136344, DSR_GetErrorText(SSDsr_GetF12(enroll->dsr))) != 1) {
                CDispatcher_SendError2Router(enroll->cdispatcher, s_081370c0);
            }
            if (StarRec_PAL_fclose(file) != 0) {
                CDispatcher_SendError2Router(enroll->cdispatcher, s_081373f0);
            }
            if (rc == 48) {
                if (path != 0)
                    StarRec_PAL_remove(path);
                CDispatcher_SendError2Router(enroll->cdispatcher, s_08137420);
            }
            if (path != 0)
                SS_FreePath(path);
            return s_081364dc;
        }
        internStarRec_PAL_free(data);
    }
    if (path != 0)
        SS_FreePath(path);
    if (StarRec_PAL_fclose(file) != 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_081373f0);
    }
    if (playerIsTep(rulename) != 0) {
        if (SSVERulePatternList_FindVERuleInList(enroll->patternList, rulename, pattern) != 0 &&
            SSVERulePatternList_SetVERulePatternInList(enroll->patternList, rulename, pattern) != 0) {
            CDispatcher_SendError2Router(enroll->cdispatcher, s_08137288);
            if (SSDsr_SetErrorMsg(enroll->dsr, s_081372c4, 0) != 1) {
                CDispatcher_SendError2Router(enroll->cdispatcher, s_081370c0);
            }
            return s_081364dc;
        }
        if (enroll->config->callname != 0) {
            if (SendCall2VERulePatternListSvcComp(enroll, enroll->config->callname, rulename, pattern) != 1) {
                CDispatcher_SendError2Router(enroll->cdispatcher, s_081372f4);
                if (SSDsr_SetErrorMsg(enroll->dsr, s_08137330, 0) != 1) {
                    CDispatcher_SendError2Router(enroll->cdispatcher, s_081370c0);
                }
                return s_081364dc;
            }
        }
    }
    return s_081364d4;
}

int DSR_SetPatterns(struct SSDsrEnroll *handle, struct GCFStruct *msg) __asm__("FUN_0806670c");

int DSR_SetPatterns(struct SSDsrEnroll *handle, struct GCFStruct *msg)
{
    struct SSDsrEnroll *enroll = 0;
    const char *rulename = 0;
    const char *pattern = 0;
    struct GCFStruct *resp = 0;
    const char *status = 0;
    int respond = 0;

    if (handle == 0)
        return 1;
    enroll = handle;
    if (msg == 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08137090);
        return 1;
    }
    if (SSDsr_SetErrorMsg(enroll->dsr, 0, 0) != 1) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_081370c0);
    }
    if (msg->type != 1) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_081370ec);
        return 1;
    }
    if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08137114);
        return 1;
    }
    if (StarRec_PAL_MutexWait(enroll->f76) != 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08137144);
    }
    if (enroll->f92[0] == 1) {
        if (GCFStruct_AppendIdentFV(resp, s_08137180, s_081364dc) != 0) {
            if (StarRec_PAL_MutexSignal(enroll->f76) != 0) {
                CDispatcher_SendError2Router(enroll->cdispatcher, s_08137190);
            }
            GCFStruct_FreeGCFStruct(resp);
            CDispatcher_SendError2Router(enroll->cdispatcher, s_08137478);
            return 1;
        }
        if (CDispatcher_SendGCFStruct2Router(enroll->cdispatcher, resp) != 0) {
            if (StarRec_PAL_MutexSignal(enroll->f76) != 0) {
                CDispatcher_SendError2Router(enroll->cdispatcher, s_08137190);
            }
            GCFStruct_FreeGCFStruct(resp);
            CDispatcher_SendError2Router(enroll->cdispatcher, s_081374b8);
            return 1;
        }
        if (StarRec_PAL_MutexSignal(enroll->f76) != 0) {
            CDispatcher_SendError2Router(enroll->cdispatcher, s_08137190);
        }
        return 0;
    }
    enroll->f92[0] = 1;
    if (GCFStruct_GetString(msg, s_0813644c, &rulename) != 0) {
        enroll->f92[0] = 0;
        if (StarRec_PAL_MutexSignal(enroll->f76) != 0) {
            CDispatcher_SendError2Router(enroll->cdispatcher, s_08137190);
        }
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_081371d0);
        return 1;
    }
    if (GCFStruct_GetString(msg, s_08136d7c, &pattern) != 0) {
        enroll->f92[0] = 0;
        if (StarRec_PAL_MutexSignal(enroll->f76) != 0) {
            CDispatcher_SendError2Router(enroll->cdispatcher, s_08137190);
        }
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08137204);
        return 1;
    }
    status = SetPatterns(enroll, rulename, pattern);
    if (status == 0) {
        enroll->f92[0] = 0;
        if (StarRec_PAL_MutexSignal(enroll->f76) != 0) {
            CDispatcher_SendError2Router(enroll->cdispatcher, s_08137190);
        }
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08137458);
        return 1;
    }
    if (playerIsVepFile(rulename) != 0)
        respond = 1;
    else if (StarRec_PAL_strcmp(status, s_081364d4) != 0)
        respond = 1;
    else if (enroll->config->callname == 0)
        respond = 1;
    if (respond == 1) {
        if (GCFStruct_AppendIdentFV(resp, s_08137180, status) != 0) {
            enroll->f92[0] = 0;
            if (StarRec_PAL_MutexSignal(enroll->f76) != 0) {
                CDispatcher_SendError2Router(enroll->cdispatcher, s_08137190);
            }
            GCFStruct_FreeGCFStruct(resp);
            CDispatcher_SendError2Router(enroll->cdispatcher, s_08137478);
            return 1;
        }
        if (CDispatcher_SendGCFStruct2Router(enroll->cdispatcher, resp) != 0) {
            enroll->f92[0] = 0;
            if (StarRec_PAL_MutexSignal(enroll->f76) != 0) {
                CDispatcher_SendError2Router(enroll->cdispatcher, s_08137190);
            }
            GCFStruct_FreeGCFStruct(resp);
            CDispatcher_SendError2Router(enroll->cdispatcher, s_081374b8);
            return 1;
        }
        enroll->f92[0] = 0;
    } else {
        if (enroll->f56 != 0) {
            enroll->f92[0] = 0;
            if (StarRec_PAL_MutexSignal(enroll->f76) != 0) {
                CDispatcher_SendError2Router(enroll->cdispatcher, s_08137190);
            }
            GCFStruct_FreeGCFStruct(enroll->f56);
            enroll->f56 = 0;
            CDispatcher_SendError2Router(enroll->cdispatcher, s_081374e8);
            return 1;
        }
        enroll->f56 = resp;
        resp = 0;
    }
    if (StarRec_PAL_MutexSignal(enroll->f76) != 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08137190);
    }
    return 0;
}
