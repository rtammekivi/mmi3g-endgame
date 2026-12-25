#include "layermanager.h"

int getVideoLayerPosition(int index)
{
    Display *display = getDisplay(index);

    if (display == NULL)
        return -1;
    if (chip == CHIP_CORAL) {
        unsigned i;

        for (i = 0; i < display->info.nlayers; i++) {
            if (display->order[i] == 4)
                return i;
        }
    }
    else if (chip == CHIP_FPGA)
        return 1;
    else if (chip == CHIP_EMP) {
        unsigned i;

        if (empOption == 2)
            return 0;
        for (i = 0; i < display->info.nlayers; i++) {
            if (display->info.nlayers > 1) {
                if (display->order[i] == display->info.nlayers - 2)
                    return i;
            }
            else
                return 0;
        }
    }
    else if (chip == CHIP_CARMINE) {
        unsigned i;

        for (i = 0; i < display->info.nlayers; i++) {
            if (display->order[i] == 6)
                return i;
        }
    }
    else if (chip == CHIP_WINSIM) {
        unsigned i;

        for (i = 0; i < display->info.nlayers; i++) {
            if (display->order[i] == 4)
                return i;
        }
    }
    else if (chip == CHIP_VMWARE)
        return 0;
    else if (chip == CHIP_CARMINE16) {
        unsigned i;

        for (i = 0; i < display->info.nlayers; i++) {
            if (display->order[i] == 6)
                return i;
        }
    }
    else if (chip == CHIP_CARMINE24) {
        unsigned i;

        for (i = 0; i < display->info.nlayers; i++) {
            if (display->order[i] == 6)
                return i;
        }
    }
    else if (chip == CHIP_ATLAS)
        return -1;
    else if (chip == CHIP_FPGA16)
        return 1;
    return -1;
}
