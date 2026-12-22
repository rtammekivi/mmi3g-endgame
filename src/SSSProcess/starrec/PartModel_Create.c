/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "signal.h"

int PartModel_Create(struct PartModel **handle, int **map, struct FeatInfo *info)
{
    int f0 = info->f0;
    int f4 = info->f4;
    struct PartModel *model;

    model = *handle = internStarRec_PAL_calloc(1, sizeof(struct PartModel));
    if (model == 0)
        return 0xa510;
    if (map != 0) {
        *map = internStarRec_PAL_calloc(f4 + 1, sizeof(int));
        if (*map == 0) {
            PartModel_Free(handle, map);
            return 0xa510;
        }
    }
    model->ids = internStarRec_PAL_calloc(1, 820);
    if (model->ids == 0) {
        PartModel_Free(handle, map);
        return 0xa510;
    }
    model->f8 = info->f8;
    model->f12 = info->f12;
    model->f4 = f4;
    model->f0 = f0;
    return 0;
}
