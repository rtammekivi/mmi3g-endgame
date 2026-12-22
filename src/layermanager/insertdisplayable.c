#include <stdlib.h>

#include "hblog.h"
#include "layermanager.h"

void insertDisplayable(int index, int position, Displayable *displayable)
{
    Display *display = getDisplay(index);
    Layer *layer;
    ListNode *node;

    if (display == NULL)
        return;
    layer = getLayer(display, position);
    if (layer == NULL)
        return;
    if (displayable == NULL)
        return;
    if (displayable->valid)
        layer->enabled = 1;
    node = calloc(1, sizeof(ListNode));
    if (node == NULL) {
        hb_error("insertDisplayable: Could not allocate memory");
        return;
    }
    node->data = displayable;
    node->next = layer->displayables;
    layer->displayables = node;
    node = calloc(1, sizeof(ListNode));
    if (node == NULL) {
        hb_error("insertDisplayable: Could not allocate memory");
        return;
    }
    node->data = layer;
    node->next = displayable->layers;
    displayable->layers = node;
    layer->displayableCount++;
}
