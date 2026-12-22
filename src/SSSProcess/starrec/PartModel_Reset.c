/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "signal.h"

struct PartTable {
    int f0;
    int f4;
    int f8;
    int f12;
    int f16;
    int f20;
    int f24;
    int f28[72];
    int f316[72];
    int f604[37];
    int f752[17];
};

int PartModel_Reset(struct PartModel *model)
{
    struct PartTable *table = (struct PartTable *)model->ids;
    int none;
    int i;

    table->f0 = 72;
    table->f4 = 72;
    for (i = 0; i < 72; i++) {
        table->f28[i] = 0;
        table->f316[i] = 0;
    }
    none = 59;
    table->f28[none] = 37;
    table->f12 = 0;
    for (i = 0; i < 37; i++)
        table->f604[i] = none;
    table->f24 = 17;
    table->f316[none] = 17;
    table->f8 = 0;
    table->f16 = none;
    table->f20 = none;
    for (i = 0; i < 17; i++)
        table->f752[i] = none;
    return 0;
}
