#include <stdio.h>
#include <string.h>

#include "layermanager.h"
#include "surfacecache.h"
#include "updatethread.h"

int appendString(char *buffer, const char *text, unsigned size)
{
    if (buffer == NULL || text == NULL)
        return 0;
    if (strlen(buffer) + strlen(text) + 1 > size)
        return 0;
    strcat(buffer, text);
    return 1;
}

void dumpAll(char *buffer, int size)
{
    char line[128];
    gf_surface_info_t info;
    ListNode *node;
    ListNode *layerNode;
    unsigned i;
    unsigned j;
    int sids[2] = {0, 0};

    if (buffer == NULL)
        return;
    waitForUpdates();
    buffer[0] = '\0';
    strcpy(line, "------------------\n");
    if (!appendString(buffer, line, size))
        return;
    strcpy(line, "--- Dump Start ---\n");
    if (!appendString(buffer, line, size))
        return;
    strcpy(line, "------------------\n");
    if (!appendString(buffer, line, size))
        return;
    strcpy(line, "\n");
    if (!appendString(buffer, line, size))
        return;
    sprintf(line, "Video Memory Usage: In Use %d + In Cache %d = Total %d\n", cacheGetUsedMemory() - cacheGetCachedMemory(), cacheGetCachedMemory(),
            cacheGetUsedMemory());
    if (!appendString(buffer, line, size))
        return;
    strcpy(line, "\n");
    if (!appendString(buffer, line, size))
        return;
    for (node = displayables; node != NULL; node = node->next) {
        Displayable *displayable = node->data;

        strcpy(line, "--- Displayable Start ---\n");
        if (!appendString(buffer, line, size))
            return;
        sprintf(line, "   Displayable %d is %s.\n", displayable->cid, displayable->valid ? "valid" : "not valid");
        if (!appendString(buffer, line, size))
            return;
        sprintf(line, "   Width %d Height %d.\n", displayable->w, displayable->h);
        if (!appendString(buffer, line, size))
            return;
        sprintf(line, "   VX %d VY %d VW %d VH %d.\n", displayable->source.x, displayable->source.y, displayable->source.w,
                displayable->source.h);
        if (!appendString(buffer, line, size))
            return;
        if (displayable->flags == 0) {
            strcpy(line, "   Has standard 2D surface.\n");
            if (!appendString(buffer, line, size))
                return;
        } else if (displayable->flags & DISPLAYABLE_OPENGL) {
            strcpy(line, "   Has OpenGL ES surface.\n");
            if (!appendString(buffer, line, size))
                return;
        } else if (displayable->flags & DISPLAYABLE_VIDEO) {
            strcpy(line, "   Is video.\n");
            if (!appendString(buffer, line, size))
                return;
        }
        if (displayable->flags & DISPLAYABLE_TRANSPARENT) {
            strcpy(line, "   Is transparent.\n");
            if (!appendString(buffer, line, size))
                return;
        }
        if (displayable->flags & DISPLAYABLE_SYNC_BUFFERS) {
            strcpy(line, "   Is synching buffers.\n");
            if (!appendString(buffer, line, size))
                return;
        }
        if (displayable->flags & DISPLAYABLE_PREMULTIPLIED) {
            strcpy(line, "   Is using premultiplied alpha values.\n");
            if (!appendString(buffer, line, size))
                return;
        }
        if (displayable->chroma.mode) {
            strcpy(line, "   Uses chroma.\n");
            if (!appendString(buffer, line, size))
                return;
        }
        for (layerNode = displayable->layers; layerNode != NULL; layerNode = layerNode->next) {
            Layer *layer = layerNode->data;
            DisplaySettings *settings;
            ListNode *settingsNode;

            sprintf(line, "   Is visible on layer %u at display %u.\n", layer->index, layer->display->index);
            if (!appendString(buffer, line, size))
                return;
            settings = NULL;
            for (settingsNode = displayable->settings; settingsNode != NULL;
                 settingsNode = settingsNode->next) {
                settings = settingsNode->data;
                if (settings->display == layer->display)
                    break;
                settings = NULL;
            }
            if (settings != NULL) {
                sprintf(line, "   Settings: x=%d y=%d o=%u\n", settings->x, settings->y, settings->opacity);
                if (!appendString(buffer, line, size))
                    return;
            } else {
                strcpy(line, "   Settings: x=0 y=0 o=255\n");
                if (!appendString(buffer, line, size))
                    return;
            }
        }
        sprintf(line, "   UID %d %d %d - Current %d\n", displayable->uids[0], displayable->uids[1], displayable->uids[2],
                displayable->currentBuffer);
        if (!appendString(buffer, line, size))
            return;
        if (displayable->surfaces[0] != NULL && displayable->surfaces[1] != NULL) {
            gf_surface_get_info(displayable->surfaces[0], &info);
            sids[0] = info.sid;
            gf_surface_get_info(displayable->surfaces[1], &info);
            sids[1] = info.sid;
            sprintf(line, "   SID %d %d ?\n", sids[0], sids[1]);
            if (!appendString(buffer, line, size))
                return;
        }
        strcpy(line, "--- Displayable End ---\n");
        if (!appendString(buffer, line, size))
            return;
    }
    strcpy(line, "\n");
    if (!appendString(buffer, line, size))
        return;
    for (i = 0; i < deviceInfo.ndisplays; i++) {
        strcpy(line, "--- Display Start ---\n");
        if (!appendString(buffer, line, size))
            return;
        sprintf(line, "   Display %u is %s.\n", displays[i].index, displays[i].attached == 1 ? "attached" : "not attached");
        if (!appendString(buffer, line, size))
            return;
        sprintf(line, "   Is %s.\n", displays[i].state ? "locked" : "not locked");
        if (!appendString(buffer, line, size))
            return;
        for (j = 0; j < displays[i].displayableCount; j++) {
            sprintf(line, "   Displayable %d is on display.\n", displays[i].displayables[j]);
            if (!appendString(buffer, line, size))
                return;
        }
        for (j = 0; j < displays[i].info.nlayers; j++) {
            sprintf(line, "   Layer order %d.\n", displays[i].order[j]);
            if (!appendString(buffer, line, size))
                return;
        }
        if (displays[i].attached == 1) {
            for (j = 0; j < displays[i].info.nlayers; j++) {
                strcpy(line, "   --- Layer Start ---\n");
                if (!appendString(buffer, line, size))
                    return;
                sprintf(line, "      Layer %u is %s.\n", displays[i].layers[displays[i].order[j]].index,
                        displays[i].layers[displays[i].order[j]].attached ? "attached" : "not attached");
                if (!appendString(buffer, line, size))
                    return;
                if (displays[i].layers[displays[i].order[j]].attached) {
                    if (displays[i].layers[displays[i].order[j]].enabled) {
                        sprintf(line, "      Bounds x1=%d y1=%d x2=%d y2=%d\n", displays[i].layers[displays[i].order[j]].x1, displays[i].layers[displays[i].order[j]].y1, displays[i].layers[displays[i].order[j]].x2, displays[i].layers[displays[i].order[j]].y2);
                        if (!appendString(buffer, line, size))
                            return;
                        sprintf(line, "      Transparent=%d Overlapping=%d Video=%d\n", displays[i].layers[displays[i].order[j]].transparent, displays[i].layers[displays[i].order[j]].overlapping, displays[i].layers[displays[i].order[j]].video);
                        if (!appendString(buffer, line, size))
                            return;
                        if (displays[i].layers[displays[i].order[j]].video == 0) {
                            gf_surface_info_t visible;

                            gf_surface_get_info(displays[i].layers[displays[i].order[j]].current == 1 ? displays[i].layers[displays[i].order[j]].surfaces[0] : displays[i].layers[displays[i].order[j]].current == 2 ? displays[i].layers[displays[i].order[j]].surfaces[1] : displays[i].layers[displays[i].order[j]].surfaces[2], &visible);
                            sprintf(line, "      State [%d][%d][%d] Visible Surface SID=%d\n", displays[i].layers[displays[i].order[j]].states[0], displays[i].layers[displays[i].order[j]].states[1], displays[i].layers[displays[i].order[j]].states[2], visible.sid);
                            if (!appendString(buffer, line, size))
                                return;
                        }
                        for (node = displays[i].layers[displays[i].order[j]].displayables; node != NULL; node = node->next) {
                            sprintf(line, "      Contains Displayable %d\n", ((Displayable *)node->data)->cid);
                            if (!appendString(buffer, line, size))
                                return;
                        }
                    } else {
                        strcpy(line, "      Is not visible.\n");
                        if (!appendString(buffer, line, size))
                            return;
                    }
                }
                strcpy(line, "   --- Layer End ---\n");
                if (!appendString(buffer, line, size))
                    return;
            }
        }
        strcpy(line, "--- Display End ---\n");
        if (!appendString(buffer, line, size))
            return;
    }
    strcpy(line, "\n");
    if (!appendString(buffer, line, size))
        return;
    strcpy(line, "----------------\n");
    if (!appendString(buffer, line, size))
        return;
    strcpy(line, "--- Dump End ---\n");
    if (!appendString(buffer, line, size))
        return;
    strcpy(line, "----------------\n");
    appendString(buffer, line, size);
}

void dumpStatus(char *buffer, int size)
{
    char line[128];
    ListNode *node;
    ListNode *layerNode;

    if (buffer == NULL)
        return;
    waitForUpdates();
    buffer[0] = '\0';
    sprintf(line, "Video Memory Usage: In Use %d + In Cache %d = Total %d\n", cacheGetUsedMemory() - cacheGetCachedMemory(), cacheGetCachedMemory(),
            cacheGetUsedMemory());
    if (!appendString(buffer, line, size))
        return;
    strcpy(line, "\n");
    if (!appendString(buffer, line, size))
        return;
    for (node = displayables; node != NULL; node = node->next) {
        Displayable *displayable = node->data;

        sprintf(line, "   DISPLAYABLE %d is %s.\n", displayable->cid, displayable->valid ? "valid" : "not valid");
        if (!appendString(buffer, line, size))
            return;
        sprintf(line, "   Width %d Height %d.\n", displayable->w, displayable->h);
        if (!appendString(buffer, line, size))
            return;
        for (layerNode = displayable->layers; layerNode != NULL; layerNode = layerNode->next) {
            Layer *layer = layerNode->data;
            DisplaySettings *settings;
            ListNode *settingsNode;

            sprintf(line, "   Is visible on layer %u at display %u.\n", layer->index, layer->display->index);
            if (!appendString(buffer, line, size))
                return;
            settings = NULL;
            for (settingsNode = displayable->settings; settingsNode != NULL;
                 settingsNode = settingsNode->next) {
                settings = settingsNode->data;
                if (settings->display == layer->display)
                    break;
                settings = NULL;
            }
        }
    }
    strcpy(line, "\n");
    if (!appendString(buffer, line, size))
        return;
    strcpy(line, "--- Dump End ---\n");
    appendString(buffer, line, size);
}
