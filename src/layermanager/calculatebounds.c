#include "layermanager.h"

int calculateBounds(Layer *layer, int *x1, int *y1, int *x2, int *y2)
{
    int count = 0;
    int overlapping = 0;
    ListNode *node;

    if (layer == NULL || x1 == NULL || y1 == NULL || x2 == NULL || y2 == NULL)
        return 0;
    node = layer->displayables;
    while (node != NULL) {
        Displayable *displayable = node->data;

        if (displayable != NULL) {
            int x = 0;
            int y = 0;
            int w = displayable->source.w;
            int h = displayable->source.h;
            DisplaySettings *settings = findSettings(displayable, layer->display);

            if (settings != NULL) {
                x = settings->x;
                y = settings->y;
            }
            if (count == 0) {
                *x1 = x;
                *y1 = y;
                *x2 = x + w - 1;
                *y2 = y + h - 1;
                count = 1;
                overlapping = 0;
            } else if (*x1 <= x && *y1 <= y && *x2 >= x + w - 1 && *y2 >= y + h - 1) {
                count++;
                node = node->next;
                continue;
            } else if (*x1 >= x && *y1 >= y && *x2 <= x + w - 1 && *y2 <= y + h - 1) {
                *x1 = x;
                *y1 = y;
                *x2 = x + w - 1;
                *y2 = y + h - 1;
                count++;
                overlapping = 0;
                node = node->next;
                continue;
            } else if ((*x1 == x && *x2 == x + w - 1) || (*y1 == y && *y2 == y + h - 1)) {
                if (*x1 > x)
                    *x1 = x;
                if (*y1 > y)
                    *y1 = y;
                if (*x2 < x + w - 1)
                    *x2 = x + w - 1;
                if (*y2 < y + h - 1)
                    *y2 = y + h - 1;
                count++;
                overlapping = 0;
                node = node->next;
                continue;
            } else {
                if (*x1 > x)
                    *x1 = x;
                if (*y1 > y)
                    *y1 = y;
                if (*x2 < x + w - 1)
                    *x2 = x + w - 1;
                if (*y2 < y + h - 1)
                    *y2 = y + h - 1;
                count++;
                overlapping = 1;
            }
        }
        node = node->next;
    }
    if (chip == CHIP_FPGA || chip == CHIP_FPGA16 || (chip == CHIP_EMP && empOption == 2)) {
        if (layer->video == 0) {
            if (*x1 == 0 && *y1 == 0 && *x2 == layer->display->info.xres - 1 && *y2 == layer->display->info.yres - 1)
                overlapping = 0;
            else
                overlapping = 1;
            *x1 = 0;
            *y1 = 0;
            *x2 = layer->display->info.xres - 1;
            *y2 = layer->display->info.yres - 1;
        }
    }
    return overlapping;
}
