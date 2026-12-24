/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

extern char s_08164b64[], s_08164ecc[], s_08164f8c[], s_08164f9c[], s_08164fb4[], s_08164fb8[], s_08164fe0[];
extern char s_08164ffc[], s_08165018[];

int StarRec_PAL_printf(const char *fmt, ...);
int Svox_Init(struct DynString *dir, void *config, void **out) __asm__("FUN_080e2a38");
int Svox_Open(void *engine, struct SttsConfig *config, struct DynString *voice, struct DynString *dir, void *open,
    void *write, void *close, void *data, struct Svox **out, void *channelData) __asm__("FUN_080e2530");
int SttsText_Load(const char *path, void *map) __asm__("FUN_080dd7f0");
int STTS_InitDecoders(struct Stts *stts) __asm__("FUN_080dcd74");
int STTS_CheckLang(void *queue, const char *lang) __asm__("FUN_080df5f4");
int STTS_CheckVoice(void *queue, const char *name) __asm__("FUN_080df58c");
int STTS_Release(struct SttsEngine *engine, struct Stts *stts) __asm__("FUN_080dd3bc");
int STTS_Fail(int error, const char *text, struct Stts **stts) __asm__("FUN_080dd594");
int STTS_OpenChannel(const char *name, struct SttsEngine *engine, struct Stts **out) __asm__("FUN_080deb74");

static inline int STTS_CreateChannel(struct Stts **out, struct SttsEngine *engine, const char *name)
{
    int ret = 0;
    struct Stts *stts = 0;

    if (out == 0 || name == 0 || engine == 0) {
        ret = 1;
    } else {
        *out = 0;
        if (engine->f1040 != 193) {
            stts = internStarRec_PAL_calloc(1, sizeof(*stts));
            if (stts == 0)
                ret = 11;
        }
        if (ret == 0) {
            engine->f1040 = 0;
            stts->f0[1] = 193;
            stts->f1112[1] = 0;
            stts->voice[0] = 0;
            stts->type = STTS_TYPE_NONE;
            stts->f1112[2] = 0;
            stts->f1112[3] = 0;
            stts->f1092 = 0;
            stts->converted = 0;
            stts->ansi = 0;
            stts->ansiSize = 0;
            stts->f0[3] = 0;
            stts->f0[2] = 0;
            stts->f28 = 0;
            stts->f32 = 0;
            stts->mutex = 0;
            SttsText_Load(s_08164ecc, stts->f556);
            stts->f0[0] = (int)engine;
            if (SttsItem_Create((struct SttsItem **)&stts->queue, engine->config, engine->type) != 0
                || dynstring_init((struct DynString **)&stts->f1112[0]) != 0)
                ret = 1;
            if (STTS_PutSamples(stts, (void *)name, (void *)stts->f1112[0], &stts->type) != 0) {
                ret = 6;
            } else {
                ret = STTS_CheckLang(stts->queue, *(char **)stts->f1112[0]);
                if (ret == 6 || STTS_CheckVoice(stts->queue, name) != 0
                    || SttsConfig_GetLang(stts->queue, stts->lang) != 0
                    || dynstring_init((struct DynString **)&stts->f1092) != 0 || dynstring_init(&stts->converted) != 0
                    || StarRec_PAL_MutexInit(&stts->mutex) != 0 || StarRec_PAL_strlen(name) > 511u) {
                    ret = 1;
                } else {
                    StarRec_PAL_strncpy(stts->voice, name, 512);
                    stts->voice[511] = 0;
                }
            }
        }
        if (ret != 0) {
            if (stts != 0) {
                if (STTS_Release(engine, stts) != 0)
                    ret = 1;
                stts = 0;
            }
        }
        *out = stts;
    }
    return ret;
}

int STTS_OpenChannel(const char *name, struct SttsEngine *engine, struct Stts **out)
{
    int speed = -1;
    int volume = 0;
    int ret = 0;

    if (STTS_CheckEngine(engine) != 0)
        return 4;
    ret = STTS_CreateChannel(out, engine, name);
    if (ret != 0) {
        STTS_Release(engine, *out);
        *out = 0;
    } else {
        if ((*out)->type == STTS_TYPE_SVOX) {
            int pitch = 0;
            struct DynString *dir = 0;

            if (dynstring_init(&dir) != 0)
                return STTS_Fail(1, s_08164fe0, out);
            if (engine->svox == 0 && Svox_Init((struct DynString *)(*out)->f1112[0], (*out)->queue, &engine->svox) != 0) {
                dynstring_deInit(&dir);
                return STTS_Fail(9, s_08164ffc, out);
            }
            ret = Svox_Open(engine->svox, (*out)->queue, (struct DynString *)(*out)->f1112[0], dir, Svox_OutputCallback, 0,
                0, *out, &(*out)->svox, &(*out)->f0[4]);
            if (ret != 0 || (ret = STTS_InitDecoders(*out)) != 0) {
                dynstring_deInit(&dir);
                return STTS_Fail(9, s_08165018, out);
            }
            (*out)->f0[5] = STTS_TYPE_SVOX;
            if (SttsConfig_GetSpeed((*out)->queue, &speed, 20, 500, 100) == 0)
                STTS_SetSpeedInRange(*out, speed, 20, 500, s_08164b64);
            if (SttsConfig_GetVolume((*out)->queue, &volume, 0, 100, 100) == 0)
                STTS_SetVolumeInRange(*out, volume, 0, 100, s_08164b64);
            if (SttsConfig_GetPitch((*out)->queue, &pitch, 50, 200, 100) == 0)
                STTS_SetPitchInRange(*out, pitch, 50, 200, s_08164b64);
            if (SttsConfig_GetPhonemeMapFile((*out)->queue, (struct DynString *)(*out)->f1112[0]) == 0) {
                if (SttsText_Load(*(char **)(*out)->f1112[0], (*out)->f556) != 0) {
                    StarRec_PAL_printf(s_08164f8c);
                    StarRec_PAL_printf(s_08164f9c);
                    StarRec_PAL_printf(s_08164fb4);
                }
            }
            (*out)->type = STTS_TYPE_SVOX;
            if (dir != 0)
                dynstring_deInit(&dir);
        } else {
            return STTS_Fail(1, s_08164fb8, out);
        }
    }
    return ret;
}
