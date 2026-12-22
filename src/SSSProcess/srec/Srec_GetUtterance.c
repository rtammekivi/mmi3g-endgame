/* asmtree-cflags: -gcc=3.4 -O0 */
#include "srec.h"

int avn_Init(void **norm);
int avn_ComputeMax(void *norm, short *samples, int count);
int avn_ComputeScalFact(void *norm, float level);
float avn_GetScaleFact(void *norm);
int avn_Scale(float factor, short *samples, int count);
void avn_DeInit(void **norm);
short *Srec_GetUtterance(struct Srec *srec, int *count, int level) __asm__("FUN_080c0f34");

short *Srec_GetUtterance(struct Srec *srec, int *count, int level)
{
    int nsamples = srec->nsamples;
    short *samples = srec->samples;

    if (level >= 0) {
        void *norm = 0;
        int error = avn_Init(&norm);
        short *data = samples;
        int left = nsamples;
        int size = srec->frameSize * 5;

        while (!error && left > 0) {
            int n = size < left ? size : left;

            error = avn_ComputeMax(norm, data, n);
            left -= n;
            data += n;
        }
        if (!error)
            error = avn_ComputeScalFact(norm, level);
        if (!error)
            error = avn_Scale(avn_GetScaleFact(norm), samples, nsamples);
        avn_DeInit(&norm);
    }
    *count = nsamples;
    return samples;
}
