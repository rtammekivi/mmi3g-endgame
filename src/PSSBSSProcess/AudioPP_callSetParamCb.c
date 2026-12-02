/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse --param max-cse-path-length=3 */
#include "audiopp.h"

extern const char key_param_id[] __asm__("s_083856c4");
extern const char key_param[] __asm__("s_0838553c");
extern const char key_result[] __asm__("s_083853e8");
extern const char AUDIOPP_ERROR[] __asm__("s_083853f0");
extern const char AUDIOPP_ERROR_BUSY[] __asm__("s_0838543c");

int AudioPP_callSetParamCb(struct audiopp_module *m, struct gcf_header *req) __asm__("FUN_081d4554");

int AudioPP_callSetParamCb(struct audiopp_module *m, struct gcf_header *req)
{
    int ret = 0;
    int busy = 0;
    int sent = 0;
    void *resp = 0;
    const char *param_id = 0;
    const char *param = 0;
    const char *value = AUDIOPP_ERROR;
    struct audiopp *inst;
    unsigned id;
    int r;

    bss_lock();
    if (audiopp_checkParams(m, req) != 0 || audiopp_checkGcfHeaderContent(m, req, 1) != 0
        || GCFStruct_CreateRespHeader(req, &resp) != 0) {
        __asm__ volatile ("" : : "r" (ret));
        ret = 1;
    } else if (GCFStruct_GetString(req, key_param_id, &param_id) == 0
               && GCFStruct_GetString(req, key_param, &param) == 0) {
        inst = m->instances;
        if (inst->state != 0) {
            if (inst->pending[1] != 0) {
                busy = 1;
            } else {
                id = audiopp_getParamId(param_id);
                inst->pending[1] = resp;
                if (id > 8) {
                    inst->pending[1] = 0;
                } else {
                    r = AudioPP_logic_SetParam(id, param);
                    switch (r) {
                    case 0:
                        sent = 1;
                        break;
                    case 3:
                        value = AUDIOPP_ERROR_BUSY;
                        inst->pending[1] = 0;
                        break;
                    default:
                        inst->pending[1] = 0;
                    }
                }
            }
        }
    }
    if (!busy) {
        if (resp != 0 && !sent) {
            ret = audiopp_sendGCFResp(m, resp, key_result, value);
            resp = 0;
        }
    } else {
        audioppBusyCommon(m, req);
    }
    bss_unlock();
    return ret;
}
