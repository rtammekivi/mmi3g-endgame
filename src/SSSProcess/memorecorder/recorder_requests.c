/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "recorder.h"

extern char s_0814acec[], s_0814e16c[], s_0814f7f8[], s_0814ffe8[], s_0815113c[], s_081511d8[], s_0815120c[],
    s_08151248[], s_0815127c[], s_081512b8[], s_081512f0[], s_08151314[], s_08151350[], s_08151388[], s_081513c4[],
    s_081513fc[], s_08151438[], s_08151470[], s_081514b0[], s_081514e8[], s_08151510[], s_08151550[], s_0815158c[],
    s_081515c8[], s_081515fc[], s_08151634[], s_08151668[], s_081516a4[], s_081516d8[], s_081516fc[], s_08151738[],
    s_08151770[], s_081517a8[], s_081517dc[], s_08151818[], s_0815184c[], s_08151888[], s_081518c0[], s_081518fc[],
    s_08151934[], s_08151968[], s_081519a4[], s_081519d8[], s_08151a10[], s_08151a44[], s_08151a80[], s_08151ab4[],
    s_08151aec[], s_08151b24[], s_08151b5c[], s_08151b98[], s_08151bd0[], s_08151c10[], s_08151c48[], s_08151c8c[],
    s_08151cc8[];

int sRecorder_CBPause(void *param, struct GCFStruct *call)
{
    struct sRecorder *rec = param;
    int ret = 0;
    struct GCFStruct *resp = 0;
    const char *error = s_0814e16c;

    if (rec == 0) {
        CDC_ThrowMsg(0, s_081511d8, s_0814acec, 11057, 1, 1);
        ret = 1;
    } else if (call == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0815120c, s_0814acec, 11063, 1, 1);
        ret = 1;
    } else if (call->type != 1) {
        CDC_ThrowMsg(rec->cdispatcher, s_08151248, s_0814acec, 11069, 1, 1);
        ret = 1;
    } else if (GCFStruct_CreateRespHeader(call, &resp) != 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0815127c, s_0814acec, 11078, 1, 1);
        ret = 1;
    } else {
        if (StarRec_PAL_MutexWait(rec->mutex) != 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_081512b8, s_0814acec, 11089, 1, 1);
            error = s_0814ffe8;
        } else {
            if (rec->state != 1 && rec->state != 2) {
                CDC_ThrowMsg(rec->cdispatcher, s_081512f0, s_0814acec, 11101, 1, 1);
                error = s_0814ffe8;
            } else {
                rec->stateSaved = rec->state;
                if (sRecorder_StateSetAndTrigger(rec, 3) != 0) {
                    CDC_ThrowMsg(rec->cdispatcher, s_08151314, s_0814acec, 11117, 1, 1);
                    error = s_0814ffe8;
                }
            }
            if (StarRec_PAL_MutexSignal(rec->mutex) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_08151350, s_0814acec, 11127, 1, 1);
                error = s_0814ffe8;
            }
        }
        if (sRecorder_GCFSendResponse(rec, &resp, error) != 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_08151388, s_0814acec, 11137, 1, 1);
            ret = 1;
        }
        if (ret != 0 && resp != 0)
            GCFStruct_FreeGCFStruct(resp);
    }
    return ret;
}

int sRecorder_CBContinue(void *param, struct GCFStruct *call)
{
    struct sRecorder *rec = param;
    int ret = 0;
    struct GCFStruct *resp = 0;
    const char *error = s_0814e16c;

    if (rec == 0) {
        CDC_ThrowMsg(0, s_081513c4, s_0814acec, 11199, 1, 1);
        ret = 1;
    } else if (call == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_081513fc, s_0814acec, 11205, 1, 1);
        ret = 1;
    } else if (call->type != 1) {
        CDC_ThrowMsg(rec->cdispatcher, s_08151438, s_0814acec, 11211, 1, 1);
        ret = 1;
    } else if (GCFStruct_CreateRespHeader(call, &resp) != 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_08151470, s_0814acec, 11220, 1, 1);
        ret = 1;
    } else {
        if (StarRec_PAL_MutexWait(rec->mutex) != 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_081514b0, s_0814acec, 11231, 1, 1);
            error = s_0814ffe8;
        } else {
            if (rec->state != 3) {
                CDC_ThrowMsg(rec->cdispatcher, s_081514e8, s_0814acec, 11242, 1, 1);
                error = s_0814ffe8;
            } else {
                if (sRecorder_StateSetAndTrigger(rec, rec->stateSaved) != 0) {
                    CDC_ThrowMsg(rec->cdispatcher, s_08151510, s_0814acec, 11253, 1, 1);
                    error = s_0814ffe8;
                }
            }
            if (StarRec_PAL_MutexSignal(rec->mutex) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_08151550, s_0814acec, 11263, 1, 1);
                error = s_0814ffe8;
            }
        }
        if (sRecorder_GCFSendResponse(rec, &resp, error) != 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_0815158c, s_0814acec, 11273, 1, 1);
            ret = 1;
        }
        if (ret != 0 && resp != 0)
            GCFStruct_FreeGCFStruct(resp);
    }
    return ret;
}

int sRecorder_CBStop(void *param, struct GCFStruct *call)
{
    struct sRecorder *rec = param;
    int ret = 0;
    struct GCFStruct *resp = 0;
    const char *error = s_0814e16c;

    if (rec == 0) {
        CDC_ThrowMsg(0, s_081515c8, s_0814acec, 11335, 1, 1);
        ret = 1;
    } else if (call == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_081515fc, s_0814acec, 11341, 1, 1);
        ret = 1;
    } else if (call->type != 1) {
        CDC_ThrowMsg(rec->cdispatcher, s_08151634, s_0814acec, 11347, 1, 1);
        ret = 1;
    } else if (GCFStruct_CreateRespHeader(call, &resp) != 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_08151668, s_0814acec, 11356, 1, 1);
        ret = 1;
    } else {
        if (StarRec_PAL_MutexWait(rec->mutex) != 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_081516a4, s_0814acec, 11367, 1, 1);
            error = s_0814ffe8;
        } else {
            if (rec->state != 1 && rec->state != 2 && rec->state != 3) {
                CDC_ThrowMsg(rec->cdispatcher, s_081516d8, s_0814acec, 11380, 1, 1);
                error = s_0814ffe8;
            } else {
                if (sRecorder_StateSetAndTrigger(rec, 4) != 0) {
                    CDC_ThrowMsg(rec->cdispatcher, s_081516fc, s_0814acec, 11391, 1, 1);
                    error = s_0814ffe8;
                }
            }
            if (StarRec_PAL_MutexSignal(rec->mutex) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_08151738, s_0814acec, 11401, 1, 1);
                error = s_0814ffe8;
            }
        }
        if (sRecorder_GCFSendResponse(rec, &resp, error) != 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_08151770, s_0814acec, 11411, 1, 1);
            ret = 1;
        }
        if (ret != 0 && resp != 0)
            GCFStruct_FreeGCFStruct(resp);
    }
    return ret;
}

int sRecorder_CBAbort(void *param, struct GCFStruct *call)
{
    struct sRecorder *rec = param;
    int ret = 0;
    struct GCFStruct *resp = 0;
    const char *error = s_0814e16c;
    int wait = 0;

    if (rec == 0) {
        CDC_ThrowMsg(0, s_081517a8, s_0814acec, 11474, 1, 1);
        ret = 1;
    } else if (call == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_081517dc, s_0814acec, 11480, 1, 1);
        ret = 1;
    } else if (call->type != 1) {
        CDC_ThrowMsg(rec->cdispatcher, s_08151818, s_0814acec, 11486, 1, 1);
        ret = 1;
    } else if (GCFStruct_CreateRespHeader(call, &resp) != 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0815184c, s_0814acec, 11495, 1, 1);
        ret = 1;
    } else {
        if (StarRec_PAL_MutexWait(rec->mutex) != 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_08151888, s_0814acec, 11506, 1, 1);
            error = s_0814ffe8;
        } else {
            if (rec->state != 0) {
                if (sRecorder_StateSetAndTrigger(rec, 6) != 0) {
                    CDC_ThrowMsg(rec->cdispatcher, s_081518c0, s_0814acec, 11522, 1, 1);
                    error = s_0814ffe8;
                } else
                    wait = 1;
            }
            if (StarRec_PAL_MutexSignal(rec->mutex) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_081518fc, s_0814acec, 11540, 1, 1);
                error = s_0814ffe8;
            }
            if (wait == 1 && StarRec_PAL_strcmp(s_0814e16c, error) == 0) {
                if (StarRec_PAL_SemaWait(rec->semaIdle) != 0) {
                    CDC_ThrowMsg(rec->cdispatcher, s_08151934, s_0814acec, 11553, 1, 1);
                    error = s_0814ffe8;
                }
            }
        }
        if (sRecorder_GCFSendResponse(rec, &resp, error) != 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_08151968, s_0814acec, 11565, 1, 1);
            ret = 1;
        }
        if (ret != 0 && resp != 0)
            GCFStruct_FreeGCFStruct(resp);
    }
    return ret;
}

int sRecorder_CBWait(void *param, struct GCFStruct *call)
{
    struct sRecorder *rec = param;
    int send = 1;
    int ret = 0;
    struct GCFStruct *resp = 0;
    const char *error = s_0814e16c;

    if (rec == 0) {
        CDC_ThrowMsg(0, s_081519a4, s_0814acec, 11628, 1, 1);
        ret = 1;
    } else if (call == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_081519d8, s_0814acec, 11634, 1, 1);
        ret = 1;
    } else if (call->type != 1) {
        CDC_ThrowMsg(rec->cdispatcher, s_08151a10, s_0814acec, 11640, 1, 1);
        ret = 1;
    } else if (GCFStruct_CreateRespHeader(call, &resp) != 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_08151a44, s_0814acec, 11649, 1, 1);
        ret = 1;
    } else {
        if (StarRec_PAL_MutexWait(rec->mutex) != 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_08151a80, s_0814acec, 11660, 1, 1);
            error = s_0814ffe8;
        } else {
            if (rec->response != 0)
                error = s_0814ffe8;
            else if (rec->state != 0) {
                rec->response = resp;
                send = 0;
            }
            if (StarRec_PAL_MutexSignal(rec->mutex) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_08151ab4, s_0814acec, 11694, 1, 1);
                error = s_0814ffe8;
            }
        }
        if (send == 1) {
            if (sRecorder_GCFSendResponse(rec, &resp, error) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_08151aec, s_0814acec, 11706, 1, 1);
                ret = 1;
            }
        }
        if (ret != 0 && resp != 0)
            GCFStruct_FreeGCFStruct(resp);
    }
    return ret;
}

int sRecorder_CBGetState(void *param, struct GCFStruct *call)
{
    struct sRecorder *rec = param;
    int ret = 0;
    struct GCFStruct *resp = 0;
    const char *error = s_0814e16c;
    unsigned int time = 0;

    if (rec == 0) {
        CDC_ThrowMsg(0, s_08151b24, s_0814acec, 11770, 1, 1);
        ret = 1;
    } else if (call == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_08151b5c, s_0814acec, 11776, 1, 1);
        ret = 1;
    } else if (call->type != 1) {
        CDC_ThrowMsg(rec->cdispatcher, s_08151b98, s_0814acec, 11782, 1, 1);
        ret = 1;
    } else if (GCFStruct_CreateRespHeader(call, &resp) != 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_08151bd0, s_0814acec, 11791, 1, 1);
        ret = 1;
    } else {
        if (StarRec_PAL_MutexWait(rec->mutex) != 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_08151c10, s_0814acec, 11802, 1, 1);
            error = s_0814ffe8;
        } else {
            if (rec->state != 0)
                error = s_0814f7f8;
            else if (sRecorder_PersDataGetTimeMemos(rec, &time) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_08151c48, s_0814acec, 11822, 1, 1);
                error = s_0814ffe8;
            } else if (time >= rec->maxTimeMemos)
                error = s_0815113c;
            if (StarRec_PAL_MutexSignal(rec->mutex) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_08151c8c, s_0814acec, 11840, 1, 1);
                error = s_0814ffe8;
            }
        }
        if (sRecorder_GCFSendResponse(rec, &resp, error) != 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_08151cc8, s_0814acec, 11850, 1, 1);
            ret = 1;
        }
        if (ret != 0 && resp != 0)
            GCFStruct_FreeGCFStruct(resp);
    }
    return ret;
}
