/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gcfgdm.h"

int SSSConfigMgr_Request(const char *path, void **c);
int SSSConfigMgr_Free(void **c);
int ConfigMgr_GetValueIntegerElem(void *c, const char *section, const char *key, int index, void *value);
int GcfGdmData_ClearParams(struct GdmData *d) __asm__("FUN_0804d9c0");
int GcfGdm_GetInitPath(char **dst, void *cfg, const char *key) __asm__("FUN_0804da60");

extern const char str_initData[] __asm__("s_0811bff0");
extern const char str_gddpath[] __asm__("s_0811c0dc");
extern const char str_gdbpath[] __asm__("s_0811c0e4");
extern const char str_gddname[] __asm__("s_0811c0c4");
extern const char str_gdbname[] __asm__("s_0811c0cc");
extern const char str_timeout[] __asm__("s_0811c0d4");

int GcfGdmData_LoadConfig(struct GdmData *d) __asm__("FUN_0804edb8");

int GcfGdmData_LoadConfig(struct GdmData *d)
{
    int ret = 0;
    void *cfg = 0;
    int timeout = 0;

    if (d == 0 || d->params == 0 || d->name == 0) {
        ret = 1;
    } else if (GcfGdmData_ClearParams(d) != 0) {
        ret = 1;
    } else {
        StarRec_PAL_MutexWait(d->mutex);
        if (SSSConfigMgr_Request(d->name[1], &cfg) != 0) {
            ret = 1;
        } else {
            if (GcfGdm_GetInitPath(&d->params->f0, cfg, str_gddpath) != 0)
                ret = 1;
            else if (GcfGdm_GetInitPath(&d->params->f4, cfg, str_gdbpath) != 0)
                ret = 1;
            else if (GcfGdm_GetInitPath(&d->params->f8, cfg, str_gddname) != 0)
                ret = 1;
            else if (GcfGdm_GetInitPath(&d->params->f12, cfg, str_gdbname) != 0)
                ret = 1;
            else if (ConfigMgr_GetValueIntegerElem(cfg, str_initData, str_timeout, 0, &timeout) == 0)
                d->params->timeout = timeout;
            if (SSSConfigMgr_Free(&cfg) != 0)
                ret = 1;
        }
        StarRec_PAL_MutexSignal(d->mutex);
    }
    return ret;
}
