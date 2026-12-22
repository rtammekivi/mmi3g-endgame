/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "enroll.h"

struct DynString {
    char *text;
};

struct Text2 {
    char text[2] __attribute__((aligned(2)));
};

struct EncoderNames {
    const char *name[4];
};

int CDispatcher_GetSvcCompHandle(void *cdispatcher, const char *name, void **handle);
int CDispatcher_AddCallMsgListener(void *cdispatcher, const char *svc, const char *name, const char *params,
                                   const char *resp, void *fn, void *arg);
int CDispatcher_AddAbrtMsgListener(void *cdispatcher, const char *svc, const char *name, void *fn, void *arg);
int CDispatcher_AddCtrlMsgListener(void *cdispatcher, const char *svc, int type, void *fn, void *arg);
int CDispatcher_AddRespMsgListener(void *cdispatcher, const char *svc, const char *name, void *fn, void *arg);
int ConfigMgr_GetValueStringElem(void *mgr, const char *section, const char *key, int elem, const char **value,
                                 unsigned int *len);
int ConfigMgr_GetValueStringDef(void *mgr, const char *section, const char *key, const char *def, const char **value,
                                unsigned int *len);
int ConfigMgr_GetValueIntegerElem(void *mgr, const char *section, const char *key, int elem, int *value);
int ConfigMgr_GetValueIntegerElemDef(void *mgr, const char *section, const char *key, int elem, int min, int max,
                                     int def, int *value);
int ConfigMgr_GetNumValueElems(void *mgr, const char *section, const char *key, unsigned int *count);
int StarRec_PAL_MutexInit(void **m);
int StarRec_PAL_SemaInit(void **sema, int value);
void *internStarRec_PAL_malloc(int size);
void *internStarRec_PAL_calloc(int count, int size);
int StarRec_PAL_strlen(const char *s);
char *StarRec_PAL_strcpy(char *dst, const char *src);
char *StarRec_PAL_strncpy(char *dst, const char *src, unsigned int len);
char *StarRec_PAL_strncat(char *dst, const char *src, unsigned int len);
int itostr(int value, char **str);
int dynstring_init(struct DynString **s);
int dynstring_deInit(struct DynString **s);
int dynstring_append(struct DynString *s, const char *fmt, ...);
int dynstring_reset(struct DynString *s);
int EncMgr_Init(void **mgr) __asm__("FUN_0809ebe0");
int EncMgr_Register(void *mgr, const char *name, void *ops, void *param) __asm__("FUN_0809ec60");
int StarRec_EncoderMgr_SetParam(void *mgr, const char *encoder, const char *name,
                                const char *value) __asm__("FUN_0809eea4");
int SSDsr_Init(void **dsr, void *cdispatcher, void *configMgr, void *params) __asm__("FUN_080e70a0");
int SSDsrEnroll_Destroy(struct SSDsrEnroll **handle) __asm__("FUN_0806582c");
int SSDsrEnroll_CtrlRsetCb(void *data) __asm__("FUN_0806b4e8");
int SSDsrEnroll_SetVERulePatternInListRespMsgCb(void *data, struct GCFStruct *msg) __asm__("FUN_0806b654");
int DSR_Finish(void *data, struct GCFStruct *msg) __asm__("FUN_08069868");
int DSR_GetFreePatternNr(void *data, struct GCFStruct *msg) __asm__("FUN_08065be0");
int DSR_GetNrOfPatterns(void *data, struct GCFStruct *msg) __asm__("FUN_08065dd4");
int DSR_GetPatternNrList(void *data, struct GCFStruct *msg) __asm__("FUN_0806604c");
int DSR_SetPatterns(void *data, struct GCFStruct *msg) __asm__("FUN_0806670c");
int DSR_GetPatterns(void *data, struct GCFStruct *msg) __asm__("FUN_080664cc");
int DSR_DeletePatterns(void *data, struct GCFStruct *msg) __asm__("FUN_08066fd8");
int DSR_CheckConsistency(void *data, struct GCFStruct *msg) __asm__("FUN_08067128");
int DSR_StartEnroll(void *data, struct GCFStruct *msg) __asm__("FUN_08067bc4");
int DSR_TextEnroll(void *data, struct GCFStruct *msg) __asm__("FUN_08067f50");
int DSR_VoiceEnroll(void *data, struct GCFStruct *msg) __asm__("FUN_08069a48");
int DSR_CheckUtterances(void *data, struct GCFStruct *msg) __asm__("FUN_08069f58");
int DSR_GetPrompt(void *data, struct GCFStruct *msg) __asm__("FUN_0806c51c");
int DSR_GetPromptGetStatus(void *data, struct GCFStruct *msg) __asm__("FUN_0806a234");
int DSR_GetPromptWait(void *data, struct GCFStruct *msg) __asm__("FUN_0806a45c");
int DSR_DeletePrompt(void *data, struct GCFStruct *msg) __asm__("FUN_0806a5ec");
int DSR_EndEnroll(void *data, struct GCFStruct *msg) __asm__("FUN_0806a83c");
int DSR_AbortEnroll(void *data, struct GCFStruct *msg) __asm__("FUN_0806aa50");
int DSR_GetTEPPhonetic(void *data, struct GCFStruct *msg) __asm__("FUN_0806ac7c");
int SSDsrEnroll_Init(struct SSDsrEnroll **handle, void *cdispatcher, void *configMgr,
                     struct SSDsrEnrollConfig *config) __asm__("FUN_0806b838");

extern const struct Text2 s_0813d4c0;
extern const struct EncoderNames s_0813d034;

extern char s_08139784[], s_0813d044[], s_0813d0b4[], s_0813d110[], s_0813d174[], s_0813d188[], s_0813d1f8[],
    s_0813d26c[], s_0813d2ec[], s_0813d368[], s_0813d3e8[], s_0813d45c[], s_0813d474[], s_0813d494[], s_0813d4a8[],
    s_0813d4c4[], s_0813d4cc[], s_0813d4e0[], s_0813d4f4[], s_0813d51c[], s_0813d540[], s_0813d560[],
    s_0813d580[], s_0813d648[], s_0813d65c[], s_0813d668[], s_0813d68c[], s_0813d6a4[], s_0813d6b4[], s_0813d6dc[],
    s_0813d6f0[], s_0813d724[], s_0813d73c[], s_0813d750[], s_0813d770[], s_0813d780[], s_0813d794[], s_0813d7a4[],
    s_0813d7b8[], s_0813d7d8[], s_0813d7ec[], s_0813d824[], s_0813d83c[], s_0813d88c[], s_0813d8a4[], s_0813d8b4[],
    s_0813d8c4[], s_0813d8d4[], s_0813d8ec[], s_0813d8fc[], s_0813d90c[], s_0813d950[], s_0813d9a0[], s_0813d9b4[],
    s_0813d9cc[], s_0813d9dc[], s_0813d9ec[], s_0813da1c[], s_0813da34[], s_0813da4c[], s_0813da60[], s_0813da78[],
    s_0813da8c[], s_0813dab8[], s_0813dac8[], s_0813dadc[], s_0813daec[], s_0813db40[], s_0813db54[];

static inline int SSDsrEnroll_CheckEncoderConfiguration(struct SSDsrEnroll *enroll, void *configMgr)
{
    const char *encoder = 0;
    int j = 0;
    unsigned int len = 0;
    int i = 0;
    int ret = 0;
    struct EncoderNames defaults = s_0813d034;

    if (enroll == 0)
        ret = 1;
    else if (enroll->cdispatcher == 0)
        ret = 1;
    else if (enroll->config->svcName == 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813d044);
        ret = 1;
    } else if (configMgr == 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813d0b4);
        ret = 1;
    } else if (enroll->extension != 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813d110);
        ret = 1;
    } else {
        switch (ConfigMgr_GetValueStringElem(configMgr, enroll->config->svcName, s_0813d174, 0, &encoder, &len)) {
        case 0:
            if (encoder != 0) {
                if (enroll->extension != 0) {
                    internStarRec_PAL_free(enroll->extension);
                    enroll->extension = 0;
                }
                enroll->extension = internStarRec_PAL_malloc(len + 1);
                if (enroll->extension == 0) {
                    CDispatcher_SendError2Router(enroll->cdispatcher, s_0813d188);
                    ret = 1;
                } else if (StarRec_PAL_strncpy(enroll->extension, encoder, len) == 0) {
                    CDispatcher_SendError2Router(enroll->cdispatcher, s_0813d1f8);
                    ret = 1;
                    internStarRec_PAL_free(enroll->extension);
                    enroll->extension = 0;
                } else
                    enroll->extension[len] = 0;
            }
            break;
        case 9:
            i = 0;
            len = StarRec_PAL_strlen(defaults.name[i]);
            if (len == 0) {
                CDispatcher_SendError2Router(enroll->cdispatcher, s_0813d26c);
                ret = 1;
            } else {
                if (enroll->extension != 0) {
                    internStarRec_PAL_free(enroll->extension);
                    enroll->extension = 0;
                }
                enroll->extension = internStarRec_PAL_malloc(len + 1);
                if (enroll->extension == 0) {
                    CDispatcher_SendError2Router(enroll->cdispatcher, s_0813d2ec);
                    ret = 1;
                } else if (StarRec_PAL_strncpy(enroll->extension, defaults.name[j], len) == 0) {
                    CDispatcher_SendError2Router(enroll->cdispatcher, s_0813d368);
                    ret = 1;
                    internStarRec_PAL_free(enroll->extension);
                    enroll->extension = 0;
                } else
                    enroll->extension[len] = 0;
            }
            break;
        default:
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813d3e8);
            ret = 1;
            break;
        }
    }
    return ret;
}

int SSDsrEnroll_Init(struct SSDsrEnroll **handle, void *cdispatcher, void *configMgr, struct SSDsrEnrollConfig *config)
{
    int ret;
    struct SSDsrEnroll **out = handle;
    struct SSDsrEnroll *enroll = 0;
    struct DynString *usage = 0;
    int sampleRate = 0;
    int promptRate = 0;
    char *rate = 0;
    char *prate = 0;
    unsigned int k = 0;
    int added = 0;
    int i = 0;
    int res;
    const char *tep;
    unsigned int len;

    if (handle == 0)
        ret = 1;
    else if (cdispatcher == 0)
        ret = 1;
    else if (configMgr == 0)
        ret = 1;
    else if (config == 0)
        ret = 1;
    else {
        *handle = 0;
        enroll = internStarRec_PAL_malloc(sizeof(*enroll));
        if (enroll == 0)
            ret = 1;
        else {
            enroll->f4 = configMgr;
            enroll->config = config;
            enroll->dsr = 0;
            if (SSDsr_Init(&enroll->dsr, cdispatcher, configMgr, config) != 0) {
                internStarRec_PAL_free(enroll);
                ret = 1;
            } else if (StarRec_PAL_MutexInit(&enroll->f72) != 0) {
                SSDsrEnroll_Destroy(&enroll);
                ret = 1;
            } else if (StarRec_PAL_MutexInit(&enroll->f76) != 0) {
                SSDsrEnroll_Destroy(&enroll);
                ret = 1;
            } else if (StarRec_PAL_MutexInit(&enroll->f80) != 0) {
                SSDsrEnroll_Destroy(&enroll);
                ret = 1;
            } else if (StarRec_PAL_MutexInit(&enroll->mutex) != 0) {
                SSDsrEnroll_Destroy(&enroll);
                ret = 1;
            } else if (CDispatcher_GetSvcCompHandle(cdispatcher, enroll->config->patternListName,
                                                    &enroll->patternList) != 0) {
                SSDsrEnroll_Destroy(&enroll);
                ret = 1;
            } else {
                enroll->enrollRule = 0;
                enroll->patternname = 0;
                enroll->f52 = 0;
                enroll->f56 = 0;
                enroll->f60 = 0;
                enroll->extension = 0;
                enroll->source = 0;
                enroll->rulename = 0;
                enroll->lastPattern = 0;
                enroll->f64 = 0;
                enroll->f68 = 0;
                enroll->sema = 0;
                enroll->cdispatcher = cdispatcher;
                enroll->f40 = -1;
                enroll->number = -1;
                enroll->ignoredErrors = 0;
                enroll->f120 = 0;
                enroll->f92[0] = 0;
                enroll->f92[2] = 0;
                enroll->f92[1] = 0;
                enroll->f92[3] = 0;
                enroll->f108 = 0;
                enroll->numIgnoredErrors = 0;
                enroll->f124 = 0;
                if (EncMgr_Init(&enroll->source) != 0) {
                    SSDsrEnroll_Destroy(&enroll);
                    ret = 1;
                } else if (SSDsrEnroll_CheckEncoderConfiguration(enroll, configMgr) != 0) {
                    SSDsrEnroll_Destroy(&enroll);
                    ret = 1;
                } else if (StarRec_PAL_SemaInit(&enroll->sema, 0) != 0) {
                    SSDsrEnroll_Destroy(&enroll);
                    ret = 1;
                } else if (ConfigMgr_GetValueIntegerElemDef(configMgr, enroll->config->svcName, s_0813d45c, 0, 5000,
                                                            49152, 11025, &sampleRate) != 0) {
                    SSDsrEnroll_Destroy(&enroll);
                    ret = 1;
                } else if (itostr(sampleRate, &rate) != 1) {
                    SSDsrEnroll_Destroy(&enroll);
                    ret = 1;
                } else {
                    res = ConfigMgr_GetValueIntegerElem(configMgr, enroll->config->svcName, s_0813d474, 0, &promptRate);
                    if (res != 0) {
                        if (__builtin_expect(res != 9, 1)) {
                            SSDsrEnroll_Destroy(&enroll);
                            if (rate != 0) {
                                internStarRec_PAL_free(rate);
                                rate = 0;
                            }
                            ret = 1;
                            goto end;
                        }
                        promptRate = sampleRate;
                    }
                    if (itostr(promptRate, &prate) != 1) {
                        SSDsrEnroll_Destroy(&enroll);
                        if (rate != 0) {
                            internStarRec_PAL_free(rate);
                            rate = 0;
                        }
                        ret = 1;
                        goto end;
                    }
                    tep = 0;
                    len = 0;
                    if (ConfigMgr_GetValueStringDef(configMgr, enroll->config->svcName, s_0813d494, s_0813d4a8, &tep,
                                                    &len) == 0) {
                        struct Text2 space = s_0813d4c0;

                        enroll->f124 = internStarRec_PAL_calloc(len + 2, 1);
                        if (enroll->f124 != 0) {
                            if (StarRec_PAL_strcmp(tep, s_0813d4c4) == 0)
                                len = 0;
                            if (len != 0) {
                                StarRec_PAL_strcpy(enroll->f124, space.text);
                                StarRec_PAL_strncat(enroll->f124, tep, len);
                                len++;
                            }
                            ((char *)enroll->f124)[len] = 0;
                        }
                    }
                    if (enroll->f124 == 0) {
                        SSDsrEnroll_Destroy(&enroll);
                        ret = 1;
                        goto end;
                    }
                    for (; enroll->config->encoders[i].name != 0; i++) {
                        if (StarRec_PAL_strcmp(enroll->config->encoders[i].name, enroll->extension) == 0) {
                            if (EncMgr_Register(enroll->source, enroll->config->encoders[i].name,
                                                enroll->config->encoders[i].ops, enroll->config->encoders[i].param) != 0) {
                                SSDsrEnroll_Destroy(&enroll);
                                if (prate != 0) {
                                    internStarRec_PAL_free(prate);
                                    prate = 0;
                                }
                                if (rate != 0) {
                                    internStarRec_PAL_free(rate);
                                    rate = 0;
                                }
                                ret = 1;
                                goto end;
                            }
                            if (StarRec_EncoderMgr_SetParam(enroll->source, enroll->config->encoders[i].name,
                                                            s_0813d4cc, rate) != 0) {
                                SSDsrEnroll_Destroy(&enroll);
                                if (prate != 0) {
                                    internStarRec_PAL_free(prate);
                                    prate = 0;
                                }
                                if (rate != 0) {
                                    internStarRec_PAL_free(rate);
                                    rate = 0;
                                }
                                ret = 1;
                                goto end;
                            }
                            if (StarRec_EncoderMgr_SetParam(enroll->source, enroll->config->encoders[i].name,
                                                            s_0813d4e0, prate) != 0) {
                                SSDsrEnroll_Destroy(&enroll);
                                if (prate != 0) {
                                    internStarRec_PAL_free(prate);
                                    prate = 0;
                                }
                                if (rate != 0) {
                                    internStarRec_PAL_free(rate);
                                    rate = 0;
                                }
                                ret = 1;
                                goto end;
                            }
                            added = 1;
                        }
                    }
                    if (prate != 0) {
                        internStarRec_PAL_free(prate);
                        prate = 0;
                    }
                    if (rate != 0) {
                        internStarRec_PAL_free(rate);
                        rate = 0;
                    }
                    if (added != 1) {
                        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813d4f4);
                        SSDsrEnroll_Destroy(&enroll);
                        ret = 1;
                    } else if (ConfigMgr_GetValueIntegerElemDef(configMgr, enroll->config->svcName, s_0813d51c, 0, 0,
                                                                1, 0, &enroll->f92[3]) != 0) {
                        SSDsrEnroll_Destroy(&enroll);
                        ret = 1;
                    } else if (ConfigMgr_GetValueIntegerElemDef(configMgr, enroll->config->svcName, s_0813d540, 0, 0,
                                                                1, 0, &enroll->f108) != 0) {
                        SSDsrEnroll_Destroy(&enroll);
                        ret = 1;
                    } else {
                        res = ConfigMgr_GetNumValueElems(configMgr, enroll->config->svcName, s_0813d560,
                                                         &enroll->numIgnoredErrors);
                        if (res != 0 && res != 9) {
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                            goto end;
                        }
                        if (enroll->numIgnoredErrors != 0) {
                            enroll->ignoredErrors = internStarRec_PAL_calloc(enroll->numIgnoredErrors, 4);
                            if (enroll->ignoredErrors == 0) {
                                SSDsrEnroll_Destroy(&enroll);
                                ret = 1;
                                goto end;
                            }
                            for (k = 0; k < enroll->numIgnoredErrors; k++) {
                                if (ConfigMgr_GetValueIntegerElem(configMgr, enroll->config->svcName, s_0813d560, k,
                                                                  &enroll->ignoredErrors[k]) != 0) {
                                    SSDsrEnroll_Destroy(&enroll);
                                    ret = 1;
                                    goto end;
                                }
                            }
                        }
                        if (CDispatcher_AddCtrlMsgListener(cdispatcher, enroll->config->svcName, 12,
                                                           SSDsrEnroll_CtrlRsetCb, enroll) != 0) {
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (enroll->config->callname != 0 && CDispatcher_AddRespMsgListener(cdispatcher,
                                                                                                   enroll->config->svcName, enroll->config->callname, SSDsrEnroll_SetVERulePatternInListRespMsgCb, enroll) != 0) {
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (dynstring_init(&usage) != 0) {
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (dynstring_append(usage, s_0813d648, s_0813d580) != 0) {
                            dynstring_deInit(&usage);
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (CDispatcher_AddCallMsgListener(cdispatcher, enroll->config->svcName, s_0813d65c,
                                                                  s_08139784, usage->text, DSR_Finish, enroll) != 0) {
                            dynstring_deInit(&usage);
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (dynstring_reset(usage) != 0) {
                            dynstring_deInit(&usage);
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (dynstring_append(usage, s_0813d668, s_0813d580) != 0) {
                            dynstring_deInit(&usage);
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (CDispatcher_AddCallMsgListener(cdispatcher, enroll->config->svcName, s_0813d68c,
                                                                  s_0813d6a4, usage->text, DSR_GetFreePatternNr, enroll) != 0) {
                            dynstring_deInit(&usage);
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (dynstring_reset(usage) != 0 && dynstring_reset(usage) != 0) {
                            dynstring_deInit(&usage);
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (dynstring_append(usage, s_0813d6b4, s_0813d580) != 0) {
                            dynstring_deInit(&usage);
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (CDispatcher_AddCallMsgListener(cdispatcher, enroll->config->svcName, s_0813d6dc,
                                                                  s_0813d6a4, usage->text, DSR_GetNrOfPatterns, enroll) != 0) {
                            dynstring_deInit(&usage);
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (dynstring_reset(usage) != 0) {
                            dynstring_deInit(&usage);
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (dynstring_append(usage, s_0813d6f0, s_0813d580) != 0) {
                            dynstring_deInit(&usage);
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (CDispatcher_AddCallMsgListener(cdispatcher, enroll->config->svcName, s_0813d724,
                                                                  s_0813d6a4, usage->text, DSR_GetPatternNrList, enroll) != 0) {
                            dynstring_deInit(&usage);
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (dynstring_reset(usage) != 0) {
                            dynstring_deInit(&usage);
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (dynstring_append(usage, s_0813d73c, s_0813d580) != 0) {
                            dynstring_deInit(&usage);
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (CDispatcher_AddCallMsgListener(cdispatcher, enroll->config->svcName, s_0813d770,
                                                                  s_0813d750, usage->text, DSR_SetPatterns, enroll) != 0) {
                            dynstring_deInit(&usage);
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (dynstring_reset(usage) != 0) {
                            dynstring_deInit(&usage);
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (dynstring_append(usage, s_0813d780, s_0813d580) != 0) {
                            dynstring_deInit(&usage);
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (CDispatcher_AddCallMsgListener(cdispatcher, enroll->config->svcName, s_0813d794,
                                                                  s_0813d750, usage->text, DSR_GetPatterns, enroll) != 0) {
                            dynstring_deInit(&usage);
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (dynstring_reset(usage) != 0) {
                            dynstring_deInit(&usage);
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (dynstring_append(usage, s_0813d7a4, s_0813d580) != 0) {
                            dynstring_deInit(&usage);
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (CDispatcher_AddCallMsgListener(cdispatcher, enroll->config->svcName, s_0813d7d8,
                                                                  s_0813d7b8, usage->text, DSR_DeletePatterns, enroll) != 0) {
                            dynstring_deInit(&usage);
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (dynstring_reset(usage) != 0) {
                            dynstring_deInit(&usage);
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (dynstring_append(usage, s_0813d7ec, s_0813d580) != 0) {
                            dynstring_deInit(&usage);
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (CDispatcher_AddCallMsgListener(cdispatcher, enroll->config->svcName, s_0813d824,
                                                                  s_0813d83c, usage->text, DSR_CheckConsistency, enroll) != 0) {
                            dynstring_deInit(&usage);
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (dynstring_reset(usage) != 0) {
                            dynstring_deInit(&usage);
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (dynstring_append(usage, s_0813d88c, s_0813d580) != 0) {
                            dynstring_deInit(&usage);
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (CDispatcher_AddCallMsgListener(cdispatcher, enroll->config->svcName, s_0813d8a4,
                                                                  s_0813d7b8, usage->text, DSR_StartEnroll, enroll) != 0) {
                            dynstring_deInit(&usage);
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (dynstring_reset(usage) != 0) {
                            dynstring_deInit(&usage);
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (dynstring_append(usage, s_0813d8b4, s_0813d580) != 0) {
                            dynstring_deInit(&usage);
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (CDispatcher_AddCallMsgListener(cdispatcher, enroll->config->svcName, s_0813d8c4,
                                                                  s_0813d8d4, usage->text, DSR_TextEnroll, enroll) != 0) {
                            dynstring_deInit(&usage);
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (dynstring_reset(usage) != 0) {
                            dynstring_deInit(&usage);
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (dynstring_append(usage, s_0813d8ec, s_0813d580) != 0) {
                            dynstring_deInit(&usage);
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (CDispatcher_AddCallMsgListener(cdispatcher, enroll->config->svcName, s_0813d8fc,
                                                                  s_0813d90c, usage->text, DSR_VoiceEnroll, enroll) != 0) {
                            dynstring_deInit(&usage);
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (CDispatcher_AddAbrtMsgListener(cdispatcher, enroll->config->svcName, s_0813d8fc,
                                                                  DSR_VoiceEnroll, enroll) != 0) {
                            dynstring_deInit(&usage);
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (dynstring_reset(usage) != 0) {
                            dynstring_deInit(&usage);
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (dynstring_append(usage, s_0813d950, s_0813d580) != 0) {
                            dynstring_deInit(&usage);
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (CDispatcher_AddCallMsgListener(cdispatcher, enroll->config->svcName, s_0813d9a0,
                                                                  s_0813d6a4, usage->text, DSR_CheckUtterances, enroll) != 0) {
                            dynstring_deInit(&usage);
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (dynstring_reset(usage) != 0) {
                            dynstring_deInit(&usage);
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (dynstring_append(usage, s_0813d9b4, s_0813d580) != 0) {
                            dynstring_deInit(&usage);
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (CDispatcher_AddCallMsgListener(cdispatcher, enroll->config->svcName, s_0813d9cc,
                                                                  s_0813d9dc, usage->text, DSR_GetPrompt, enroll) != 0) {
                            dynstring_deInit(&usage);
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (CDispatcher_AddAbrtMsgListener(cdispatcher, enroll->config->svcName, s_0813d9cc,
                                                                  DSR_GetPrompt, enroll) != 0) {
                            dynstring_deInit(&usage);
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (dynstring_reset(usage) != 0) {
                            dynstring_deInit(&usage);
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (dynstring_append(usage, s_0813d9ec, s_0813d580) != 0) {
                            dynstring_deInit(&usage);
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (CDispatcher_AddCallMsgListener(cdispatcher, enroll->config->svcName, s_0813da1c,
                                                                  s_08139784, usage->text, DSR_GetPromptGetStatus, enroll) != 0) {
                            dynstring_deInit(&usage);
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (dynstring_reset(usage) != 0) {
                            dynstring_deInit(&usage);
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (dynstring_append(usage, s_0813da34, s_0813d580) != 0) {
                            dynstring_deInit(&usage);
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (CDispatcher_AddCallMsgListener(cdispatcher, enroll->config->svcName, s_0813da4c,
                                                                  s_08139784, usage->text, DSR_GetPromptWait, enroll) != 0) {
                            dynstring_deInit(&usage);
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (CDispatcher_AddAbrtMsgListener(cdispatcher, enroll->config->svcName, s_0813da4c,
                                                                  DSR_GetPromptWait, enroll) != 0) {
                            dynstring_deInit(&usage);
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (dynstring_reset(usage) != 0) {
                            dynstring_deInit(&usage);
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (dynstring_append(usage, s_0813da60, s_0813d580) != 0) {
                            dynstring_deInit(&usage);
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (CDispatcher_AddCallMsgListener(cdispatcher, enroll->config->svcName, s_0813da78,
                                                                  s_0813d9dc, usage->text, DSR_DeletePrompt, enroll) != 0) {
                            dynstring_deInit(&usage);
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (dynstring_reset(usage) != 0) {
                            dynstring_deInit(&usage);
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (dynstring_append(usage, s_0813da8c, s_0813d580) != 0) {
                            dynstring_deInit(&usage);
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (CDispatcher_AddCallMsgListener(cdispatcher, enroll->config->svcName, s_0813dab8,
                                                                  s_08139784, usage->text, DSR_EndEnroll, enroll) != 0) {
                            dynstring_deInit(&usage);
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (dynstring_reset(usage) != 0) {
                            dynstring_deInit(&usage);
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (dynstring_append(usage, s_0813dac8, s_0813d580) != 0) {
                            dynstring_deInit(&usage);
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (CDispatcher_AddCallMsgListener(cdispatcher, enroll->config->svcName, s_0813dadc,
                                                                  s_08139784, usage->text, DSR_AbortEnroll, enroll) != 0) {
                            dynstring_deInit(&usage);
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (dynstring_reset(usage) != 0) {
                            dynstring_deInit(&usage);
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (dynstring_append(usage, s_0813daec, s_0813d580) != 0) {
                            dynstring_deInit(&usage);
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (CDispatcher_AddCallMsgListener(cdispatcher, enroll->config->svcName, s_0813db40,
                                                                  s_0813db54, usage->text, DSR_GetTEPPhonetic, enroll) != 0) {
                            dynstring_deInit(&usage);
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else if (dynstring_deInit(&usage) != 0) {
                            SSDsrEnroll_Destroy(&enroll);
                            ret = 1;
                        } else {
                            *out = enroll;
                            ret = 0;
                        }
                    }
                }
            }
        }
    }
end:
    return ret;
}
