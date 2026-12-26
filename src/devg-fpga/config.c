#include <stdlib.h>
#include "fpga.h"

#define PNP_ID 0
#define PNP_VERSION_MAJOR 1
#define PNP_VERSION_MINOR 2
#define PNP_FEATURES 8
#define PNP_VRAM_SIZE 9
#define PNP_FORMAT 10
#define PNP_VCAP_START_X 11
#define PNP_VCAP_START_Y 12
#define PNP_IRQ 14
#define PNP_MODULE_ID 0x6c

#define DEFAULT_IRQ 9
#define DEFAULT_VRAM_SIZE 0x800000
#define DEFAULT_CAPTURE_SIZE 0x200000
#define DMA_CHANNEL_COUNT 12

static char *tokens[] = {
    "irq", "vsize", "dctrl", "capbuf", "dmachan", "blitter", "vcap", "engine",
    "debug", "regmap", "pci_idx", "modelist", "invertplanemask", "verbose",
};

int fpga_get_config_data(fpga_t *fpga, const char *options)
{
    char *copy = NULL;
    char *next;
    char *option;
    char *value;

    if (!fpga)
        return -1;
    fpga->irq = NOT_SET;
    fpga->regmap.vramSize = NOT_SET;
    fpga->captureSize = NOT_SET;
    fpga->dctrl = NOT_SET;
    fpga->dmaChannel = NOT_SET;
    fpga->regmap.type = 0;
    fpga->blitter = NOT_SET;
    fpga->engine2d = NOT_SET;
    fpga->blitter888 = NOT_SET;
    fpga->vcap = NOT_SET;
    fpga->vcapStartX = NOT_SET;
    fpga->vcapStartY = NOT_SET;

    if (!options) {
        fpga_printf(fpga, 0, "No config parameters specified, using defaults");
        return 0;
    }
    copy = strdup(options);
    if (!copy) {
        fpga_printf(fpga, 0, "Memory allocation failed");
        return -1;
    }
    next = copy;
    while (*next) {
        option = next;
        switch (getsubopt(&next, tokens, &value)) {
        case 0:
            fpga->irq = strtol(value, NULL, 0);
            break;
        case 1:
            fpga->regmap.vramSize = strtol(value, NULL, 0);
            break;
        case 2:
            fpga->dctrl = strtol(value, NULL, 0);
            break;
        case 3:
            fpga->captureSize = strtol(value, NULL, 0);
            break;
        case 4:
            fpga->dmaChannel = strtol(value, NULL, 0);
            if (fpga->dmaChannel < 0 || fpga->dmaChannel >= DMA_CHANNEL_COUNT)
                fpga->dmaChannel = NOT_SET;
            break;
        case 5:
            fpga->blitter = strtol(value, NULL, 0) ? 1 : 0;
            break;
        case 6:
            fpga->vcap = strtol(value, NULL, 0) ? 1 : 0;
            break;
        case 7:
            fpga->engine2d = strtol(value, NULL, 0) ? 1 : 0;
            break;
        case 8:
            fpga->debug = strtol(value, NULL, 0) ? 1 : 0;
            break;
        case 9:
            fpga->regmap.type = strtol(value, NULL, 0);
            break;
        case 10:
            fpga->pciIndex = strtol(value, NULL, 0);
            break;
        case 11:
            fpga_parse_mode_file(fpga, value);
            break;
        case 12:
            fpga->invertPlanemask = (short)strtol(value, NULL, 0);
            break;
        case 13:
            fpga->verbose = (short)strtol(value, NULL, 0);
            break;
        default:
            fpga_printf(fpga, 0, "unknown option %s", option);
            break;
        }
    }
    fpga_printf(fpga, 2, "display.conf options: %s", options);
    free(copy);
    return 0;
}

int fpga_read_pnp_config(fpga_t *fpga, char *regs)
{
    volatile int *pnp = (int *)(regs + fpga->regmap.pnp);
    int present = fpga->regmap.pnp != NOT_SET;
    int id;
    int major = 0;
    int minor = 0;
    unsigned features;

    if (present) {
        *pnp = PNP_ID;
        id = *pnp;
        if (id == PNP_MODULE_ID) {
            *pnp = PNP_VERSION_MAJOR;
            major = *pnp;
            *pnp = PNP_VERSION_MINOR;
            minor = *pnp;
            fpga_printf(fpga, 2, "PnP version code=%d.%d", major, minor);
            if (major != 1 && minor <= 0)
                goto unsupported;
            *pnp = PNP_FEATURES;
            features = *pnp;
            if (fpga->irq == NOT_SET) {
                *pnp = PNP_IRQ;
                fpga->irq = *pnp;
            }
            if (fpga->regmap.vramSize == NOT_SET) {
                *pnp = PNP_VRAM_SIZE;
                fpga->regmap.vramSize = 0x100000 << *pnp;
            }
            if (fpga->blitter == NOT_SET)
                fpga->blitter = features >> 5 & 1;
            if (fpga->engine2d == NOT_SET)
                fpga->engine2d = features >> 4 & 1;
            if (fpga->vcap == NOT_SET)
                fpga->vcap = features & 1;
            if (fpga->blitter888 == NOT_SET) {
                *pnp = PNP_FORMAT;
                fpga->blitter888 = (*pnp & 3) == 2;
            }
            if (major == 1 && minor > 1) {
                *pnp = PNP_VCAP_START_X;
                fpga->vcapStartX = *pnp;
                *pnp = PNP_VCAP_START_Y;
                fpga->vcapStartY = *pnp;
            }
            goto done;
        unsupported:
            fpga_printf(fpga, 0, "PnP module version not supported (version=%d.%d)", major, minor);
        } else {
            fpga_printf(fpga, 0, "invalid PnP module ID (0x%x). PnP module not available", id);
        }
    }
    if (fpga->irq == NOT_SET)
        fpga->irq = DEFAULT_IRQ;
    if (fpga->regmap.vramSize == NOT_SET)
        fpga->regmap.vramSize = DEFAULT_VRAM_SIZE;
    if (fpga->blitter == NOT_SET)
        fpga->blitter = 0;
    if (fpga->engine2d == NOT_SET)
        fpga->engine2d = 0;
    if (fpga->blitter888 == NOT_SET)
        fpga->blitter888 = 0;
    if (fpga->vcap == NOT_SET)
        fpga->vcap = 1;
done:
    if (fpga->captureSize == NOT_SET) {
        if (fpga->vcap)
            fpga->captureSize = DEFAULT_CAPTURE_SIZE;
        else
            fpga->captureSize = 0;
    }
    fpga_printf(fpga, 2, "config: irq=0x%x, vram=%d MB, blitter=%d, 2dengine=%d, vcap=%d, capbuf=%d MB", fpga->irq,
                (unsigned)fpga->regmap.vramSize >> 20, fpga->blitter, fpga->engine2d, fpga->vcap,
                fpga->captureSize >> 20);
    return 0;
}
