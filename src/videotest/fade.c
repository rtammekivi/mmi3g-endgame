#include <stdio.h>
#include <string.h>

#include "videotest.h"

void fadeVideo(void)
{
    gf_alpha_t alpha;
    int i;

    memset(&alpha, 0, sizeof(alpha));
    printf("fading video from bright to dark...\n");
    for (i = 255; i >= 0; i--) {
        alpha.mode = 0x40102;
        alpha.m1 = i;
        gf_layer_set_blending(layer, &alpha);
        gf_layer_update(layer, 0);
    }
    printf("fading video from dark to bright...\n");
    for (i = 0; i <= 254; i++) {
        alpha.mode = 0x40102;
        alpha.m1 = i;
        gf_layer_set_blending(layer, &alpha);
        gf_layer_update(layer, 0);
    }
}
