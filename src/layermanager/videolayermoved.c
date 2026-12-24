#include "layermanager.h"

int isVideoLayerMoved(int index)
{
    Display *display = getDisplay(index);

    if (display == NULL)
        return 0;
    if (chip == CHIP_CORAL) {
        if (display->order[2] == 4)
            return 0;
        else
            return 1;
    } else if (chip == CHIP_FPGA) {
        return 0;
    } else if (chip == CHIP_EMP) {
        if (empOption == 2) {
            return 0;
        } else if (display->info.nlayers > 2) {
            if (display->order[1] == display->info.nlayers - 2)
                return 0;
            else
                return 1;
        } else {
            return 0;
        }
    } else if (chip == CHIP_CARMINE) {
        if (display->order[1] == 6)
            return 0;
        else
            return 1;
    } else if (chip == CHIP_WINSIM) {
        if (display->order[1] == 4)
            return 0;
        else
            return 1;
    } else if (chip == CHIP_VMWARE) {
        return 0;
    } else if (chip == CHIP_CARMINE16) {
        if (display->order[1] == 6)
            return 0;
        else
            return 1;
    } else if (chip == CHIP_CARMINE24) {
        if (display->order[1] == 6)
            return 0;
        else
            return 1;
    } else if (chip == CHIP_ATLAS) {
        return 0;
    } else if (chip == CHIP_FPGA16) {
        return 0;
    }
    return 0;
}
