/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "recogresult.h"

extern char s_081683fc[], s_0816fbb8[], s_0816fc20[], s_0816fc30[], s_0816fc90[], s_0816fc94[];

int RecogResult_AddWordConfs(struct Recog *recog, int index, struct DynString *text, int brackets)
{
    unsigned int count = 0;
    unsigned int i = 0;
    u16 *confs = 0;
    int ret = 0;

    if (recog == 0) {
        ret = RECOG_ERROR;
    } else if (recog->handle < 0) {
        ret = RECOG_ERROR;
    } else if (text == 0) {
        ret = RECOG_ERROR;
    } else {
        if (brackets == 1) {
            if (index != 0 && dynstring_append(text, s_0816fbb8) != 0)
                ret = RECOG_ERROR;
        }
        if (ret == 0) {
            if (DsrResult_Get(recog->handle, index, 1, &count) != 0) {
                SSDsr_SetErrorMsg(recog, s_081683fc, Dsr_GetErrorText(recog->handle));
                ret = RECOG_ERROR;
            } else if (DsrResult_Get(recog->handle, index, 6, &confs) != 0) {
                ret = RECOG_ERROR;
            } else {
                if (brackets == 1 && dynstring_append(text, s_0816fc20) != 0)
                    ret = RECOG_ERROR;
                if (count == 0 && dynstring_append(text, s_0816fc90) != 0)
                    ret = RECOG_ERROR;
                if (ret == 0) {
                    for (i = 0; i < count; i++) {
                        if (i != 0 && dynstring_append(text, s_0816fbb8) != 0) {
                            ret = RECOG_ERROR;
                            i = count;
                        }
                        if (ret == 0) {
                            if (confs == 0) {
                                ret = RECOG_ERROR;
                                i = count;
                            } else if (dynstring_append(text, s_0816fc94, confs[i]) != 0) {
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

