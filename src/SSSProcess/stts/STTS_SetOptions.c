/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

extern char s_08164ed0[], s_08164ed8[], s_08164ee0[], s_08164f54[];

int STTS_ReadInt(const char *name, int *value, const char **pos) __asm__("FUN_080dd988");
int SttsOption_GetValue(const char *name, char *value, const char **pos) __asm__("FUN_080dda18");
int STTS_CheckVoice(void *queue, const char *name) __asm__("FUN_080df58c");
int STTS_OpenVoice(const char *name, struct SttsEngine *engine, struct Stts *stts) __asm__("FUN_080de3f0");
int STTS_FreeVoice(struct SttsEngine *engine, int type) __asm__("FUN_080dd1c8");
int Svox_Init(struct DynString *dir, void *config, void **out) __asm__("FUN_080e2a38");
int Svox_GetUsers(void *engine, int *count) __asm__("FUN_080e3754");
int Svox_FindUsers(void *engine, struct Svox *svox, void *config, struct DynString *file, struct DynString *dir,
    unsigned int *count) __asm__("FUN_080e35f8");

static inline int STTS_GetUsers(struct SttsEngine *engine, int type, int *count)
{
    int ret = 0;

    if (STTS_CheckEngine(engine) != 0) {
        ret = 3;
    } else {
        switch (type) {
        case STTS_TYPE_SVOX:
            if (Svox_GetUsers(engine->svox, count) != 0)
                ret = 1;
            break;
        default:
            ret = 1;
            break;
        }
    }
    return ret;
}

static inline int STTS_InitSvox(struct SttsEngine *engine, struct Stts *stts)
{
    int ret = 0;

    if (STTS_CheckEngine(engine) != 0) {
        ret = 3;
    } else if (STTS_CheckHandle(engine, stts) != 0) {
        ret = 4;
    } else if (engine->mutex == 0) {
        ret = 3;
    } else if (StarRec_PAL_MutexWait(engine->mutex) != 0) {
        ret = 1;
    } else {
        if (engine->svox == 0 && Svox_Init((struct DynString *)stts->f1112[0], stts->queue, &engine->svox) != 0)
            ret = 1;
        if (StarRec_PAL_MutexSignal(engine->mutex) != 0)
            ret = 1;
    }
    return ret;
}

static inline int STTS_SetVoice(struct SttsEngine *engine, struct Stts **stts, const char *voice, int valid)
{
    int ret = 0;
    struct DynString *name;
    int type;
    int users;
    struct DynString *dir = 0;
    struct DynString *file = 0;
    unsigned long count;
    int oldType;

    type = -1;
    oldType = -1;
    count = 0;
    name = 0;
    users = 0;

    if (STTS_CheckEngine(engine) != 0) {
        ret = 4;
    } else if (STTS_CheckVoice((*stts)->queue, voice) != 0 || dynstring_init(&name) != 0
        || SttsConfig_GetSynthesizer((*stts)->queue, name, &type) != 0 || type == -1) {
        ret = 1;
    } else {
        if (valid)
            oldType = (*stts)->type;
        if (oldType != type && oldType != -1) {
            if (STTS_Reset(engine, *stts) != 0)
                ret = 1;
            else if (STTS_GetUsers(engine, oldType, &users) != 0)
                ret = 1;
            else if (users == 0 && STTS_FreeVoice(engine, oldType) != 0)
                ret = 1;
        }
        if (ret == 0) {
            if (type == STTS_TYPE_SVOX) {
                int created = 0;

                if ((*stts)->svox != 0) {
                    if (StarRec_PAL_strcmp(voice, (*stts)->voice) != 0) {
                        if (dynstring_init(&dir) != 0 || dynstring_init(&file) != 0
                            || SttsConfig_GetBinFile((*stts)->queue, file, 0) != 0
                            || SttsConfig_GetSvoxDir((*stts)->queue, dir, 0) != 0
                            || Svox_FindUsers(engine->svox, (*stts)->svox, (*stts)->queue, file, dir, &count) != 0) {
                            ret = 1;
                        } else if (count <= 1) {
                            if (oldType != -1 && STTS_Reset(engine, *stts) != 0)
                                ret = 1;
                            if (ret == 0)
                                ret = STTS_OpenVoice(voice, engine, *stts);
                            (*stts)->type = STTS_TYPE_SVOX;
                        }
                    }
                } else {
                    if (engine->svox == 0) {
                        ret = STTS_InitSvox(engine, *stts);
                        if (ret == 0)
                            created = 1;
                    }
                    if (ret == 0) {
                        ret = STTS_OpenVoice(voice, engine, *stts);
                        if (ret != 0) {
                            if (created == 1)
                                STTS_FreeVoice(engine, STTS_TYPE_SVOX);
                        }
                    }
                }
                if (dir != 0)
                    dynstring_deInit(&dir);
                if (file != 0)
                    dynstring_deInit(&file);
            } else {
                ret = 2;
            }
        }
    }
    if (name != 0 && dynstring_deInit(&name) != 0)
        ret = 1;
    return ret;
}

int STTS_SetOptions(struct SttsEngine *engine, struct Stts *stts, const char *text)
{
    char voice[512];
    int speed;
    const char *pos;
    int volume;
    int pitch;
    int valid = STTS_CheckHandle(engine, stts) == 0;
    int ret = 0;

    pos = text;
    while (*pos != 0 && ret == 0) {
        if (STTS_ReadInt(s_08164ed0, &speed, &pos)) {
            if (!valid)
                return 4;
            ret = STTS_SetSpeed(stts, speed);
        } else if (STTS_ReadInt(s_08164ed8, &volume, &pos)) {
            if (valid)
                ret = STTS_SetVolume(stts, volume);
            else
                return 4;
        } else if (STTS_ReadInt(s_08164ee0, &pitch, &pos)) {
            if (valid)
                ret = STTS_SetPitch(stts, pitch);
            else
                return 4;
        } else {
            if (SttsOption_GetValue(s_08164f54, voice, &pos))
                ret = STTS_SetVoice(engine, &stts, voice, valid);
            else
                return 1;
        }
    }
    return ret;
}
