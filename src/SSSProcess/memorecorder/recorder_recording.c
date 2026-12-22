/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "recorder.h"

extern char s_0814acec[], s_0814b4a0[], s_0814d630[], s_0814d66c[], s_0814d6b0[], s_0814d6f8[], s_0814d738[],
    s_0814d77c[], s_0814d788[], s_0814d7c8[], s_0814d810[], s_0814d84c[], s_0814d884[], s_0814d8c0[], s_0814d8d4[],
    s_0814d91c[], s_0814d954[], s_0814d994[], s_0814d9c8[], s_0814da00[], s_0814da40[], s_0814da7c[], s_0814dab4[],
    s_0814db14[], s_0814db44[], s_0814db84[], s_0814dbc0[], s_0814dbc8[], s_0814dbd4[], s_0814dc10[], s_0814dc1c[],
    s_0814dc68[], s_0814dc74[], s_0814dc80[], s_0814dcc8[], s_0814dd04[], s_0814dd4c[], s_0814dd94[], s_0814ddd0[],
    s_0814de0c[], s_0814de48[], s_0814de84[], s_0814decc[], s_0814df0c[], s_0814df40[], s_0814df80[], s_0814dfbc[],
    s_0814dffc[], s_0814e010[], s_0814e050[], s_0814e090[], s_0814e0d0[], s_0814e114[], s_0814e128[], s_0814e16c[],
    s_0814e17c[];

int sRecorder_GCFSendResponse(struct sRecorder *rec, struct GCFStruct **resp, const char *error)
{
    int ret = 0;

    if (rec == 0) {
        CDC_ThrowMsg(0, s_0814d630, s_0814acec, 7995, 1, 1);
        ret = 1;
    } else if (resp == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814d66c, s_0814acec, 8001, 1, 1);
        ret = 1;
    } else if (*resp == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814d6b0, s_0814acec, 8007, 1, 1);
        ret = 1;
    } else if (error == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814d6f8, s_0814acec, 8013, 1, 1);
        ret = 1;
    } else if (*error == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814d738, s_0814acec, 8019, 1, 1);
        ret = 1;
    } else {
        if (GCFStruct_AppendIdentFV(*resp, s_0814d77c, error) != 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_0814d788, s_0814acec, 8028, 1, 1);
            ret = 7;
        } else if (CDispatcher_SendGCFStruct2Router(rec->cdispatcher, *resp) != 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_0814d7c8, s_0814acec, 8039, 1, 1);
            ret = 7;
        } else
            *resp = 0;
    }
    return ret;
}

int sRecorder_RecordingReset(struct sRecorder *rec)
{
    int ret = 0;

    if (rec == 0) {
        CDC_ThrowMsg(0, s_0814d810, s_0814acec, 9479, 1, 1);
        ret = 1;
    } else {
        rec->state = 0;
        rec->stateSaved = 0;
        if (rec->inputChName != 0) {
            internStarRec_PAL_free(rec->inputChName);
            rec->inputChName = 0;
        }
        rec->inputCtrl = 0;
        rec->channel = 0;
        if (rec->eventAddr != 0) {
            internStarRec_PAL_free(rec->eventAddr);
            rec->eventAddr = 0;
        }
        if (rec->memoGroup != 0) {
            internStarRec_PAL_free(rec->memoGroup);
            rec->memoGroup = 0;
        }
        if (rec->memoName != 0) {
            internStarRec_PAL_free(rec->memoName);
            rec->memoName = 0;
        }
        if (rec->memoFilePath != 0) {
            internStarRec_PAL_free(rec->memoFilePath);
            rec->memoFilePath = 0;
        }
        if (rec->memoFileName != 0) {
            internStarRec_PAL_free(rec->memoFileName);
            rec->memoFileName = 0;
        }
        if (rec->memoFile != 0) {
            internStarRec_PAL_free(rec->memoFile);
            rec->memoFile = 0;
        }
        if (rec->audio.buffer != 0) {
            internStarRec_PAL_free(rec->audio.buffer);
            rec->audio.buffer = 0;
        }
        rec->modeSwitched = 0;
        rec->startedSent = 0;
        rec->prepared = 0;
        rec->segActive = 0;
        rec->voiceDetected = 0;
        rec->audio.muxType = 0;
        rec->audio.numChannels = 0;
        rec->audio.frameSize = 0;
        rec->audio.sampleRate = 0;
        rec->audio.bufferActive = 0;
        rec->audio.samplesDone = 0;
        rec->audio.samplesLeft = 0;
        if (rec->audio.file != 0)
            StarRec_IoFileClose(&rec->audio.file);
        rec->fillLevel = 0;
        rec->timeMemos = 0;
        rec->f236 = 0;
        rec->encoderPrepared = 0;
        rec->matrixNodeSet = 0;
        rec->warnTimeMemoSent = 0;
        rec->warnTimeMemosSent = 0;
        if (rec->tmpMemoFile != 0) {
            ret = sRecorder_FileCheck(rec, 0, rec->tmpMemoFile);
            switch (ret) {
            case 0:
                if (StarRec_PAL_remove(rec->tmpMemoFile) != 0) {
                    CDC_ThrowMsg(rec->cdispatcher, s_0814d84c, s_0814acec, 9623, 1, 1);
                    ret = 7;
                }
                break;
            case 3:
                ret = 0;
                break;
            default:
                CDC_ThrowMsg(rec->cdispatcher, s_0814d884, s_0814acec, 9635, 1, 1);
                break;
            }
            internStarRec_PAL_free(rec->tmpMemoFile);
            rec->tmpMemoFile = 0;
        }
        if (ret == 0 && rec->response != 0) {
            ret = sRecorder_GCFSendResponse(rec, &rec->response, s_0814d8c0);
            if (ret != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_0814d8d4, s_0814acec, 9653, 1, 1);
            }
        }
    }
    return ret;
}

int sRecorder_SegProcess(struct sRecorder *rec, unsigned int type, void *msg, unsigned int size)
{
    int ret = 0;
    int result[4] = {0};
    void *audio = 0;
    unsigned int audioSize = 0;
    int voicePresent = 0;
    int aboveBg = 0;

    if (rec == 0) {
        CDC_ThrowMsg(0, s_0814d91c, s_0814acec, 9015, 1, 1);
        ret = 1;
    } else if (rec->seg == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814d954, s_0814acec, 9021, 1, 1);
        ret = 1;
    } else if (msg == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814d994, s_0814acec, 9027, 1, 1);
        ret = 1;
    } else if (size == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814d9c8, s_0814acec, 9033, 1, 1);
        ret = 1;
    } else {
        ret = sRecorder_AmxMsgGetPitchFlags(rec, type, msg, &voicePresent, &aboveBg);
        if (ret != 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_0814da00, s_0814acec, 9046, 1, 1);
        } else {
            ret = sRecorder_AmxMsgGetAudio(rec, type, msg, size, &audio, &audioSize);
            if (ret != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_0814da40, s_0814acec, 9058, 1, 1);
            } else if (audio == 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_0814da7c, s_0814acec, 9066, 1, 1);
                ret = 7;
            } else if (audioSize == 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_0814da7c, s_0814acec, 9072, 1, 1);
                ret = 7;
            } else if (audioSize != rec->segBlockSize) {
                CDC_ThrowMsg(rec->cdispatcher, s_0814dab4, s_0814acec, 9078, 1, 1);
                ret = 7;
            } else {
                if (rec->recMode == 3 && rec->voiceDetected == 0) {
                    if (voicePresent == 0) {
                        rec->seg->voicePresent = 1;
                        rec->seg->aboveBg = 1;
                    } else
                        rec->voiceDetected = 1;
                } else if (rec->recMode == 2 && rec->seg->speechState != 0) {
                    rec->seg->voicePresent = 1;
                    rec->seg->aboveBg = 1;
                } else {
                    rec->seg->voicePresent = voicePresent;
                    rec->seg->aboveBg = aboveBg;
                }
                if (seg_GrobFein(rec->seg, result, audio) != 0) {
                    CDC_ThrowMsg(rec->cdispatcher, s_0814db14, s_0814acec, 9144, 1, 1);
                    ret = 7;
                } else
                    seg_ItemEvaluate(&rec->seg->items[rec->seg->item], rec->seg);
            }
        }
    }
    return ret;
}

static inline int sRecorder_ConfigGetRecording(struct sRecorder *rec)
{
    int ret = 0;
    char **prefix = 0;

    if (dynstring_init(&prefix) != 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814db84, s_0814acec, 1513, 1, 1);
        ret = 7;
    } else {
        if (rec->configSet != 0) {
            if (dynstring_append(prefix, s_0814dbc0, s_0814dbc8, rec->configSet) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_0814dbd4, s_0814acec, 1526, 1, 1);
                ret = 7;
            }
        } else {
            if (dynstring_append(prefix, s_0814b4a0, s_0814dbc8) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_0814dbd4, s_0814acec, 1544, 1, 1);
                ret = 7;
            }
        }
        if (ret == 0) {
            if (ConfigMgr_GetValueIntegerElemDef(rec->configMgr, *prefix, s_0814dc10, 0, 0, 1, 1,
                                                 &rec->inputCtrl) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_0814dc1c, s_0814acec, 1563, 1, 1);
                ret = 7;
            } else if (ConfigMgr_GetValueIntegerElemDef(rec->configMgr, *prefix, s_0814dc68, 0, 1, 16, 1,
                                                        &rec->channel) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_0814dc1c, s_0814acec, 1579, 1, 1);
                ret = 7;
            } else {
                ret = sRecorder_ConfigGetStrValue(rec, rec->configMgr, *prefix, s_0814dc74, &rec->inputChName);
                if (ret != 0 && ret != 3) {
                    CDC_ThrowMsg(rec->cdispatcher, s_0814dc80, s_0814acec, 1596, 1, 1);
                } else
                    ret = 0;
            }
        }
        if (dynstring_deInit(&prefix) != 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_0814dcc8, s_0814acec, 1612, 1, 1);
            ret = 7;
        }
        if (ret != 0) {
            if (rec->inputChName != 0) {
                internStarRec_PAL_free(rec->inputChName);
                rec->inputChName = 0;
            }
        }
    }
    return ret;
}

int sRecorder_RecordingPrepare(struct sRecorder *rec)
{
    int ret = 0;

    if (rec == 0) {
        CDC_ThrowMsg(0, s_0814db44, s_0814acec, 9703, 1, 1);
        ret = 1;
    } else {
        ret = sRecorder_ConfigGetRecording(rec);
        if (ret != 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_0814dd04, s_0814acec, 9716, 1, 1);
        } else {
            if (rec->inputChName != 0) {
                if (AmxSvcComp_SetMatrixNodeByName(rec->matrix, rec->inputChName, s_0814dbc8, 0) != 0) {
                    CDC_ThrowMsg(rec->cdispatcher, s_0814dd4c, s_0814acec, 9731, 1, 1);
                    ret = 7;
                } else
                    rec->matrixNodeSet = 1;
            }
            if (ret == 0 && rec->inputCtrl == 1) {
                if (rec->amx->sendInputCtrlMsg(rec->amx, 0, 0) != 0) {
                    CDC_ThrowMsg(rec->cdispatcher, s_0814dd94, s_0814acec, 9750, 1, 1);
                    ret = 7;
                }
            }
            if (ret == 0 && rec->segActive == 1) {
                if (rec->amx->sendInputCtrlMsg(rec->amx, 3, 0) != 0) {
                    CDC_ThrowMsg(rec->cdispatcher, s_0814dd94, s_0814acec, 9764, 1, 1);
                    ret = 7;
                }
            }
            if (ret == 0)
                rec->prepared = 1;
        }
    }
    return ret;
}

int sRecorder_RecordingAbort(struct sRecorder *rec)
{
    int ret = 0;
    int wait = 0;
    int result;

    if (rec == 0) {
        CDC_ThrowMsg(0, s_0814ddd0, s_0814acec, 9205, 1, 1);
        ret = 1;
    } else {
        if (StarRec_PAL_MutexWait(rec->mutex) != 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_0814de0c, s_0814acec, 9214, 1, 1);
            ret = 7;
        } else {
            if (rec->state != 6)
                rec->state = 6;
            if (rec->inputCtrl == 1) {
                result = rec->amx->sendInputCtrlMsg(rec->amx, 2, 0);
                if (result != 0 && result != 3) {
                    CDC_ThrowMsg(rec->cdispatcher, s_0814de48, s_0814acec, 9245, 1, 1);
                    ret = 7;
                }
            }
            if (ret == 0) {
                result = rec->amx->sendInputCtrlMsg(rec->amx, 4, 0);
                if (result != 0 && result != 3) {
                    CDC_ThrowMsg(rec->cdispatcher, s_0814de48, s_0814acec, 9267, 1, 1);
                    ret = 7;
                }
            }
            if (ret == 0 && rec->inputChName != 0 && rec->matrixNodeSet == 1) {
                if (AmxSvcComp_SetMatrixNodeByName(rec->matrix, rec->inputChName, s_0814dbc8, 1) != 0) {
                    CDC_ThrowMsg(rec->cdispatcher, s_0814de84, s_0814acec, 9282, 1, 1);
                    ret = 7;
                }
            }
            if (ret == 0 && rec->encoderPrepared == 1) {
                if (StarRec_EncoderMgr_Abort(rec->encoderMgr, rec->encoderName) != 0) {
                    CDC_ThrowMsg(rec->cdispatcher, s_0814decc, s_0814acec, 9295, 1, 1);
                    ret = 7;
                } else
                    wait = 1;
            }
            if (ret == 0 && rec->seg != 0) {
                if (seg_DeInit(&rec->seg) != 0) {
                    CDC_ThrowMsg(rec->cdispatcher, s_0814df0c, s_0814acec, 9314, 1, 1);
                    ret = 7;
                }
            }
            if (StarRec_PAL_MutexSignal(rec->mutex) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_0814df40, s_0814acec, 9324, 1, 1);
                ret = 7;
            }
            if (ret == 0 && wait != 0) {
                if (StarRec_PAL_SemaWait(rec->semaEncoder) != 0) {
                    CDC_ThrowMsg(rec->cdispatcher, s_0814df80, s_0814acec, 9336, 1, 1);
                    ret = 7;
                }
            }
            if (ret == 0 && rec->memoMemHandle != 0) {
                if (StarRec_PAL_SemaWait(rec->semaCallback) != 0) {
                    CDC_ThrowMsg(rec->cdispatcher, s_0814df80, s_0814acec, 9349, 1, 1);
                    ret = 7;
                } else if (StarRec_PAL_SemaSignal(rec->semaCallback) != 0) {
                    CDC_ThrowMsg(rec->cdispatcher, s_0814df80, s_0814acec, 9358, 1, 1);
                    ret = 7;
                }
            }
            if (ret == 0) {
                if (StarRec_PAL_MutexWait(rec->mutex) != 0) {
                    CDC_ThrowMsg(rec->cdispatcher, s_0814de0c, s_0814acec, 9371, 1, 1);
                    ret = 7;
                } else {
                    if (rec->response != 0) {
                        ret = sRecorder_GCFSendResponse(rec, &rec->response, s_0814d8c0);
                        if (ret != 0) {
                            CDC_ThrowMsg(rec->cdispatcher, s_0814dfbc, s_0814acec, 9386, 1, 1);
                        }
                    }
                    if (ret == 0) {
                        if (sRecorder_GCFSendEvent(rec, s_0814dffc) != 0) {
                            CDC_ThrowMsg(rec->cdispatcher, s_0814e010, s_0814acec, 9399, 1, 1);
                        }
                        ret = sRecorder_RecordingReset(rec);
                        if (ret != 0) {
                            CDC_ThrowMsg(rec->cdispatcher, s_0814e050, s_0814acec, 9409, 1, 1);
                        } else if (StarRec_PAL_SemaSignal(rec->semaIdle) != 0) {
                            CDC_ThrowMsg(rec->cdispatcher, s_0814e090, s_0814acec, 9419, 1, 1);
                            ret = 7;
                        }
                    }
                    if (StarRec_PAL_MutexSignal(rec->mutex) != 0) {
                        CDC_ThrowMsg(rec->cdispatcher, s_0814df40, s_0814acec, 9430, 1, 1);
                        ret = 7;
                    }
                }
            }
        }
    }
    return ret;
}

int sRecorder_RecordingTryToFinish(struct sRecorder *rec)
{
    int ret = 0;

    if (rec == 0) {
        CDC_ThrowMsg(0, s_0814e0d0, s_0814acec, 10023, 1, 1);
        ret = 1;
    } else if (rec->audio.bufferActive == 0 && rec->memoMemHandle == 0) {
        ret = sRecorder_GCFSendEvent(rec, s_0814e114);
        if (ret != 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_0814e128, s_0814acec, 10043, 1, 1);
        } else {
            if (rec->response != 0) {
                ret = sRecorder_GCFSendResponse(rec, &rec->response, s_0814e16c);
                if (ret != 0) {
                    CDC_ThrowMsg(rec->cdispatcher, s_0814d8d4, s_0814acec, 10057, 1, 1);
                }
            }
            if (ret == 0) {
                ret = sRecorder_RecordingReset(rec);
                if (ret != 0) {
                    CDC_ThrowMsg(rec->cdispatcher, s_0814e17c, s_0814acec, 10070, 1, 1);
                }
            }
        }
    }
    return ret;
}
