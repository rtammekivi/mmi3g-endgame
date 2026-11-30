/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "dmldevlist.h"

int DmlMgrDeviceList_SetInfo(struct DmlMgrModelInfo *info, const char *vendor, const char *model, const char *version)
{
    int ok = 1;

    if (info == 0)
        ok = 0;
    else if (vendor == 0)
        ok = 0;
    else if (model == 0)
        ok = 0;
    else if (version == 0)
        ok = 0;
    else if (StarRec_PAL_strlen(vendor) > 127)
        ok = 0;
    else if (StarRec_PAL_strlen(model) > 127)
        ok = 0;
    else if (StarRec_PAL_strlen(version) > 127)
        ok = 0;
    else {
        StarRec_PAL_memset(info, 0, sizeof(*info));
        StarRec_PAL_strcpy(info->vendor, vendor);
        StarRec_PAL_strcpy(info->model, model);
        StarRec_PAL_strcpy(info->version, version);
    }
    return ok;
}
