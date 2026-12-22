/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer -nopad */
#include "recorder.h"

extern char s_0814a520[], s_0814acec[], s_0814b7cc[], s_0814e16c[], s_0814e260[], s_0814e318[], s_0814f7f8[],
    s_0814fa84[], s_0814ffe8[], s_0815007c[], s_081500b0[], s_081500ec[], s_08150120[], s_0815015c[], s_08150180[],
    s_081501d0[], s_08150220[], s_08150270[], s_0815027c[], s_081502c4[], s_081502d0[], s_0815030c[], s_0815034c[],
    s_08150358[], s_0815039c[], s_081503b0[], s_081503c8[], s_08150428[], s_08150440[], s_08150478[], s_081504c0[],
    s_081504fc[], s_0815053c[], s_08150548[], s_08150588[], s_081505a4[], s_081505c4[], s_081505e0[], s_081505f8[],
    s_08150618[], s_08150638[], s_08150674[], s_081506bc[], s_08150708[], s_0815074c[], s_081507a0[], s_081507fc[],
    s_0815084c[], s_081508a4[], s_081508ec[], s_0815094c[], s_08150988[], s_081509d0[], s_08150a1c[], s_08150a68[],
    s_08150abc[], s_08150b14[], s_08150b4c[], s_08150b84[], s_08150b8c[], s_08150bc4[], s_08150c00[], s_08150c38[],
    s_08150c78[], s_08150cb0[], s_08150cf8[], s_08150d68[], s_08150dd8[], s_08150e1c[], s_08150e5c[], s_08150e9c[],
    s_08150ee0[], s_08150f34[], s_08150f7c[], s_08150fc0[], s_08151038[], s_081510b4[], s_08151100[], s_0815113c[],
    s_08151154[], s_08151164[], s_0815119c[];

static inline int sRecorder_GCFGetFileMode(struct sRecorder *rec, struct GCFStruct *call)
{
    int ret = 0;
    const char *value = 0;

    if (rec == 0) {
        CDC_ThrowMsg(0, s_081502d0, s_0814acec, 7485, 1, 1);
        ret = 1;
    } else if (call == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0815030c, s_0814acec, 7491, 1, 1);
        ret = 1;
    } else if (GCFStruct_GetIdentifier(call, s_0815034c, &value) != 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_08150358, s_0814acec, 7500, 1, 1);
        ret = 7;
    } else if (StarRec_PAL_strcmp(value, s_0815039c) == 0) {
        rec->fileMode = 0;
    } else if (StarRec_PAL_strcmp(value, s_081503b0) == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_081503c8, s_0814acec, 7515, 0, 0);
        ret = 1;
    } else if (StarRec_PAL_strcmp(value, s_08150428) == 0) {
        rec->fileMode = 2;
    } else {
        CDC_ThrowMsg(rec->cdispatcher, s_08150440, s_0814acec, 7527, 1, 1);
        ret = 7;
    }
    return ret;
}

static inline int sRecorder_GCFGetRecMode(struct sRecorder *rec, struct GCFStruct *call)
{
    int ret = 0;
    const char *value = 0;

    if (rec == 0) {
        CDC_ThrowMsg(0, s_081504c0, s_0814acec, 7581, 1, 1);
        ret = 1;
    } else if (call == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_081504fc, s_0814acec, 7587, 1, 1);
        ret = 1;
    } else if (GCFStruct_GetIdentifier(call, s_0815053c, &value) != 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_08150548, s_0814acec, 7596, 1, 1);
        ret = 7;
    } else if (StarRec_PAL_strcmp(value, s_08150588) == 0) {
        rec->recMode = 0;
    } else if (StarRec_PAL_strcmp(value, s_081505a4) == 0) {
        rec->recMode = 1;
    } else if (StarRec_PAL_strcmp(value, s_081505c4) == 0) {
        rec->recMode = 2;
        rec->segActive = 1;
    } else if (StarRec_PAL_strcmp(value, s_081505e0) == 0) {
        rec->recMode = 3;
        rec->segActive = 1;
    } else if (StarRec_PAL_strcmp(value, s_081505f8) == 0) {
        rec->recMode = 4;
        rec->segActive = 1;
    } else if (StarRec_PAL_strcmp(value, s_08150618) == 0) {
        rec->recMode = 5;
        rec->segActive = 1;
    } else {
        CDC_ThrowMsg(rec->cdispatcher, s_08150638, s_0814acec, 7639, 1, 1);
        ret = 7;
    }
    return ret;
}

static inline int sRecorder_FileNamesCreate(struct sRecorder *rec)
{
    int ret = 0;
    char **str = 0;

    if (rec == 0) {
        CDC_ThrowMsg(0, s_0815094c, s_0814acec, 6295, 1, 1);
        ret = 1;
    } else if (rec->memoName == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_08150988, s_0814acec, 6301, 1, 1);
        ret = 1;
    } else if (*rec->memoName == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_081509d0, s_0814acec, 6307, 1, 1);
        ret = 1;
    } else if (rec->memoFileName != 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_08150a1c, s_0814acec, 6313, 1, 1);
        ret = 1;
    } else if (rec->memoFile != 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_08150a68, s_0814acec, 6319, 1, 1);
        ret = 1;
    } else if (rec->tmpMemoFile != 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_08150abc, s_0814acec, 6325, 1, 1);
        ret = 1;
    } else if (dynstring_init(&str) != 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_08150b14, s_0814acec, 6334, 1, 1);
        ret = 7;
    } else {
        if (rec->memoFilePath == 0) {
            if (SS_GetMemoPath(rec->cdispatcher, s_0814b7cc, s_0814a520, &rec->memoFilePath) != 1) {
                CDC_ThrowMsg(rec->cdispatcher, s_08150b4c, s_0814acec, 6347, 1, 1);
                ret = 7;
            }
        }
        if (ret == 0) {
            if (dynstring_append(str, s_08150b84, rec->memoName, rec->encoderName) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_08150b8c, s_0814acec, 6359, 1, 1);
                ret = 7;
            } else if (sRecorder_CopyString(rec, *str, &rec->memoFileName) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_08150bc4, s_0814acec, 6365, 1, 1);
                ret = 7;
            } else if (dynstring_reset(str) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_08150c00, s_0814acec, 6374, 1, 1);
                ret = 7;
            } else if (sRecorder_FileNameCreate(rec, rec->memoFileName, rec->memoFilePath, str) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_08150c38, s_0814acec, 6380, 1, 1);
                ret = 7;
            } else if (sRecorder_CopyString(rec, *str, &rec->memoFile) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_08150bc4, s_0814acec, 6386, 1, 1);
                ret = 7;
            } else if (dynstring_reset(str) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_08150c00, s_0814acec, 6395, 1, 1);
                ret = 7;
            } else if (sRecorder_FileNameCreate(rec, s_0814fa84, rec->memoFilePath, str) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_08150c38, s_0814acec, 6401, 1, 1);
                ret = 7;
            } else if (sRecorder_CopyString(rec, *str, &rec->tmpMemoFile) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_08150bc4, s_0814acec, 6409, 1, 1);
                ret = 7;
            }
        }
        if (dynstring_deInit(&str) != 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_08150c78, s_0814acec, 6420, 1, 1);
            ret = 7;
        }
    }
    return ret;
}

static inline int sRecorder_PersDataMemoCheck(struct sRecorder *rec, const char *name)
{
    int ret = 3;
    int result = 0;
    const char *prefix = 0;
    const char *key = 0;
    unsigned int len = 0;
    int end;
    int i, k;

    if (rec == 0) {
        CDC_ThrowMsg(0, s_08150e1c, s_0814acec, 2914, 1, 1);
        ret = 1;
    } else if (name == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_08150e5c, s_0814acec, 2920, 1, 1);
        ret = 1;
    } else if (*name == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_08150e9c, s_0814acec, 2926, 1, 1);
        ret = 1;
    } else if (rec->persDataConfigMgr == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_08150ee0, s_0814acec, 2932, 1, 1);
        ret = 1;
    } else {
        i = 0;
        do {
            prefix = 0;
            end = 0;
            result = ConfigMgr_GetPrefixElem(rec->persDataConfigMgr, i, &prefix, &len);
            switch (result) {
            case 0:
                k = 0;
                while (ret == 3 && end != 1) {
                    key = 0;
                    result = ConfigMgr_GetKeyElem(rec->persDataConfigMgr, prefix, k, &key, &len);
                    switch (result) {
                    case 0:
                        if (StarRec_PAL_strcmp(name, key) == 0)
                            ret = 0;
                        break;
                    case 9:
                        end = 1;
                        result = 0;
                        break;
                    default:
                        CDC_ThrowMsg(rec->cdispatcher, s_08150f34, s_0814acec, 2984, 1, 1);
                        ret = 7;
                        break;
                    }
                    k++;
                }
                break;
            case 9:
                break;
            default:
                CDC_ThrowMsg(rec->cdispatcher, s_08150f7c, s_0814acec, 2996, 1, 1);
                ret = 7;
                break;
            }
            i++;
        } while (result != 9 && ret == 3);
    }
    return ret;
}

static inline int sRecorder_GCFGetCheckStartParams(struct sRecorder *rec, struct GCFStruct *call)
{
    int ret = 0;
    int numMemos = 0;
    int inUse = 0;

    if (rec == 0) {
        CDC_ThrowMsg(0, "sRecorder_GCFGetCheckStartParams(): invalid parameter \"pRecorder\".", s_0814acec, 7178, 1, 1);
        ret = 1;
    } else if (call == 0) {
        CDC_ThrowMsg(rec->cdispatcher, "sRecorder_GCFGetCheckStartParams(): invalid parameter \"pCallGCFStruct\".",
                     s_0814acec, 7184, 1, 1);
        ret = 1;
    } else if (rec->memoGroup != 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_08150180, s_0814acec, 7190, 1, 1);
        ret = 1;
    } else if (rec->memoName != 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_081501d0, s_0814acec, 7196, 1, 1);
        ret = 1;
    } else if (rec->eventAddr != 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_08150220, s_0814acec, 7202, 1, 1);
        ret = 1;
    } else {
        if (sRecorder_GCFGetStrValue(rec, call, s_08150270, &rec->memoGroup) != 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_0815027c, s_0814acec, 7211, 1, 1);
            ret = 7;
        } else if (sRecorder_GCFGetStrValue(rec, call, s_081502c4, &rec->memoName) != 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_0815027c, s_0814acec, 7220, 1, 1);
            ret = 7;
        } else if (sRecorder_GCFGetFileMode(rec, call) != 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_08150478, s_0814acec, 7229, 1, 1);
            ret = 7;
        } else if (sRecorder_GCFGetRecMode(rec, call) != 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_08150674, s_0814acec, 7238, 1, 1);
            ret = 7;
        } else {
            if (rec->recMode == 0) {
                if (rec->configSet == 0) {
                    CDC_ThrowMsg(rec->cdispatcher, s_081506bc, s_0814acec, 7252, 1, 1);
                    ret = 7;
                } else if (StarRec_PAL_strcmp(rec->amxMode, rec->configSet) == 0) {
                    CDC_ThrowMsg(rec->cdispatcher, s_0814e318, s_0814acec, 7261, 1, 1);
                    ret = 7;
                }
            }
            if (ret == 0) {
                if (sRecorder_CopyString(rec, *call->addr, &rec->eventAddr) != 0) {
                    CDC_ThrowMsg(rec->cdispatcher, s_08150708, s_0814acec, 7274, 1, 1);
                    ret = 7;
                } else if (sRecorder_PersDataGetNumGroupMemos(rec, rec->memoGroup, &numMemos) != 0) {
                    CDC_ThrowMsg(rec->cdispatcher, s_0815074c, s_0814acec, 7284, 1, 1);
                    ret = 7;
                } else if (numMemos >= rec->maxGroupMemos) {
                    CDC_ThrowMsg(rec->cdispatcher, s_081507a0, s_0814acec, 7291, 0, 0);
                    ret = 4;
                } else if (sRecorder_PersDataGetTimeMemos(rec, &rec->timeMemos) != 0) {
                    CDC_ThrowMsg(rec->cdispatcher, s_081507fc, s_0814acec, 7301, 1, 1);
                    ret = 7;
                } else if (rec->timeMemos >= rec->maxTimeMemos) {
                    CDC_ThrowMsg(rec->cdispatcher, s_0815084c, s_0814acec, 7308, 0, 0);
                    ret = 4;
                } else if (sRecorder_MemoAccessCheck(rec, rec->memoName, &inUse) != 0) {
                    CDC_ThrowMsg(rec->cdispatcher, s_081508a4, s_0814acec, 7318, 1, 1);
                    ret = 7;
                } else if (rec->fileMode != 0 && inUse == 1) {
                    CDC_ThrowMsg(rec->cdispatcher, s_081508ec, s_0814acec, 7325, 0, 0);
                    ret = 5;
                } else {
                    ret = sRecorder_FileNamesCreate(rec);
                    if (ret != 0) {
                        CDC_ThrowMsg(rec->cdispatcher, s_08150cb0, s_0814acec, 7338, 1, 1);
                    } else {
                        ret = sRecorder_FileCheck(rec, 0, rec->memoFile);
                        switch (ret) {
                        case 0:
                            if (rec->fileMode == 0) {
                                CDC_ThrowMsg(rec->cdispatcher, s_08150cf8, s_0814acec, 7355, 0, 0);
                                ret = 6;
                            }
                            break;
                        case 3:
                            if (rec->fileMode != 0) {
                                CDC_ThrowMsg(rec->cdispatcher, s_08150d68, s_0814acec, 7364, 0, 0);
                                ret = 6;
                            } else
                                ret = 0;
                            break;
                        default:
                            CDC_ThrowMsg(rec->cdispatcher, s_08150dd8, s_0814acec, 7376, 1, 1);
                            break;
                        }
                        if (ret == 0) {
                            ret = sRecorder_PersDataMemoCheck(rec, rec->memoName);
                            switch (ret) {
                            case 0:
                                if (rec->fileMode == 0) {
                                    CDC_ThrowMsg(rec->cdispatcher, s_08150fc0, s_0814acec, 7395, 0, 0);
                                    ret = 6;
                                }
                                break;
                            case 3:
                                if (rec->fileMode != 0) {
                                    CDC_ThrowMsg(rec->cdispatcher, s_08151038, s_0814acec, 7404, 0, 0);
                                    ret = 6;
                                } else
                                    ret = 0;
                                break;
                            default:
                                CDC_ThrowMsg(rec->cdispatcher, s_081510b4, s_0814acec, 7416, 1, 1);
                                ret = 7;
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
    if (ret != 0)
        sRecorder_RecordingReset(rec);
    return ret;
}

int sRecorder_CBStart(void *param, struct GCFStruct *call)
{
    struct sRecorder *rec = param;
    int ret = 0;
    struct GCFStruct *resp = 0;
    const char *error = s_0814e16c;
    int result = 0;

    if (rec == 0) {
        CDC_ThrowMsg(0, s_0815007c, s_0814acec, 10885, 1, 1);
        ret = 1;
    } else if (call == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_081500b0, s_0814acec, 10891, 1, 1);
        ret = 1;
    } else if (call->type != 1) {
        CDC_ThrowMsg(rec->cdispatcher, s_081500ec, s_0814acec, 10897, 1, 1);
        ret = 1;
    } else if (GCFStruct_CreateRespHeader(call, &resp) != 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_08150120, s_0814acec, 10906, 1, 1);
        ret = 1;
    } else {
        if (StarRec_PAL_MutexWait(rec->mutex) != 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_0814e260, s_0814acec, 10917, 1, 1);
            error = s_0814ffe8;
        } else {
            if (rec->state != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_0815015c, s_0814acec, 10928, 1, 1);
                error = s_0814f7f8;
            } else {
                result = sRecorder_GCFGetCheckStartParams(rec, call);
                switch (result) {
                case 0:
                    if (sRecorder_StateSetAndTrigger(rec, 1) != 0) {
                        CDC_ThrowMsg(rec->cdispatcher, s_08151100, s_0814acec, 10948, 1, 1);
                        error = s_0814ffe8;
                        ret = 1;
                    }
                    break;
                case 4:
                    error = s_0815113c;
                    break;
                case 5:
                    error = s_0814f7f8;
                    break;
                case 6:
                    error = s_08151154;
                    break;
                default:
                    error = s_0814ffe8;
                    break;
                }
            }
            if (StarRec_PAL_MutexSignal(rec->mutex) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_08151164, s_0814acec, 10981, 1, 1);
                error = s_0814ffe8;
            }
        }
        if (sRecorder_GCFSendResponse(rec, &resp, error) != 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_0815119c, s_0814acec, 10991, 1, 1);
            ret = 1;
        }
        if (ret != 0) {
            if (resp != 0)
                GCFStruct_FreeGCFStruct(resp);
            sRecorder_RecordingReset(rec);
        }
    }
    return ret;
}
