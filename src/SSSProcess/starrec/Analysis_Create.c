/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "signal.h"

extern const float d_0817ae30[];

int StarRec_PAL_FFTInit_Float(int *fft, int inverse, int size);
int Analysis_Create(int hop, struct PreFilter **analysis, struct Features **features) __asm__("FUN_0810d0fc");

int Analysis_Create(int hop, struct PreFilter **analysis, struct Features **features)
{
    char name[] = "dsrAnalysisInit";
    struct PreFilter *a;
    struct Features *buffer;
    unsigned int size;
    int ret = 0;
    const float *config;

    if (analysis == 0 || features == 0) {
        ret = 2;
        goto done;
    }
    if (*analysis != 0 && *features != 0) {
        ret = 3;
        goto done;
    }
    a = 0;
    buffer = 0;
    config = d_0817ae30;
    size = (unsigned int)config[1];
    if (hop <= 0 || hop > (int)config[3])
        ret = 4;
    if (ret == 0) {
        buffer = internStarRec_PAL_calloc(1, sizeof(struct Features));
        if (buffer != 0)
            buffer->data = internStarRec_PAL_calloc((size >> 1) + 1, 8);
        a = internStarRec_PAL_calloc(1, sizeof(struct PreFilter));
        if (a != 0) {
            a->hop = hop;
            a->size = size;
            a->window = config + (int)config[0];
            a->work = internStarRec_PAL_calloc(size + 1, 4);
            a->state = internStarRec_PAL_calloc(size, 4);
        }
        if (buffer == 0 || buffer->data == 0 || a == 0 || a->work == 0 || a->state == 0)
            ret = 1;
    }
    if (ret == 0) {
        if (StarRec_PAL_FFTInit_Float(&a->fft, 0, size) != 0)
            ret = 5;
    }
    if (ret == 0)
        PreFilter_Reset(a);
    else
        FftWork_Free((struct FftWork **)&a, (void ***)&buffer);
    *analysis = a;
    *features = buffer;

done:
    return ret;
}
