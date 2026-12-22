/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "recorder.h"

extern char s_0814a520[], s_0814acac[], s_0814acec[], s_0814ad0c[], s_0814ad4c[], s_0814ad8c[], s_0814add0[],
    s_0814ae10[], s_0814ae50[], s_0814ae90[], s_0814aed4[], s_0814af08[], s_0814af4c[], s_0814af94[], s_0814afdc[],
    s_0814b028[], s_0814b070[], s_0814b0cc[], s_0814b114[], s_0814b158[], s_0814b19c[], s_0814b1f4[], s_0814b244[],
    s_0814b298[], s_0814b2e4[], s_0814b330[], s_0814b374[], s_0814b3b0[], s_0814b3ec[], s_0814b42c[], s_0814b468[],
    s_0814b4a0[], s_0814b4a4[], s_0814b4dc[], s_0814b4e0[], s_0814b524[], s_0814b56c[], s_0814b5b4[], s_0814b5f8[],
    s_0814b640[], s_0814b688[], s_0814b6e0[], s_0814b734[], s_0814b78c[], s_0814b7cc[], s_0814b7dc[], s_0814b81c[],
    s_0814b868[], s_0814b8b0[], s_0814b8b4[], s_0814b8f4[], s_0814b938[], s_0814b974[], s_0814b9a8[], s_0814b9e4[],
    s_0814ba14[], s_0814ba28[], s_0814ba6c[], s_0814bab0[], s_0814baf8[], s_0814bb38[], s_0814bb74[], s_0814bbb8[],
    s_0814bc14[], s_0814bc6c[], s_0814bcc4[], s_0814bd14[], s_0814bd78[], s_0814bdd4[], s_0814be18[], s_0814be54[],
    s_0814be98[], s_0814bed8[], s_0814bf2c[], s_0814bf70[], s_0814bfbc[], s_0814c000[], s_0814c05c[], s_0814c0b8[];

static inline int sRecorder_IsSeparator(unsigned char c)
{
    return c == '\\' || c == '/';
}

int sRecorder_ConfigGetStrValue(struct sRecorder *rec, void *configMgr, const char *prefix, const char *key,
                                char **value)
{
    int ret = 0;
    const char *str = 0;
    unsigned int len = 0;

    if (rec == 0) {
        CDC_ThrowMsg(0, s_0814acac, s_0814acec, 1798, 1, 1);
        ret = 1;
    } else if (configMgr == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814ad0c, s_0814acec, 1804, 1, 1);
        ret = 1;
    } else if (prefix == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814ad4c, s_0814acec, 1810, 1, 1);
        ret = 1;
    } else if (*prefix == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814ad8c, s_0814acec, 1816, 1, 1);
        ret = 1;
    } else if (key == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814add0, s_0814acec, 1822, 1, 1);
        ret = 1;
    } else if (*key == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814ae10, s_0814acec, 1828, 1, 1);
        ret = 1;
    } else if (value == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814ae50, s_0814acec, 1834, 1, 1);
        ret = 1;
    } else if (*value != 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814ae90, s_0814acec, 1840, 1, 1);
        ret = 1;
    } else {
        switch (ConfigMgr_GetValueString(configMgr, prefix, key, &str, &len)) {
        case 0:
            *value = internStarRec_PAL_calloc(len + 1, 1);
            if (*value == 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_0814aed4, s_0814acec, 1862, 1, 1);
                ret = 2;
            } else
                StarRec_PAL_strncpy(*value, str, len);
            break;
        case 9:
            ret = 3;
            break;
        default:
            CDC_ThrowMsg(rec->cdispatcher, s_0814af08, s_0814acec, 1882, 1, 1);
            ret = 7;
            break;
        }
    }
    return ret;
}

int sRecorder_PersDataGetNumGroupMemos(struct sRecorder *rec, const char *group, int *num)
{
    int ret = 0;
    const char *key = 0;
    unsigned int len = 0;
    int i;
    int result;

    if (rec == 0) {
        CDC_ThrowMsg(0, s_0814af4c, s_0814acec, 3221, 1, 1);
        ret = 1;
    } else if (group == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814af94, s_0814acec, 3227, 1, 1);
        ret = 1;
    } else if (*group == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814afdc, s_0814acec, 3233, 1, 1);
        ret = 1;
    } else if (num == 0) {
        CDC_ThrowMsg(0, s_0814b028, s_0814acec, 3239, 1, 1);
        ret = 1;
    } else if (rec->persDataConfigMgr == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814b070, s_0814acec, 3245, 1, 1);
        ret = 1;
    } else {
        *num = 0;
        i = 0;
        do {
            key = 0;
            len = 0;
            result = ConfigMgr_GetKeyElem(rec->persDataConfigMgr, group, i, &key, &len);
            switch (result) {
            case 0:
                (*num)++;
                break;
            case 9:
                break;
            default:
                CDC_ThrowMsg(rec->cdispatcher, s_0814b0cc, s_0814acec, 3276, 1, 1);
                ret = 7;
                break;
            }
            i++;
        } while (result != 9 && ret == 0);
    }
    return ret;
}

int sRecorder_PersDataGetTimeMemos(struct sRecorder *rec, int *time)
{
    int ret = 0;
    const char *prefix = 0;
    const char *key = 0;
    int value = 0;
    unsigned int len = 0;
    int i, k;
    int result;
    int end;

    if (rec == 0) {
        CDC_ThrowMsg(0, s_0814b114, s_0814acec, 3059, 1, 1);
        ret = 1;
    } else if (time == 0) {
        CDC_ThrowMsg(0, s_0814b158, s_0814acec, 3065, 1, 1);
        ret = 1;
    } else if (rec->persDataConfigMgr == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814b19c, s_0814acec, 3071, 1, 1);
        ret = 1;
    } else if (rec->persDataFile == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814b1f4, s_0814acec, 3077, 1, 1);
        ret = 1;
    } else if (*rec->persDataFile == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814b244, s_0814acec, 3083, 1, 1);
        ret = 1;
    } else {
        *time = 0;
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
                    result = ConfigMgr_GetKeyElem(rec->persDataConfigMgr, prefix, k, &key, &len);
                    switch (result) {
                    case 0:
                        if (ConfigMgr_GetValueIntegerElem(rec->persDataConfigMgr, prefix, key, 1, &value) != 0) {
                            CDC_ThrowMsg(rec->cdispatcher, s_0814b298, s_0814acec, 3129, 1, 1);
                            ret = 7;
                        } else
                            *time += value;
                        break;
                    case 9:
                        end = 1;
                        result = 0;
                        break;
                    default:
                        CDC_ThrowMsg(rec->cdispatcher, s_0814b2e4, s_0814acec, 3147, 1, 1);
                        ret = 7;
                        break;
                    }
                    k++;
                }
                break;
            case 9:
                break;
            default:
                CDC_ThrowMsg(rec->cdispatcher, s_0814b330, s_0814acec, 3159, 1, 1);
                ret = 7;
                break;
            }
            i++;
        } while (result != 9 && ret == 0);
    }
    return ret;
}

int sRecorder_FileNameCreate(struct sRecorder *rec, const char *name, const char *dir, void *file)
{
    int ret = 0;

    if (rec == 0) {
        CDC_ThrowMsg(0, s_0814b374, s_0814acec, 6480, 1, 1);
        ret = 1;
    } else if (name == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814b3b0, s_0814acec, 6486, 1, 1);
        ret = 1;
    } else if (*name == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814b3ec, s_0814acec, 6492, 1, 1);
        ret = 1;
    } else if (file == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814b42c, s_0814acec, 6498, 1, 1);
        ret = 1;
    } else {
        if (dynstring_reset(file) != 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_0814b468, s_0814acec, 6507, 1, 1);
            ret = 7;
        } else {
            if (dir != 0 && *dir != 0) {
                if (sRecorder_IsSeparator(dir[StarRec_PAL_strlen(dir) - 1])) {
                    if (dynstring_append(file, s_0814b4a0, dir) != 0) {
                        CDC_ThrowMsg(rec->cdispatcher, s_0814b4a4, s_0814acec, 6527, 1, 1);
                        ret = 7;
                    }
                } else {
                    if (dynstring_append(file, s_0814b4dc, dir) != 0) {
                        CDC_ThrowMsg(rec->cdispatcher, s_0814b4a4, s_0814acec, 6537, 1, 1);
                        ret = 7;
                    }
                }
                if (ret == 0) {
                    if (sRecorder_IsSeparator(*name)) {
                        if (dynstring_append(file, s_0814b4a0, name + 1) != 0) {
                            CDC_ThrowMsg(rec->cdispatcher, s_0814b4a4, s_0814acec, 6550, 1, 1);
                            ret = 7;
                        }
                    } else {
                        if (dynstring_append(file, s_0814b4a0, name) != 0) {
                            CDC_ThrowMsg(rec->cdispatcher, s_0814b4a4, s_0814acec, 6560, 1, 1);
                            ret = 7;
                        }
                    }
                }
            } else {
                if (dynstring_append(file, s_0814b4a0, name) != 0) {
                    CDC_ThrowMsg(rec->cdispatcher, s_0814b4a4, s_0814acec, 6575, 1, 1);
                    ret = 7;
                }
            }
            if (ret != 0)
                dynstring_reset(file);
        }
    }
    return ret;
}

int sRecorder_PersDataMemoGetFileName(struct sRecorder *rec, const char *group, const char *name, void *file)
{
    int ret = 0;
    const char *str = 0;
    unsigned int len = 0;

    if (rec == 0) {
        CDC_ThrowMsg(0, s_0814b4e0, s_0814acec, 3601, 1, 1);
        ret = 1;
    } else if (group == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814b524, s_0814acec, 3607, 1, 1);
        ret = 1;
    } else if (*group == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814b56c, s_0814acec, 3613, 1, 1);
        ret = 1;
    } else if (name == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814b5b4, s_0814acec, 3619, 1, 1);
        ret = 1;
    } else if (*name == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814b5f8, s_0814acec, 3625, 1, 1);
        ret = 1;
    } else if (file == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814b640, s_0814acec, 3631, 1, 1);
        ret = 1;
    } else if (rec->persDataConfigMgr == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814b688, s_0814acec, 3637, 1, 1);
        ret = 1;
    } else if (rec->persDataFile == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814b6e0, s_0814acec, 3643, 1, 1);
        ret = 1;
    } else if (*rec->persDataFile == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814b734, s_0814acec, 3649, 1, 1);
        ret = 1;
    } else {
        if (dynstring_reset(file) != 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_0814b78c, s_0814acec, 3658, 1, 1);
            ret = 7;
        } else {
            if (rec->memoFilePath == 0) {
                if (SS_GetMemoPath(rec->cdispatcher, s_0814b7cc, s_0814a520, &rec->memoFilePath) != 1) {
                    CDC_ThrowMsg(rec->cdispatcher, s_0814b7dc, s_0814acec, 3671, 1, 1);
                    ret = 7;
                }
            }
            if (ret == 0) {
                if (ConfigMgr_GetValueStringElem(rec->persDataConfigMgr, group, name, 0, &str, &len) != 0) {
                    CDC_ThrowMsg(rec->cdispatcher, s_0814b81c, s_0814acec, 3689, 1, 1);
                    ret = 7;
                } else if (sRecorder_FileNameCreate(rec, name, rec->memoFilePath, file) != 0) {
                    CDC_ThrowMsg(rec->cdispatcher, s_0814b868, s_0814acec, 3696, 1, 1);
                    ret = 7;
                } else if (dynstring_append(file, s_0814b8b0) != 0) {
                    CDC_ThrowMsg(rec->cdispatcher, s_0814b8b4, s_0814acec, 3703, 1, 1);
                    ret = 7;
                } else if (dynstring_nappend(file, str, len) != 0) {
                    CDC_ThrowMsg(rec->cdispatcher, s_0814b8f4, s_0814acec, 3711, 1, 1);
                    ret = 7;
                }
            }
        }
    }
    return ret;
}

int sRecorder_EncoderPrepare(struct sRecorder *rec)
{
    int ret = 0;
    char *rate = 0;

    if (rec == 0) {
        CDC_ThrowMsg(0, s_0814b938, s_0814acec, 4002, 1, 1);
        ret = 1;
    } else {
        rec->audio.samplesLeft = rec->audio.sampleRate * (rec->blockTime / 1000);
        if (rec->directWrite == 0) {
            rec->audio.bufferActive = 1;
            rec->audio.buffer = internStarRec_PAL_calloc(rec->audio.samplesLeft, 2);
            if (rec->audio.buffer == 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_0814b974, s_0814acec, 4029, 1, 1);
                ret = 2;
            }
        }
        if (ret == 0) {
            if (StarRec_IoFileInit(&rec->audio.file, rec->tmpMemoFile, 3, 2) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_0814b9a8, s_0814acec, 4045, 1, 1);
                ret = 7;
            } else if (itostr(rec->audio.sampleRate, &rate) != 1) {
                CDC_ThrowMsg(rec->cdispatcher, s_0814b9e4, s_0814acec, 4054, 1, 1);
                ret = 7;
            } else if (StarRec_EncoderMgr_SetParam(rec->encoderMgr, rec->encoderName, s_0814ba14, rate) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_0814ba28, s_0814acec, 4063, 1, 1);
                ret = 7;
            } else if (StarRec_EncoderMgr_Prepare(rec->encoderMgr, rec->encoderName, rec->audio.file,
                                                  sRecorder_CBEncoder, rec) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_0814ba6c, s_0814acec, 4076, 1, 1);
                ret = 7;
            } else {
                rec->encoderPrepared = 1;
                if (StarRec_EncoderMgr_WriteHeader(rec->encoderMgr, rec->encoderName) != 0) {
                    CDC_ThrowMsg(rec->cdispatcher, s_0814bab0, s_0814acec, 4093, 1, 1);
                    ret = 7;
                }
            }
        }
        if (rate != 0) {
            internStarRec_PAL_free(rate);
            rate = 0;
        }
        if (ret != 0) {
            if (rec->audio.buffer != 0) {
                internStarRec_PAL_free(rec->audio.buffer);
                rec->audio.buffer = 0;
            }
            if (rec->audio.file != 0)
                StarRec_IoFileClose(&rec->audio.file);
            if (rec->encoderPrepared == 1) {
                StarRec_EncoderMgr_Abort(rec->encoderMgr, rec->encoderName);
                rec->encoderPrepared = 0;
            }
        }
    }
    return ret;
}

int sRecorder_AmxMsgGetPitchFlags(struct sRecorder *rec, unsigned int type, void *msg, int *voicePresent, int *aboveBg)
{
    int ret = 0;
    char *voice = 0;
    char *above = 0;
    unsigned short len = 0;
    int value = 0;
    int result;

    if (rec == 0) {
        CDC_ThrowMsg(0, s_0814baf8, s_0814acec, 4312, 1, 1);
        ret = 1;
    } else if (msg == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814bb38, s_0814acec, 4318, 1, 1);
        ret = 1;
    } else if (voicePresent == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814bb74, s_0814acec, 4324, 1, 1);
        ret = 1;
    } else if (aboveBg == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814bb74, s_0814acec, 4330, 1, 1);
        ret = 1;
    } else {
        if (type == 1) {
            if (StarRec_Pdb_GetPartOfPDBlock(msg, 5, &voice, &len) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_0814bbb8, s_0814acec, 4345, 1, 1);
                ret = 7;
            } else if (*voice != 0 && *voice != 1) {
                CDC_ThrowMsg(rec->cdispatcher, s_0814bc14, s_0814acec, 4352, 1, 1);
                ret = 7;
            } else if (StarRec_Pdb_GetPartOfPDBlock(msg, 4, &above, &len) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_0814bc6c, s_0814acec, 4362, 1, 1);
                ret = 7;
            } else if (*above != 0 && *above != 1) {
                CDC_ThrowMsg(rec->cdispatcher, s_0814bcc4, s_0814acec, 4369, 1, 1);
                ret = 7;
            } else {
                *voicePresent = *voice;
                *aboveBg = *above;
            }
        } else {
            result = rec->amx->dynHeaderGetValue(rec->amx, msg, 2, 2, &value);
            if (result != 0) {
                if (result == 3)
                    ret = 3;
                else {
                    CDC_ThrowMsg(rec->cdispatcher, s_0814bd14, s_0814acec, 4401, 1, 1);
                    ret = 1;
                }
            } else {
                *voicePresent = value;
                if (rec->amx->dynHeaderGetValue(rec->amx, msg, 1, 2, &value) != 0) {
                    CDC_ThrowMsg(rec->cdispatcher, s_0814bd78, s_0814acec, 4420, 1, 1);
                    ret = 7;
                } else
                    *aboveBg = value;
            }
        }
    }
    return ret;
}

int sRecorder_AmxMsgGetAudioFormat(struct sRecorder *rec, void *msg)
{
    int ret = 0;

    if (rec == 0) {
        CDC_ThrowMsg(0, s_0814bdd4, s_0814acec, 4479, 1, 1);
        ret = 1;
    } else if (msg == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814be18, s_0814acec, 4485, 1, 1);
        ret = 1;
    } else if (rec->audio.muxType != 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814be54, s_0814acec, 4494, 1, 1);
        ret = 7;
    } else if (rec->audio.sampleRate != 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814be54, s_0814acec, 4500, 1, 1);
        ret = 7;
    } else if (rec->audio.numChannels != 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814be54, s_0814acec, 4506, 1, 1);
        ret = 7;
    } else if (rec->audio.frameSize != 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814be54, s_0814acec, 4512, 1, 1);
        ret = 7;
    } else {
        if (rec->amx->statHdrGetMuxType(rec->amx, msg, &rec->audio.muxType) != 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_0814be98, s_0814acec, 4525, 1, 1);
            ret = 7;
        } else if (rec->audio.muxType == 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_0814bed8, s_0814acec, 4531, 1, 1);
            ret = 7;
        } else if (rec->amx->statHdrGetSampleRate(rec->amx, msg, &rec->audio.sampleRate) != 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_0814bf2c, s_0814acec, 4544, 1, 1);
            ret = 7;
        } else if (rec->audio.sampleRate == 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_0814bf70, s_0814acec, 4550, 1, 1);
            ret = 7;
        } else if (rec->amx->statHdrGetNumChannels(rec->amx, msg, &rec->audio.numChannels) != 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_0814bfbc, s_0814acec, 4563, 1, 1);
            ret = 7;
        } else if (rec->audio.numChannels == 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_0814c000, s_0814acec, 4569, 1, 1);
            ret = 7;
        } else if (rec->audio.numChannels > 1 && rec->audio.muxType == 1) {
            CDC_ThrowMsg(rec->cdispatcher, s_0814c05c, s_0814acec, 4575, 1, 1);
            ret = 7;
        } else if (rec->amx->statHdrGetFrameSize(rec->amx, msg, &rec->audio.frameSize) != 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_0814bfbc, s_0814acec, 4588, 1, 1);
            ret = 7;
        } else if (rec->audio.frameSize == 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_0814c0b8, s_0814acec, 4596, 1, 1);
            ret = 7;
        }
        if (ret != 0) {
            rec->audio.muxType = 0;
            rec->audio.sampleRate = 0;
            rec->audio.numChannels = 0;
            rec->audio.frameSize = 0;
        }
    }
    return ret;
}
