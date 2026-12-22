/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "segment.h"

void seg_UpdateThreshold(struct Segmenter *seg)
{
    int noise;
    int speech;

    if (seg->noiseCount == 0)
        noise = seg_EnergyToDb(seg->current->energy);
    else
        noise = seg_EnergyToDb(seg->noiseEnergy) - seg_EnergyToDb(seg->noiseCount);
    if (seg->speechCount == 0)
        speech = seg_EnergyToDb(seg->current->energy);
    else
        speech = seg_EnergyToDb(seg->speechEnergy) - seg_EnergyToDb(seg->speechCount) + 30;
    if (noise > speech)
        noise = speech;
    seg->snr = speech - noise;
    seg->threshold = speech - 72;
}
