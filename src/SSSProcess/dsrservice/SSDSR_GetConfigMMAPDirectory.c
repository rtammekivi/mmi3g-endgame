/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsrservice.h"

extern char s_08166b9c[], s_08166be8[], s_08166c24[], s_08166c60[], s_08166ca0[], s_08166ce0[], s_08166d18[],
    s_08166d58[];

int SSDSR_GetConfigMMAPDirectory(struct SSDsr *dsr, void *mgr, const char *key, char **out)
{
    int ret = DSR_ERROR;
    char *copy = 0;
    const char *value = 0;
    unsigned int size = 0;
    int err;

    if (dsr != 0 && dsr->router != 0) {
        if (dsr->params == 0) {
            CDispatcher_SendError2Router(dsr->router, s_08166b9c);
        } else if (mgr == 0) {
            CDispatcher_SendError2Router(dsr->router, s_08166be8);
        } else if (key == 0) {
            CDispatcher_SendError2Router(dsr->router, s_08166c24);
        } else if (out == 0) {
            CDispatcher_SendError2Router(dsr->router, s_08166c60);
        } else if (*out != 0) {
            CDispatcher_SendError2Router(dsr->router, s_08166ca0);
        } else {
            err = ConfigMgr_GetValueString(mgr, dsr->params->name, key, &value, &size);
            switch (err) {
            case 0:
                if (value != 0) {
                    copy = internStarRec_PAL_malloc(size + 1);
                    if (copy == 0) {
                        CDispatcher_SendError2Router(dsr->router, s_08166ce0);
                    } else if (StarRec_PAL_strncpy(copy, value, size) == 0) {
                        CDispatcher_SendError2Router(dsr->router, s_08166d18);
                    } else {
                        copy[size] = 0;
                        *out = copy;
                        ret = 0;
                    }
                }
                break;
            case 9:
                ret = 0;
                break;
            default:
                CDispatcher_SendError2Router(dsr->router, s_08166d58);
                break;
            }
        }
    }
    if (ret == DSR_ERROR) {
        if (copy != 0) {
            internStarRec_PAL_free(copy);
            copy = 0;
        }
    }
    return ret;
}
