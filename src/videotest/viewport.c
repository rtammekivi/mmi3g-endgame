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

void setInputViewport(int print, InputViewport viewport)
{
    inputDimension.processor = viewport.processor;
    if (print)
        printf("Set input dimension to width: %i height: %i\n", inputDimension.w, inputDimension.h);
    if (devctlVideoCtrl(DCMD_VIDEO_INPUT_DIMENSION, &inputDimension, sizeof(inputDimension)) != 1)
        perror("error: devctlVideoCtrl error");
    if (print)
        printf("Set input viewport to x: %i y: %i width: %i height: %i\n", viewport.x, viewport.y, viewport.w,
               viewport.h);
    if (devctlVideoCtrl(DCMD_VIDEO_INPUT_VIEWPORT, &viewport, sizeof(viewport)) != 1)
        perror("error: devctlVideoCtrl error");
}

void setOutputViewport(OutputViewport viewport, int print)
{
    Size size = {viewport.w, viewport.h};

    if (print)
        printf("Set output dimension to width: %i height: %i\n", size.w, size.h);
    gf_vcap_set_output_dimensions(vcap, size.w, size.h);
    if (gf_vcap_update(vcap, 0) != 0)
        fprintf(stderr, "gf_vcap_update error \n");
    if (print)
        printf("Set output viewport to x: %i y: %i width: %i height: %i\n", viewport.x, viewport.y, viewport.w,
               viewport.h);
    gf_layer_set_dst_viewport(layer, viewport.x, viewport.y, viewport.w - 1, viewport.h - 1);
    if (gf_layer_update(layer, 0) != 0)
        fprintf(stderr, "error in gf_layer_set_dst_viewport\n");
}
