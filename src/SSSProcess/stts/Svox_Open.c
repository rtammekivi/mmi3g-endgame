/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

struct SvoxEngine {
    void *system;
    int f4[3];
    void *mutex;
    void *list;
    int count;
    void *lingwareMutex;
};

int SVOX_NewEngine(void *system, const char *dir, struct Svox *svox);
int SVOX_NewChannel(void *engine, const char *voice, void **channel, void *data);
int SVOX_UnloadLingware(void *system, struct PlayItem *lingware);
int SVOX_SetOutputCallbacks(void *engine, void *channel, void *open, void *write, void *close, void *data);
int StarRec_LL_addLast(void *list, void *elem);
int Svox_LoadLingware(struct SvoxEngine *engine, const char *voice, const char *dir, int mode, struct PlayItem **lingware)
    __asm__("FUN_080e1b48");
int Svox_Open(struct SvoxEngine *engine, struct SttsConfig *config, struct DynString *voice, struct DynString *dir, void *open,
              void *write, void *close, void *data, struct Svox **out, void *channelData) __asm__("FUN_080e2530");

int Svox_Open(struct SvoxEngine *engine, struct SttsConfig *config, struct DynString *voice, struct DynString *dir, void *open,
              void *write, void *close, void *data, struct Svox **out, void *channelData)
{
    int ret = 0;
    int prebuffer = 0;
    int mode = 0;
    int source = 0;
    int ignore = 0;
    int sendInfo = 0;
    struct Svox *svox = 0;

    if ((engine == 0 || voice == 0) || (out == 0 || channelData == 0) || (dir == 0 || data == 0) || config == 0
        || SttsConfig_GetBinFile(config, voice, 0) != 0 || SttsConfig_GetSvoxDir(config, dir, 0) != 0
        || SttsConfig_GetStartupMode(config, &mode, &source) != 0 || SttsConfig_GetIgnoreStartupMode(config, &ignore) != 0
        || SttsConfig_GetSendInfoUsedAudioFiles(config, &sendInfo) != 0) {
        ret = 1;
    } else {
        if (ignore != 0)
            mode = source;
        svox = internStarRec_PAL_calloc(1, sizeof(*svox));
        if (svox != 0) {
            if (StarRec_PAL_MutexWait(engine->lingwareMutex) != 0) {
                ret = 1;
            } else {
                if (Svox_LoadLingware(engine, voice->text, dir->text, mode, &svox->playItem) != 0) {
                    ret = 1;
                } else {
                    if (SttsConfig_GetPrebufferSize(config, &prebuffer) != 0 || SttsConfig_GetVoiceFile(config, voice) != 0
                        || SttsConfig_GetVoiceDir(config, dir) != 0)
                        ret = 1;
                    else if (SVOX_NewEngine(engine->system, dir->text, svox) != 0
                             || SVOX_NewChannel(svox->engine, voice->text, &svox->channel, channelData) != 0)
                        ret = 9;
                    if (svox->playItem != 0)
                        SVOX_UnloadLingware(engine->system, svox->playItem);
                }
                if (StarRec_PAL_MutexSignal(engine->lingwareMutex) != 0)
                    ret = 1;
            }
        }
        if (ret != 1) {
            if (StarRec_PAL_MutexInit(&svox->mutex) != 0 || StarRec_PAL_MutexInit(&svox->decoderMutex) != 0
                || dynstring_init(&svox->name) != 0) {
                ret = 1;
            } else {
                svox->itemSize = prebuffer;
                svox->itemLen = 0;
                svox->f52[2] = 0;
                svox->textSize = 0;
                svox->f52[0] = 0;
                svox->f52[1] = 0;
                svox->playMutex = 0;
                svox->text = 0;
                svox->item = 0;
                svox->state = 0;
                svox->sendInfo = sendInfo;
                StarRec_PAL_strncpy(svox->voiceFile, voice->text, sizeof(svox->voiceFile) - 1);
                StarRec_PAL_strncpy(svox->voiceDir, dir->text, sizeof(svox->voiceDir) - 1);
                if (SVOX_SetOutputCallbacks(svox->engine, svox->channel, open, write, close, data) != 0)
                    ret = 1;
                if (StarRec_PAL_MutexWait(engine->mutex) != 0) {
                    ret = 1;
                } else {
                    if (StarRec_LL_addLast(engine->list, svox) != 0)
                        ret = 1;
                    engine->count++;
                    if (StarRec_PAL_MutexSignal(engine->mutex) != 0)
                        ret = 1;
                    svox->state = 1;
                }
            }
        }
    }
    if (ret != 0) {
        if (engine != 0 && svox != 0)
            Svox_Close(engine, &svox);
    } else if (out != 0) {
        *out = svox;
    }
    return ret;
}
