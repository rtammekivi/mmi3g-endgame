/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "uar_syscalls.h"

extern char s_0815d2f8[], s_0815d334[], s_0815d384[], s_0815d3f0[], s_0815d450[], s_0815d458[], s_0815d4a4[],
    s_0815d530[], s_0815d550[], s_0815d5ac[], s_0815d5d4[], s_0815d5dc[], s_0815d5e0[], s_0815d63c[], s_0815d648[],
    s_0815d6a8[], s_0815d6b0[], s_0815d70c[], s_0815d768[], s_0815d798[], s_0815d7cc[], s_0815d7f8[], s_0815d83c[],
    s_0815d87c[], s_0815d884[], s_0815d890[], s_0815d8d8[], s_0815d928[], s_0815d964[], s_0815d9a8[], s_0815d9f0[],
    s_0815da34[], s_0815da74[], s_0815dabc[], s_0815db04[], s_0815db4c[], s_0815dba4[], s_0815dbfc[], s_0815dc5c[],
    s_0815dc94[], s_0815dcd0[], s_0815dd04[], s_0815dd10[], s_0815dd1c[], s_0815dd28[], s_0815dd3c[], s_0815dd50[],
    s_0815dd64[], s_0815dd74[], s_0815dda8[], s_0815dddc[], s_0815de14[], s_0815de44[], s_0815de4c[], s_0815de90[];

int uarSysCallRegisterSystemCalls(struct uar *uar)
{
    int ret;

    if (uar == 0) {
        ret = 4;
        uarError(0, 1, s_0815d2f8, s_0815d5ac, 166);
    } else if (uar->compParams->prefix == 0) {
        ret = 4;
        uarError(uar->cdispatcher, 1, s_0815d334, s_0815d5ac, 173);
    } else if (StarRec_PAL_strlen(uar->compParams->prefix) == 0) {
        ret = 4;
        uarError(uar->cdispatcher, 1, s_0815d384, s_0815d5ac, 179);
    } else {
        ret = CDispatcher_AddCtrlMsgListener(uar->cdispatcher, uar->compParams->instId, 12, uarSysCallCtrlReset, uar);
        if (ret != 0)
            uarError(uar->cdispatcher, 1, s_0815d3f0, s_0815d5ac, 192);
        else {
            uar->syscallPlay =
                internStarRec_PAL_malloc(StarRec_PAL_strlen(uar->compParams->prefix) + StarRec_PAL_strlen(s_0815d450) + 1);
            if (uar->syscallPlay == 0) {
                ret = 5;
                uarError(uar->cdispatcher, 1, s_0815d458, s_0815d5ac, 215);
            } else {
                *uar->syscallPlay = 0;
                StarRec_PAL_strcpy(uar->syscallPlay, uar->compParams->prefix);
                StarRec_PAL_strcat(uar->syscallPlay, s_0815d450);
                ret = CDispatcher_AddCallMsgListener(uar->cdispatcher, uar->compParams->instId, uar->syscallPlay,
                                                     s_0815d530, s_0815d4a4, uarSysCallPlayCallback, uar);
                if (ret != 0)
                    uarError(uar->cdispatcher, 1, s_0815d550, s_0815d5ac, 237);
            }
            uar->syscallStop =
                internStarRec_PAL_malloc(StarRec_PAL_strlen(uar->compParams->prefix) + StarRec_PAL_strlen(s_0815d5d4) + 1);
            if (uar->syscallStop == 0) {
                ret = 5;
                uarError(uar->cdispatcher, 1, s_0815d458, s_0815d5ac, 259);
            } else {
                *uar->syscallStop = 0;
                StarRec_PAL_strcpy(uar->syscallStop, uar->compParams->prefix);
                StarRec_PAL_strcat(uar->syscallStop, s_0815d5d4);
                ret = CDispatcher_AddCallMsgListener(uar->cdispatcher, uar->compParams->instId, uar->syscallStop,
                                                     s_0815d5dc, s_0815d4a4, uarSysCallStopCallback, uar);
                if (ret != 0)
                    uarError(uar->cdispatcher, 1, s_0815d5e0, s_0815d5ac, 281);
            }
            uar->syscallGetStatus = internStarRec_PAL_malloc(StarRec_PAL_strlen(uar->compParams->prefix) +
                                                             StarRec_PAL_strlen(s_0815d63c) + 1);
            if (uar->syscallGetStatus == 0) {
                ret = 5;
                uarError(uar->cdispatcher, 1, s_0815d458, s_0815d5ac, 304);
            } else {
                *uar->syscallGetStatus = 0;
                StarRec_PAL_strcpy(uar->syscallGetStatus, uar->compParams->prefix);
                StarRec_PAL_strcat(uar->syscallGetStatus, s_0815d63c);
                ret = CDispatcher_AddCallMsgListener(uar->cdispatcher, uar->compParams->instId, uar->syscallGetStatus,
                                                     s_0815d5dc, s_0815d4a4, uarSysCallGetStatusCallback, uar);
                if (ret != 0)
                    uarError(uar->cdispatcher, 1, s_0815d648, s_0815d5ac, 326);
            }
            uar->syscallWait = internStarRec_PAL_malloc(StarRec_PAL_strlen(uar->compParams->prefix) +
                                                        StarRec_PAL_strlen(s_0815d63c) + 1);
            if (uar->syscallWait == 0) {
                ret = 5;
                uarError(uar->cdispatcher, 1, s_0815d458, s_0815d5ac, 348);
            } else {
                *uar->syscallWait = 0;
                StarRec_PAL_strcpy(uar->syscallWait, uar->compParams->prefix);
                StarRec_PAL_strcat(uar->syscallWait, s_0815d6a8);
                ret = CDispatcher_AddCallMsgListener(uar->cdispatcher, uar->compParams->instId, uar->syscallWait,
                                                     s_0815d5dc, s_0815d4a4, uarSysCallWaitCallback, uar);
                if (ret != 0)
                    uarError(uar->cdispatcher, 1, s_0815d6b0, s_0815d5ac, 370);
                else {
                    ret = CDispatcher_AddAbrtMsgListener(uar->cdispatcher, uar->compParams->instId, uar->syscallWait,
                                                         uarAbortWaitCallback, uar);
                    if (ret != 0)
                        uarError(uar->cdispatcher, 1, s_0815d70c, s_0815d5ac, 384);
                }
            }
        }
    }
    return ret;
}

int uarSysCallCtrlReset(void *handle, struct GCFStruct *gcfstrct)
{
    struct uar *uar = 0;
    int ret = 0;
    struct GCFStruct *gcf = 0;

    if (handle == 0) {
        ret = 1;
        uarError(uar, 1, s_0815d768, s_0815d5ac, 438);
    } else {
        uar = handle;
        if (gcfstrct == 0) {
            ret = 1;
            uarError(uar->cdispatcher, 1, s_0815d798, s_0815d5ac, 448);
        } else if (gcfstrct->type != 5) {
            ret = 1;
            uarError(uar->cdispatcher, 1, s_0815d7cc, s_0815d5ac, 457);
        } else if (gcfstrct->ctrl == 12) {
            if (StarRec_PAL_MutexWait(uar->mutexLLAccess) != 0) {
                ret = 1;
                uarError(uar->cdispatcher, 1, s_0815d7f8, s_0815d5ac, 476);
            } else {
                int r = StarRec_LL_getFirst(uar->lstWaitSysCalls, &gcf);

                while (r == 0) {
                    if (StarRec_LL_remove(uar->lstWaitSysCalls, gcf) != 0) {
                        ret = 1;
                        uarError(uar->cdispatcher, 1, s_0815d83c, s_0815d5ac, 494);
                    } else if (GCFStruct_AppendIdentFV(gcf, s_0815d87c, s_0815d884) != 0) {
                        ret = 1;
                        GCFStruct_FreeGCFStruct(gcf);
                        uarError(uar->cdispatcher, 1, s_0815d890, s_0815d5ac, 507);
                    } else if (CDispatcher_SendGCFStruct2Router(uar->cdispatcher, gcf) != 0) {
                        ret = 1;
                        GCFStruct_FreeGCFStruct(gcf);
                        uarError(uar->cdispatcher, 1, s_0815d8d8, s_0815d5ac, 519);
                    }
                    r = StarRec_LL_getNext(uar->lstWaitSysCalls, &gcf);
                }
                if (StarRec_PAL_MutexSignal(uar->mutexLLAccess) != 0) {
                    ret = 1;
                    uarError(uar->cdispatcher, 1, s_0815d7f8, s_0815d5ac, 535);
                }
                if (uar->comConfig != 0) {
                    if (uar->comConfig->com != 0 && uar->comConfig->com->close(uar->comConfig->com) != 0) {
                        ret = 1;
                        uarError(uar->cdispatcher, 1, s_0815d928, s_0815d5ac, 552);
                    }
                    if (StarRec_PAL_MutexWait(uar->mutexCommConnect) != 0) {
                        ret = 1;
                        uarError(uar->cdispatcher, 1, s_0815d964, s_0815d5ac, 566);
                    } else if (StarRec_PAL_MutexSignal(uar->mutexCommConnect) != 0) {
                        ret = 1;
                        uarError(uar->cdispatcher, 1, s_0815d9a8, s_0815d5ac, 572);
                    }
                }
                if (uniAudioReaderStop(uar) == 1) {
                    ret = 1;
                    uarError(uar->cdispatcher, 1, s_0815d9f0, s_0815d5ac, 588);
                }
            }
        }
    }
    return ret;
}

int uarSysCallSvcComp_SendIdentFVResp(struct uar *uar, struct GCFStruct *callGCFStruct, const char *respFVName,
                                      const char *respFVValue)
{
    int ret = 0;
    struct GCFStruct *resp = 0;

    if (uar == 0) {
        ret = 1;
        uarError(0, 1, s_0815da34, s_0815d5ac, 1456);
    } else if (callGCFStruct == 0) {
        ret = 1;
        uarError(uar->cdispatcher, 1, s_0815da74, s_0815d5ac, 1462);
    } else if (respFVName == 0) {
        ret = 1;
        uarError(uar->cdispatcher, 1, s_0815dabc, s_0815d5ac, 1468);
    } else if (respFVValue == 0) {
        ret = 1;
        uarError(uar->cdispatcher, 1, s_0815db04, s_0815d5ac, 1474);
    } else if (GCFStruct_CreateRespHeader(callGCFStruct, &resp) != 0) {
        ret = 1;
        uarError(uar->cdispatcher, 1, s_0815db4c, s_0815d5ac, 1483);
    } else if (GCFStruct_AppendIdentFV(resp, respFVName, respFVValue) != 0) {
        ret = 1;
        GCFStruct_FreeGCFStruct(resp);
        uarError(uar->cdispatcher, 1, s_0815dba4, s_0815d5ac, 1493);
    } else if (CDispatcher_SendGCFStruct2Router(uar->cdispatcher, resp) != 0) {
        ret = 1;
        GCFStruct_FreeGCFStruct(resp);
        uarError(uar->cdispatcher, 1, s_0815dbfc, s_0815d5ac, 1503);
    }
    return ret;
}

int uarSysCallGetStatusCallback(void *handle, struct GCFStruct *gcfstrct)
{
    struct uar *uar = 0;
    int ret = 0;
    const char *error;

    if (handle == 0) {
        ret = 1;
        uarError(uar, 1, s_0815dc5c, s_0815d5ac, 1074);
    } else {
        uar = handle;
        if (gcfstrct == 0) {
            ret = 1;
            uarError(uar->cdispatcher, 1, s_0815dc94, s_0815d5ac, 1084);
        } else if (gcfstrct->type != 1) {
            ret = 1;
            uarError(uar->cdispatcher, 1, s_0815dcd0, s_0815d5ac, 1092);
        } else {
            switch (uarGetStatus(uar)) {
            case 0:
                error = s_0815dd04;
                break;
            case 1:
                error = s_0815dd10;
                break;
            case 2:
                error = s_0815dd1c;
                break;
            case 3:
                error = s_0815dd28;
                break;
            case 4:
                error = s_0815dd3c;
                break;
            case 5:
                error = s_0815dd50;
                break;
            case 6:
                error = s_0815dd64;
                break;
            default:
                error = s_0815dd04;
                uarError(uar->cdispatcher, 1, s_0815dd74, s_0815d5ac, 1133);
                break;
            }
            if (uarSysCallSvcComp_SendIdentFVResp(uar, gcfstrct, s_0815d87c, error) != 0)
                ret = 1;
        }
    }
    return ret;
}

int uarSysCallStopCallback(void *handle, struct GCFStruct *gcfstrct)
{
    struct uar *uar = 0;
    int ret = 0;
    const char *error;

    if (handle == 0) {
        ret = 1;
        uarError(uar, 1, s_0815dda8, s_0815d5ac, 966);
    } else {
        uar = handle;
        if (gcfstrct == 0) {
            ret = 1;
            uarError(uar->cdispatcher, 1, s_0815dddc, s_0815d5ac, 976);
        } else if (gcfstrct->type != 1) {
            ret = 1;
            uarError(uar->cdispatcher, 1, s_0815de14, s_0815d5ac, 984);
        } else {
            switch (uniAudioReaderStop(uar)) {
            case 0:
                error = s_0815dd10;
                break;
            case 5:
                error = s_0815de44;
                break;
            case 1:
                error = s_0815dd04;
                uarError(uar->cdispatcher, 1, s_0815de4c, s_0815d5ac, 1006);
                break;
            default:
                error = s_0815dd04;
                uarError(uar->cdispatcher, 1, s_0815de90, s_0815d5ac, 1012);
                break;
            }
            if (uarSysCallSvcComp_SendIdentFVResp(uar, gcfstrct, s_0815d87c, error) != 0)
                ret = 1;
        }
    }
    return ret;
}
