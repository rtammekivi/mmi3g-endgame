#include <stdlib.h>
#include "resmgr.h"

i2c_ocb_t *i2c_ocb_calloc(resmgr_context_t *ctp, i2c_dev_t *dev)
{
    i2c_ocb_t *ocb;

    ocb = calloc(1, sizeof(*ocb));
    if (ocb != NULL && dev != NULL) {
        ocb->bus_speed = dev->bus_speed;
        return ocb;
    }
    free(ocb);
    return NULL;
}

void i2c_ocb_free(i2c_ocb_t *ocb)
{
    free(ocb);
}
