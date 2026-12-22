/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "enroll.h"

struct DynString {
    char *text;
};

int dynstring_init(struct DynString **s);
int dynstring_deInit(struct DynString **s);
int dynstring_append(struct DynString *s, const char *fmt, ...);
int dynstring_reset(struct DynString *s);
int GCFStruct_AppendStringListFV(void *fv, const char *value);
int StarRec_PAL_strlen(const char *s);
char *StarRec_PAL_strchr(const char *s, int c);
char *StarRec_PAL_strcpy(char *dst, const char *src);
int DsrF_GetTEPhonetic(void *handle, const char *text, const char *rulename, char *phon,
                       int *inconsistent) __asm__("FUN_080b1df8");
int SSDsrEnroll_EvaluateTEError(struct SSDsrEnroll *enroll, int status, const char *text,
                                int *ok) __asm__("FUN_080659d4");
int SSDsr_GetStringList(void *dsr, struct GCFStruct *msg, const char *name, const char ***list) __asm__("FUN_080e6844");
void SSDsr_FreeList(const char ***list) __asm__("FUN_080e6804");
int DSR_GetTEPPhonetic(void *data, struct GCFStruct *msg) __asm__("FUN_0806ac7c");

extern char s_08136344[], s_0813644c[], s_081364d4[], s_081364dc[], s_08137ea0[], s_081394a0[], s_081394e4[],
    s_0813ada0[], s_0813b73c[], s_0813b770[], s_0813b7a0[], s_0813b7cc[], s_0813b800[], s_0813b838[], s_0813b848[],
    s_0813b894[], s_0813b8a0[], s_0813c570[], s_0813c5a4[], s_0813c60c[], s_0813c64c[], s_0813c67c[], s_0813c6d4[],
    s_0813c71c[], s_0813c790[], s_0813c7c0[], s_0813c81c[], s_0813c854[], s_0813c8b8[], s_0813c908[], s_0813c940[],
    s_0813c998[], s_0813c9a8[], s_0813c9f8[], s_0813ca08[];

#define SEND_ERROR(e, m) CDispatcher_SendError2Router((e)->cdispatcher, m)
#define SET_ERROR(e, p, m)                                                                                             \
    do {                                                                                                               \
        if (SSDsr_SetErrorMsg((e)->dsr, p, m) != 1)                                                                    \
            SEND_ERROR(e, s_0813b770);                                                                                 \
    } while (0)

static inline const char *SSDsrEnroll_GetTEPPhonetic(struct SSDsrEnroll *enroll, const char *rulename,
                                                     const char **list, const char *ttsInfo,
                                                     int *consistent, void *tags)
{
    char phon[1039] = "\0";
    unsigned int len;
    const char *result = s_081364d4;
    struct DynString *elem = 0;
    struct DynString *text = 0;
    unsigned int i = 0;
    int status;
    int inconsistent = 0;
    int stop = 0;
    int ok = 0;

    if (enroll->cdispatcher == 0) {
        result = s_081364dc;
    } else if (enroll->dsr == 0) {
        SEND_ERROR(enroll, "DSR_GetTEPPhonetic: SSDsrEnroll_GetTEPPhonetic(), invalid parameter ssEnroll->recognizer !");
        result = s_081364dc;
    } else if (rulename == 0) {
        SEND_ERROR(enroll, "DSR_GetTEPPhonetic: SSDsrEnroll_GetTEPPhonetic(), invalid parameter pRulename !");
        result = s_081364dc;
    } else if (list == 0) {
        SEND_ERROR(enroll, "DSR_GetTEPPhonetic: SSDsrEnroll_GetTEPPhonetic(), invalid parameter ppOrthographyArray !");
        result = s_081364dc;
    } else if (*list == 0 || list[i] == 0) {
        SEND_ERROR(enroll, "DSR_GetTEPPhonetic: SSDsrEnroll_GetTEPPhonetic(), invalid parameter *ppOrthographyArray !");
        result = s_081364dc;
    } else if (ttsInfo == 0) {
        SEND_ERROR(enroll, "DSR_GetTEPPhonetic: SSDsrEnroll_GetTEPPhonetic(), invalid parameter ttsInfo!");
        result = s_081364dc;
    } else if (consistent == 0) {
        SEND_ERROR(enroll, "DSR_GetTEPPhonetic: SSDsrEnroll_GetTEPPhonetic(), invalid parameter pPhoConsistency !");
        result = s_081364dc;
    } else if (tags == 0 || list[i] == 0) {
        SEND_ERROR(enroll, "DSR_GetTEPPhonetic: SSDsrEnroll_GetTEPPhonetic(), invalid parameter pPhoTagListFV !");
        result = s_081364dc;
    } else if (dynstring_init(&elem) != 0) {
        SET_ERROR(enroll, "Error: dynstring_init() failed !", 0);
        SEND_ERROR(enroll, "DSR_GetTEPPhonetic: SSDsrEnroll_GetTEPPhonetic(), dynstring_init() failed !");
        result = s_081364dc;
    } else {
        *consistent = 1;
        while (list[i] != 0 && !stop) {
            phon[0] = 0;
            if (i < 10) {
                len = StarRec_PAL_strlen(list[i]);
                if (len > 1022 || len == 0) {
                    CDispatcher_SendInfo2Router(enroll->cdispatcher, "DSR_GetTEPPhonetic: SSDsrEnroll_GetTEPPhonetic(), invalid orthography length !");
                    *consistent = 0;
                } else {
                    status = DsrF_GetTEPhonetic(SSDsr_GetF12(enroll->dsr), list[i], rulename, phon, &inconsistent);
                    if (status != 0) {
                        if (dynstring_init(&text) != 0) {
                            SEND_ERROR(enroll, "DSR_GetTEPPhonetic: DsrF_GetTEPhonetic(), dynstring_init() failed");
                        } else if (dynstring_append(text, "DSR_GetTEPPhonetic: DsrF_GetTEPhonetic(), %s parameter ( ",
                                       DSR_GetErrorText(SSDsr_GetF12(enroll->dsr))) != 0) {
                            SEND_ERROR(enroll, "DSR_GetTEPPhonetic: DsrF_GetTEPhonetic(), dynstring_append() failed");
                        } else {
                            if (list[i] != 0 && dynstring_append(text, s_081394a0, list[i]) != 0)
                                SEND_ERROR(enroll, "DSR_GetTEPPhonetic: DsrF_GetTEPhonetic(), dynstring_append() failed");
                            if (rulename != 0 && dynstring_append(text, s_081394a0, rulename) != 0)
                                SEND_ERROR(enroll, "DSR_GetTEPPhonetic: DsrF_GetTEPhonetic(), dynstring_append() failed");
                            if (dynstring_append(text, s_081394e4, phon) != 0)
                                SEND_ERROR(enroll, "DSR_GetTEPPhonetic: DsrF_GetTEPhonetic(), dynstring_append() failed");
                        }
                        ok = 1;
                        if (SSDsrEnroll_EvaluateTEError(enroll, status, text->text, &ok) != 1) {
                            SEND_ERROR(enroll, "DSR_GetTEPPhonetic: DsrF_GetTEPhonetic(), SSDsrEnroll_EvaluateTEError() failed");
                            SET_ERROR(enroll, s_08136344, DSR_GetErrorText(SSDsr_GetF12(enroll->dsr)));
                            if (text != 0) {
                                if (dynstring_deInit(&text) != 0)
                                    SEND_ERROR(enroll, "DSR_GetTEPPhonetic: DsrF_GetTEPhonetic(), dynstring_deinit() failed");
                            }
                            result = s_081364dc;
                            *consistent = 0;
                            stop = 1;
                        } else {
                            if (ok == 0) {
                                result = s_081364dc;
                                *consistent = 0;
                            }
                            if (text != 0) {
                                if (dynstring_deInit(&text) != 0)
                                    SEND_ERROR(enroll, "DSR_GetTEPPhonetic: DsrF_GetTEPhonetic(), dynstring_deinit() failed");
                            }
                        }
                    }
                }
                if (StarRec_PAL_strchr(phon, '"') != 0 && !stop) {
                    char escaped[1039] = "";
                    unsigned int j = 0;
                    int k = 0;
                    char c;

                    do {
                        c = phon[k];
                        if (j > 1037) {
                            if (c != 0)
                                stop = 1;
                            c = 0;
                        } else if (c == '"') {
                            if (j <= 1036) {
                                escaped[j] = '\\';
                                j++;
                            } else {
                                c = 0;
                                stop = 1;
                            }
                        }
                        escaped[j] = c;
                        j++;
                        k++;
                    } while (c != 0);
                    if (!stop) {
                        StarRec_PAL_strcpy(phon, escaped);
                    } else {
                        SET_ERROR(enroll, s_0813c570, 0);
                        SEND_ERROR(enroll, s_0813c5a4);
                        result = s_081364dc;
                        stop = 1;
                        *consistent = 0;
                    }
                }
                if (stop != 1) {
                    if (inconsistent == 0 && *consistent == 1)
                        *consistent = 0;
                    if (dynstring_append(elem, s_0813c60c, phon, ttsInfo, list[i]) != 0) {
                        SET_ERROR(enroll, s_0813c64c, 0);
                        SEND_ERROR(enroll, s_0813c67c);
                        result = s_081364dc;
                        *consistent = 0;
                        stop = 1;
                    } else if (GCFStruct_AppendStringListFV(tags, elem->text) != 0) {
                        SET_ERROR(enroll, s_0813c6d4, 0);
                        SEND_ERROR(enroll, s_0813c71c);
                        stop = 1;
                        *consistent = 0;
                        result = s_081364dc;
                    } else if (dynstring_reset(elem) != 0) {
                        SET_ERROR(enroll, s_0813c790, 0);
                        SEND_ERROR(enroll, s_0813c7c0);
                        *consistent = 0;
                        result = s_081364dc;
                        stop = 1;
                    } else {
                        i++;
                    }
                }
            } else {
                SET_ERROR(enroll, s_0813c81c, 0);
                SEND_ERROR(enroll, s_0813c854);
                result = s_081364dc;
                *consistent = 0;
                stop = 1;
            }
        }
        if (dynstring_deInit(&elem) != 0)
            SEND_ERROR(enroll, s_0813c8b8);
    }
    return result;
}

int DSR_GetTEPPhonetic(void *data, struct GCFStruct *msg)
{
    struct SSDsrEnroll *enroll = 0;
    struct GCFStruct *resp = 0;
    void *tags = 0;
    const char *rulename = 0;
    const char **list = 0;
    int consistent = 0;
    int ret = 0;
    const char *result;

    if (data == 0) {
        ret = 1;
        goto out;
    }
    enroll = data;
    if (enroll->cdispatcher == 0) {
        ret = 1;
    } else if (msg == 0) {
        SEND_ERROR(enroll, s_0813b73c);
        ret = 1;
    } else if (SSDsr_SetErrorMsg(enroll->dsr, 0, 0) != 1) {
        SEND_ERROR(enroll, s_0813b770);
        ret = 1;
    } else if (msg->type != 1) {
        SEND_ERROR(enroll, s_0813b7a0);
        ret = 1;
    } else if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
        SEND_ERROR(enroll, s_0813b7cc);
        ret = 1;
    } else if (GCFStruct_GetString(msg, s_0813644c, &rulename) != 0) {
        SEND_ERROR(enroll, s_0813b800);
        ret = 1;
    } else if (GCFStruct_InitListFV(&tags, s_0813b838) != 0) {
        SEND_ERROR(enroll, s_0813b848);
        ret = 1;
    } else if (SSDsr_GetStringList(enroll->dsr, msg, s_0813b894, &list) != 0) {
        SEND_ERROR(enroll, s_0813b8a0);
        ret = 1;
    } else {
        if ((result = SSDsrEnroll_GetTEPPhonetic(enroll, rulename, list, enroll->f124, &consistent, tags)) == 0) {
            SEND_ERROR(enroll, s_0813c908);
            ret = 1;
        } else {
            if (GCFStruct_AppendFV(resp, tags) != 0)
                SEND_ERROR(enroll, s_0813c940);
            if (consistent != 1) {
                if (GCFStruct_AppendIdentFV(resp, s_0813c998, s_0813ada0) != 0)
                    SEND_ERROR(enroll, s_0813c9a8);
            } else {
                if (GCFStruct_AppendIdentFV(resp, s_0813c998, s_08137ea0) != 0)
                    SEND_ERROR(enroll, s_0813c9a8);
            }
            if (GCFStruct_AppendIdentFV(resp, s_0813c9f8, result) != 0)
                SEND_ERROR(enroll, s_0813c9a8);
            if (CDispatcher_SendGCFStruct2Router(enroll->cdispatcher, resp) != 0) {
                SEND_ERROR(enroll, s_0813ca08);
                ret = 1;
            } else {
                resp = 0;
                tags = 0;
            }
        }
        if (list != 0)
            SSDsr_FreeList(&list);
    }
    if (tags) {
        GCFStruct_FreeFV(tags);
        tags = 0;
    }
    if (resp != 0)
        GCFStruct_FreeGCFStruct(resp);
out:
    return ret;
}
