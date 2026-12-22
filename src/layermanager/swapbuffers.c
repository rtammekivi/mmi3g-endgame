#include <string.h>

#include "layermanager.h"

void swapBuffers(Displayable *displayable)
{
    if (displayable != NULL) {
        int merged = -1;
        ListNode *node = NULL;

        displayable->valid = 1;
        displayable->current = displayable->current == 0;
        memset(displayable->updated, 1, deviceInfo.ndisplays);
        displayable->copied = 0;
        for (node = displayable->layers; node != NULL; node = node->next) {
            Layer *layer = node->data;

            layer->enabled = 1;
            updateLayer(layer, 1);
            if (layer->displayableCount == 1)
                merged = 0;
            else if (layer->displayableCount > 1 && merged != 0)
                merged = 1;
        }
        if (merged == -1 || merged == 1)
            displayable->currentBuffer = (displayable->currentBuffer + 1) % 2;
        memset(displayable->updated, 0, deviceInfo.ndisplays);
    }
}

void flushDisplayable(int cid)
{
    Displayable *displayable = findDisplayable(cid);

    if (displayable == NULL)
        return;
    if (displayable->flags & DISPLAYABLE_SYNC_BUFFERS) {
        Region *damage = &displayable->damage[displayable->currentBuffer];

        damage->x = 0;
        damage->y = 0;
        damage->w = displayable->w;
        damage->h = displayable->h;
    }
    swapBuffers(displayable);
}

void flushDisplayableRegion(int cid, int x, int y, int w, int h)
{
    Displayable *displayable = findDisplayable(cid);

    if (displayable == NULL)
        return;
    if (displayable->flags & DISPLAYABLE_SYNC_BUFFERS) {
        Region *damage = &displayable->damage[displayable->currentBuffer];

        if (damage->x < 0 || damage->y < 0 || damage->w < 0 || damage->h < 0) {
            if (damage->x < displayable->w)
                damage->x = x;
            else
                damage->x = displayable->w - 1;
            if (damage->y < displayable->h)
                damage->y = y;
            else
                damage->y = displayable->h - 1;
            if (damage->x + damage->w <= displayable->w)
                damage->w = w;
            else
                damage->w = displayable->w - damage->x;
            if (damage->y + damage->h < displayable->h)
                damage->h = h;
            else
                damage->h = displayable->h - damage->y;
        } else {
            if (x >= 0 && x < displayable->w && x < damage->x) {
                damage->w += damage->x - x;
                damage->x = x;
            }
            if (y >= 0 && y < displayable->h && y < damage->y) {
                damage->h += damage->y - y;
                damage->y = y;
            }
            if (w >= 0 && w + x > damage->w + damage->x) {
                if (w + x > displayable->w)
                    damage->w = displayable->w - damage->x;
                else
                    damage->w = w + x - damage->x;
            }
            if (h >= 0 && h + y > damage->h + damage->y) {
                if (h + damage->y > displayable->h)
                    damage->h = displayable->h - damage->y;
                else
                    damage->h = h + y - damage->y;
            }
        }
    }
    swapBuffers(displayable);
}
