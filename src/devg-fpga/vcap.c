#include "fpga.h"

#define VCAP_INTERLACED_LINES 500
#define VCAP_SCALE 0x04000000
#define VCAP_INTERLACED 0x04000000
#define VCAP_ENABLED 0x08000000

#define PACK12(x, y) (((x) & 0xfff) << 12 | ((y) & 0xfff))

int fpga_vcap_init(disp_adapter_t *adapter);
void fpga_vcap_fini(disp_adapter_t *adapter);
int fpga_vcap_bind_layer(disp_adapter_t *adapter, int unit, int source, int layer);
void fpga_vcap_wait_vsync(void);
int fpga_vcap_set_enabled(disp_adapter_t *adapter, int unit, int enabled);
int fpga_vcap_set_props(disp_adapter_t *adapter, int unit, vcap_props_t *props);

int devg_get_vcapfuncs(disp_adapter_t *adapter, vcap_funcs_t *funcs, unsigned tabsize)
{
    DISP_ADD_FUNC(funcs, vcap_funcs_t, init, fpga_vcap_init, tabsize);
    DISP_ADD_FUNC(funcs, vcap_funcs_t, fini, fpga_vcap_fini, tabsize);
    DISP_ADD_FUNC(funcs, vcap_funcs_t, module_info, fpga_module_info, tabsize);
    DISP_ADD_FUNC(funcs, vcap_funcs_t, set_props, fpga_vcap_set_props, tabsize);
    DISP_ADD_FUNC(funcs, vcap_funcs_t, set_enabled, fpga_vcap_set_enabled, tabsize);
    DISP_ADD_FUNC(funcs, vcap_funcs_t, bind_layer, fpga_vcap_bind_layer, tabsize);
    DISP_ADD_FUNC(funcs, vcap_funcs_t, wait_vsync, fpga_vcap_wait_vsync, tabsize);
    return 0;
}

void fpga_vcap_check_version(void)
{
}

int fpga_vcap_bind_layer(disp_adapter_t *adapter, int unit, int source, int layer)
{
    if (!adapter->ext->vcap || unit != 0)
        return -1;
    if (layer == -1)
        return 0;
    if (layer == 1)
        return 0;
    return -1;
}

void fpga_vcap_wait_vsync(void)
{
}

void fpga_vcap_program(fpga_t *fpga)
{
    volatile struct vcap_regs *regs = fpga->vcapRegs;
    vcap_props_t *props = &fpga->vcapProps;
    int startX = 0, startY = 0;
    int width = 0, height = 0;
    int endX = 0, endY = 0;
    int maxX = 0, maxY = 0;
    int field = props->field & 3;
    int srcWidth = props->x2 - props->x1 + 1;
    int srcHeight = props->y2 - props->y1 + 1;
    int enabled = fpga->vcapEnabled;
    int interlaced = 0;
    int scale = fpga->invertPlanemask;

    if (props->width <= 0 || props->height <= 0)
        scale = 0;
    if (props->srcWidth <= 0 || props->srcHeight <= 0 || srcWidth <= 0 || srcHeight <= 0) {
        enabled = 0;
        scale = 0;
    } else if (scale) {
        int originX = fpga->vcapStartX;
        int originY = fpga->vcapStartY;
        float scaleX = props->width * (1.0f / srcWidth);
        float scaleY = props->height * (1.0f / srcHeight);
        int x = clamp(props->x1 * scaleX, 0, 0xfff);
        int y = clamp(props->y1 * scaleY, 0, 0xfff);

        endX = clamp(fpga->vcapOffsetX + originX, 0, 0xfff);
        endY = clamp(fpga->vcapOffsetY + originY, 0, 0xfff);
        startX = clamp(endX - x - 2, 0, 0xfff);
        startY = clamp(endY - y, 0, 0xfff);
        width = clamp(props->srcWidth * scaleX - 1.0f, 0, 0xfff);
        height = clamp(props->srcHeight * scaleY - 1.0f, 0, 0xfff);
        maxX = clamp(fpga->vcapMaxX - 1, -1, 0xfff);
        maxY = clamp(fpga->vcapMaxY - 1, -1, 0xfff);
        if (maxX < 0 || maxY < 0) {
            maxY = 0;
            maxX = 0;
            scale = 0;
        }
    }
    if (props->srcHeight < VCAP_INTERLACED_LINES)
        interlaced = 1;

    regs->source = PACK12(props->srcWidth, props->srcHeight) | field << 24
        | (interlaced ? VCAP_INTERLACED : 0) | (enabled ? VCAP_ENABLED : 0);
    regs->start = PACK12(startX, startY) | (scale ? VCAP_SCALE : 0);
    regs->size = PACK12(width, height);
    regs->end = PACK12(endX, endY);
    regs->max = PACK12(maxX, maxY);
}

void fpga_vcap_fini(disp_adapter_t *adapter)
{
    fpga_t *fpga = adapter->ext;

    if (!fpga->vcap)
        return;
    fpga->vcapEnabled = 0;
    fpga_vcap_program(fpga);
}

int fpga_vcap_init(disp_adapter_t *adapter)
{
    fpga_t *fpga = adapter->ext;
    volatile struct vcap_regs *regs = fpga->vcapRegs;

    if (fpga->vcap) {
        regs->control = 1;
        if (fpga->vcapStartX == -1 || fpga->vcapStartY == -1) {
            unsigned end = regs->end;

            fpga->vcapStartX = end >> 12 & 0xfff;
            fpga->vcapStartY = end & 0xfff;
        }
        regs->control = 0;
        fpga->vcapEnabled = 0;
        adapter->vcapExt = fpga;
        fpga_vcap_program(fpga);
    }
    return 1;
}

int fpga_vcap_set_enabled(disp_adapter_t *adapter, int unit, int enabled)
{
    fpga_t *fpga = adapter->ext;

    if (!fpga->vcap || unit != 0)
        return -1;
    if (enabled) {
        if (!fpga->vcapEnabled) {
            fpga->vcapEnabled = 1;
            fpga_vcap_program(fpga);
        }
    } else {
        if (fpga->vcapEnabled) {
            fpga->vcapEnabled = 0;
            fpga_vcap_program(fpga);
        }
    }
    return 0;
}

int fpga_vcap_set_props(disp_adapter_t *adapter, int unit, vcap_props_t *props)
{
    fpga_t *fpga = adapter->ext;

    if (!fpga->vcap || unit != 0 || props == NULL)
        return -1;
    fpga->vcapProps = *props;
    fpga_vcap_program(fpga);
    return 0;
}
