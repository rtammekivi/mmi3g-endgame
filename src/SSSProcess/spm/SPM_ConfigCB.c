/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "callback.h"

int SPMCheckConfMatrix(void *cdispatcher, const char *name, char **path) __asm__("FUN_08078a8c");
int ReadConfMatrix(const char *path, void **matrix) __asm__("FUN_08070e54");
int CreateConfigMessage(struct SPM *spm, struct GCFStruct *gcf, struct SPMMsg **out) __asm__("FUN_0807134c");
int SPM_ConfigCB(void *data, struct GCFStruct *msg) __asm__("FUN_08071a44");

extern char s_081442ec[], s_08144314[], s_0814433c[], s_08144368[], s_0814437c[], s_081443b8[], s_081443bc[],
    s_081443ec[], s_08144424[], s_08144448[], s_08144478[], s_081444b0[], s_081444dc[], s_08144514[], s_08144540[],
    s_08144570[], s_081445a0[], s_081445d4[], s_08144604[], s_08144648[], s_0814468c[];

int SPM_ConfigCB(void *data, struct GCFStruct *msg)
{
    struct SPMMsg *convertMsg = 0;
    struct SPMMsg *matchMsg = 0;
    int status = 1;
    const char *name = 0;
    char *path = 0;
    int err = 0;
    struct SPM *spm = data;
    int ret = 0;

    if (spm == 0 || msg == 0)
        return 1;
    if (msg->type != 1) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_081442ec);
        return 1;
    }
    if (SPMCheck_GetState(spm->matcher) == 2) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_08144314);
        status = 6;
    } else if (SPMConvert_GetState(spm->converter) == 2) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_0814433c);
        status = 6;
    } else if (GCFStruct_GetString(msg, s_08144368, &name) != 0) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_0814437c);
        status = 6;
    } else {
        if (spm->confMatrix != 0) {
            internStarRec_PAL_free(spm->confMatrix);
            spm->confMatrix = 0;
        }
        if (spm->confMatrixPath != 0) {
            internStarRec_PAL_free(spm->confMatrixPath);
            spm->confMatrixPath = 0;
        }
        if (StarRec_PAL_strcmp(s_081443b8, name) != 0) {
            if (SPMCheckConfMatrix(spm->cdispatcher, name, &path) != 1) {
                if (dynstring_reset(spm->text) != 0)
                    CDispatcher_SendError2Router(spm->cdispatcher, s_081443bc);
                else if (dynstring_append(spm->text, s_081443ec, path) == 0)
                    CDispatcher_SendError2Router(spm->cdispatcher, *spm->text);
                status = 6;
            } else if (ReadConfMatrix(path, &spm->confMatrix) == 0) {
                CDispatcher_SendError2Router(spm->cdispatcher, s_08144424);
                status = 6;
            }
        }
    }
    if (status == 1) {
        status = CreateConfigMessage(spm, msg, &convertMsg);
        if (status == 1) {
            if (SPMConvert_SetConfMatrix(spm->converter, spm->confMatrix) == 0) {
                CDispatcher_SendError2Router(spm->cdispatcher, s_08144448);
                status = 6;
            } else if (MsgQueue_SendMsg(SPMConvert_GetQueue(spm->converter), convertMsg, 0) != 0) {
                SPMMsg_Free(&convertMsg);
                CDispatcher_SendError2Router(spm->cdispatcher, s_08144478);
                status = 6;
                ret = 0;
            } else {
                status = CreateConfigMessage(spm, msg, &matchMsg);
                if (status == 1) {
                    if (SPMMatch_SetConfMatrix(spm->matcher, spm->confMatrix) == 0) {
                        CDispatcher_SendError2Router(spm->cdispatcher, s_081444b0);
                        status = 6;
                    } else if (MsgQueue_SendMsg(SPMMatch_GetQueue(spm->matcher), matchMsg, 0) != 0) {
                        SPMMsg_Free(&matchMsg);
                        CDispatcher_SendError2Router(spm->cdispatcher, s_081444dc);
                        if (StarRec_PAL_SemaWait(SPMConvert_GetDoneSema(spm->converter)) != 0) {
                            CDispatcher_SendError2Router(spm->cdispatcher, s_08144514);
                        }
                        status = 6;
                        ret = 0;
                    } else {
                        if (StarRec_PAL_SemaWait(SPMMatch_GetDoneSema(spm->matcher)) != 0) {
                            CDispatcher_SendError2Router(spm->cdispatcher, s_08144514);
                            status = 6;
                            ret = 0;
                        }
                        if (StarRec_PAL_SemaWait(SPMConvert_GetDoneSema(spm->converter)) != 0) {
                            CDispatcher_SendError2Router(spm->cdispatcher, s_08144514);
                            status = 6;
                            ret = 0;
                        }
                    }
                } else {
                    ret = 0;
                }
            }
        } else {
            ret = 0;
        }
        if (status == 1) {
            if (SPMCheck_GetState(spm->matcher) == 0) {
                CDispatcher_SendError2Router(spm->cdispatcher, s_08144540);
                status = 6;
            } else if (SPMConvert_GetState(spm->converter) == 0) {
                CDispatcher_SendError2Router(spm->cdispatcher, s_08144570);
                status = 6;
            } else if (SPMConvert_SetStatus(spm->converter, 1) != 1) {
                CDispatcher_SendError2Router(spm->cdispatcher, s_081445a0);
                status = 6;
            } else if (SPMMatch_SetStatus(spm->matcher, 1) != 1) {
                CDispatcher_SendError2Router(spm->cdispatcher, s_081445d4);
                status = 6;
            }
        }
    }
    if (status == 1) {
        spm->confMatrixPath = path;
    } else {
        if (path != 0) {
            internStarRec_PAL_free(path);
            path = 0;
        }
        if (spm->confMatrix != 0) {
            internStarRec_PAL_free(spm->confMatrix);
            spm->confMatrix = 0;
        }
        if (spm->confMatrixPath != 0) {
            internStarRec_PAL_free(spm->confMatrixPath);
            spm->confMatrixPath = 0;
        }
        if (SPMConvert_SetStatus(spm->converter, 0) != 1)
            CDispatcher_SendError2Router(spm->cdispatcher, s_08144604);
        if (SPMMatch_SetStatus(spm->matcher, 0) != 1)
            CDispatcher_SendError2Router(spm->cdispatcher, s_08144648);
    }
    if (BuildAndSendSimpleResp(spm->cdispatcher, status, msg) != 1) {
        ret = 1;
        CDispatcher_SendError2Router(spm->cdispatcher, s_0814468c);
    }
    return ret;
}
