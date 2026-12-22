/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsrservice.h"

extern char s_08171580[], s_081715bc[], s_08169978[], s_0816a0d8[], s_08171610[], s_08171650[];

int SetErrorIdentInRespGCFStruct(struct SSDsr *dsr, const char *value)
{
    void *fv = 0;
    void *values;

    if (dsr == 0)
        return DSR_ERROR;
    if (value == 0) {
        CDispatcher_SendError2Router(dsr->router, s_08171580);
        StarRec_PAL_MutexSignal(dsr->lock);
        return DSR_ERROR;
    }
    if (dsr->response == 0) {
        CDispatcher_SendError2Router(dsr->router, s_081715bc);
        StarRec_PAL_MutexSignal(dsr->lock);
        return DSR_ERROR;
    }
    values = ((struct DsrResponse *)dsr->response)->values;
    if (GCFStruct_GetNextFV4Name(values, s_08169978, &fv) != 0) {
        fv = 0;
        if (GCFStruct_GetNextFV4Name(values, s_0816a0d8, &fv) != 0) {
            if (dsr->response != 0) {
                GCFStruct_FreeGCFStruct(dsr->response);
                dsr->response = 0;
            }
            StarRec_PAL_MutexSignal(dsr->lock);
            CDispatcher_SendError2Router(dsr->router, s_08171610);
            return DSR_ERROR;
        }
    }
    if (GCFStruct_SetFV_Value(fv, 1, value) != 0) {
        if (dsr->response != 0) {
            GCFStruct_FreeGCFStruct(dsr->response);
            dsr->response = 0;
        }
        StarRec_PAL_MutexSignal(dsr->lock);
        CDispatcher_SendError2Router(dsr->router, s_08171650);
        return DSR_ERROR;
    }
    return 0;
}
