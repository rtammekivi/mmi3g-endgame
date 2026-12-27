/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

int SaopDevice_GetChannelIds(struct SaopDevice *dev, unsigned int **ids) __asm__("FUN_08092624");
int StarRec_CC_OutputData(void *out, short *samples, int *mark, int *done, int *count);
int SaopDevice_Stop(struct SaopDevice *dev) __asm__("FUN_08092938");
int SaopDevice_ReleaseBuffers(struct SaopDevice *dev) __asm__("FUN_080929e8");

extern const char s_08156954[];
extern const char s_08156964[];
extern const char d_08156974[];

static inline int SaopChain_ConvertOutput(struct SaopChain *chain, unsigned int channels, unsigned int frames,
                                          unsigned int *ids, short *samples, unsigned int *sizes, unsigned int *marks,
                                          int *allDone, int *hasData)
{
    int ret = 0;
    int ccRet = 0;
    int done = 0;
    int count = 0;
    int mark = 0;
    unsigned int i;

    if (chain == 0 || ids == 0 || samples == 0 || sizes == 0 || marks == 0 || allDone == 0 || hasData == 0) {
        ret = 1;
    } else {
        *allDone = 1;
        *hasData = 1;
        for (i = 0; i < channels; i++) {
            if (ids[i] != 0) {
                SaopDbgInfo_Trace(chain->dbg, 4, s_08156954, ids[i], 0, 0);
                if (chain->f32 == 1)
                    count = frames;
                else
                    ccRet = StarRec_CC_OutputData(chain->inputs[ids[i] - 1], samples, &mark, &done, &count);
                SaopDbgInfo_Trace(chain->dbg, 4, s_08156964, ids[i], count * 2, samples);
                if (ccRet != 0) {
                    *allDone = 0;
                    *hasData = 0;
                    ret = 7;
                } else if (done == 0) {
                    *allDone = 0;
                }
                if (count < 0 || mark < 0) {
                    ret = 7;
                } else {
                    sizes[i] = count;
                    marks[i] = mark;
                }
            }
            if (i < chain->channels)
                samples += frames;
        }
    }
    return ret;
}

static inline void SaopChain_HandleOutput(struct SaopChain *chain, struct SaopDevice *dev)
{
    unsigned int i = 0;
    int err = 0;
    const char *errStr = 0;
    unsigned int channels = 0;
    unsigned int frames = 0;
    unsigned int *ids = 0;
    short *samples = 0;
    unsigned int *sizes = 0;
    unsigned int *marks = 0;
    int allDone = 0;
    int hasData = 0;
    int release = 0;

    if (chain == 0)
        return;
    if (dev == 0)
        return;
    if (chain->started == 1
        && SaopDevice_GetFormat(dev, 0, &channels, 0, &frames, 0, 0, 0) == 0
        && SaopDevice_GetChannelIds(dev, &ids) == 0
        && SaopDevice_GetBuffers(dev, &samples, &sizes, &marks) == 0) {
        err = SaopChain_ConvertOutput(chain, channels, frames, ids, samples, sizes, marks, &allDone, &hasData);
        if (err != 0) {
            release = 1;
        } else {
            if (hasData == 1) {
                if (SaopDevice_WriteChunk(dev) != 0 && SaopDevice_SendChunk(dev) != 0)
                    release = 1;
            }
            if (allDone == 1 && chain->endPending == 0) {
                SaopDevice_Stop(dev);
                if (StarRec_CC_FinalErrorString(chain->cc, &errStr) == 0) {
                    SaopDbgInfo_Trace(chain->dbg, 2, d_08156974, 0, StarRec_PAL_strlen(errStr), errStr);
                }
            }
        }
        if (release == 1) {
            for (i = 0; i < channels; i++)
                PaCo_ReleaseSamplesForChannel(chain->paco, marks[i], ids[i], 0);
            SaopDevice_ReleaseBuffers(dev);
        }
    }
}

void SaopChain_OutputCallBack(struct SaopDevice *dev, struct SaopChain *chain)
{
    if (dev == 0 || chain == 0)
        return;
    SaopChain_HandleOutput(chain, dev);
}
