#include <stdio.h>

#include "videotest.h"

void updateLayer(void)
{
    if (initialized) {
        if (layerEnabled)
            gf_layer_enable(layer);
        else
            gf_layer_disable(layer);
        if (gf_layer_update(layer, 0) != 0)
            fprintf(stderr, "error in gf_layer_enable\n");
    }
}
