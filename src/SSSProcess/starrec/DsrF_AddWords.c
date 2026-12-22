/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsr.h"

int Srec_FindModel(void *srec, const char *name, int *index) __asm__("FUN_080b5cc4");
int DsrF_ReportModel(int code, char *message, const char *name) __asm__("FUN_080af078");
int Srec_AddWords(void *srec, int index, int no, const char *text, const char *value) __asm__("FUN_080bce0c");
int Srec_AddNet(void *srec, int index, const char *text, const char *value) __asm__("FUN_080bda0c");
int DsrF_AddWords(int handle, const char *name, const char *text, const char *value) __asm__("FUN_080af350");

int DsrF_AddWords(int handle, const char *name, const char *text, const char *value)
{
    int ret = DsrF_CheckState(handle, 4, 11, 13, DSR_END_STATES);
    void *srec;
    int index;
    int type;
    int err;

    if (ret == 0) {
        srec = DSR_handles[handle]->srec;
        if (name == 0 || text == 0 || value == 0)
            ret = -20;
        if (ret == 0) {
            type = Srec_FindModel(srec, name, &index);
            if (type == 5)
                err = Srec_AddWords(srec, index, -1, text, value);
            else if (type == 7 || type == 11)
                err = Srec_AddNet(srec, index, text, value);
            else if (type < 0)
                err = -21;
            else
                err = 0;
            switch (err) {
            case 0:
            case -5:
            case -21:
                ret = err;
                break;
            default:
                ret = -30000;
                break;
            }
        }
        ret = DsrF_ReportModel(ret, DSR_handles[handle]->message, name);
        DsrParam_MutexSignal(DSR_handles[handle]->mutex);
    }
    return ret;
}
