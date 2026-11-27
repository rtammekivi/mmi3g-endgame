/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "audiopp.h"

extern const char msg_not_used[] __asm__("s_083854ec");
extern const char msg_param_set_failed[] __asm__("s_08385514");
extern const char key_param[] __asm__("s_0838553c");
extern const char msg_add_param[] __asm__("s_08385544");
extern const char msg_param_get_failed[] __asm__("s_08385588");
extern const char msg_mode_set_failed[] __asm__("s_083855bc");
extern const char key_result[] __asm__("s_083853e8");
extern const char AUDIOPP_OK[] __asm__("s_083855b0");
extern const char AUDIOPP_ERROR[] __asm__("s_083853f0");

static inline void audiopp_addStringRespParam(struct audiopp *inst, const char *param)
{
    if (inst->pending[2] != 0)
        if (GCFStruct_AppendStringFV(inst->pending[2], key_param, param) != 0)
            CDispatcher_SendError2Router(inst->module->owner, msg_add_param);
}

void AudioPP_callback(int event, struct audiopp *inst, const char *param)
{
    struct audiopp_module *m;

    if (inst == 0)
        return;
    if (inst->state == 0) {
        CDispatcher_SendError2Router(inst->module->owner, msg_not_used);
        return;
    }
    m = inst->module;
    switch (event) {
    case 8:
        audiopp_terminateCall(inst, 1, key_result, AUDIOPP_OK);
        break;
    case 9:
        audiopp_terminateCall(inst, 1, key_result, AUDIOPP_ERROR);
        CDispatcher_SendError2Router(m->owner, msg_param_set_failed);
        break;
    case 10:
        audiopp_addStringRespParam(inst, param);
        audiopp_terminateCall(inst, 2, key_result, AUDIOPP_OK);
        break;
    case 11:
        audiopp_terminateCall(inst, 2, key_result, AUDIOPP_ERROR);
        CDispatcher_SendError2Router(m->owner, msg_param_get_failed);
        break;
    case 6:
        audiopp_terminateCall(inst, 0, key_result, AUDIOPP_OK);
        break;
    case 7:
        audiopp_terminateCall(inst, 0, key_result, AUDIOPP_ERROR);
        CDispatcher_SendError2Router(m->owner, msg_mode_set_failed);
        break;
    }
}
