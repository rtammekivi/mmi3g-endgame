/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

extern char s_0815733c[], s_08157750[], s_08157798[], s_081577cc[], s_081577fc[], s_08157828[], s_08157858[],
    s_08157880[], s_081578a8[], s_081578b8[], s_08157a24[], s_08157a44[], s_08157a50[], s_08157b4c[], s_08157b8c[],
    s_08157c08[], s_08157c18[], s_08157c58[], s_08157c68[], s_08157d20[], s_08157d5c[], s_08157d70[], s_08157d98[],
    s_08157dd8[], s_08157dec[], s_08157e14[], s_08157e28[], s_08157e3c[], s_08157e7c[];

static inline int SAIP_CheckSSEVersion(void *cdispatcher)
{
    int count = 0;
    int *numbers = 0;
    int ret = 1;
    const char *version = 0;
    const char *comment = 0;

    if (cdispatcher == 0)
        ret = 4;
    else {
        sseGetVersion(&count, &numbers, &version, &comment);
        if (count != 4 || numbers == 0) {
            CDispatcher_SendError2Router(cdispatcher, s_08157750);
            ret = 3;
        } else if (numbers[0] != 2) {
            CDispatcher_SendError2Router(cdispatcher, s_08157798);
            ret = 3;
        } else if (numbers[1] <= 5) {
            CDispatcher_SendError2Router(cdispatcher, s_081577cc);
            ret = 3;
        }
    }
    return ret;
}

int SAIP_Init(struct Saip **out, void *cdispatcher, void *configMgr, struct SaipModule *svc)
{
    int ret = 0;
    struct Saip *saip = 0;
    dynstring_t *errors = 0;
    int instId = 0;
    struct SaipModule *module = svc;

    if (out == 0 || cdispatcher == 0 || configMgr == 0 || svc == 0)
        ret = 1;
    if (ret == 0) {
        if (SAIP_CheckSSEVersion(cdispatcher) != 1) {
            CDispatcher_SendError2Router(cdispatcher, s_081577fc);
            ret = 1;
        }
    }
    if (ret == 0 && module != 0) {
        if (CDispatcher_GetInstId(cdispatcher, &instId) != 0) {
            SAIP_TraceError(cdispatcher, instId, 0, s_08157828);
            ret = 1;
        } else if (SAIP_InitHandle(&saip, cdispatcher, configMgr, svc, instId) != 1) {
            SAIP_TraceError(cdispatcher, instId, 0, s_08157858);
            ret = 1;
        }
    }
    if (ret == 0 && module != 0) {
        if (dynstring_init(&errors) != 0) {
            SAIP_SendError(saip, s_08157880);
            ret = 1;
        } else if (dynstring_append(errors, s_081578a8, s_081578b8) != 0) {
            SAIP_SendError(saip, s_08157a24);
            ret = 1;
        } else if (CDispatcher_AddCallMsgListener(cdispatcher, module->name, s_08157a44, s_08157a50, errors->str,
                                                  SAIP_StartDebugCB, saip) != 0) {
            SAIP_SendError(saip, s_08157b4c);
            ret = 1;
        } else if (CDispatcher_AddCallMsgListener(cdispatcher, module->name, s_08157c08, s_0815733c, s_08157b8c,
                                                  SAIP_GetVersionCB, saip) != 0) {
            SAIP_SendError(saip, s_08157c18);
            ret = 1;
        } else if (CDispatcher_AddCallMsgListener(cdispatcher, module->name, s_08157c58, s_08157c68, errors->str,
                                                  SAIP_SetEventCB, saip) != 0) {
            SAIP_SendError(saip, s_08157d20);
            ret = 1;
        } else if (CDispatcher_AddCallMsgListener(cdispatcher, module->name, s_08157d5c, s_08157d70, errors->str,
                                                  SAIP_SetSSEParamCB, saip) != 0) {
            SAIP_SendError(saip, s_08157d98);
            ret = 1;
        } else if (dynstring_append(errors, s_08157dd8) != 0) {
            SAIP_SendError(saip, s_08157dec);
            ret = 1;
        } else if (CDispatcher_AddCallMsgListener(cdispatcher, module->name, s_08157e14, s_08157e28, errors->str,
                                                  SAIP_GetSSEParamCB, saip) != 0) {
            SAIP_SendError(saip, s_08157e3c);
            ret = 1;
        } else if (CDispatcher_AddCtrlMsgListener(cdispatcher, module->name, 12, SAIP_PreSetModeCB, saip) != 0) {
            SAIP_SendError(saip, s_08157e7c);
            ret = 1;
        }
    }
    if (ret != 0 && saip != 0)
        ret = SAIP_DeInit(&saip);
    if (errors != 0) {
        if (dynstring_deInit(&errors) != 0) {
            SAIP_SendError(saip, s_08157880);
            ret = 1;
        }
    }
    if (out != 0)
        *out = saip;
    return ret;
}
