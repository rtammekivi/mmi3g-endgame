#include "layermanager.h"

int needsBlending(Layer *layer)
{
    ListNode *node;
    int count = 0;

    if (layer == NULL)
        return 0;
    for (node = layer->displayables; node != NULL; node = node->next) {
        Displayable *displayable = node->data;
        int opacity = 255;
        DisplaySettings *settings = findSettings(displayable, layer->display);

        if (settings != NULL)
            opacity = settings->opacity;
        if ((displayable->flags & DISPLAYABLE_TRANSPARENT) || (count != 0 && opacity < 255))
            return 1;
        count++;
    }
    return 0;
}

Displayable *findDisplayable(int cid)
{
    ListNode *node;

    for (node = displayables; node != NULL; node = node->next) {
        Displayable *displayable = node->data;

        if (displayable->cid == cid)
            return displayable;
    }
    return NULL;
}

int isNextTransparent(int *cids, unsigned count, unsigned first)
{
    unsigned i;

    if (cids == NULL)
        return 0;
    for (i = first; i < count; i++) {
        Displayable *displayable = findDisplayable(cids[i]);

        if (displayable != NULL) {
            if (displayable->flags & DISPLAYABLE_VIDEO)
                return 0;
            if (displayable->flags & DISPLAYABLE_TRANSPARENT)
                return 1;
        }
    }
    return 0;
}

int hasTransparent(int *cids, unsigned count, unsigned first)
{
    unsigned i;

    if (cids == NULL)
        return 0;
    for (i = first; i < count; i++) {
        Displayable *displayable = findDisplayable(cids[i]);

        if (displayable != NULL) {
            if (displayable->flags & DISPLAYABLE_TRANSPARENT)
                return 1;
        }
    }
    return 0;
}

int hasVideo(int *cids, unsigned count, unsigned first)
{
    unsigned i;

    if (cids == NULL)
        return 0;
    for (i = first; i < count; i++) {
        Displayable *displayable = findDisplayable(cids[i]);

        if (displayable != NULL) {
            if (displayable->flags & DISPLAYABLE_VIDEO)
                return 1;
        }
    }
    return 0;
}
