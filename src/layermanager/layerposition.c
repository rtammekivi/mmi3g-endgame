#include "layermanager.h"

int getLayerPosition(Layer *layer)
{
    Display *display;
    unsigned i;

    if (layer == NULL)
        return -1;
    display = layer->display;
    if (display == NULL)
        return -1;
    for (i = 0; i < display->info.nlayers; i++) {
        if (display->order[i] == layer->index)
            return i;
    }
    return -1;
}
