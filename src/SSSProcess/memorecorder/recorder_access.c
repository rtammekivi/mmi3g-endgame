/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "recorder.h"

extern char s_0814acec[], s_08152db0[], s_08152df0[], s_08152e30[], s_08152e70[], s_08152eb4[], s_08152ef8[],
    s_08152f3c[], s_08152f84[], s_08152fc4[], s_08153000[], s_0815303c[], s_0815308c[], s_081530c4[], s_08153100[],
    s_08153140[], s_08153144[], s_0815318c[], s_081531d8[], s_08153224[], s_0815326c[], s_081532b8[], s_08153304[],
    s_08153360[], s_081533b0[], s_08153400[], s_0815343c[], s_0815348c[], s_081534d8[], s_08153524[], s_0815355c[],
    s_081535a8[], s_081535e4[];

static inline int sRecorder_PersDataGetMemoAttributes(struct sRecorder *rec, const char *name, char **group,
                                                      char **dec, int *time)
{
    int ret = 3;
    int result = 0;
    const char *prefix = 0;
    const char *key = 0;
    const char *value = 0;
    unsigned int prefixLen = 0;
    unsigned int valueLen = 0;
    unsigned int keyLen = 0;
    int i, k;
    int end;

    if (rec == 0) {
        CDC_ThrowMsg(0, s_08153144, s_0814acec, 3358, 1, 1);
        ret = 1;
    } else if (*name == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0815318c, s_0814acec, 3370, 1, 1);
        ret = 1;
    } else if (*group != 0) {
        CDC_ThrowMsg(0, s_081531d8, s_0814acec, 3382, 1, 1);
        ret = 1;
    } else if (dec == 0) {
        CDC_ThrowMsg(0, s_08153224, s_0814acec, 3388, 1, 1);
        ret = 1;
    } else if (*dec != 0) {
        CDC_ThrowMsg(0, s_0815326c, s_0814acec, 3394, 1, 1);
        ret = 1;
    } else if (*time != 0) {
        CDC_ThrowMsg(0, s_081532b8, s_0814acec, 3406, 1, 1);
        ret = 1;
    } else if (rec->persDataConfigMgr == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_08153304, s_0814acec, 3412, 1, 1);
        ret = 1;
    } else {
        i = 0;
        do {
            prefix = 0;
            end = 0;
            result = ConfigMgr_GetPrefixElem(rec->persDataConfigMgr, i, &prefix, &prefixLen);
            switch (result) {
            case 0:
                k = 0;
                while (ret == 3 && end != 1) {
                    key = 0;
                    result = ConfigMgr_GetKeyElem(rec->persDataConfigMgr, prefix, k, &key, &keyLen);
                    switch (result) {
                    case 0:
                        if (StarRec_PAL_strcmp(name, key) == 0) {
                            if (ConfigMgr_GetValueIntegerElem(rec->persDataConfigMgr, prefix, key, 1, time) != 0) {
                                CDC_ThrowMsg(rec->cdispatcher, s_08153360, s_0814acec, 3452, 1, 1);
                                ret = 7;
                            } else if (ConfigMgr_GetValueStringElem(rec->persDataConfigMgr, prefix, key, 0, &value,
                                                                    &valueLen) != 0) {
                                CDC_ThrowMsg(rec->cdispatcher, s_081533b0, s_0814acec, 3463, 1, 1);
                                ret = 7;
                            } else {
                                *dec = internStarRec_PAL_calloc(valueLen + 1, 1);
                                if (*dec == 0) {
                                    CDC_ThrowMsg(rec->cdispatcher, s_08153400, s_0814acec, 3473, 1, 1);
                                    ret = 2;
                                } else {
                                    StarRec_PAL_strncpy(*dec, value, valueLen);
                                    *group = internStarRec_PAL_calloc(prefixLen + 1, 1);
                                    if (*group == 0) {
                                        CDC_ThrowMsg(rec->cdispatcher, s_08153400, s_0814acec, 3486, 1, 1);
                                        ret = 2;
                                    } else {
                                        StarRec_PAL_strncpy(*group, prefix, prefixLen);
                                        ret = 0;
                                    }
                                }
                            }
                        }
                        break;
                    case 9:
                        end = 1;
                        result = 0;
                        break;
                    default:
                        CDC_ThrowMsg(rec->cdispatcher, s_0815343c, s_0814acec, 3510, 1, 1);
                        ret = 7;
                        break;
                    }
                    k++;
                }
                break;
            case 9:
                break;
            default:
                CDC_ThrowMsg(rec->cdispatcher, s_0815348c, s_0814acec, 3522, 1, 1);
                ret = 7;
                break;
            }
            i++;
        } while (result != 9 && ret == 3);
        if (ret != 0) {
            if (*dec != 0) {
                internStarRec_PAL_free(*dec);
                *dec = 0;
            } else {
                result = 0;
            }
            if (*group != 0) {
                internStarRec_PAL_free(*group);
                *group = 0;
            }
        }
    }
    return ret;
}

int Recorder_MemoAccessRequest(void *param, const char *name, const char **dec, void **file)
{
    struct sRecorder *rec = param;
    int ret = 0;
    int stored = 1;
    char *group = 0;
    char **str = 0;
    int time = 0;

    if (rec == 0) {
        CDC_ThrowMsg(0, s_08152db0, s_0814acec, 12818, 1, 1);
        ret = 1;
    } else if (name == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_08152df0, s_0814acec, 12824, 1, 1);
        ret = 1;
    } else if (*name == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_08152e30, s_0814acec, 12830, 1, 1);
        ret = 1;
    } else if (dec == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_08152e70, s_0814acec, 12836, 1, 1);
        ret = 1;
    } else if (*dec != 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_08152eb4, s_0814acec, 12842, 1, 1);
        ret = 1;
    } else if (file == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_08152ef8, s_0814acec, 12848, 1, 1);
        ret = 1;
    } else if (*file != 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_08152f3c, s_0814acec, 12854, 1, 1);
        ret = 1;
    } else {
        if (StarRec_PAL_MutexWait(rec->mutex) != 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_08152f84, s_0814acec, 12863, 1, 1);
            ret = 7;
        } else {
            if (rec->memoFileHandle != 0 || rec->memoMemHandle != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_08152fc4, s_0814acec, 12874, 1, 1);
                ret = 7;
            } else if (sRecorder_CopyString(rec, name, &rec->memoInUse) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_08153000, s_0814acec, 12883, 1, 1);
                ret = 7;
            } else {
                if (rec->memoName != 0 && StarRec_PAL_strcmp(rec->memoName, name) == 0) {
                    if (rec->directWrite == 1) {
                        ret = 5;
                    } else {
                        stored = 0;
                        if (rec->state != 4 && rec->state != 5) {
                            CDC_ThrowMsg(rec->cdispatcher, s_0815303c, s_0814acec, 12910, 1, 1);
                            ret = 7;
                        } else if (rec->audio.buffer == 0 || rec->audio.samplesDone == 0) {
                            CDC_ThrowMsg(rec->cdispatcher, s_0815308c, s_0814acec, 12917, 1, 1);
                            ret = 7;
                        } else if (StarRec_IoMemInit(&rec->memoMemHandle, rec->audio.buffer, rec->audio.samplesDone,
                                                     rec->audio.samplesDone, 0, 2) != 0) {
                            CDC_ThrowMsg(rec->cdispatcher, s_081530c4, s_0814acec, 12929, 1, 1);
                            ret = 7;
                        } else if (StarRec_PAL_SemaWait(rec->semaCallback) != 0) {
                            CDC_ThrowMsg(rec->cdispatcher, s_08153100, s_0814acec, 12936, 1, 1);
                            ret = 7;
                        } else {
                            *dec = s_08153140;
                            *file = rec->memoMemHandle;
                        }
                    }
                }
                if (ret == 0 && stored == 1) {
                    ret = sRecorder_PersDataGetMemoAttributes(rec, name, &group, &rec->memoDec, &time);
                    if (ret != 0) {
                        CDC_ThrowMsg(rec->cdispatcher, s_081534d8, s_0814acec, 12962, 1, 1);
                    } else if (dynstring_init(&str) != 0) {
                        CDC_ThrowMsg(rec->cdispatcher, s_08153524, s_0814acec, 12968, 1, 1);
                        ret = 7;
                    } else {
                        ret = sRecorder_PersDataMemoGetFileName(rec, group, name, str);
                        if (ret != 0) {
                            CDC_ThrowMsg(rec->cdispatcher, s_0815355c, s_0814acec, 12979, 1, 1);
                        } else if (StarRec_IoFileInit(&rec->memoFileHandle, *str, 0, 2) != 0) {
                            CDC_ThrowMsg(rec->cdispatcher, s_08153000, s_0814acec, 12988, 1, 1);
                            ret = 7;
                        } else {
                            *dec = rec->memoDec;
                            *file = rec->memoFileHandle;
                        }
                        if (dynstring_deInit(&str) != 0) {
                            CDC_ThrowMsg(rec->cdispatcher, s_081535a8, s_0814acec, 13004, 1, 1);
                            ret = 7;
                        }
                    }
                }
                if (group != 0) {
                    internStarRec_PAL_free(group);
                    group = 0;
                }
                if (ret != 0) {
                    if (rec->memoInUse != 0) {
                        internStarRec_PAL_free(rec->memoInUse);
                        rec->memoInUse = 0;
                    }
                    if (rec->memoDec != 0) {
                        internStarRec_PAL_free(rec->memoDec);
                        rec->memoDec = 0;
                    }
                    if (rec->memoMemHandle != 0)
                        StarRec_IoMemClose(&rec->memoMemHandle);
                    if (rec->memoFileHandle != 0)
                        StarRec_IoFileClose(&rec->memoFileHandle);
                    *dec = 0;
                    *file = 0;
                }
            }
            if (StarRec_PAL_MutexSignal(rec->mutex) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_081535e4, s_0814acec, 13049, 1, 1);
                ret = 7;
            }
        }
    }
    return ret;
}
