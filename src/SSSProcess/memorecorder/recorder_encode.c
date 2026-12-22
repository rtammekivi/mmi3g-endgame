/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "recorder.h"

extern char s_0814acec[], s_0814d14c[], s_0814d188[], s_0814d1c4[], s_0814d200[], s_0814d23c[], s_0814d278[],
    s_0814d2b8[], s_0814d2f0[], s_0814d324[], s_0814d35c[], s_0814d390[], s_0814d3cc[], s_0814d40c[], s_0814d44c[],
    s_0814d460[], s_0814d49c[], s_0814d4bc[], s_0814d4dc[], s_0814d4fc[], s_0814d540[], s_0814d5a4[], s_0814d5c4[];

static inline int sRecorder_EncoderSetSrc(struct sRecorder *rec, void **msg, unsigned int size, unsigned int type,
                                          void **src, unsigned int *srcSize)
{
    int ret = 0;
    void *audio = 0;
    void *ptr = 0;
    void *buffer = 0;
    char *dest = 0;
    unsigned int num = 0;
    unsigned int offset;
    unsigned int total = 0;
    unsigned int audioSize = 0;
    unsigned int left;
    int header;
    void **pos;

    if (rec == 0) {
        CDC_ThrowMsg(0, "sRecorder_EncoderSetSrc(): invalid parameter \"pRecorder\".", s_0814acec, 4894, 1, 1);
        ret = 1;
    } else if (msg == 0) {
        CDC_ThrowMsg(rec->cdispatcher, "sRecorder_EncoderSetSrc(): invalid parameter \"ppAmxMsg\".", s_0814acec, 4900,
                     1, 1);
        ret = 1;
    } else if (*msg == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814d1c4, s_0814acec, 4906, 1, 1);
        ret = 1;
    } else if (size == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814d200, s_0814acec, 4912, 1, 1);
        ret = 1;
    } else if (src == 0) {
        CDC_ThrowMsg(rec->cdispatcher, "sRecorder_EncoderSetSrc(): invalid parameter \"ppSrcIoHandle\".", s_0814acec,
                     4918, 1, 1);
        ret = 1;
    } else if (*src != 0) {
        CDC_ThrowMsg(rec->cdispatcher, "sRecorder_EncoderSetSrc(): invalid parameter \"(*ppSrcIoHandle)\".",
                     s_0814acec, 4924, 1, 1);
        ret = 1;
    } else if (srcSize == 0) {
        CDC_ThrowMsg(rec->cdispatcher, "sRecorder_EncoderSetSrc(): invalid parameter \"puSrcBSize\".", s_0814acec,
                     4930, 1, 1);
        ret = 1;
    } else if (*srcSize != 0) {
        CDC_ThrowMsg(rec->cdispatcher, "sRecorder_EncoderSetSrc(): invalid parameter \"(*puSrcBSize)\".", s_0814acec,
                     4936, 1, 1);
        ret = 1;
    } else {
        offset = rec->audio.samplesDone * 2;
        left = rec->audio.samplesLeft * 2;
        if (rec->seg != 0) {
            if (rec->directWrite == 1) {
                pos = rec->seg->readPos;
                while (pos != rec->seg->writePos && num != left) {
                    num += rec->segBlockSize;
                    if (left < num)
                        num = left;
                    pos = seg_RingNext(pos, rec->seg, 1);
                }
                if (num != 0) {
                    if (rec->amx->requestCtrlMsgBuffer(rec->amx, 0, &buffer, num) != 0) {
                        CDC_ThrowMsg(rec->cdispatcher, s_0814d23c, s_0814acec, 4997, 1, 1);
                        ret = 7;
                    } else
                        dest = buffer;
                }
            } else
                dest = (char *)rec->audio.buffer + offset;
            if (ret == 0 && dest != 0) {
                while (rec->seg->readPos != rec->seg->writePos && left != 0) {
                    num = rec->segBlockSize;
                    if (left < num)
                        num = left;
                    StarRec_PAL_memcpy(dest + total, *rec->seg->readPos, num);
                    total += num;
                    offset += num;
                    left -= num;
                    rec->seg->readPos = seg_RingNext(rec->seg->readPos, rec->seg, 1);
                }
            }
        } else if (rec->directWrite == 1) {
            ret = sRecorder_AmxMsgGetAudio(rec, type, *msg, size, &audio, &audioSize);
            if (ret != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_0814d278, s_0814acec, 5095, 1, 1);
            } else {
                if (left < audioSize)
                    audioSize = left;
                if (audioSize != 0) {
                    header = (char *)audio - (char *)*msg;
                    if (StarRec_IoMemInit(src, *msg, header + audioSize, header + audioSize, 0, 2) != 0) {
                        CDC_ThrowMsg(rec->cdispatcher, s_0814d2b8, s_0814acec, 5125, 1, 1);
                        ret = 7;
                    } else if (StarRec_IoSeek(*src, header, 0) != 0) {
                        CDC_ThrowMsg(rec->cdispatcher, s_0814d2f0, s_0814acec, 5132, 1, 1);
                        ret = 7;
                    } else if (StarRec_IoPtrGet(*src, &ptr) != 0) {
                        CDC_ThrowMsg(rec->cdispatcher, s_0814d324, s_0814acec, 5139, 1, 1);
                        ret = 7;
                    } else if (ptr != audio) {
                        CDC_ThrowMsg(rec->cdispatcher, s_0814d35c, s_0814acec, 5146, 1, 1);
                        ret = 7;
                    } else {
                        rec->audio.samplesDone += audioSize / 2;
                        rec->audio.samplesLeft -= audioSize / 2;
                        *srcSize = audioSize;
                        *msg = 0;
                    }
                }
            }
        } else {
            ret = sRecorder_AmxMsgGetAudio(rec, type, *msg, size, &audio, &num);
            if (ret != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_0814d390, s_0814acec, 5181, 1, 1);
            } else {
                if (left < num)
                    num = left;
                StarRec_PAL_memcpy((short *)rec->audio.buffer + offset / 2, audio, num);
                total = num;
                offset += num;
                left -= num;
                dest = (char *)((short *)rec->audio.buffer + rec->audio.samplesDone);
            }
        }
        if (ret == 0 && total != 0) {
            if (StarRec_IoMemInit(src, dest, total, total, 0, 2) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_0814d2b8, s_0814acec, 5219, 1, 1);
                ret = 7;
            } else {
                rec->audio.samplesLeft = left / 2;
                rec->audio.samplesDone = offset / 2;
                *srcSize = total;
            }
        }
        if (ret != 0) {
            if (*src != 0)
                StarRec_IoMemClose(src);
            if (buffer != 0)
                rec->amx->releaseMsgBuffer(rec->amx, buffer);
        }
    }
    return ret;
}

int sRecorder_EncoderEncode(struct sRecorder *rec, void **msg, unsigned int size, unsigned int type)
{
    int ret = 0;
    void *src = 0;
    unsigned int srcSize = 0;
    unsigned int time;
    unsigned int timeAll;
    unsigned int num;
    unsigned int i;

    if (rec == 0) {
        CDC_ThrowMsg(0, s_0814d14c, s_0814acec, 5433, 1, 1);
        ret = 1;
    } else if (msg == 0) {
        CDC_ThrowMsg(0, s_0814d188, s_0814acec, 5439, 1, 1);
        ret = 1;
    } else {
        if (*msg != 0 && size != 0) {
            ret = sRecorder_EncoderSetSrc(rec, msg, size, type, &src, &srcSize);
            if (ret != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_0814d3cc, s_0814acec, 5455, 1, 1);
            }
            if (ret == 0 && src != 0 && srcSize != 0) {
                if (StarRec_EncoderMgr_Encode(rec->encoderMgr, rec->encoderName, src) != 0) {
                    CDC_ThrowMsg(rec->cdispatcher, s_0814d40c, s_0814acec, 5467, 1, 1);
                    ret = 7;
                } else {
                    time = rec->audio.samplesDone * 1000 / rec->audio.sampleRate;
                    timeAll = rec->timeMemos + time;
                    if (rec->fillLevelStep != 0) {
                        rec->fillLevel += srcSize * 500 / rec->audio.sampleRate;
                        if (rec->fillLevel >= rec->fillLevelStep) {
                            num = rec->fillLevel / rec->fillLevelStep;
                            for (i = 0; i < num && ret == 0; i++) {
                                ret = sRecorder_GCFSendEvent(rec, s_0814d44c);
                                if (ret != 0) {
                                    CDC_ThrowMsg(rec->cdispatcher, s_0814d460, s_0814acec, 5502, 1, 1);
                                }
                            }
                            if (ret == 0)
                                rec->fillLevel -= num * rec->fillLevelStep;
                        }
                    }
                    if (ret == 0 && rec->warnTimeMemo != 0 && rec->warnTimeMemoSent == 0 && time >= rec->warnTimeMemo) {
                        ret = sRecorder_GCFSendEvent(rec, s_0814d49c);
                        if (ret != 0) {
                            CDC_ThrowMsg(rec->cdispatcher, s_0814d460, s_0814acec, 5528, 1, 1);
                        } else
                            rec->warnTimeMemoSent = 1;
                    }
                    if (ret == 0 && rec->warnTimeMemos != 0 && rec->warnTimeMemosSent == 0 && timeAll >= rec->warnTimeMemos) {
                        ret = sRecorder_GCFSendEvent(rec, s_0814d4bc);
                        if (ret != 0) {
                            CDC_ThrowMsg(rec->cdispatcher, s_0814d460, s_0814acec, 5548, 1, 1);
                        } else
                            rec->warnTimeMemoSent = 1;
                    }
                    if (ret == 0 && rec->audio.samplesLeft == 0) {
                        ret = sRecorder_GCFSendEvent(rec, s_0814d4dc);
                        if (ret != 0) {
                            CDC_ThrowMsg(rec->cdispatcher, s_0814d460, s_0814acec, 5568, 1, 1);
                        } else {
                            ret = sRecorder_StateSetAndTrigger(rec, 4);
                            if (ret != 0) {
                                CDC_ThrowMsg(rec->cdispatcher, s_0814d4fc, s_0814acec, 5578, 1, 1);
                            }
                            CDC_ThrowMsg(rec->cdispatcher, s_0814d540, s_0814acec, 5581, 0, 0);
                        }
                    }
                    if (ret == 0 && timeAll >= rec->maxTimeMemos) {
                        ret = sRecorder_GCFSendEvent(rec, s_0814d5a4);
                        if (ret != 0) {
                            CDC_ThrowMsg(rec->cdispatcher, s_0814d460, s_0814acec, 5593, 1, 1);
                        } else {
                            ret = sRecorder_StateSetAndTrigger(rec, 4);
                            if (ret != 0) {
                                CDC_ThrowMsg(rec->cdispatcher, s_0814d4fc, s_0814acec, 5603, 1, 1);
                            }
                            CDC_ThrowMsg(rec->cdispatcher, s_0814d5c4, s_0814acec, 5606, 0, 0);
                        }
                    }
                }
            }
        }
        if (ret != 0) {
            if (src != 0)
                StarRec_IoMemClose(&src);
        }
    }
    return ret;
}
