#include "NvMixer_AudioUtils.h"

#define RESERVE_BUFFERS 10

int mixer_reserve(int owner)
{
    AudioStream *stream;
    int dry = 0;
    int playing = 0;
    unsigned i;

    for (i = 0; i < MIXER_ROUTES; i++) {
        stream = &nvTIAMixer.RoutingTable[i].stream;
        if (nvTIAMixer.RoutingTable[i].source != owner)
            continue;
        if (!QUE_empty(stream->fullBuffers)) {
            playing = 1;
        } else if (stream->delay != RESERVE_BUFFERS) {
            stream->delay = RESERVE_BUFFERS;
            dry = 1;
        }
    }
    return dry && !playing;
}
