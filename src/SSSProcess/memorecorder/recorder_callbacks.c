/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "recorder.h"

extern char s_0814a520[], s_0814acec[], s_0814b7cc[], s_0814d84c[], s_0814dbc8[], s_0814e16c[], s_0814ec94[],
    s_0814eccc[], s_0814ed08[], s_0814ed40[], s_0814ed78[], s_0814edb4[], s_0814edf0[], s_0814ee38[], s_0814ee6c[],
    s_0814eea8[], s_0814eee4[], s_0814ef24[], s_0814ef78[], s_0814efc8[], s_0814f01c[], s_0814f068[], s_0814f0b8[],
    s_0814f104[], s_0814f154[], s_0814f1a4[], s_0814f1f4[], s_0814f230[], s_0814f238[], s_0814f274[], s_0814f2b8[],
    s_0814f304[], s_0814f308[], s_0814f348[], s_0814f384[], s_0814f3c8[], s_0814f404[], s_0814f44c[], s_0814f488[],
    s_0814f4c0[], s_0814f4f4[], s_0814f52c[], s_0814f56c[], s_0814f5b0[], s_0814f5f8[], s_0814f638[], s_0814f67c[],
    s_0814f6bc[], s_0814f700[], s_0814f740[], s_0814f788[], s_0814f7c8[], s_0814f7f8[], s_0814f808[], s_0814f85c[],
    s_0814f8a8[], s_0814f8f8[], s_0814f930[], s_0814f96c[], s_0814f9bc[], s_0814fa04[], s_0814fa50[], s_0814fa84[],
    s_0814fa90[], s_0814fad0[], s_0814fb1c[], s_0814fb54[], s_0814fb8c[], s_0814fbcc[], s_0814fc08[], s_0814fc58[],
    s_0814fca4[], s_0814fcf0[], s_0814fd24[], s_0814fd5c[], s_0814fda4[], s_0814fde0[], s_0814fe1c[], s_0814fe60[],
    s_0814fea0[], s_0814fee4[], s_0814ff28[], s_0814ff60[], s_0814ffa0[], s_0814ffe8[], s_0814fff4[], s_08150038[];

static inline int sRecorder_PersDataMemoCreate(struct sRecorder *rec)
{
    int ret = 0;
    char **str = 0;

    if (rec == 0) {
        CDC_ThrowMsg(0, s_0814eee4, s_0814acec, 2729, 1, 1);
        ret = 1;
    } else if (rec->persDataConfigMgr == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814ef24, s_0814acec, 2735, 1, 1);
        ret = 1;
    } else if (rec->persDataFile == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814ef78, s_0814acec, 2741, 1, 1);
        ret = 1;
    } else if (*rec->persDataFile == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814efc8, s_0814acec, 2747, 1, 1);
        ret = 1;
    } else if (rec->memoGroup == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814f01c, s_0814acec, 2753, 1, 1);
        ret = 1;
    } else if (*rec->memoGroup == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814f068, s_0814acec, 2759, 1, 1);
        ret = 1;
    } else if (rec->memoName == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814f0b8, s_0814acec, 2765, 1, 1);
        ret = 1;
    } else if (*rec->memoName == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814f104, s_0814acec, 2771, 1, 1);
        ret = 1;
    } else if (rec->encoderName == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814f154, s_0814acec, 2777, 1, 1);
        ret = 1;
    } else if (*rec->encoderName == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814f1a4, s_0814acec, 2783, 1, 1);
        ret = 1;
    } else {
        if (dynstring_init(&str) != 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_0814f1f4, s_0814acec, 2792, 1, 1);
            ret = 7;
        } else {
            if (dynstring_append(str, s_0814f230, rec->encoderName,
                                 rec->audio.samplesDone * 1000 / rec->audio.sampleRate) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_0814f238, s_0814acec, 2808, 1, 1);
                ret = 7;
            } else if (ConfigMgr_SetValueString(rec->persDataConfigMgr, rec->memoGroup, rec->memoName, *str) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_0814f274, s_0814acec, 2817, 1, 1);
                ret = 7;
            } else {
                ret = sRecorder_PersDataResFileStore(rec);
                if (ret != 0) {
                    CDC_ThrowMsg(rec->cdispatcher, s_0814f2b8, s_0814acec, 2830, 1, 1);
                } else if (ConfigMgr_StoreFile(rec->persDataConfigMgr, rec->persDataFile, s_0814f304, 0) != 0) {
                    CDC_ThrowMsg(rec->cdispatcher, s_0814f308, s_0814acec, 2843, 1, 1);
                    ret = 7;
                }
            }
            if (dynstring_deInit(&str) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_0814f348, s_0814acec, 2854, 1, 1);
                ret = 7;
            }
        }
    }
    return ret;
}

static inline int sRecorder_RecordingFinish(struct sRecorder *rec)
{
    int ret = 0;
    int result;

    if (rec == 0) {
        CDC_ThrowMsg(0, s_0814ed78, s_0814acec, 9830, 1, 1);
        ret = 1;
    } else {
        if (rec->inputCtrl == 1) {
            result = rec->amx->sendInputCtrlMsg(rec->amx, 2, 0);
            if (result != 0 && result != 3) {
                CDC_ThrowMsg(rec->cdispatcher, s_0814edb4, s_0814acec, 9853, 1, 1);
                ret = 7;
            }
        }
        if (ret == 0 && rec->segActive == 1) {
            result = rec->amx->sendInputCtrlMsg(rec->amx, 4, 0);
            if (result != 0 && result != 3) {
                CDC_ThrowMsg(rec->cdispatcher, s_0814edb4, s_0814acec, 9875, 1, 1);
                ret = 7;
            }
        }
        if (ret == 0 && rec->inputChName != 0 && rec->matrixNodeSet == 1) {
            if (AmxSvcComp_SetMatrixNodeByName(rec->matrix, rec->inputChName, s_0814dbc8, 1) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_0814edf0, s_0814acec, 9890, 1, 1);
                ret = 7;
            }
        }
        if (ret == 0 && rec->seg != 0) {
            if (seg_DeInit(&rec->seg) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_0814ee38, s_0814acec, 9903, 1, 1);
                ret = 7;
            }
        }
        if (ret == 0) {
            if (StarRec_IoFileClose(&rec->audio.file) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_0814ee6c, s_0814acec, 9915, 1, 1);
                ret = 7;
            } else {
                if (rec->fileMode == 1 || rec->fileMode == 2) {
                    if (StarRec_PAL_remove(rec->memoFile) != 0) {
                        CDC_ThrowMsg(rec->cdispatcher, s_0814eea8, s_0814acec, 9928, 1, 1);
                        ret = 7;
                    }
                }
                if (ret == 0) {
                    ret = sRecorder_PersDataMemoCreate(rec);
                    if (ret != 0) {
                        CDC_ThrowMsg(rec->cdispatcher, s_0814f384, s_0814acec, 9942, 1, 1);
                    } else if (StarRec_PAL_rename(rec->tmpMemoFile, rec->memoFile) != 0) {
                        CDC_ThrowMsg(rec->cdispatcher, s_0814f3c8, s_0814acec, 9951, 1, 1);
                        ret = 7;
                    } else {
                        rec->audio.bufferActive = 0;
                        ret = sRecorder_RecordingTryToFinish(rec);
                        if (ret != 0) {
                            CDC_ThrowMsg(rec->cdispatcher, s_0814f404, s_0814acec, 9969, 1, 1);
                        }
                    }
                }
            }
        }
    }
    return ret;
}

void sRecorder_CBEncoder(void *param, void *src, unsigned int type)
{
    struct sRecorder *rec = param;

    if (rec == 0) {
        CDC_ThrowMsg(0, s_0814ec94, s_0814acec, 10482, 1, 1);
    } else {
        switch (type) {
        case 0:
        case 3:
            if (src != 0 && sRecorder_EncoderFreeSrc(rec, &src) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_0814eccc, s_0814acec, 10500, 1, 1);
            }
            break;
        case 1:
            CDC_ThrowMsg(rec->cdispatcher, s_0814ed08, s_0814acec, 10510, 1, 1);
            break;
        case 2:
            if (StarRec_PAL_MutexWait(rec->mutex) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_0814ed40, s_0814acec, 10520, 1, 1);
            } else {
                rec->encoderPrepared = 0;
                if (rec->state != 6) {
                    if (sRecorder_RecordingFinish(rec) != 0) {
                        CDC_ThrowMsg(rec->cdispatcher, s_0814f44c, s_0814acec, 10534, 1, 1);
                    }
                }
                if (StarRec_PAL_MutexSignal(rec->mutex) != 0) {
                    CDC_ThrowMsg(rec->cdispatcher, s_0814ed40, s_0814acec, 10541, 1, 1);
                }
            }
            break;
        case 4:
            if (StarRec_PAL_MutexWait(rec->mutex) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_0814ed40, s_0814acec, 10553, 1, 1);
            } else {
                rec->encoderPrepared = 0;
                if (rec->state == 6) {
                    if (StarRec_PAL_SemaSignal(rec->semaEncoder) != 0) {
                        CDC_ThrowMsg(rec->cdispatcher, s_0814f488, s_0814acec, 10567, 1, 1);
                    }
                }
                if (StarRec_PAL_MutexSignal(rec->mutex) != 0) {
                    CDC_ThrowMsg(rec->cdispatcher, s_0814ed40, s_0814acec, 10574, 1, 1);
                }
            }
            break;
        case 5:
            if (src != 0 && sRecorder_EncoderFreeSrc(rec, &src) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_0814eccc, s_0814acec, 10589, 1, 1);
            }
            CDC_ThrowMsg(rec->cdispatcher, s_0814f4c0, s_0814acec, 10593, 1, 1);
            break;
        default:
            CDC_ThrowMsg(rec->cdispatcher, s_0814f4f4, s_0814acec, 10602, 1, 1);
            break;
        }
    }
}

void sRecorder_CBAmxPreModeSwitch(void *param, const char *mode)
{
    struct sRecorder *rec = param;

    if (rec == 0) {
        CDC_ThrowMsg(0, s_0814f52c, s_0814acec, 10649, 1, 1);
    } else if (mode == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814f56c, s_0814acec, 10654, 1, 1);
    } else if (*mode == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814f5b0, s_0814acec, 10659, 1, 1);
    } else {
        if (StarRec_PAL_MutexWait(rec->mutex) != 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_0814f5f8, s_0814acec, 10667, 1, 1);
        } else {
            if (rec->configSet != 0) {
                internStarRec_PAL_free(rec->configSet);
                rec->configSet = 0;
            }
            if (sRecorder_CopyString(rec, mode, &rec->configSet) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_0814f5f8, s_0814acec, 10684, 1, 1);
            }
            if (StarRec_PAL_MutexSignal(rec->mutex) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_0814f638, s_0814acec, 10692, 1, 1);
            }
        }
    }
}

static inline int sRecorder_CheckTmpMemo(struct sRecorder *rec)
{
    int ret = 0;
    char **str = 0;

    if (rec == 0) {
        CDC_ThrowMsg(0, s_0814f930, s_0814acec, 3764, 1, 1);
        ret = 1;
    } else if (rec->persDataConfigMgr == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814f96c, s_0814acec, 3770, 1, 1);
        ret = 1;
    } else if (rec->memoFilePath == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814f9bc, s_0814acec, 3776, 1, 1);
        ret = 1;
    } else if (*rec->memoFilePath == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814fa04, s_0814acec, 3782, 1, 1);
        ret = 1;
    } else {
        if (dynstring_init(&str) != 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_0814fa50, s_0814acec, 3791, 1, 1);
            ret = 7;
        } else {
            if (sRecorder_FileNameCreate(rec, s_0814fa84, rec->memoFilePath, str) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_0814fa90, s_0814acec, 3804, 1, 1);
            }
            ret = sRecorder_FileCheck(rec, 0, *str);
            switch (ret) {
            case 0:
                if (StarRec_PAL_remove(*str) != 0) {
                    CDC_ThrowMsg(rec->cdispatcher, s_0814d84c, s_0814acec, 3819, 1, 1);
                    ret = 7;
                } else {
                    CDC_ThrowMsg(rec->cdispatcher, s_0814fad0, s_0814acec, 3824, 0, 0);
                }
                break;
            case 3:
                ret = 0;
                break;
            default:
                CDC_ThrowMsg(rec->cdispatcher, s_0814fb1c, s_0814acec, 3835, 1, 1);
                break;
            }
            if (dynstring_deInit(&str) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_0814fb54, s_0814acec, 3845, 1, 1);
                ret = 7;
            }
        }
    }
    return ret;
}

static inline int sRecorder_PersDataCheck(struct sRecorder *rec)
{
    int end;
    int ret = 0;
    int deleted = 0;
    char **str = 0;
    const char *prefix = 0;
    const char *key = 0;
    unsigned int len = 0;
    int result;
    int i, k;

    if (rec == 0) {
        CDC_ThrowMsg(0, s_0814fbcc, s_0814acec, 2508, 1, 1);
        ret = 1;
    } else if (rec->persDataConfigMgr == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814fc08, s_0814acec, 2514, 1, 1);
        ret = 1;
    } else if (rec->persDataFile == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814fc58, s_0814acec, 2520, 1, 1);
        ret = 1;
    } else if (*rec->persDataFile == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814fca4, s_0814acec, 2526, 1, 1);
        ret = 1;
    } else {
        if (dynstring_init(&str) != 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_0814fcf0, s_0814acec, 2535, 1, 1);
            ret = 7;
        } else {
            i = 0;
            do {
                prefix = 0;
                end = 0;
                result = ConfigMgr_GetPrefixElem(rec->persDataConfigMgr, i, &prefix, &len);
                switch (result) {
                case 0:
                    k = 0;
                    while (end != 1 && ret == 0) {
                        key = 0;
                        if (dynstring_reset(str) != 0) {
                            CDC_ThrowMsg(rec->cdispatcher, s_0814fd24, s_0814acec, 2564, 1, 1);
                            ret = 7;
                        } else {
                            result = ConfigMgr_GetKeyElem(rec->persDataConfigMgr, prefix, k, &key, &len);
                            switch (result) {
                            case 0:
                                ret = sRecorder_PersDataMemoGetFileName(rec, prefix, key, str);
                                if (ret != 0) {
                                    CDC_ThrowMsg(rec->cdispatcher, s_0814fd5c, s_0814acec, 2582, 1, 1);
                                } else {
                                    ret = sRecorder_FileCheck(rec, 0, *str);
                                    switch (ret) {
                                    case 0:
                                        break;
                                    case 3:
                                        if (ConfigMgr_DeleteKey(rec->persDataConfigMgr, prefix, key) != 0) {
                                            CDC_ThrowMsg(0, s_0814fda4, s_0814acec, 2600, 1, 1);
                                            ret = 7;
                                        } else {
                                            deleted = 1;
                                            ret = 0;
                                        }
                                        break;
                                    default:
                                        CDC_ThrowMsg(rec->cdispatcher, s_0814fde0, s_0814acec, 2613, 1, 1);
                                        break;
                                    }
                                }
                                break;
                            case 9:
                                end = 1;
                                result = 0;
                                break;
                            default:
                                CDC_ThrowMsg(rec->cdispatcher, s_0814fe1c, s_0814acec, 2628, 1, 1);
                                ret = 7;
                                break;
                            }
                        }
                        k++;
                    }
                    break;
                case 9:
                    break;
                default:
                    CDC_ThrowMsg(rec->cdispatcher, s_0814fe60, s_0814acec, 2641, 1, 1);
                    ret = 7;
                    break;
                }
                i++;
            } while (result != 9 && ret == 0);
            if (ret == 0 && deleted == 1) {
                ret = sRecorder_PersDataResFileStore(rec);
                if (ret != 0) {
                    CDC_ThrowMsg(rec->cdispatcher, s_0814fea0, s_0814acec, 2658, 1, 1);
                } else if (ConfigMgr_StoreFile(rec->persDataConfigMgr, rec->persDataFile, s_0814f304, 0) != 0) {
                    CDC_ThrowMsg(rec->cdispatcher, s_0814fee4, s_0814acec, 2668, 1, 1);
                    ret = 7;
                }
            }
            if (dynstring_deInit(&str) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_0814ff28, s_0814acec, 2679, 1, 1);
                ret = 7;
            }
        }
    }
    return ret;
}

static inline int sRecorder_CheckConsistency(struct sRecorder *rec)
{
    int ret = 0;

    if (rec->persDataConfigMgr == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814f808, s_0814acec, 3900, 1, 1);
        ret = 1;
    } else if (rec->persDataFile == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814f85c, s_0814acec, 3906, 1, 1);
        ret = 1;
    } else if (*rec->persDataFile == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814f8a8, s_0814acec, 3912, 1, 1);
        ret = 1;
    } else {
        if (rec->memoFilePath == 0) {
            if (SS_GetMemoPath(rec->cdispatcher, s_0814b7cc, s_0814a520, &rec->memoFilePath) != 1) {
                CDC_ThrowMsg(rec->cdispatcher, s_0814f8f8, s_0814acec, 3925, 1, 1);
                ret = 7;
            }
        }
        if (ret == 0) {
            ret = sRecorder_CheckTmpMemo(rec);
            if (ret != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_0814fb8c, s_0814acec, 3939, 1, 1);
            } else {
                ret = sRecorder_PersDataCheck(rec);
                if (ret != 0) {
                    CDC_ThrowMsg(rec->cdispatcher, s_0814ff60, s_0814acec, 3951, 1, 1);
                }
            }
        }
    }
    return ret;
}

int sRecorder_CBCheckConsistency(void *param, struct GCFStruct *call)
{
    struct sRecorder *rec = param;
    int ret = 0;
    struct GCFStruct *resp = 0;
    const char *error = s_0814e16c;

    if (rec == 0) {
        CDC_ThrowMsg(0, s_0814f67c, s_0814acec, 10745, 1, 1);
        ret = 1;
    } else if (call == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814f6bc, s_0814acec, 10751, 1, 1);
        ret = 1;
    } else if (call->type != 1) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814f700, s_0814acec, 10757, 1, 1);
        ret = 1;
    } else if (GCFStruct_CreateRespHeader(call, &resp) != 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814f740, s_0814acec, 10766, 1, 1);
        ret = 1;
    } else {
        if (StarRec_PAL_MutexWait(rec->mutex) != 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_0814f788, s_0814acec, 10777, 1, 1);
            error = s_0814ffe8;
        } else {
            if (rec->state != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_0814f7c8, s_0814acec, 10788, 1, 1);
                error = s_0814f7f8;
            } else if (sRecorder_CheckConsistency(rec) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_0814ffa0, s_0814acec, 10799, 1, 1);
                error = s_0814ffe8;
            }
            if (StarRec_PAL_MutexSignal(rec->mutex) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_0814fff4, s_0814acec, 10809, 1, 1);
                error = s_0814ffe8;
            }
        }
        if (sRecorder_GCFSendResponse(rec, &resp, error) != 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_08150038, s_0814acec, 10819, 1, 1);
            ret = 1;
        }
        if (ret != 0 && resp != 0)
            GCFStruct_FreeGCFStruct(resp);
    }
    return ret;
}
