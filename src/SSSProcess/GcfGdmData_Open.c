/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gcfgdm.h"

int GcfGdm_ReadFile(const char *dir, const char *file, char **buf, unsigned int *len) __asm__("FUN_0804db28");
void internStarRec_PAL_free(void *p);
int GDM_Create(int *handle, struct GdmParams *params, void *arg) __asm__("FUN_08050104");
int dynstring_append(void *ds, const char *fmt, ...);

extern char s_0811c044[], s_0811c06c[], s_0811c080[], s_0811c090[], s_0811c0a4[], s_0811c0b4[];

static inline int loadFiles(struct GdmData *data)
{
    int err = 0;

    if (data == 0) {
        err = 1;
    } else if (data->params->f8 != 0) {
        if (GcfGdm_ReadFile(data->params->f0, data->params->f8, &data->params->f16, &data->params->f24) != 0) {
            err = 1;
        } else if (data->params->f12 != 0) {
            if (GcfGdm_ReadFile(data->params->f4, data->params->f12, &data->params->f20, &data->params->f28) != 0) {
                err = 1;
            }
        } else {
            if (data->params->f20 != 0) {
                internStarRec_PAL_free(data->params->f20);
                data->params->f20 = 0;
            }
            data->params->f28 = 0;
        }
    } else {
        if (data->params->f16 != 0) {
            internStarRec_PAL_free(data->params->f16);
            data->params->f16 = 0;
        }
        data->params->f24 = 0;
        err = 1;
    }
    return err;
}

int GcfGdmData_Open(struct GdmData *data, void *arg, int *outErr, void *errStr) __asm__("FUN_0804ea54");

int GcfGdmData_Open(struct GdmData *data, void *arg, int *outErr, void *errStr)
{
    int ret = 0;
    int handle = 0;

    if (data == 0 || outErr == 0 || errStr == 0) {
        ret = 1;
    } else {
        StarRec_PAL_MutexWait(data->mutex);
        if (data->handle != 0) {
            ret = 1;
        } else {
            if ((ret = loadFiles(data)) != 0) {
                *outErr = 4;
            } else {
                int rc = GDM_Create(&handle, data->params, arg);
                *outErr = rc;
                if (rc != 0) {
                    ret = 1;
                    data->handle = 0;
                } else {
                    data->handle = handle;
                }
            }
            if (ret != 0) {
                if (dynstring_append(errStr, s_0811c044) != 0) {
                    *outErr = 23;
                    ret = 1;
                }
                if (data->params->f0 != 0 && data->params->f8 != 0) {
                    if (dynstring_append(errStr, s_0811c06c, data->params->f0, data->params->f8) != 0) {
                        *outErr = 23;
                        ret = 1;
                    }
                } else {
                    if (dynstring_append(errStr, s_0811c080) != 0) {
                        *outErr = 23;
                        ret = 1;
                    }
                }
                if (data->params->f4 != 0 && data->params->f12 != 0) {
                    if (dynstring_append(errStr, s_0811c090, data->params->f4, data->params->f12) != 0) {
                        *outErr = 23;
                        ret = 1;
                    }
                } else {
                    if (dynstring_append(errStr, s_0811c0a4) != 0) {
                        *outErr = 23;
                        ret = 1;
                    }
                }
                if (dynstring_append(errStr, s_0811c0b4, data->params->timeout) != 0) {
                    *outErr = 23;
                    ret = 1;
                }
            }
        }
        StarRec_PAL_MutexSignal(data->mutex);
    }
    return ret;
}
