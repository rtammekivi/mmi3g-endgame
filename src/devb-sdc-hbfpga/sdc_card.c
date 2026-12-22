#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "log.h"
#include "sdc_card.h"

uint32_t sdc_size(sdc_t *sdc)
{
    ASSERT(sdc != NULL);
    return sdc->info.blk_count;
}

uint32_t sdc_blk_size(sdc_t *sdc)
{
    ASSERT(sdc != NULL);
    return sdc->info.blk_size;
}

const char *sdc_vend_id(sdc_t *sdc)
{
    ASSERT(sdc != NULL);
    return sdc->info.name[0] ? sdc->info.name : "sdc";
}

char *sdc_prod_rev(sdc_t *sdc)
{
    static char rev[4];

    ASSERT(sdc != NULL);
    snprintf(rev, sizeof(rev), "%d.%d", sdc->info.rev >> 4, sdc->info.rev & 0xf);
    return rev;
}

int sdc_vend_spc(sdc_t *sdc)
{
    ASSERT(sdc != NULL);
    return sdc->info.oemid;
}
