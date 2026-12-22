/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "recogresult.h"

extern char s_081683fc[], s_0816fbb8[], s_0816fc20[], s_0816fc30[], s_0816fc54[], s_0816fc5c[];

int RecogResult_AddTimes(struct Recog *recog, int index, struct DynString *text, int brackets)
{
    unsigned int count = 0;
    unsigned int i = 0;
    int *starts = 0;
    int *ends = 0;
    int ret = 0;

    if (recog == 0 || recog->handle < 0) {
        ret = RECOG_ERROR;
    } else if (text == 0) {
        ret = RECOG_ERROR;
    } else {
        if (brackets == 1) {
            if (index != 0 && dynstring_append(text, s_0816fbb8) != 0)
                ret = RECOG_ERROR;
        }
        if (ret == 0) {
            if (DsrResult_Get(recog->handle, index, 1, &count) != 0
                || DsrResult_Get(recog->handle, index, 3, &starts) != 0
                || DsrResult_Get(recog->handle, index, 4, &ends) != 0) {
                SSDsr_SetErrorMsg(recog, s_081683fc, Dsr_GetErrorText(recog->handle));
                ret = RECOG_ERROR;
            } else {
                if (brackets == 1 && dynstring_append(text, s_0816fc20) != 0)
                    ret = RECOG_ERROR;
                if (count == 0 && dynstring_append(text, s_0816fc54) != 0)
                    ret = RECOG_ERROR;
                if (ret == 0) {
                    for (i = 0; i < count; i++) {
                        if (i != 0 && dynstring_append(text, s_0816fbb8) != 0) {
                            ret = RECOG_ERROR;
                            i = count;
                        }
                        if (ret == 0) {
                            if (starts == 0 || ends == 0) {
                                ret = RECOG_ERROR;
                                i = count;
                            } else if (dynstring_append(text, s_0816fc5c, starts[i], ends[i]) != 0) {
                                ret = RECOG_ERROR;
                                i = count;
                            }
                        }
                    }
                }
                if (brackets == 1) {
                    if (ret == 0 && dynstring_append(text, s_0816fc30) != 0)
                        ret = RECOG_ERROR;
                }
            }
        }
    }
    return ret;
}

