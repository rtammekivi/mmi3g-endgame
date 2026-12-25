/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "recorder.h"

extern char s_0814acec[], s_0814c108[], s_0814c144[], s_0814c180[], s_0814c1bc[], s_0814c1fc[], s_0814c23c[],
    s_0814c278[], s_0814c2c0[], s_0814c300[], s_0814c344[];

int sRecorder_AmxMsgGetAudio(struct sRecorder *rec, unsigned int type, void *msg, unsigned int size, void **audio,
                             unsigned int *audioSize)
{
    int ret = 0;
    unsigned int header = 0;
    unsigned short pdbSize = 0;
    unsigned int channelSize = 0;

    if (rec == 0) {
        CDC_ThrowMsg(0, s_0814c108, s_0814acec, 4680, 1, 1);
        ret = 1;
    } else if (audio == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814c144, s_0814acec, 4686, 1, 1);
        ret = 1;
    } else if (*audio != 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814c180, s_0814acec, 4692, 1, 1);
        ret = 1;
    } else if (audioSize == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814c1bc, s_0814acec, 4698, 1, 1);
        ret = 1;
    } else if (*audioSize != 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814c1fc, s_0814acec, 4704, 1, 1);
        ret = 1;
    } else if (rec->audio.numChannels == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814c23c, s_0814acec, 4713, 1, 1);
        ret = 7;
    } else if (msg != 0 && size != 0) {
        if (rec->audio.numChannels < rec->channel) {
            CDC_ThrowMsg(rec->cdispatcher, s_0814c278, s_0814acec, 4726, 1, 1);
            ret = 1;
        } else {
            switch (type) {
            case 1:
                if (rec->audio.numChannels > 1) {
                    CDC_ThrowMsg(rec->cdispatcher, s_0814c2c0, s_0814acec, 4746, 1, 1);
                    ret = 7;
                } else if (StarRec_Pdb_GetPartOfPDBlock(msg, 1, audio, &pdbSize) != 0) {
                    CDC_ThrowMsg(rec->cdispatcher, s_0814c300, s_0814acec, 4758, 1, 1);
                    ret = 7;
                } else {
                    *audioSize = pdbSize * 2;
                }
                break;
            case 8:
                header = 16;
            default:
                if (size <= header) {
                    CDC_ThrowMsg(rec->cdispatcher, s_0814c344, s_0814acec, 4789, 1, 1);
                    ret = 1;
                } else {
                    size -= header;
                    if (size % rec->audio.numChannels != 0) {
                        CDC_ThrowMsg(rec->cdispatcher, s_0814c344, s_0814acec, 4795, 1, 1);
                        ret = 1;
                    } else {
                        channelSize = size;
                        channelSize /= rec->audio.numChannels;
                        *audio = (char *)msg + header + (rec->channel - 1) * channelSize;
                        *audioSize = channelSize;
                    }
                }
                break;
            }
        }
    }
    return ret;
}
