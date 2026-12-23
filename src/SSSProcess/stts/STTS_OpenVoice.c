/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

extern char s_08164b64[], s_08164f8c[], s_08164f9c[], s_08164fb4[];

int StarRec_PAL_printf(const char *fmt, ...);
int Svox_Open(void *engine, struct SttsConfig *config, struct DynString *voice, struct DynString *dir, void *open,
    void *write, void *close, void *data, struct Svox **out, void *channelData) __asm__("FUN_080e2530");
int SttsText_Load(const char *path, void *map) __asm__("FUN_080dd7f0");
int STTS_InitDecoders(struct Stts *stts) __asm__("FUN_080dcd74");
int STTS_CheckLang(void *queue, const char *lang) __asm__("FUN_080df5f4");
int STTS_CheckVoice(void *queue, const char *name) __asm__("FUN_080df58c");
int STTS_OpenVoice(const char *name, struct SttsEngine *engine, struct Stts *stts) __asm__("FUN_080de3f0");

int STTS_OpenVoice(const char *name, struct SttsEngine *engine, struct Stts *stts)
{
    int speed = -1;
    int volume = 0;
    int ret = 0;

    if (STTS_CheckEngine(engine) != 0)
        ret = 3;
    else if (STTS_PutSamples(stts, (void *)name, (void *)stts->f1112[0], &stts->type) == 6)
        ret = 4;
    else if (STTS_CheckLang(stts->queue, *(char **)stts->f1112[0]) != 0 || StarRec_PAL_strlen(name) > 511u
        || STTS_CheckVoice(stts->queue, name) != 0 || SttsConfig_GetLang(stts->queue, stts->lang) != 0)
        ret = 1;
    stts->f0[1] = 193;
    stts->f0[3] = 0;
    stts->f0[2] = 0;
    stts->f1112[1] = 0;
    stts->f1112[2] = 0;
    stts->f28 = 0;
    stts->f32 = 0;
    stts->voice[0] = 0;
    stts->f1112[3] = 0;
    StarRec_PAL_memset(stts->f572, 0, 512);
    if (ret == 0) {
        if (stts->type == STTS_TYPE_SVOX) {
            int pitch = 0;
            struct DynString *dir = 0;
            struct DynString *file = 0;

            if (dynstring_init(&dir) != 0) {
                ret = 1;
            } else if (dynstring_init(&file) != 0) {
                ret = 1;
            } else if (Svox_Open(engine->svox, stts->queue, (struct DynString *)stts->f1112[0], dir, Svox_OutputCallback,
                           0, 0, stts, &stts->svox, &stts->f0[4]) != 0) {
                ret = 1;
            } else if ((ret = STTS_InitDecoders(stts)) != 0) {
                ret = 1;
            } else {
                stts->f0[5] = STTS_TYPE_SVOX;
                if (SttsConfig_GetSpeed(stts->queue, &speed, 20, 500, 100) == 0)
                    STTS_SetSpeedInRange(stts, speed, 20, 500, s_08164b64);
                if (SttsConfig_GetVolume(stts->queue, &volume, 0, 100, 100) == 0)
                    STTS_SetVolumeInRange(stts, volume, 0, 100, s_08164b64);
                if (SttsConfig_GetPitch(stts->queue, &pitch, 50, 200, 100) == 0)
                    STTS_SetPitchInRange(stts, pitch, 50, 200, s_08164b64);
                if (SttsConfig_GetPhonemeMapFile(stts->queue, (struct DynString *)stts->f1112[0]) == 0) {
                    if (SttsText_Load(*(char **)stts->f1112[0], stts->f556) != 0) {
                        StarRec_PAL_printf(s_08164f8c);
                        StarRec_PAL_printf(s_08164f9c);
                        StarRec_PAL_printf(s_08164fb4);
                    }
                }
            }
            if (ret == 0) {
                stts->type = STTS_TYPE_SVOX;
                StarRec_PAL_strncpy(stts->voice, name, 512);
                stts->voice[511] = ret;
            }
            if (dir != 0)
                dynstring_deInit(&dir);
            if (file != 0)
                dynstring_deInit(&file);
        } else {
            ret = 1;
        }
    }
    if (ret != 0)
        STTS_Reset(engine, stts);
    return ret;
}
