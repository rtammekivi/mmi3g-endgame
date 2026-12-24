/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "recorder.h"

extern char s_0814acec[], s_0814dbc8[], s_0814dc74[], s_0814f304[], s_08153ac0[], s_08153af4[], s_08153b28[],
    s_08153b5c[], s_08153b90[], s_08153bb8[], s_08153bc8[], s_08153c14[], s_08153c24[], s_08153c38[],
    s_08153c4c[], s_08153c5c[], s_08153c70[], s_08153c7c[], s_08153c90[], s_08153c9c[], s_08153cac[],
    s_08153cbc[], s_08153cc8[], s_08153d0c[], s_08153d18[], s_08153d28[], s_08153d68[], s_08153db4[],
    s_08153dc0[], s_08153e0c[], s_08153e58[], s_08153ea0[], s_08153ed8[], s_08153f14[], s_08153f5c[],
    s_08153fa8[], s_08153ff8[], s_0815402c[], s_08154084[], s_081540dc[], s_08154134[], s_08154180[],
    s_08154188[], s_081541c4[], s_0815420c[], s_08154258[], s_08154290[], s_081542c8[], s_0815431c[],
    s_08154374[], s_081543cc[], s_08154424[], s_08154468[], s_081544ac[], s_08154530[], s_081545a0[],
    s_08154628[], s_08154660[], s_08154694[], s_081546d4[], s_08154720[], s_08154774[], s_081547c0[],
    s_08154810[], s_08154868[], s_081548bc[], s_081548fc[], s_08154950[], s_081549ac[], s_081549fc[],
    s_08154a40[], s_08154a88[], s_08154ac0[], s_08154af8[], s_08154b30[], s_08154b60[], s_08154bac[],
    s_08154c04[], s_08154c50[], s_08154ca0[], s_08154cf0[], s_08154d34[], s_08154d68[], s_08154dac[],
    s_08154df8[], s_08154e34[], s_08154e68[], s_08154e8c[], s_08154ea0[], s_08154ed8[], s_08154f0c[],
    s_08154f3c[], s_08154f50[], s_08154f84[], s_08154fb8[], s_08154fe8[], s_0815502c[], s_08155078[];

struct sRecorderCall {
    const char *name;
    const char *params;
    const char *resp;
    void *fn;
};

extern struct sRecorderCall d_0817f6a0[];

static inline int sRecorder_ConfigGetThreadPrio(struct sRecorder *rec)
{
    int ret = 0;
    int prio = 0;

    if (rec == 0) {
        CDC_ThrowMsg(0, s_08153d28, s_0814acec, 1669, 1, 1);
        ret = 1;
    } else if (rec->configMgr == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_08153d68, s_0814acec, 1675, 1, 1);
        ret = 1;
    } else if (ConfigMgr_GetValueIntegerElemDef(rec->configMgr, s_0814dbc8, s_08153db4, 0, -3, 3, 0, &prio) != 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_08153dc0, s_0814acec, 1691, 1, 1);
        ret = 7;
    } else {
        switch (prio) {
            case -3:
            rec->threadPrio = 0;
            break;
            case -2:
            rec->threadPrio = 1;
            break;
            case -1:
            rec->threadPrio = 2;
            break;
            case 0:
            rec->threadPrio = 3;
            break;
            case 1:
            rec->threadPrio = 4;
            break;
            case 2:
            rec->threadPrio = 5;
            break;
            case 3:
            rec->threadPrio = 6;
            break;
            default:
            CDC_ThrowMsg(rec->cdispatcher, s_08153e0c, s_0814acec, 1725, 1, 1);
            ret = 7;
            break;
        }
    }
    return ret;
}

static inline int sRecorder_ConfigGetGeneral(struct sRecorder *rec)
{
    int ret = 0;

    if (ConfigMgr_GetValueIntegerElemDef(rec->configMgr, s_0814dbc8, s_08153bb8, 0, 10, 10000, 100, &rec->queueDepth)
            != 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_08153bc8, s_0814acec, 960, 1, 1);
        ret = 7;
    } else if (ConfigMgr_GetValueIntegerElemDef(rec->configMgr, s_0814dbc8, s_08153c14, 0, 500, 10000, 1000,
            &rec->segBlockTime) != 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_08153bc8, s_0814acec, 976, 1, 1);
        ret = 7;
    } else if (ConfigMgr_GetValueIntegerElemDef(rec->configMgr, s_0814dbc8, s_08153c24, 0, 0, 3600, 0,
            &rec->fillLevelStep) != 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_08153bc8, s_0814acec, 992, 1, 1);
        ret = 7;
    } else if (ConfigMgr_GetValueIntegerElemDef(rec->configMgr, s_0814dbc8, s_08153c38, 0, 1, 100, 10,
            &rec->maxListMemos) != 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_08153bc8, s_0814acec, 1008, 1, 1);
        ret = 7;
    } else if (ConfigMgr_GetValueIntegerElemDef(rec->configMgr, s_0814dbc8, s_08153c4c, 0, 1, 3600, 300,
            &rec->maxTimeMemos) != 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_08153bc8, s_0814acec, 1024, 1, 1);
        ret = 7;
    } else if (ConfigMgr_GetValueIntegerElemDef(rec->configMgr, s_0814dbc8, s_08153c5c, 0, 0, 3600, 0,
            &rec->warnTimeMemos) != 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_08153bc8, s_0814acec, 1040, 1, 1);
        ret = 7;
    } else if (ConfigMgr_GetValueIntegerElemDef(rec->configMgr, s_0814dbc8, s_08153c70, 0, 1, 3600, 300,
            &rec->blockTime) != 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_08153bc8, s_0814acec, 1056, 1, 1);
        ret = 7;
    } else if (ConfigMgr_GetValueIntegerElemDef(rec->configMgr, s_0814dbc8, s_08153c7c, 0, 0, 3600, 0,
            &rec->warnTimeMemo) != 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_08153bc8, s_0814acec, 1072, 1, 1);
        ret = 7;
    } else if (ConfigMgr_GetValueIntegerElemDef(rec->configMgr, s_0814dbc8, s_08153c90, 0, 1, 1000, 20,
            &rec->maxGroupMemos) != 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_08153bc8, s_0814acec, 1088, 1, 1);
        ret = 7;
    } else if (ConfigMgr_GetValueIntegerElemDef(rec->configMgr, s_0814dbc8, s_08153c9c, 0, 8000, 44100, 11025,
            &rec->sampleRate) != 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_08153bc8, s_0814acec, 1104, 1, 1);
        ret = 7;
    } else if (ConfigMgr_GetValueIntegerElemDef(rec->configMgr, s_0814dbc8, s_08153cac, 0, 0, 1, 0, &rec->directWrite)
            != 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_08153bc8, s_0814acec, 1120, 1, 1);
        ret = 7;
    } else {
        ret = sRecorder_ConfigGetStrValue(rec, rec->configMgr, s_0814dbc8, s_08153cbc, &rec->amxMode);
        if (ret != 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_08153cc8, s_0814acec, 1137, 1, 1);
        } else {
            ret = sRecorder_ConfigGetStrValue(rec, rec->configMgr, s_0814dbc8, s_08153d0c, &rec->encoderName);
            if (ret != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_08153cc8, s_0814acec, 1153, 1, 1);
            } else {
                ret = sRecorder_ConfigGetStrValue(rec, rec->configMgr, s_0814dbc8, s_08153d18, &rec->persDataFile);
                if (ret != 0) {
                    CDC_ThrowMsg(rec->cdispatcher, s_08153cc8, s_0814acec, 1169, 1, 1);
                } else {
                    ret = sRecorder_ConfigGetThreadPrio(rec);
                    if (ret != 0) {
                        CDC_ThrowMsg(rec->cdispatcher, s_08153e58, s_0814acec, 1181, 1, 1);
                    } else {
                        rec->fillLevelStep *= 1000;
                        rec->maxTimeMemos *= 1000;
                        rec->warnTimeMemos *= 1000;
                        rec->blockTime *= 1000;
                        rec->warnTimeMemo *= 1000;
                    }
                }
            }
        }
        if (ret != 0) {
            if (rec->amxMode != 0) {
                internStarRec_PAL_free(rec->amxMode);
                rec->amxMode = 0;
            }
            if (rec->encoderName != 0) {
                internStarRec_PAL_free(rec->encoderName);
                rec->encoderName = 0;
            }
            if (rec->persDataFile != 0) {
                internStarRec_PAL_free(rec->persDataFile);
                rec->persDataFile = 0;
            }
        }
    }
    return ret;
}

static inline int sRecorder_IsSeparator(unsigned char c)
{
    return c == '\\' || c == '/';
}

static inline int sRecorder_PersDataResFileCreateName(struct sRecorder *rec)
{
    int ret = 0;
    unsigned int len;
    unsigned int pos;
    int done = 0;
    unsigned char c;
    const char *file;

    if (rec->persDataFile == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0815402c, s_0814acec, 1941, 1, 1);
        ret = 1;
    } else if (*rec->persDataFile == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_08154084, s_0814acec, 1947, 1, 1);
        ret = 1;
    } else if (rec->resPersDataFile != 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_081540dc, s_0814acec, 1953, 1, 1);
        ret = 1;
    } else {
        len = StarRec_PAL_strlen(rec->persDataFile);
        pos = len;
        file = rec->persDataFile;
        c = file[len - 1];
        if (sRecorder_IsSeparator(c) || c == '.') {
            CDC_ThrowMsg(rec->cdispatcher, s_08154134, s_0814acec, 1971, 1, 1);
            ret = 7;
        } else {
            while (pos != 0 && done == 0) {
                switch ((unsigned char)file[pos - 1]) {
                    case '\\':
                    case '/':
                    pos = len;
                    done = 1;
                    break;
                    case '.':
                    pos--;
                    done = 1;
                    break;
                    default:
                    pos--;
                    break;
                }
            }
            if (pos == 0)
                pos = len;
            rec->resPersDataFile = internStarRec_PAL_calloc(StarRec_PAL_strlen(s_08154180) + pos + 1, 1);
            if (rec->resPersDataFile == 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_08154188, s_0814acec, 2029, 1, 1);
                ret = 2;
            } else {
                StarRec_PAL_strncpy(rec->resPersDataFile, rec->persDataFile, pos);
                StarRec_PAL_strcat(rec->resPersDataFile, s_08154180);
            }
        }
    }
    return ret;
}

static inline int sRecorder_PersDataResFileRestore(struct sRecorder *rec)
{
    int ret = 0;

    if (rec->persDataFile == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_081542c8, s_0814acec, 2200, 1, 1);
        ret = 1;
    } else if (*rec->persDataFile == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0815431c, s_0814acec, 2206, 1, 1);
        ret = 1;
    } else if (rec->resPersDataFile == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_08154374, s_0814acec, 2212, 1, 1);
        ret = 1;
    } else if (*rec->resPersDataFile == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_081543cc, s_0814acec, 2218, 1, 1);
        ret = 1;
    } else {
        ret = sRecorder_FileCheck(rec, 0, rec->resPersDataFile);
        switch (ret) {
            case 0:
            ret = sRecorder_FileCopy(rec, rec->persDataFile, rec->resPersDataFile);
            if (ret != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_08154424, s_0814acec, 2238, 1, 1);
            }
            break;
            case 3:
            break;
            default:
            CDC_ThrowMsg(rec->cdispatcher, s_08154468, s_0814acec, 2247, 1, 1);
            break;
        }
    }
    return ret;
}

static inline int sRecorder_PersDataLoad(struct sRecorder *rec)
{
    int ret = 0;
    int result;

    if (rec == 0) {
        CDC_ThrowMsg(0, s_08153ed8, s_0814acec, 2300, 1, 1);
        ret = 1;
    } else if (rec->persDataFile == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_08153f14, s_0814acec, 2306, 1, 1);
        ret = 1;
    } else if (*rec->persDataFile == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_08153f5c, s_0814acec, 2312, 1, 1);
        ret = 1;
    } else if (rec->persDataConfigMgr != 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_08153fa8, s_0814acec, 2318, 1, 1);
        ret = 1;
    } else if (ConfigMgr_Init(&rec->persDataConfigMgr) != 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_08153ff8, s_0814acec, 2327, 1, 1);
        ret = 7;
    } else if (sRecorder_PersDataResFileCreateName(rec) != 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_081541c4, s_0814acec, 2336, 1, 1);
        ret = 7;
    } else {
        ret = sRecorder_FileCheck(rec, 0, rec->persDataFile);
        switch (ret) {
            case 0:
            if (ConfigMgr_LoadFile(rec->persDataConfigMgr, rec->persDataFile, s_0814f304) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_0815420c, s_0814acec, 2354, 0, 0);
                result = ConfigMgr_FreeKey(rec->persDataConfigMgr, s_0814f304, 0);
                if (result != 0 && result != 9) {
                    CDC_ThrowMsg(rec->cdispatcher, s_08154258, s_0814acec, 2361, 1, 1);
                    ret = 7;
                } else if (StarRec_PAL_remove(rec->persDataFile) != 0) {
                    CDC_ThrowMsg(rec->cdispatcher, s_08154290, s_0814acec, 2368, 1, 1);
                    ret = 7;
                } else {
                    ret = sRecorder_PersDataResFileRestore(rec);
                    switch (ret) {
                        case 0:
                        if (ConfigMgr_LoadFile(rec->persDataConfigMgr, rec->persDataFile, s_0814f304) != 0) {
                            CDC_ThrowMsg(rec->cdispatcher, s_081544ac, s_0814acec, 2384, 0, 0);
                            result = ConfigMgr_FreeKey(rec->persDataConfigMgr, s_0814f304, 0);
                            if (result != 0 && result != 9) {
                                CDC_ThrowMsg(rec->cdispatcher, s_08154258, s_0814acec, 2391, 1, 1);
                                ret = 7;
                            }
                            if (StarRec_PAL_remove(rec->persDataFile) != 0) {
                                CDC_ThrowMsg(rec->cdispatcher, s_08154290, s_0814acec, 2398, 1, 1);
                                ret = 7;
                            }
                            if (StarRec_PAL_remove(rec->resPersDataFile) != 0) {
                                CDC_ThrowMsg(rec->cdispatcher, s_08154290, s_0814acec, 2405, 1, 1);
                                ret = 7;
                            }
                        } else {
                            CDC_ThrowMsg(rec->cdispatcher, s_08154530, s_0814acec, 2411, 0, 0);
                        }
                        break;
                        case 3:
                        CDC_ThrowMsg(rec->cdispatcher, s_081545a0, s_0814acec, 2417, 0, 0);
                        ret = 0;
                        break;
                        default:
                        CDC_ThrowMsg(rec->cdispatcher, s_08154628, s_0814acec, 2422, 1, 1);
                        break;
                    }
                }
            }
            break;
            case 3:
            ret = 0;
            break;
            default:
            CDC_ThrowMsg(rec->cdispatcher, s_08154628, s_0814acec, 2436, 1, 1);
            break;
        }
        if (ret != 0) {
            ConfigMgr_DeInit(&rec->persDataConfigMgr);
        }
    }
    return ret;
}

static inline int sRecorder_ConfigCheckNumMemos(struct sRecorder *rec)
{
    int ret = 0;
    const char *prefix = 0;
    int num = 0;
    unsigned int len = 0;
    int i;
    int result;

    if (rec == 0) {
        CDC_ThrowMsg(0, s_081548bc, s_0814acec, 1394, 1, 1);
        ret = 1;
    } else if (rec->persDataConfigMgr == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_081548fc, s_0814acec, 1400, 1, 1);
        ret = 1;
    } else if (rec->maxGroupMemos == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_08154950, s_0814acec, 1409, 1, 1);
        ret = 7;
    } else {
        i = 0;
        do {
            prefix = 0;
            num = 0;
            len = 0;
            result = ConfigMgr_GetPrefixElem(rec->persDataConfigMgr, i, &prefix, &len);
            switch (result) {
                case 0:
                ret = sRecorder_PersDataGetNumGroupMemos(rec, prefix, &num);
                if (ret != 0) {
                    CDC_ThrowMsg(rec->cdispatcher, s_081549ac, s_0814acec, 1436, 1, 1);
                } else if (rec->maxGroupMemos < num) {
                    CDC_ThrowMsg(rec->cdispatcher, s_08154950, s_0814acec, 1443, 1, 1);
                    ret = 7;
                }
                break;
                case 9:
                break;
                default:
                CDC_ThrowMsg(rec->cdispatcher, s_081549fc, s_0814acec, 1453, 1, 1);
                ret = 7;
                break;
            }
            i++;
        } while (result != 9 && ret == 0);
    }
    return ret;
}

static inline int sRecorder_ConfigCheckGeneral(struct sRecorder *rec)
{
    int ret = 0;
    int time = 0;

    if (rec == 0) {
        CDC_ThrowMsg(0, s_08154694, s_0814acec, 1263, 1, 1);
        ret = 1;
    } else if (rec->configMgr == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_081546d4, s_0814acec, 1269, 1, 1);
        ret = 1;
    } else if (rec->queueDepth == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_08154720, s_0814acec, 1278, 1, 1);
        ret = 7;
    } else {
        ret = sRecorder_PersDataGetTimeMemos(rec, &time);
        if (ret != 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_08154774, s_0814acec, 1291, 1, 1);
        } else if (time > rec->maxTimeMemos || rec->maxTimeMemos == 0 || rec->warnTimeMemos >= rec->maxTimeMemos) {
            CDC_ThrowMsg(rec->cdispatcher, s_081547c0, s_0814acec, 1301, 1, 1);
            ret = 7;
        } else if (rec->warnTimeMemos != 0 && rec->maxTimeMemos <= rec->warnTimeMemos) {
            CDC_ThrowMsg(rec->cdispatcher, s_08154810, s_0814acec, 1310, 1, 1);
            ret = 7;
        } else if (rec->blockTime == 0 || rec->warnTimeMemo >= rec->blockTime) {
            CDC_ThrowMsg(rec->cdispatcher, s_081547c0, s_0814acec, 1319, 1, 1);
            ret = 7;
        } else if (rec->warnTimeMemo != 0 && rec->blockTime <= rec->warnTimeMemo) {
            CDC_ThrowMsg(rec->cdispatcher, s_08154868, s_0814acec, 1328, 1, 1);
            ret = 7;
        } else {
            ret = sRecorder_ConfigCheckNumMemos(rec);
            if (ret != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_08154a40, s_0814acec, 1341, 1, 1);
            }
        }
    }
    return ret;
}

static inline int sRecorder_AmxSetModeSwitchNotification(struct sRecorder *rec)
{
    int ret = 0;
    const char **names = 0;
    const char **name;
    unsigned int offset;

    if (rec == 0) {
        CDC_ThrowMsg(0, s_08154b60, s_0814acec, 4179, 1, 1);
        ret = 1;
    } else if (rec->configMgr == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_08154bac, s_0814acec, 4185, 1, 1);
        ret = 1;
    } else {
        switch (ConfigMgr_GetPrefixArray(rec->configMgr, s_0814dc74, &names)) {
            case 0:
            offset = StarRec_PAL_strlen(s_0814dbc8) + 1;
            name = names;
            while (*name != 0 && ret == 0) {
                if (rec->amx->setModeNotification(rec->amx, *name + offset, 0) != 0) {
                    CDC_ThrowMsg(rec->cdispatcher, s_08154c04, s_0814acec, 4216, 1, 1);
                    ret = 7;
                } else {
                    name++;
                }
            }
            if (ConfigMgr_FreeStringArray(rec->configMgr, &names) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_08154c50, s_0814acec, 4230, 1, 1);
                ret = 7;
            }
            break;
            case 9:
            break;
            default:
            CDC_ThrowMsg(rec->cdispatcher, s_08154ca0, s_0814acec, 4240, 1, 1);
            ret = 7;
            break;
        }
    }
    return ret;
}

static inline int sRecorder_EncoderGetDescription(struct sRecorder *rec, struct sRecorderEncoder **desc)
{
    int ret = 3;
    struct sRecorderEncoder *encoders;
    int i = 0;

    if (rec == 0) {
        CDC_ThrowMsg(0, s_08154d68, s_0814acec, 5677, 1, 1);
        ret = 1;
    } else if (*desc != 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_08154dac, s_0814acec, 5689, 1, 1);
        ret = 1;
    } else {
        encoders = rec->params->encoders;
        while (encoders[i].name != 0 && ret != 0) {
            if (StarRec_PAL_strcmp(encoders[i].name, rec->encoderName) == 0) {
                *desc = &encoders[i];
                ret = 0;
            }
            i++;
        }
    }
    return ret;
}

static inline int sRecorder_RegisterGCFCallbacks(struct sRecorder *rec)
{
    int ret = 0;
    struct sRecorderCall *call = 0;

    if (rec == 0) {
        CDC_ThrowMsg(0, s_08154fe8, s_0814acec, 865, 1, 1);
        ret = 1;
    } else {
        call = d_0817f6a0;
        while (call->name != 0 && ret == 0) {
            if (CDispatcher_AddCallMsgListener(rec->cdispatcher, rec->params->name, call->name, call->params,
                    call->resp, call->fn, rec) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_0815502c, s_0814acec, 886, 1, 1);
                ret = 7;
            } else {
                call++;
            }
        }
    }
    return ret;
}

int Recorder_Init(struct sRecorder **handle, void *cdispatcher, void *configMgr, struct sRecorderParams *params)
{
    int ret = 0;
    struct sRecorder *rec = 0;
    struct sRecorderEncoder *desc = 0;
    char *rate = 0;

    if (cdispatcher == 0) {
        CDC_ThrowMsg(0, s_08153ac0, s_0814acec, 12499, 1, 1);
        ret = 1;
    } else if (handle == 0) {
        CDC_ThrowMsg(cdispatcher, s_08153af4, s_0814acec, 12505, 1, 1);
        ret = 1;
    } else if (configMgr == 0) {
        CDC_ThrowMsg(cdispatcher, s_08153b28, s_0814acec, 12511, 1, 1);
        ret = 1;
    } else if (params == 0) {
        CDC_ThrowMsg(cdispatcher, s_08153b5c, s_0814acec, 12517, 1, 1);
        ret = 1;
    } else {
        rec = internStarRec_PAL_calloc(1, sizeof(*rec));
        if (rec == 0) {
            CDC_ThrowMsg(cdispatcher, s_08153b90, s_0814acec, 12530, 1, 1);
            ret = 1;
        } else {
            rec->configMgr = configMgr;
            rec->cdispatcher = cdispatcher;
            rec->state = 0;
            rec->segActive = 0;
            rec->audio.muxType = 0;
            rec->voiceDetected = 0;
            rec->params = params;
            rec->encoderPrepared = 0;
            rec->modeSwitched = 0;
            rec->matrixNodeSet = 0;
            rec->startedSent = 0;
            rec->prepared = 0;
            rec->audio.bufferActive = 0;
            rec->warnTimeMemosSent = 0;
            rec->warnTimeMemoSent = 0;

            if (sRecorder_ConfigGetGeneral(rec) != 0) {
                CDC_ThrowMsg(cdispatcher, s_08153ea0, s_0814acec, 12560, 1, 1);
                ret = 1;
            } else if (sRecorder_PersDataLoad(rec) != 0) {
                CDC_ThrowMsg(cdispatcher, s_08154660, s_0814acec, 12569, 1, 1);
                ret = 1;
            } else if (sRecorder_ConfigCheckGeneral(rec) != 0) {
                CDC_ThrowMsg(cdispatcher, s_08154a88, s_0814acec, 12578, 1, 1);
                ret = 1;
            } else if (CDispatcher_GetSvcCompHandle(rec->cdispatcher, rec->params->amxName, &rec->matrix) != 0) {
                CDC_ThrowMsg(cdispatcher, s_08154ac0, s_0814acec, 12589, 1, 1);
                ret = 1;
            } else if (AmxSvcComp_AddOutputChannel(rec->matrix, s_0814dbc8, rec->queueDepth, &rec->amx) != 0) {
                CDC_ThrowMsg(cdispatcher, s_08154af8, s_0814acec, 12601, 1, 1);
                ret = 1;
            } else if (rec->amx->setModeSwitchCb(rec->amx, sRecorder_CBAmxPreModeSwitch, rec, 0, 0) != 0) {
                CDC_ThrowMsg(cdispatcher, s_08154b30, s_0814acec, 12615, 1, 1);
                ret = 1;
            } else if (sRecorder_AmxSetModeSwitchNotification(rec) != 0) {
                CDC_ThrowMsg(cdispatcher, s_08154cf0, s_0814acec, 12624, 1, 1);
                ret = 1;
            } else if (StarRec_EncoderMgr_Init(&rec->encoderMgr) != 0) {
                CDC_ThrowMsg(cdispatcher, s_08154d34, s_0814acec, 12633, 1, 1);
                ret = 1;
            } else if (sRecorder_EncoderGetDescription(rec, &desc) != 0) {
                CDC_ThrowMsg(cdispatcher, s_08154df8, s_0814acec, 12642, 1, 1);
                ret = 1;
            } else if (StarRec_EncoderMgr_Add(rec->encoderMgr, desc->name, desc->ops, desc->param) != 0) {
                CDC_ThrowMsg(cdispatcher, s_08154e34, s_0814acec, 12654, 1, 1);
                ret = 1;
            } else if (itostr(rec->sampleRate, &rate) != 1) {
                CDC_ThrowMsg(cdispatcher, s_08154e68, s_0814acec, 12663, 1, 1);
                ret = 1;
            } else if (StarRec_EncoderMgr_SetParam(rec->encoderMgr, rec->encoderName, s_08154e8c, rate) != 0) {
                CDC_ThrowMsg(cdispatcher, s_08154ea0, s_0814acec, 12672, 1, 1);
                ret = 1;
            } else if (StarRec_PAL_MutexInit(&rec->mutex) != 0) {
                CDC_ThrowMsg(cdispatcher, s_08154ed8, s_0814acec, 12681, 1, 1);
                ret = 1;
            } else if (StarRec_PAL_SemaInit(&rec->semaIdle, 0) != 0) {
                CDC_ThrowMsg(cdispatcher, s_08154f0c, s_0814acec, 12690, 1, 1);
                ret = 1;
            } else if (StarRec_PAL_SemaInit(&rec->semaEncoder, 0) != 0) {
                CDC_ThrowMsg(cdispatcher, s_08154f0c, s_0814acec, 12699, 1, 1);
                ret = 1;
            } else if (StarRec_PAL_SemaInit(&rec->semaCallback, 1) != 0) {
                CDC_ThrowMsg(cdispatcher, s_08154f0c, s_0814acec, 12708, 1, 1);
                ret = 1;
            } else if (StarRec_PAL_SemaInit(&rec->semaThread, 0) != 0) {
                CDC_ThrowMsg(cdispatcher, s_08154f0c, s_0814acec, 12717, 1, 1);
                ret = 1;
            } else if (StarRec_PAL_ThreadInit(&rec->thread, s_08154f3c, rec->threadPrio) != 0) {
                CDC_ThrowMsg(cdispatcher, s_08154f50, s_0814acec, 12728, 1, 1);
                ret = 1;
            } else if (StarRec_PAL_ThreadCreate(rec->thread, sRecorder_Thread, rec) != 0) {
                CDC_ThrowMsg(cdispatcher, s_08154f84, s_0814acec, 12739, 1, 1);
                ret = 1;
            } else if (StarRec_PAL_SemaWait(rec->semaThread) != 0) {
                CDC_ThrowMsg(cdispatcher, s_08154fb8, s_0814acec, 12748, 1, 1);
                ret = 1;
            } else if (sRecorder_RegisterGCFCallbacks(rec) != 0) {
                CDC_ThrowMsg(cdispatcher, s_08155078, s_0814acec, 12757, 1, 1);
                ret = 1;
            } else {
                *handle = rec;
            }
            if (rate != 0) {
                internStarRec_PAL_free(rate);
                rate = 0;
            }
        }
    }
    if (ret != 0 && rec != 0)
        Recorder_DeInit(&rec);
    return ret;
}
