/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lists.h"

struct VoiceInfo {
    int count;
    int f4;
    int width;
};

struct Voice *Voice_Create(struct VoiceInfo *info, int id) __asm__("FUN_080cc048");

struct Voice *Voice_Create(struct VoiceInfo *info, int id)
{
    int count = info->count;
    int width = info->width;
    struct Voice *voice = internStarRec_PAL_calloc(1, sizeof(struct Voice));

    if (voice == 0)
        return 0;
    voice->f0 = internStarRec_PAL_calloc(count, 4);
    if (voice->f0 == 0)
        goto fail;
    voice->f4 = internStarRec_PAL_calloc(count, 4);
    if (voice->f4 == 0)
        goto fail;
    voice->f8 = internStarRec_PAL_calloc(count * width, 4);
    if (voice->f8 == 0) {
    fail:
        Voice_Free(&voice);
        return 0;
    }
    voice->id = id;
    return voice;
}
