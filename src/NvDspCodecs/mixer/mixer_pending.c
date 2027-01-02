#include "NvMixer_AudioUtils.h"

#define ROUTE_SILENT 2

int mixer_pending(int owner)
{
    AudioRoute *route;
    QUE_Elem *elem;
    int most = -1;
    int pending;
    unsigned i;

    LCK_pend(nvTIAMixer.lock, SYS_FOREVER);
    for (i = 0; i < MIXER_OUTPUTS; i++) {
        route = &nvTIAMixer.RoutingTable[i];
        if (route->source != owner)
            continue;
        pending = route->state != ROUTE_SILENT;
        for (elem = route->stream.fullBuffers->next; elem != route->stream.fullBuffers; elem = elem->next)
            pending++;
        if (pending > most)
            most = pending;
    }
    LCK_post(nvTIAMixer.lock);
    return most;
}
