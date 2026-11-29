/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "audiopp.h"

extern const char msg_multiple_call[] __asm__("s_083856d0");
extern const char msg_check_params[] __asm__("s_083856fc");
extern const char msg_check_header[] __asm__("s_0838573c");
extern const char msg_resp_header[] __asm__("s_08385778");
extern const char key_mode[] __asm__("s_083857b8");
extern const char msg_parse_mode[] __asm__("s_083857c0");
extern const char AUDIOPP_MODE_MUTE_MIC[] __asm__("s_083857f8");
extern const char AUDIOPP_MODE_MUTE_SPEAKER[] __asm__("s_08385810");
extern const char AUDIOPP_MODE_MUTE_BOTH[] __asm__("s_0838582c");
extern const char AUDIOPP_MODE_CONNECTED[] __asm__("s_08385844");
extern const char AUDIOPP_MODE_INVALID[] __asm__("s_0838585c");
extern const char msg_set_mode_failed[] __asm__("s_08385874");
extern const char msg_operation_failed[] __asm__("s_083858ac");
extern const char key_result[] __asm__("s_083853e8");
extern const char AUDIOPP_ERROR[] __asm__("s_083853f0");
extern const char AUDIOPP_ERROR_BUSY[] __asm__("s_0838543c");

int AudioPP_callSetModeCb(struct audiopp_module *m, struct gcf_header *req) __asm__("FUN_081d47dc");

static inline int audiopp_getModeId(const char *mode)
{
    register int id __asm__("r13") = 4;

    if (StarRec_PAL_strncmp(mode, AUDIOPP_MODE_MUTE_MIC, StarRec_PAL_strlen(AUDIOPP_MODE_MUTE_MIC)) == 0)
        id = 0;
    else if (StarRec_PAL_strncmp(mode, AUDIOPP_MODE_MUTE_SPEAKER, StarRec_PAL_strlen(AUDIOPP_MODE_MUTE_SPEAKER)) == 0)
        id = 1;
    else if (StarRec_PAL_strncmp(mode, AUDIOPP_MODE_MUTE_BOTH, StarRec_PAL_strlen(AUDIOPP_MODE_MUTE_BOTH)) == 0)
        id = 2;
    else if (StarRec_PAL_strncmp(mode, AUDIOPP_MODE_CONNECTED, StarRec_PAL_strlen(AUDIOPP_MODE_CONNECTED)) == 0)
        id = 3;
    else if (StarRec_PAL_strncmp(mode, AUDIOPP_MODE_INVALID, StarRec_PAL_strlen(AUDIOPP_MODE_INVALID)) == 0)
        id = 4;
    return id;
}

int AudioPP_callSetModeCb(struct audiopp_module *m, struct gcf_header *req)
{
    int ret = 0;
    void *resp = 0;
    const char *mode = 0;
    const char *value = AUDIOPP_ERROR;
    int sent = 0;
    int busy = 0;
    struct audiopp *inst = m->instances;
    int id;
    int r;

    bss_lock();
    if (inst->pending[0] != 0) {
        CDispatcher_SendError2Router(m->owner, msg_multiple_call);
        busy = 1;
    } else {
        if (audiopp_checkParams(m, req) != 0) {
            CDispatcher_SendError2Router(m->owner, msg_check_params);
            ret = 1;
        } else if (audiopp_checkGcfHeaderContent(m, req, 1) != 0) {
            CDispatcher_SendError2Router(m->owner, msg_check_header);
            ret = 1;
        } else if (GCFStruct_CreateRespHeader(req, &resp) != 0) {
            CDispatcher_SendError2Router(m->owner, msg_resp_header);
            ret = 1;
        } else if (GCFStruct_GetString(req, key_mode, &mode) != 0) {
            CDispatcher_SendError2Router(m->owner, msg_parse_mode);
            ret = 1;
        } else {
            inst->pending[0] = resp;
            id = audiopp_getModeId(mode);
            r = AudioPP_logic_SetMode(id);
            switch (r) {
            case 0:
                sent = 1;
                break;
            case 3:
                value = AUDIOPP_ERROR_BUSY;
                break;
            default:
                CDispatcher_SendError2Router(m->owner, msg_set_mode_failed);
            }
        }
        if (resp != 0 && !sent) {
            CDispatcher_SendError2Router(m->owner, msg_operation_failed);
            ret = audiopp_sendGCFResp(m, resp, key_result, value);
            inst->pending[0] = 0;
            __asm__("");
            resp = 0;
        }
    }
    if (busy == 1)
        audioppBusyCommon(m, req);
    bss_unlock();
    return ret;
}
