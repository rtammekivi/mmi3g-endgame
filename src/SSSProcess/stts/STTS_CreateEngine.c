/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

int STTS_CreateEngine(const char *name, int type, struct SttsEngine **out)
{
    int ret = 0;
    struct SttsEngine *engine = 0;

    if (STTS_CheckName(name) == 7) {
        ret = 7;
    } else if (out == 0) {
        ret = 1;
    } else {
        *out = 0;
        engine = internStarRec_PAL_calloc(1, sizeof(*engine));
        if (engine == 0) {
            ret = 11;
        } else {
            engine->magic = 193;
            if (StarRec_PAL_strlen(name) > 1023u) {
                ret = 1;
            } else {
                StarRec_PAL_sprintf(engine->name, name);
                engine->type = type;
                engine->f1052 = 0;
                engine->buffer = 0;
                engine->voice = 0;
                engine->text = 0;
                ret = 1;
                if (dynstring_init(&engine->voice) == 0 && dynstring_init(&engine->text) == 0) {
                    ret = STTS_LoadConfig(&engine->config, name);
                    if (ret != 0) {
                        ret = 1;
                    } else if (SttsItem_Create(&engine->item, engine->config, engine->type) != 0) {
                        ret = 1;
                    } else if (SttsConfig_GetBufferSize(engine->config, &engine->bufferSize) != 0) {
                        ret = 1;
                    } else if (StarRec_PAL_MutexInit(&engine->mutex) != 0) {
                        ret = 1;
                    } else if (engine->bufferSize > 0) {
                        engine->buffer = internStarRec_PAL_malloc(engine->bufferSize);
                        if (engine->buffer == 0)
                            ret = 11;
                    }
                }
            }
        }
    }
    if (ret != 0)
        STTS_FreeEngine(engine);
    else
        *out = engine;
    return ret;
}
