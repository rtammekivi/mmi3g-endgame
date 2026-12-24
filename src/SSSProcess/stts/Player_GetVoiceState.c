/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

struct PlayerVoice {
    int f0[18];
    struct PlayItem *item;
    char file[1];
};

int Player_GetVoiceState(struct Player *player, struct PlayerVoice *current, struct SttsConfig *config,
    struct DynString *file, struct DynString *voice, int *state) __asm__("FUN_080e35f8");

int Player_GetVoiceState(struct Player *player, struct PlayerVoice *current, struct SttsConfig *config,
    struct DynString *file, struct DynString *voice, int *state)
{
    int ret = 0;
    struct DynString *dir = 0;
    struct DynString *name = 0;
    struct PlayItem *found = 0;

    if (player == 0 || current == 0 || state == 0 || file == 0) {
        ret = 1;
    } else if (voice == 0 || config == 0) {
        ret = 1;
    } else if (dynstring_init(&dir) != 0) {
        ret = 1;
    } else if (dynstring_init(&name) != 0) {
        ret = 1;
    } else if (SttsConfig_GetVoiceFile(config, name) != 0) {
        ret = 1;
    } else if (SttsConfig_GetVoiceDir(config, dir) != 0) {
        ret = 1;
    } else {
        *state = 0;
        if (current->item != 0) {
            if (StarRec_PAL_strcmp(file->text, current->item->file) != 0 ||
                StarRec_PAL_strcmp(voice->text, current->item->voice) != 0) {
                *state = 0;
            } else {
                *state = 1;
                if (StarRec_PAL_strcmp(name->text, current->file) == 0)
                    *state = 3;
            }
            if (*state == 0) {
                if (StarRec_PAL_MutexWait(player->mutex) != 0) {
                    ret = 1;
                } else {
                    if (Player_Find(player->list, file->text, voice->text, &found) != 0)
                        ret = 0;
                    else if (found != 0)
                        *state = 1;
                    if (StarRec_PAL_MutexSignal(player->mutex) != 0)
                        ret = 1;
                }
            }
        }
    }
    if (dir != 0)
        dynstring_deInit(&dir);
    if (name != 0)
        dynstring_deInit(&name);
    return ret;
}
