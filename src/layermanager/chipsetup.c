#include "layermanager.h"
#include "surfacecache.h"

void freeDummySurface(void)
{
    if (dummySurface == NULL)
        return;
    if (chip == CHIP_CARMINE || chip == CHIP_CORAL || chip == CHIP_EMP || chip == CHIP_WINSIM ||
        chip == CHIP_CARMINE16 || chip == CHIP_CARMINE24)
        surfaceFree(dummySurface, 1, 1);
    else if (chip == CHIP_VMWARE || chip == CHIP_ATLAS || chip == CHIP_FPGA || chip == CHIP_FPGA16)
        surfaceFree(dummySurface, 1, 1);
    dummySurface = NULL;
}

void setChip(Chip type)
{
    chip = type;
    switch (type) {
    case CHIP_CARMINE:
        pixelFormat = GF_FORMAT_BGRA8888;
        break;
    case CHIP_CORAL:
        pixelFormat = GF_FORMAT_PACK_ARGB1555;
        break;
    case CHIP_EMP:
        pixelFormat = GF_FORMAT_BGRA8888;
        break;
    case CHIP_FPGA:
        pixelFormat = GF_FORMAT_BGRA8888;
        break;
    case CHIP_WINSIM:
        pixelFormat = GF_FORMAT_BGRA8888;
        break;
    case CHIP_VMWARE:
        pixelFormat = GF_FORMAT_BGRA8888;
        break;
    case CHIP_ATLAS:
        pixelFormat = GF_FORMAT_PACK_RGB565;
        break;
    case CHIP_CARMINE16:
        pixelFormat = GF_FORMAT_PACK_ARGB1555;
        break;
    case CHIP_CARMINE24:
        pixelFormat = GF_FORMAT_BGRA8888;
        break;
    case CHIP_FPGA16:
        pixelFormat = GF_FORMAT_PACK_ARGB1555;
        break;
    default:
        pixelFormat = 0;
        break;
    }
}

void setVideoSource(int cid, int source)
{
    if (videoSources == NULL)
        videoSources = intMapCreate(64);
    intMapSet(videoSources, cid, source);
}
