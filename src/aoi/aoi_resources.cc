#include "aoi_private.h"

__SRCVERSION("aoi_resources.cc $Rev$");

const AOResource_t *AoGetResources(const AOICtrl_t *ctrl, void *ctx)
{
    AOResourceAccess *ra;

    ra = (AOResourceAccess *)AoGetInterface(ctrl, "AOResourceAccess", AORESOURCEACCESS_VERSION, 0);
    if (ra == 0)
        return 0;
    return ra->GetResources(ctx);
}

int32_t AoSetResource(const AOICtrl_t *ctrl, void *ctx, const char *resource, const void *data)
{
    AOResourceAccess *ra;

    ra = (AOResourceAccess *)AoGetInterface(ctrl, "AOResourceAccess", AORESOURCEACCESS_VERSION, 0);
    if (ra == 0)
        return 0;
    return ra->SetResource(ctx, resource, data);
}
