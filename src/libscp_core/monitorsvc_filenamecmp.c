#include "scp.h"

void CDC_ThrowMsg(void *d, const char *text, const char *file, int line, int type, int ret);
int sMonitorSvc_ToFileNameCmp(const char **data, const char *name) __asm__("FUN_0001887c");

int sMonitorSvc_ToFileNameCmp(const char **data, const char *name)
{
    int ret = -1;

    if (data == NULL) {
        CDC_ThrowMsg(NULL, "sMonitorSvc_ToFileNameCmp(): invalid parameter \"pvToFileData\".",
                     "sss/SW/monitorservice/monitorsvc.c", 2194, 1, 1);
    } else if (name == NULL) {
        CDC_ThrowMsg(NULL, "sMonitorSvc_ToFileNameCmp(): invalid parameter \"pFileName\".",
                     "sss/SW/monitorservice/monitorsvc.c", 2199, 1, 1);
    } else {
        ret = StarRec_PAL_strcmp(*data, name);
    }
    return ret;
}
