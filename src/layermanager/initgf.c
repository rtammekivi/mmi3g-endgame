#include <stdlib.h>
#include <string.h>
#include <sys/neutrino.h>
#include <sys/trace.h>

#include "gf.h"
#include "hblog.h"
#include "layermanager.h"
#include "surfacecache.h"
#include "synchronizer.h"
#include "updatethread.h"

int initGF(void)
{
    UpdateList *list = NULL;
    unsigned i;
    unsigned j;
    unsigned k;
    int error;

    TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, 273, "Before dev attach");
    error = gf_dev_attach(&device, NULL, &deviceInfo);
    if (error == GF_ERR_OK) {
        if (maxDisplays > 0 && maxDisplays <= deviceInfo.ndisplays)
            deviceInfo.ndisplays = maxDisplays;
        if (verbose) {
            hb_info("initGF: Attached device");
            hb_info("initGF:   Number of displays: %d", deviceInfo.ndisplays);
        }
    } else {
        hb_error("initGF: gf_dev_attach() failed 0x%x", error);
        return 0;
    }
    TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, 273, "After dev attach");
    if (zone >= 0 && gf_dev_select_zone(device, zone) != GF_ERR_OK) {
        hb_error("initGF: gf_dev_select_zone() failed");
        return 0;
    }
    displays = calloc(1, deviceInfo.ndisplays * sizeof(Display));
    if (displays == NULL) {
        hb_error("initGF: Could not allocate memory");
        return 0;
    }
    for (i = 0; i < deviceInfo.ndisplays; i++) {
        unsigned j;
        displays[i].index = i;
        displays[i].display = NULL;
        displays[i].attached = 0;
        displays[i].layers = NULL;
        displays[i].state = 0;
        displays[i].displayables = NULL;
        displays[i].displayableCount = 0;
        displays[i].maxLayers = 0;
        displays[i].firstLayer = 0;
        displays[i].terminated = -1;
        displays[i].changed = 0;
        switch (chip) {
        case CHIP_CORAL:
            displays[i].info.nlayers = 6;
            break;
        case CHIP_CARMINE:
            displays[i].info.nlayers = 8;
            break;
        case CHIP_FPGA:
            displays[i].info.nlayers = 3;
            break;
        case CHIP_EMP:
            if (empOption == 2)
                displays[i].info.nlayers = 1;
            else
                displays[i].info.nlayers = 8;
            break;
        case CHIP_WINSIM:
            displays[i].info.nlayers = 6;
            break;
        case CHIP_VMWARE:
            displays[i].info.nlayers = 1;
            break;
        case CHIP_ATLAS:
            displays[i].info.nlayers = 3;
            break;
        case CHIP_CARMINE16:
            displays[i].info.nlayers = 8;
            break;
        case CHIP_CARMINE24:
            displays[i].info.nlayers = 8;
            break;
        case CHIP_FPGA16:
            displays[i].info.nlayers = 3;
            break;
        case CHIP_UNKNOWN:
            displays[i].info.nlayers = 0;
            break;
        }
        if (chip == CHIP_CORAL || chip == CHIP_FPGA || chip == CHIP_EMP || chip == CHIP_VMWARE
            || chip == CHIP_CARMINE16 || chip == CHIP_CARMINE24 || chip == CHIP_ATLAS || chip == CHIP_WINSIM
            || chip == CHIP_FPGA16) {
            for (j = 0; j < displays[i].info.nlayers; j++)
                displays[i].order[j] = j;
        } else if (chip == CHIP_CARMINE) {
            displays[i].order[0] = 0;
            displays[i].order[1] = 1;
            displays[i].order[2] = 3;
            displays[i].order[3] = 4;
            displays[i].order[4] = 5;
            displays[i].order[5] = 7;
            displays[i].order[6] = 6;
            displays[i].order[7] = 2;
        }
    }
    if (gf_context_create(&gfContext) != GF_ERR_OK) {
        hb_error("initGF: gf_context_create() failed");
        return 0;
    }
    list = calloc(1, sizeof(UpdateList));
    if (list == NULL) {
        free(displays);
        hb_error("initGF: Could not allocate memory");
        return 0;
    }
    list->ndisplays = updateList.ndisplays = deviceInfo.ndisplays;
    updateList.displays = calloc(1, updateList.ndisplays * sizeof(DisplayUpdate));
    list->displays = calloc(1, list->ndisplays * sizeof(DisplayUpdate));
    if (updateList.displays == NULL || list->displays == NULL) {
        if (updateList.displays != NULL)
            free(updateList.displays);
        free(list);
        free(displays);
        hb_error("initGF: Could not allocate memory");
        return 0;
    }
    for (i = 0; i < updateList.ndisplays; i++) {
        Display *display = getDisplay(i);
        if (display == NULL)
            continue;
        updateList.displays[i].nlayers = display->info.nlayers;
        updateList.displays[i].layers = calloc(1, updateList.displays[i].nlayers * 3 * sizeof(LayerUpdate));
        updateList.displays[i].capture = NULL;
        updateList.displays[i].reorder = 0;
        list->displays[i].nlayers = display->info.nlayers;
        list->displays[i].handles = calloc(1, list->displays[i].nlayers * sizeof(gf_layer_t));
        list->displays[i].capture = NULL;
        list->displays[i].reorder = 0;
        if (updateList.displays[i].layers == NULL || list->displays[i].handles == NULL) {
            for (j = 0; j < i; j++) {
                if (updateList.displays[j].layers != NULL)
                    free(updateList.displays[j].layers);
                if (list->displays[j].handles != NULL)
                    free(list->displays[j].handles);
            }
            free(updateList.displays);
            free(list->displays);
            free(list);
            free(displays);
            hb_error("initGF: Could not allocate memory");
            return 0;
        }
        memset(updateList.displays[i].layers, 0, updateList.displays[i].nlayers * 3 * sizeof(LayerUpdate));
        for (j = 0; j < list->displays[i].nlayers; j++) {
            if (gf_layer_attach(&list->displays[i].handles[j], display->display, j, GF_LAYER_ATTACH_PASSIVE)
                != GF_ERR_OK) {
                for (k = 0; k < i; k++) {
                    free(updateList.displays[k].layers);
                    for (j = 0; j < list->displays[k].nlayers; j++)
                        gf_layer_detach(list->displays[k].handles[j]);
                    free(list->displays[k].handles);
                }
                free(updateList.displays);
                free(list->displays);
                free(list);
                free(displays);
                hb_error("initGF: gf_layer_attach() failed");
                return 0;
            }
        }
    }
    syncInit();
    TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, 273, "Before thread create");
    if (pthread_create(&updateThread, NULL, runUpdateThread, list) != 0) {
        hb_error("initGF: pthread_create() failed");
        return 0;
    }
    TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, 273, "After thread create");
    hb_info("Update thread started");
    return 1;
}
