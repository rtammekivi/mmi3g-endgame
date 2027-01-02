#include "NvMixer_AudioUtils.h"

#define RESERVE_BUFFERS 10

void mixer_reserve(int owner)
{
    AudioStream *stream;
    unsigned i;

    for (i = 0; i < MIXER_ROUTES; i++) {
        stream = &nvTIAMixer.RoutingTable[i].stream;
        if (nvTIAMixer.RoutingTable[i].source == owner && QUE_empty(stream->fullBuffers))
            stream->delay = RESERVE_BUFFERS;
    }
}
