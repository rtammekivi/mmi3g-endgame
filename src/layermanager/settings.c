#include <stdlib.h>

#include "hblog.h"
#include "layermanager.h"
#include "updatethread.h"

void mergeAll(int index)
{
    Display *display = getDisplay(index);

    if (display == NULL)
        return;
    if (display->state == 1)
        return;
    display->state = 2;
    clearDisplay(index);
    assignLayers(display->displayables, display->displayableCount, index);
    flipBackground(display->terminated, display->index);
    updateDisplay(index);
    display->state = 1;
}

void separateLayers(int index)
{
    Display *display = getDisplay(index);

    if (display == NULL)
        return;
    if (display->state == 0)
        return;
    display->state = 0;
    clearDisplay(index);
    assignLayers(display->displayables, display->displayableCount, index);
    flipBackground(display->terminated, display->index);
    updateDisplay(index);
}

void setDisplayableOpacity(int cid, unsigned opacity, int index)
{
    Displayable *displayable = findDisplayable(cid);
    Display *display = getDisplay(index);

    if (displayable != NULL && display != NULL) {
        ListNode *node = NULL;
        DisplaySettings *settings = findSettings(displayable, display);

        if (settings == NULL) {
            settings = calloc(1, sizeof(DisplaySettings));
            if (settings == NULL) {
                hb_error("setDisplayableOpacity: Could not allocate memory");
                return;
            }
            settings->display = display;
            settings->x = 0;
            settings->y = 0;
            if (listPrepend(&displayable->settings, settings) == NULL) {
                free(settings);
                hb_error("setDisplayableOpacity: Could not allocate memory");
                return;
            }
        }
        settings->opacity = opacity;
        if (opacity < 255) {
            node = displayable->layers;
            while (node != NULL) {
                Layer *layer = node->data;

                node = node->next;
                if (layer->display == display) {
                    if (layer->transparent == 0 && layer->merged == 0 && layer->displayableCount > 1) {
                        clearDisplay(index);
                        assignLayers(display->displayables, display->displayableCount, index);
                        flipBackground(display->terminated, display->index);
                        updateDisplay(index);
                    } else {
                        updateLayer(layer, 1);
                    }
                }
            }
        } else {
            for (node = displayable->layers; node != NULL; node = node->next) {
                Layer *layer = node->data;

                if (layer->display == display) {
                    if (layer->transparent && layer->displayableCount > 1) {
                        ListNode *other = layer->displayables;

                        if (calculateBounds(layer, &layer->x1, &layer->y1, &layer->x2, &layer->y2) == 0) {
                            while (other != NULL) {
                                Displayable *merged = other->data;
                                DisplaySettings *mergedSettings = findSettings(merged, display);
                                int alpha = 255;

                                if (mergedSettings != NULL)
                                    alpha = mergedSettings->opacity;
                                if ((merged->flags & DISPLAYABLE_TRANSPARENT) || alpha < 255) {
                                    layer->transparent = 1;
                                    break;
                                }
                                layer->transparent = 0;
                                other = other->next;
                            }
                        }
                        if (layer->transparent) {
                            updateLayer(layer, 1);
                        } else {
                            clearDisplay(index);
                            assignLayers(display->displayables, display->displayableCount, index);
                            flipBackground(display->terminated, display->index);
                            updateDisplay(index);
                        }
                    } else {
                        updateLayer(layer, 1);
                    }
                }
            }
        }
    }
}

void setDisplayableChroma(int cid, unsigned mode, gf_color_t color0, gf_color_t color1)
{
    Displayable *displayable = findDisplayable(cid);

    if (displayable != NULL) {
        ListNode *node = displayable->layers;

        displayable->chroma.mode = mode;
        displayable->chroma.color0 = color0;
        displayable->chroma.color1 = color1;
        for (; node != NULL; node = node->next) {
            Layer *layer = node->data;

            clearDisplay(layer->display->index);
            assignLayers(layer->display->displayables, layer->display->displayableCount, layer->display->index);
            flipBackground(layer->display->terminated, layer->display->index);
            updateDisplay(layer->display->index);
        }
    }
}

int setDisplayRefresh(int refresh, int index)
{
    Display *display = getDisplay(index);
    int result = 0;

    if (display != NULL) {
        waitForUpdates();
        if (chip == CHIP_CORAL || chip == CHIP_FPGA || chip == CHIP_FPGA16 || chip == CHIP_CARMINE ||
            chip == CHIP_CARMINE24 || chip == CHIP_CARMINE16) {
            if (gf_display_set_mode(display->display, display->info.xres, display->info.yres, refresh,
                                    display->info.format, 0) == GF_ERR_OK)
                result = 1;
        }
    }
    return result;
}

void setDisplayableDestinationViewport(int cid, int x, int y, int w, int h, int index)
{
    Displayable *displayable = findDisplayable(cid);
    Display *display = getDisplay(index);

    if (displayable != NULL && display != NULL) {
        ListNode *node = NULL;
        DisplaySettings *settings = findSettings(displayable, display);

        if (settings == NULL) {
            settings = calloc(1, sizeof(DisplaySettings));
            if (settings == NULL) {
                hb_error("setDisplayableDestinationViewport: Could not allocate memory");
                return;
            }
            settings->display = display;
            settings->opacity = 255;
            if (listPrepend(&displayable->settings, settings) == NULL) {
                free(settings);
                hb_error("setDisplayableDestinationViewport: Could not allocate memory");
                return;
            }
        }
        settings->x = x;
        settings->y = y;
        if (w >= 0 && h >= 0) {
            if (w + displayable->source.x > displayable->w)
                w = displayable->w - displayable->source.x;
            if (h + displayable->source.y > displayable->h)
                h = displayable->h - displayable->source.y;
            displayable->source.w = w;
            displayable->source.h = h;
        }
        for (node = displayable->layers; node != NULL; node = node->next) {
            Layer *layer = node->data;

            if (layer->display == display) {
                int overlapping = layer->overlapping;

                layer->overlapping = calculateBounds(layer, &layer->x1, &layer->y1, &layer->x2, &layer->y2);
                if (overlapping == layer->overlapping) {
                    updateLayer(layer, 1);
                } else {
                    clearDisplay(index);
                    assignLayers(display->displayables, display->displayableCount, index);
                    flipBackground(display->terminated, display->index);
                    updateDisplay(index);
                }
            }
        }
    }
}

void setDisplayableSourceViewport(int cid, int x, int y, int w, int h)
{
    Displayable *displayable = findDisplayable(cid);

    if (displayable != NULL) {
        ListNode *node = NULL;

        if (x < 0 || y < 0 || w < 0 || h < 0) {
            displayable->source.x = 0;
            displayable->source.y = 0;
            displayable->source.w = displayable->w;
            displayable->source.h = displayable->h;
        } else {
            if (x > displayable->w - 1)
                x = displayable->w - 1;
            if (y > displayable->h - 1)
                y = displayable->h - 1;
            displayable->source.x = x;
            displayable->source.y = y;
            if (w + x > displayable->w)
                w = displayable->w - x;
            if (h + y > displayable->h)
                h = displayable->h - y;
            displayable->source.w = w;
            displayable->source.h = h;
        }
        for (node = displayable->layers; node != NULL; node = node->next) {
            Layer *layer = node->data;
            int overlapping = layer->overlapping;

            layer->overlapping = calculateBounds(layer, &layer->x1, &layer->y1, &layer->x2, &layer->y2);
            if (overlapping == layer->overlapping) {
                updateLayer(layer, 1);
            } else {
                clearDisplay(layer->display->index);
                assignLayers(layer->display->displayables, layer->display->displayableCount, layer->display->index);
                flipBackground(layer->display->terminated, layer->display->index);
                updateDisplay(layer->display->index);
            }
        }
    }
}

void getDisplayableSize(int cid, int *w, int *h)
{
    Displayable *displayable = findDisplayable(cid);

    if (displayable != NULL && w != NULL && h != NULL) {
        *w = displayable->w;
        *h = displayable->h;
    } else if (w != NULL && h != NULL) {
        *w = -1;
        *h = -1;
    }
}
