/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "enroll.h"

int StarRec_IoFileClose(void **file);
int StarRec_IoMemClose(void **file);
int StarRec_IoMemInit(void **file, void *data, int size, int used, int f, int mode);
int StarRec_IoFileCRCInit(void **file, const char *path, int mode, int type);
int StarRec_PAL_SemaWait(void *sema);
int StarRec_PAL_remove(const char *path);
void *StarRec_PAL_memcpy(void *dst, const void *src, unsigned int size);
void *internStarRec_PAL_malloc(int size);
void *internStarRec_PAL_calloc(int count, int size);
int StarRec_PAL_strlen(const char *s);
char *StarRec_PAL_strcpy(char *dst, const char *src);
char *StarRec_PAL_strncpy(char *dst, const char *src, unsigned int len);
char *StarRec_PAL_strcat(char *dst, const char *src);
int itostr(int value, char **str);
const char *playerIsTep(const char *name) __asm__("FUN_080654d0");
int SS_GetCatFilePath(void *cdispatcher, const char *dirname, const char *cat_dirname, const char *cat,
                      const char *filename, char **path) __asm__("FUN_0806d3c0");
int SS_GetFilePath(void *cdispatcher, const char *dirname, const char *filename, char **path) __asm__("FUN_0806d624");
void SS_FreePath(char *path) __asm__("FUN_0806d7a0");
int SSVERulePatternList_SetIncompleteEncodedVEPrompt(void *list, const char *name, void **data) __asm__("FUN_08070994");
int StarRec_EncoderMgr_Prepare(void *mgr, const char *name, void *file, void *callback,
                               void *arg) __asm__("FUN_0809ed4c");
int StarRec_EncoderMgr_Encode(void *mgr, const char *name, void *src) __asm__("FUN_0809ed9c");
int StarRec_EncoderMgr_WriteHeader(void *mgr, const char *name) __asm__("FUN_0809ede4");
int StarRec_EncoderMgr_Abort(void *mgr, const char *name) __asm__("FUN_0809ee24");
int StarRec_EncoderMgr_Finish(void *mgr, const char *name) __asm__("FUN_0809ee64");
int DsrF_GetPrompt(void *handle, int *numSamples, short **samples) __asm__("FUN_080b018c");
void SSDsrEnroll_VEPromptEncodedCb(void *data, void *io, int reason) __asm__("FUN_0806d184");
int DSR_GetPrompt(void *data, struct GCFStruct *msg) __asm__("FUN_0806c51c");

extern char s_08136290[], s_08136344[], s_081364d4[], s_081364dc[], s_08136af8[], s_08136b04[], s_08136b14[],
    s_08138cc8[], s_08139784[], s_0813b324[], s_0813b380[], s_0813db84[], s_0813dbb0[], s_0813dbdc[], s_0813dc00[],
    s_0813dc2c[], s_0813dc5c[], s_0813dc94[], s_0813dcec[], s_0813dd34[], s_0813dd78[], s_0813ddc0[], s_0813de04[],
    s_0813de54[], s_0813de9c[], s_0813dee0[], s_0813df20[], s_0813df4c[], s_0813dfb4[], s_0813dfe4[], s_0813e014[],
    s_0813e02c[], s_0813e030[], s_0813e070[], s_0813e098[], s_0813e0d8[], s_0813e110[], s_0813e14c[], s_0813e170[],
    s_0813e1b8[], s_0813e1f0[], s_0813e260[], s_0813e2b8[], s_0813e30c[], s_0813e348[], s_0813e380[], s_0813e3a0[],
    s_0813e3e0[], s_0813e408[], s_0813e454[], s_0813e48c[], s_0813e4cc[], s_0813e4f8[], s_0813e538[], s_0813e560[],
    s_0813e5a4[], s_0813e5d0[], s_0813e614[], s_0813e644[], s_0813e67c[], s_0813e6a0[], s_0813e6f4[], s_0813e748[],
    s_0813e7a4[], s_0813e7f0[], s_0813e83c[], s_0813e88c[], s_0813e8e0[], s_0813e930[], s_0813e980[], s_0813e9d0[],
    s_0813ea0c[], s_0813ea48[], s_0813ea6c[], s_0813eab4[], s_0813ead0[], s_0813eae0[], s_0813eb20[], s_0813eb4c[];

static inline int GetBaseName(const char *name, char **base)
{
    int ret = 1;
    int len;
    int i;
    int n;
    int ext;

    if (name == 0)
        ret = 0;
    else if (base == 0)
        ret = 0;
    else if (*base != 0)
        ret = 0;
    else {
        len = StarRec_PAL_strlen(name);
        if (len == 0)
            ret = 0;
        else {
            i = len - 1;
            while (name[i] != '.' && i != 0)
                i--;
            ext = i == 0 ? 0 : len - i;
            n = len - ext;
            *base = internStarRec_PAL_malloc(n + 1);
            if (*base == 0)
                ret = 0;
            else if (StarRec_PAL_strncpy(*base, name, n) == 0) {
                ret = 0;
                if (*base != 0) {
                    internStarRec_PAL_free(*base);
                    *base = 0;
                }
            } else
                (*base)[n] = 0;
        }
    }
    return ret;
}

static inline int GetVEPromptFilename(struct SSDsrEnroll *enroll, char **filename)
{
    char *base = 0;
    char *num = 0;
    int len = 0;
    int ret = 1;

    if (enroll == 0)
        ret = 0;
    else if (enroll->patternname == 0)
        ret = 0;
    else if (enroll->f40 < 0)
        ret = 0;
    else if (filename == 0)
        ret = 0;
    else if (*filename != 0)
        ret = 0;
    else {
        if (GetBaseName(enroll->patternname, &base) != 1)
            ret = 0;
        else {
            len += StarRec_PAL_strlen(base);
            if (itostr(enroll->f40, &num) != 1)
                ret = 0;
            else {
                len += StarRec_PAL_strlen(num);
                len += StarRec_PAL_strlen(enroll->extension);
                *filename = internStarRec_PAL_malloc(len + 3);
                if (*filename == 0)
                    ret = 0;
                else if (StarRec_PAL_strcpy(*filename, base) == 0)
                    ret = 0;
                else if (StarRec_PAL_strcat(*filename, s_0813e02c) == 0)
                    ret = 0;
                else if (StarRec_PAL_strcat(*filename, num) == 0)
                    ret = 0;
                else if (StarRec_PAL_strcat(*filename, s_08136290) == 0)
                    ret = 0;
                else if (StarRec_PAL_strcat(*filename, enroll->extension) == 0)
                    ret = 0;
            }
        }
        if (base != 0) {
            internStarRec_PAL_free(base);
            base = 0;
        }
        if (num != 0) {
            internStarRec_PAL_free(num);
            num = 0;
        }
        if (ret == 0 && *filename != 0) {
            internStarRec_PAL_free(*filename);
            *filename = 0;
        }
    }
    return ret;
}

static inline int SSDsrEnroll_StartEncode(struct SSDsrEnroll *enroll, void *src, void *dest)
{
    int ret = 0;

    if (enroll->cdispatcher == 0)
        ret = 1;
    else if (enroll->source == 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813e6a0);
        ret = 1;
    } else if (enroll->extension == 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813e6f4);
        ret = 1;
    } else if (enroll->sema == 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813e748);
        ret = 1;
    } else if (src == 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813e7a4);
        ret = 1;
    } else if (dest == 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813e7f0);
        ret = 1;
    } else {
        if (StarRec_EncoderMgr_Prepare(enroll->source, enroll->extension, dest, SSDsrEnroll_VEPromptEncodedCb,
                                       enroll) != 0) {
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813e83c);
            ret = 1;
        } else if (StarRec_EncoderMgr_WriteHeader(enroll->source, enroll->extension) != 0) {
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813e88c);
            ret = 1;
        } else if (StarRec_EncoderMgr_Encode(enroll->source, enroll->extension, src) != 0) {
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813e8e0);
            ret = 1;
        } else if (StarRec_EncoderMgr_Finish(enroll->source, enroll->extension) != 0) {
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813e930);
            ret = 1;
        }
        if (ret != 0) {
            if (StarRec_EncoderMgr_Abort(enroll->source, enroll->extension) == 0)
                StarRec_PAL_SemaWait(enroll->sema);
        }
    }
    return ret;
}

static inline const char *GetPrompt(struct SSDsrEnroll *enroll, const char *prompt)
{
    void *io = 0;
    void *data = 0;
    void *file = 0;
    char *filename = 0;
    char *path = 0;
    const char *dest = 0;
    const char *rule = 0;
    const char *text = s_081364d4;
    short *samples = 0;
    short *buf = 0;
    int numSamples = 0;
    char *base;
    int len;
    int i;
    int ext;
    int n;
    int res;

    if (enroll->cdispatcher == 0)
        text = s_081364dc;
    else if (prompt == 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813dc5c);
        text = s_081364dc;
    } else if (enroll->patternList == 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813dc94);
        text = s_081364dc;
    } else if (enroll->source == 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813dcec);
        text = s_081364dc;
    } else if (enroll->extension == 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813dd34);
        text = s_081364dc;
    } else if (enroll->dsr == 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813dd78);
        text = s_081364dc;
    } else if (enroll->enrollRule == 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813ddc0);
        text = s_081364dc;
    } else if (enroll->sema == 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813de04);
        text = s_081364dc;
    } else if (enroll->f40 < 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813de54);
        text = s_081364dc;
    } else {
        if (StarRec_PAL_MutexWait(enroll->mutex) != 0)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813de9c);
        if (enroll->number >= 0) {
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813dee0);
            text = s_081364dc;
            if (SSDsr_SetErrorMsg(enroll->dsr, s_0813df20, 0) != 1)
                CDispatcher_SendError2Router(enroll->cdispatcher, s_0813e0d8);
        } else if (StarRec_PAL_strcmp(prompt, s_08139784) == 0) {
            if (SSVERulePatternList_SetIncompleteEncodedVEPrompt(enroll->patternList, 0, 0) != 0) {
                CDispatcher_SendError2Router(enroll->cdispatcher, s_0813df4c);
                text = s_081364dc;
                if (SSDsr_SetErrorMsg(enroll->dsr, s_0813dfb4, 0) != 1)
                    CDispatcher_SendError2Router(enroll->cdispatcher, s_0813e0d8);
            } else {
                rule = playerIsTep(enroll->enrollRule);
                if (rule == 0) {
                    CDispatcher_SendError2Router(enroll->cdispatcher, s_0813dfe4);
                    text = s_081364dc;
                    if (SSDsr_SetErrorMsg(enroll->dsr, s_0813e014, 0) != 1)
                        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813e0d8);
                } else if (GetVEPromptFilename(enroll, &filename) != 1) {
                    CDispatcher_SendError2Router(enroll->cdispatcher, s_0813e030);
                    text = s_081364dc;
                    if (SSDsr_SetErrorMsg(enroll->dsr, s_0813e070, 0) != 1)
                        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813e0d8);
                } else {
                    if (SS_GetCatFilePath(enroll->cdispatcher, s_08136af8, s_08136b04, rule, filename, &path) != 1) {
                        if (SS_GetFilePath(enroll->cdispatcher, s_08136af8, filename, &path) != 1) {
                            if (path != 0) {
                                SS_FreePath(path);
                                path = 0;
                            }
                            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813e098);
                            text = s_081364dc;
                            if (SSDsr_SetErrorMsg(enroll->dsr, s_08136b14, 0) != 1)
                                CDispatcher_SendError2Router(enroll->cdispatcher, s_0813e0d8);
                        }
                    }
                    dest = filename;
                }
            }
        } else {
            if (SS_GetFilePath(enroll->cdispatcher, s_0813b380, prompt, &path) != 1) {
                CDispatcher_SendError2Router(enroll->cdispatcher, s_0813e110);
                text = s_081364dc;
                if (SSDsr_SetErrorMsg(enroll->dsr, s_0813e14c, 0) != 1)
                    CDispatcher_SendError2Router(enroll->cdispatcher, s_0813e0d8);
            } else
                dest = prompt;
        }
        if (enroll->number > 0)
            enroll->f92[2] = 0;
        if (StarRec_PAL_strcmp(text, s_081364dc) != 0) {
            if (path == 0) {
                CDispatcher_SendError2Router(enroll->cdispatcher, s_0813e170);
                text = s_081364dc;
                if (SSDsr_SetErrorMsg(enroll->dsr, s_08138cc8, 0) != 1)
                    CDispatcher_SendError2Router(enroll->cdispatcher, s_0813e0d8);
            } else if (DsrF_GetPrompt(SSDsr_GetF12(enroll->dsr), &numSamples, &samples) != 0) {
                CDispatcher_SendError2Router(enroll->cdispatcher, s_0813e1b8);
                text = s_081364dc;
                if (SSDsr_SetErrorMsg(enroll->dsr, s_08136344, DSR_GetErrorText(SSDsr_GetF12(enroll->dsr))) != 1)
                    CDispatcher_SendError2Router(enroll->cdispatcher, s_0813e0d8);
            } else if (numSamples <= 0) {
                CDispatcher_SendError2Router(enroll->cdispatcher, s_0813e1f0);
                text = s_081364dc;
                if (SSDsr_SetErrorMsg(enroll->dsr, s_0813e260, 0) != 1)
                    CDispatcher_SendError2Router(enroll->cdispatcher, s_0813e0d8);
            } else if (samples == 0) {
                CDispatcher_SendError2Router(enroll->cdispatcher, s_0813e2b8);
                text = s_081364dc;
                if (SSDsr_SetErrorMsg(enroll->dsr, s_0813e30c, 0) != 1)
                    CDispatcher_SendError2Router(enroll->cdispatcher, s_0813e0d8);
            } else {
                buf = internStarRec_PAL_malloc(numSamples * 2);
                if (buf == 0) {
                    CDispatcher_SendError2Router(enroll->cdispatcher, s_0813e348);
                    text = s_081364dc;
                    if (SSDsr_SetErrorMsg(enroll->dsr, s_0813e380, 0) != 1)
                        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813e0d8);
                } else if (StarRec_PAL_memcpy(buf, samples, numSamples * 2) == 0) {
                    CDispatcher_SendError2Router(enroll->cdispatcher, s_0813e3a0);
                    text = s_081364dc;
                    if (SSDsr_SetErrorMsg(enroll->dsr, s_0813e3e0, 0) != 1)
                        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813e0d8);
                } else if (StarRec_IoMemInit(&data, buf, numSamples * 2, numSamples * 2, 0, 2) != 0) {
                    CDispatcher_SendError2Router(enroll->cdispatcher, s_0813e408);
                    text = s_081364dc;
                    if (SSDsr_SetErrorMsg(enroll->dsr, s_0813e454, 0) != 1)
                        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813e0d8);
                } else if (StarRec_IoMemInit(&io, buf, numSamples * 2, numSamples * 2, 0, 2) != 0) {
                    CDispatcher_SendError2Router(enroll->cdispatcher, s_0813e408);
                    text = s_081364dc;
                    if (SSDsr_SetErrorMsg(enroll->dsr, s_0813e454, 0) != 1)
                        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813e0d8);
                } else if (StarRec_IoFileCRCInit(&file, path, 3, 2) != 0) {
                    CDispatcher_SendError2Router(enroll->cdispatcher, s_0813e48c);
                    text = s_081364dc;
                    if (SSDsr_SetErrorMsg(enroll->dsr, s_0813e4cc, 0) != 1)
                        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813e0d8);
                } else if (dest == 0) {
                    CDispatcher_SendError2Router(enroll->cdispatcher, s_0813e4f8);
                    text = s_081364dc;
                    if (SSDsr_SetErrorMsg(enroll->dsr, s_0813e538, 0) != 1)
                        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813e0d8);
                } else {
                    len = StarRec_PAL_strlen(dest);
                    i = len - 1;
                    while (dest[i] != '.' && i != 0)
                        i--;
                    ext = i == 0 ? 0 : len - i;
                    n = len - ext;
                    base = internStarRec_PAL_calloc(n + 1, 1);
                    if (base == 0) {
                        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813e348);
                        text = s_081364dc;
                        if (SSDsr_SetErrorMsg(enroll->dsr, s_0813e380, 0) != 1)
                            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813e0d8);
                    } else if (StarRec_PAL_strncpy(base, dest, n) == 0) {
                        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813e560);
                        text = s_081364dc;
                        if (SSDsr_SetErrorMsg(enroll->dsr, s_0813e5a4, 0) != 1)
                            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813e0d8);
                    } else {
                        enroll->rulename = internStarRec_PAL_malloc(StarRec_PAL_strlen(enroll->enrollRule) + 1);
                        if (enroll->rulename == 0) {
                            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813e5d0);
                            text = s_081364dc;
                            if (SSDsr_SetErrorMsg(enroll->dsr, s_0813e614, 0) != 1)
                                CDispatcher_SendError2Router(enroll->cdispatcher, s_0813e0d8);
                        } else if (StarRec_PAL_strcpy(enroll->rulename, enroll->enrollRule) == 0) {
                            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813e644);
                            text = s_081364dc;
                            if (SSDsr_SetErrorMsg(enroll->dsr, s_0813e67c, 0) != 1)
                                CDispatcher_SendError2Router(enroll->cdispatcher, s_0813e0d8);
                        } else if (SSDsrEnroll_StartEncode(enroll, io, file) != 0) {
                            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813e980);
                            text = s_081364dc;
                            if (SSDsr_SetErrorMsg(enroll->dsr, s_0813e9d0, 0) != 1)
                                CDispatcher_SendError2Router(enroll->cdispatcher, s_0813e0d8);
                        } else if (SSVERulePatternList_SetIncompleteEncodedVEPrompt(enroll->patternList, base,
                                                                                    &data) != 0) {
                            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813ea0c);
                            text = s_081364dc;
                            if (SSDsr_SetErrorMsg(enroll->dsr, s_0813ea48, 0) != 1)
                                CDispatcher_SendError2Router(enroll->cdispatcher, s_0813e0d8);
                            if (StarRec_EncoderMgr_Abort(enroll->source, enroll->extension) == 0)
                                StarRec_PAL_SemaWait(enroll->sema);
                        } else {
                            enroll->number = enroll->f40;
                            if (StarRec_PAL_MutexSignal(enroll->mutex) != 0)
                                CDispatcher_SendError2Router(enroll->cdispatcher, s_0813ea6c);
                        }
                    }
                    if (base != 0)
                        internStarRec_PAL_free(base);
                }
            }
        }
        if (StarRec_PAL_strcmp(text, s_081364dc) == 0) {
            if (StarRec_PAL_MutexSignal(enroll->mutex) != 0)
                CDispatcher_SendError2Router(enroll->cdispatcher, s_0813ea6c);
            if (data != 0)
                StarRec_IoMemClose(&data);
            if (io != 0)
                StarRec_IoMemClose(&io);
            if (file != 0) {
                StarRec_IoFileClose(&file);
                StarRec_PAL_remove(path);
            }
            if (buf != 0)
                internStarRec_PAL_free(buf);
            if (enroll->number < 0 && enroll->rulename != 0) {
                internStarRec_PAL_free(enroll->rulename);
                enroll->rulename = 0;
            }
            samples = 0;
            if (path != 0) {
                SS_FreePath(path);
                path = 0;
            }
        } else if (StarRec_PAL_strcmp(prompt, s_08139784) == 0 && enroll->f92[3] != 1) {
            if (path != 0) {
                SS_FreePath(path);
                path = 0;
            }
        } else {
            enroll->lastPattern = path;
            path = 0;
        }
        if (filename != 0) {
            internStarRec_PAL_free(filename);
            filename = 0;
        }
    }
    return text;
}

int DSR_GetPrompt(void *data, struct GCFStruct *msg)
{
    struct SSDsrEnroll *enroll = 0;
    const char *prompt = 0;
    struct GCFStruct *resp = 0;
    const char *text = 0;
    int send = 0;

    if (data == 0)
        return 1;
    enroll = data;
    if (msg == 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813db84);
        return 1;
    }
    if (SSDsr_SetErrorMsg(enroll->dsr, 0, 0) != 1)
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813dbb0);
    if (msg->type == 3) {
        StarRec_PAL_MutexWait(enroll->mutex);
        if (enroll->number >= 0 && enroll->source != 0 && enroll->extension != 0 && enroll->f64 != 0) {
            StarRec_PAL_MutexSignal(enroll->mutex);
            SSDsrEnroll_StorePattern(enroll, enroll->number, enroll->rulename);
        } else
            StarRec_PAL_MutexSignal(enroll->mutex);
        return 0;
    }
    if (msg->type != 1) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813dbdc);
        return 1;
    }
    if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813dc00);
        return 1;
    }
    if (GCFStruct_GetString(msg, s_0813b324, &prompt) != 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813dc2c);
        return 1;
    }
    text = GetPrompt(enroll, prompt);
    if (text == 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813eab4);
        return 1;
    }
    if (StarRec_PAL_strcmp(prompt, s_08139784) == 0 && enroll->f92[3] != 1)
        send = 1;
    else if (StarRec_PAL_strcmp(text, s_081364dc) == 0)
        send = 1;
    if (send == 1) {
        if (GCFStruct_AppendIdentFV(resp, s_0813ead0, text) != 0) {
            GCFStruct_FreeGCFStruct(resp);
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813eae0);
            return 1;
        }
        if (CDispatcher_SendGCFStruct2Router(enroll->cdispatcher, resp) != 0) {
            GCFStruct_FreeGCFStruct(resp);
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813eb20);
            return 1;
        }
    } else {
        if (enroll->f64 != 0) {
            GCFStruct_FreeGCFStruct(resp);
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813eb4c);
            return 1;
        }
        enroll->f64 = resp;
        resp = 0;
    }
    return 0;
}
