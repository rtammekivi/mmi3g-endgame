/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

int StarRec_DecoderMgr_Init(void **mgr) __asm__("FUN_0809e694");
int StarRec_DecoderMgr_Add(void *mgr, const char *code, void *fn, void *arg) __asm__("FUN_0809e714");
int StarRec_DecoderMgr_SetParam(void *mgr, const char *code, const char *key, const char *val) __asm__("FUN_0809e9a0");
int Svox_AddDecoder(struct Svox *svox, const char *code, void *cb, struct Stts *stts) __asm__("FUN_080e30f4");
int STTS_PlayFile() __asm__("FUN_080e322c");
int itostr(int value, char **str);
extern char s_08164b34[];

static inline int addDecoder(struct Stts *stts, const char *code)
{
    if (stts == 0 || code == 0)
        return 1;
    if (stts->type != STTS_TYPE_SVOX)
        return 2;
    return Svox_AddDecoder(stts->svox, code, STTS_PlayFile, stts);
}

int STTS_InitDecoders(struct Stts *stts) __asm__("FUN_080dcd74");

int STTS_InitDecoders(struct Stts *stts)
{
    int ret = 0;
    unsigned int i = 0;
    unsigned int count = 0;
    void *fn = 0;
    void *arg = 0;
    const char *code = 0;
    char *rateStr = 0;

    if (stts == 0) {
        ret = 1;
    } else if ((ret = SttsConfig_GetNumDecoders(stts->queue, (int *)&count)) != 0) {
        ret = 1;
    } else if ((ret = SttsConfig_GetDecoderBlockSize(stts->queue, &stts->f1112[3])) != 0) {
        ret = 1;
    } else if (count != 0) {
        if (StarRec_DecoderMgr_Init((void **)&stts->f1112[1]) != 0) {
            ret = 1;
        } else if (itostr(stts->f0[4], &rateStr) != 0) {
            for (; i < count && ret == 0; i++) {
                ret = SttsConfig_GetDecoder(stts->queue, i, (struct DynString *)stts->f1112[0], (int *)&fn, (int *)&arg,
                                            &code);
                if (ret == 0) {
                    ret = addDecoder(stts, code);
                    if (ret == 0) {
                        if (StarRec_DecoderMgr_Add((void *)stts->f1112[1], code, fn, arg) != 0)
                            ret = 1;
                        else if (StarRec_DecoderMgr_SetParam((void *)stts->f1112[1], code, s_08164b34, rateStr) != 0)
                            ret = 1;
                    }
                }
            }
        }
    }
    if (rateStr != 0) {
        internStarRec_PAL_free(rateStr);
        rateStr = 0;
    }
    return ret;
}
