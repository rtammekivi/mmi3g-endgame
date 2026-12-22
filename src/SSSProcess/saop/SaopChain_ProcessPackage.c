/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

int StarRec_CC_OutputProcessing(void *cc, const void *samples, const void *info, int *count, int last);
int *PaCo_GetStoreArray(void *paco);
int PaCo_StoreSamplePackage(void *paco, const void *data, int flags);
int PaCo_StoreInfoPackage(void *paco, const void *data);

extern char s_08156978[], s_081569d0[], s_08156a24[], s_08156a34[];

static inline int SaopChain_ConvertInput(struct SaopChain *chain, const char *info, const char *samples,
                                         unsigned int size, int *store, int *total)
{
    int ret = 0;
    int count = 0;
    unsigned int i = 0;
    unsigned int bytes = size / chain->channels;

    for (i = 0; i < chain->channels; i++) {
        if (chain->inputs[i] != 0) {
            SaopDbgInfo_Trace(chain->dbg, 3, s_08156a24, i + 1, bytes, samples);
            if (StarRec_CC_OutputProcessing(chain->inputs[i], samples, info, &count, 0) != 0)
                ret = 7;
            SaopDbgInfo_Trace(chain->dbg, 3, s_08156a34, i + 1, 0, 0);
            if (count < 0)
                ret = 7;
            else {
                store[i] = count;
                *total += count;
                count = 0;
            }
        }
        if (i < chain->channels)
            samples += bytes;
    }
    return ret;
}

int SaopChain_ProcessPackage(struct SaopChain *chain, unsigned int type, char *data, unsigned int size)
{
    int ret = 0;
    int count = 0;
    char *info = 0;
    char *samples = 0;
    int total = 0;
    int *store;
    unsigned int i;

    if (chain == 0)
        ret = 3;
    else if (chain->deviceCnt == 0 || chain->devices == 0 || chain->mutex == 0 || StarRec_PAL_MutexWait(chain->mutex) != 0)
        ret = 7;
    else {
        switch (type) {
        case 8:
            chain->f32 = 0;
            if (chain->f20 != 0) {
                chain->endPending = 1;
                chain->f20 = 0;
                ret = SaopChain_CallEndCbs(chain);
            }
            if (data == 0 || size == 0) {
                ret = 1;
                CDispatcher_SendError2Router(chain->cdispatcher, s_08156978);
            } else {
                info = data;
                samples = data + 16;
                size -= 16;
            }
        case 0:
            if (type == 0)
                samples = data;
            if (samples == 0 || size == 0) {
                ret = 1;
                CDispatcher_SendError2Router(chain->cdispatcher, s_081569d0);
            } else {
                store = PaCo_GetStoreArray(chain->paco);
                if (store == 0)
                    ret = 7;
                else {
                    if (SaopChain_ConvertInput(chain, info, samples, size, store, &total) != 0)
                        ret = 7;
                    if (total == 0 || PaCo_StoreSamplePackage(chain->paco, data, 0) != 0)
                        ret = 7;
                    else if (chain->f20 != 0) {
                        chain->f20--;
                        if (chain->f20 == 0)
                            ret = SaopChain_CallEndCbs(chain);
                    }
                }
            }
            break;
        case 3:
            if (StarRec_CC_Reset(chain->cc) != 0)
                ret = 7;
            if (PaCo_Reset(chain->paco, 0) != 0)
                ret = 7;
            chain->f20 = chain->f16 + 1;
            chain->started = 1;
            for (i = 0; i < chain->deviceCnt; i++) {
                if (SaopDevice_Start(chain->devices[i]) != 0)
                    ret = 4;
            }
            if (PaCo_StoreInfoPackage(chain->paco, data) != 0)
                ret = 7;
            break;
        case 4:
            chain->f32 = 0;
            if (SaopChain_Abort(chain) != 0)
                ret = 7;
            if (data != 0) {
                if (PaCo_StoreInfoPackage(chain->paco, data) != 0)
                    ret = 7;
            }
            break;
        case 5:
            for (i = 0; i < chain->channels; i++) {
                if (chain->inputs[i] != 0) {
                    SaopDbgInfo_Trace(chain->dbg, 3, s_08156a24, i + 1, 0, 0);
                    if (StarRec_CC_OutputProcessing(chain->inputs[i], 0, 0, &count, 1) != 0)
                        ret = 7;
                    SaopDbgInfo_Trace(chain->dbg, 3, s_08156a34, i + 1, 0, 0);
                }
            }
            if (chain->f20 != 0) {
                chain->f20 = 0;
                ret = SaopChain_CallEndCbs(chain);
            }
            if (ret == 0 || ret == 4) {
                if (PaCo_StoreInfoPackage(chain->paco, data) != 0)
                    ret = 7;
            }
            break;
        case 9:
            chain->f32 = 1;
            break;
        case 10:
            chain->f32 = 0;
            break;
        }
        if (StarRec_PAL_MutexSignal(chain->mutex) != 0)
            ret = 4;
    }
    return ret;
}
