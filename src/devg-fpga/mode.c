#include <errno.h>
#include <stdio.h>
#include <sys/neutrino.h>
#include <sys/uio.h>
#include "fpga.h"

#define MODE_GROW 16
#define MODE_FIELDS 20
#define LINE_SIZE 512
#define VSYNC_TIMEOUT_NS 500000000
#define PULSE_VSYNC 'Z'
#define IRQ_VSYNC 1
#define EVENT_VSYNC_END 1
#define EVENT_VSYNC_BEGIN 2
#define MODE_GENERIC 0x20000
#define SCREEN_400X240 0x8e
#define SCREEN_800X480 0x7e
#define INTERLACED_REFRESH 50
#define CTRL_INTERLACED 0x10

typedef struct mode_info {
    unsigned short size;
    unsigned short index;
    unsigned xres;
    unsigned yres;
    unsigned format;
    unsigned flags;
    unsigned reserved14[3];
    unsigned crtcStartGran;
    unsigned caps;
    unsigned short refresh[12];
    unsigned char pitchGran;
    unsigned char minXres;
    unsigned char minYres;
    unsigned char reserved43[5];
    int bytesPerPixel;
    int reserved4c[4];
} mode_info_t;

typedef struct mode_settings {
    int xres;
    int yres;
    int refresh;
} mode_settings_t;

typedef struct mode_funcs {
    void *init;
    void *fini;
    void *module_info;
    void *get_modeinfo;
    void *get_modelist;
    void *set_mode;
    void *reserved18;
    void *wait_vsync;
    void *reserved20[2];
    void *set_dpms_mode;
    void *set_display_offset;
    void *set_palette;
    void *set_scroll_pos;
    void *layer_query;
    void *layer_enable;
    void *layer_disable;
    void *layer_set_surface;
    void *layer_set_source_viewport;
    void *layer_set_dest_viewport;
    void *layer_set_blending;
    void *layer_set_chromakey;
    void *reserved58[3];
    void *layer_set_flags;
    void *layer_update_begin;
    void *layer_update_end;
    void *layer_reset;
    void *reserved74;
    void *layer_set_order;
    void *reserved7c[4];
    void *i2c_read;
    void *i2c_write;
    void *i2c_writeread;
    void *reserved98[2];
    void *layer_set_alpha_map;
    void *reserveda4;
    void *snapshot;
} mode_funcs_t;

int fpga_layer_query();
int fpga_layer_enable();
int fpga_layer_disable();
int fpga_layer_set_surface();
int fpga_layer_set_source_viewport();
int fpga_layer_set_dest_viewport();
int fpga_layer_set_blending();
int fpga_layer_set_chromakey();
int fpga_layer_set_flags();
int fpga_layer_update_begin();
int fpga_layer_update_end();
int fpga_layer_reset();
int fpga_layer_set_order();
int fpga_layer_set_alpha_map();
int fpga_i2c_read();
int fpga_i2c_write();
int fpga_i2c_writeread();
int fpga_snapshot();

int fpga_get_modeinfo(disp_adapter_t *adapter, int display, unsigned short index, mode_info_t *info);
int fpga_set_mode(disp_adapter_t *adapter, int display, unsigned short index, mode_settings_t *settings);
int fpga_get_modelist(disp_adapter_t *adapter, int display, unsigned short *list, int start, int size);
int fpga_wait_vsync(disp_adapter_t *adapter);
int fpga_set_display_offset(void);
void fpga_set_scroll_pos(void);
int fpga_set_palette(void);
int fpga_set_dpms_mode(void);

int devg_get_modefuncs(disp_adapter_t *adapter, mode_funcs_t *funcs, unsigned tabsize)
{
    DISP_ADD_FUNC(funcs, mode_funcs_t, init, fpga_init, tabsize);
    DISP_ADD_FUNC(funcs, mode_funcs_t, fini, fpga_fini, tabsize);
    DISP_ADD_FUNC(funcs, mode_funcs_t, module_info, fpga_module_info, tabsize);
    DISP_ADD_FUNC(funcs, mode_funcs_t, get_modeinfo, fpga_get_modeinfo, tabsize);
    DISP_ADD_FUNC(funcs, mode_funcs_t, get_modelist, fpga_get_modelist, tabsize);
    DISP_ADD_FUNC(funcs, mode_funcs_t, set_mode, fpga_set_mode, tabsize);
    DISP_ADD_FUNC(funcs, mode_funcs_t, wait_vsync, fpga_wait_vsync, tabsize);
    DISP_ADD_FUNC(funcs, mode_funcs_t, set_dpms_mode, fpga_set_dpms_mode, tabsize);
    DISP_ADD_FUNC(funcs, mode_funcs_t, set_display_offset, fpga_set_display_offset, tabsize);
    DISP_ADD_FUNC(funcs, mode_funcs_t, set_palette, fpga_set_palette, tabsize);
    DISP_ADD_FUNC(funcs, mode_funcs_t, set_scroll_pos, fpga_set_scroll_pos, tabsize);
    DISP_ADD_FUNC(funcs, mode_funcs_t, layer_query, fpga_layer_query, tabsize);
    DISP_ADD_FUNC(funcs, mode_funcs_t, layer_enable, fpga_layer_enable, tabsize);
    DISP_ADD_FUNC(funcs, mode_funcs_t, layer_disable, fpga_layer_disable, tabsize);
    DISP_ADD_FUNC(funcs, mode_funcs_t, layer_set_surface, fpga_layer_set_surface, tabsize);
    DISP_ADD_FUNC(funcs, mode_funcs_t, layer_set_source_viewport, fpga_layer_set_source_viewport, tabsize);
    DISP_ADD_FUNC(funcs, mode_funcs_t, layer_set_dest_viewport, fpga_layer_set_dest_viewport, tabsize);
    DISP_ADD_FUNC(funcs, mode_funcs_t, layer_set_blending, fpga_layer_set_blending, tabsize);
    DISP_ADD_FUNC(funcs, mode_funcs_t, layer_set_chromakey, fpga_layer_set_chromakey, tabsize);
    DISP_ADD_FUNC(funcs, mode_funcs_t, layer_set_flags, fpga_layer_set_flags, tabsize);
    DISP_ADD_FUNC(funcs, mode_funcs_t, layer_update_begin, fpga_layer_update_begin, tabsize);
    DISP_ADD_FUNC(funcs, mode_funcs_t, layer_update_end, fpga_layer_update_end, tabsize);
    DISP_ADD_FUNC(funcs, mode_funcs_t, layer_set_order, fpga_layer_set_order, tabsize);
    DISP_ADD_FUNC(funcs, mode_funcs_t, i2c_read, fpga_i2c_read, tabsize);
    DISP_ADD_FUNC(funcs, mode_funcs_t, i2c_write, fpga_i2c_write, tabsize);
    DISP_ADD_FUNC(funcs, mode_funcs_t, i2c_writeread, fpga_i2c_writeread, tabsize);
    DISP_ADD_FUNC(funcs, mode_funcs_t, layer_set_alpha_map, fpga_layer_set_alpha_map, tabsize);
    DISP_ADD_FUNC(funcs, mode_funcs_t, snapshot, fpga_snapshot, tabsize);
    DISP_ADD_FUNC(funcs, mode_funcs_t, layer_reset, fpga_layer_reset, tabsize);
    return 0;
}

int fpga_get_modeinfo(disp_adapter_t *adapter, int display, unsigned short index, mode_info_t *info)
{
    fpga_t *fpga = adapter->fpga;
    video_mode_t *mode = &fpga->modes[index];

    if (!info)
        return -1;
    memset(info, 0, sizeof(*info));
    info->size = sizeof(*info);
    info->index = index;
    info->format = mode->format;
    info->caps = 0;
    info->crtcStartGran = 1;
    info->bytesPerPixel = FORMAT_BPP(info->format);
    if (mode->xres == 0 && mode->yres == 0 && mode->refresh == 0) {
        info->flags = MODE_GENERIC;
        info->pitchGran = 1;
        info->minXres = 1;
        info->minYres = 0;
    } else {
        info->flags = 0;
        info->xres = mode->xres;
        info->yres = mode->yres;
        info->refresh[0] = mode->refresh;
        info->refresh[1] = 0;
    }
    return 0;
}

int fpga_set_mode(disp_adapter_t *adapter, int display, unsigned short index, mode_settings_t *settings)
{
    fpga_t *fpga = adapter->fpga;
    video_mode_t *mode = &fpga->modes[index];
    volatile layer_regs_t *regs = fpga->regs.mode;
    unsigned enable = 0;

    if (mode->layerFormat == 4)
        fpga->blitter888 = 1;
    else
        fpga->blitter888 = 0;
    fpga->mode = *mode;
    fpga->mode.xres = settings->xres;
    fpga->mode.yres = settings->yres;
    fpga->mode.refresh = settings->refresh;
    if (mode->builtin) {
        if (fpga->mode.builtin && fpga->mode.refresh == INTERLACED_REFRESH)
            enable = CTRL_INTERLACED;
        regs->enable = enable;
        if (fpga->dctrl != NOT_SET)
            regs->control = fpga->dctrl;
        else {
            int xres = settings->xres;
            int yres = settings->yres;

            if (xres == 400 && yres == 240)
                regs->control = SCREEN_400X240;
            else if (xres == 800 && yres == 480)
                regs->control = SCREEN_800X480;
            else
                fpga_printf(fpga, 1, "warning: unknown screen type");
        }
    } else {
        regs->control = mode->control;
        regs->enable = enable;
        regs->timing[0] = mode->timing[0];
        regs->timing[1] = mode->timing[1];
        regs->timing[2] = mode->timing[2];
        regs->timing[3] = mode->timing[3];
        regs->timing[4] = mode->timing[4];
        regs->timing[5] = mode->timing[5];
        regs->timing[6] = mode->timing[6];
        regs->timing[7] = mode->timing[7];
        regs->timing[8] = mode->timing[8];
        regs->timing[9] = mode->timing[9];
        regs->timing[10] = mode->timing[10];
        regs->timing[11] = mode->timing[11];
        regs->timing[12] = mode->timing[12];
        regs->timing[13] = mode->timing[13];
        regs->pll = mode->pll;
    }
    fpga_layer_program(fpga);
    return 0;
}

int fpga_get_modelist(disp_adapter_t *adapter, int display, unsigned short *list, int start, int size)
{
    fpga_t *fpga = adapter->fpga;
    int count;

    if (display != 0 || size < 2 || start < 0 || start >= fpga->modeCount)
        return -1;
    for (count = 0; count < size - 1 && start < fpga->modeCount; count++, start++)
        list[count] = start;
    list[count] = 0xffff;
    return 0;
}

int fpga_wait_vsync(disp_adapter_t *adapter)
{
    fpga_t *fpga = adapter->fpga;
    volatile irq_regs_t *irq = fpga->regs.irq;
    unsigned long long timeout = VSYNC_TIMEOUT_NS;
    struct _pulse pulse;
    iov_t iov;

    irq->mask &= ~IRQ_VSYNC;
    irq->enable |= IRQ_VSYNC;
    if (adapter->callback)
        adapter->callback(adapter->callbackArg, EVENT_VSYNC_BEGIN, 0);
    iov.iov_base = &pulse;
    iov.iov_len = sizeof(pulse);
    for (;;) {
        TimerTimeout(CLOCK_REALTIME, _NTO_TIMEOUT_RECEIVE, NULL, &timeout, NULL);
        if (MsgReceivev(fpga->vsyncChid, &iov, 1, NULL) == -1) {
            disp_perror(adapter, "Waiting for vsync");
            continue;
        }
        if (pulse.code == PULSE_VSYNC)
            break;
    }
    if (adapter->callback)
        adapter->callback(adapter->callbackArg, EVENT_VSYNC_END, 0);
    irq->enable &= ~IRQ_VSYNC;
    irq->mask |= IRQ_VSYNC;
    return 0;
}

int fpga_set_display_offset(void)
{
    return -1;
}

void fpga_set_scroll_pos(void)
{
}

int fpga_set_palette(void)
{
    return -1;
}

int fpga_set_dpms_mode(void)
{
    return -1;
}

static void reserve_modes(fpga_t *fpga, int count) __asm__("FUN_0000bb60") __attribute__((noinline));
static void reserve_modes(fpga_t *fpga, int count)
{
    if (fpga->modeCapacity < count) {
        fpga->modeCapacity += MODE_GROW;
        fpga->modes = realloc(fpga->modes, fpga->modeCapacity * sizeof(video_mode_t));
    }
}

#define IS_BLANK(c) ((c) == ' ' || (c) == '\t')
#define IS_END(c) ((c) == '\r' || (c) == 0x1a || (c) == '\0' || (c) == '\n' || (c) == '#')

int fpga_parse_mode_file(fpga_t *fpga, const char *path)
{
    char line[LINE_SIZE];
    int fields[MODE_FIELDS];
    char *start;
    char *p;
    int lineNumber = 0;
    int count;
    FILE *file;
    video_mode_t *mode;

    if (!path)
        return -1;
    memset(fields, 0, sizeof(fields));
    file = fopen(path, "r");
    if (!file) {
        fpga_printf(fpga, 0, "Could not open mode file \"%s\": %s", path, strerror(errno));
        return -1;
    }
    while (fgets(line, sizeof(line), file)) {
        lineNumber++;
        for (p = line; IS_BLANK(*p); p++)
            ;
        if (IS_END(*p))
            continue;
        start = p;
        while (!IS_END(*p))
            p++;
        *p = '\0';
        for (count = 0; count < MODE_FIELDS; count++) {
            while (IS_BLANK(*start) || *start == ':')
                start++;
            if (*start == '\0')
                break;
            fields[count] = strtol(start, &start, 0);
        }
        if (count != MODE_FIELDS) {
            fpga_printf(fpga, 0, "Invalid number of arguments in %s:%d", path, lineNumber, count);
            continue;
        }
        reserve_modes(fpga, fpga->modeCount + 1);
        mode = &fpga->modes[fpga->modeCount];
        memset(mode, 0, sizeof(video_mode_t));
        mode->builtin = 0;
        mode->xres = fields[0];
        mode->yres = fields[1];
        mode->refresh = fields[3];
        if (fields[2] == 16) {
            mode->layerFormat = 1;
            mode->format = FORMAT_ARGB1555;
        } else if (fields[2] == 32) {
            mode->layerFormat = 4;
            mode->format = FORMAT_ARGB8888;
        } else {
            fpga_printf(fpga, 0, "Invalid bpp value in %s:%d", path, lineNumber);
            continue;
        }
        mode->timing[0] = fields[4];
        mode->timing[1] = fields[5];
        mode->timing[2] = fields[6];
        mode->timing[3] = fields[7];
        mode->timing[4] = fields[8];
        mode->timing[5] = fields[9];
        mode->timing[6] = fields[10];
        mode->timing[7] = fields[11];
        mode->timing[8] = fields[12];
        mode->timing[9] = fields[13];
        mode->timing[10] = fields[14];
        mode->timing[11] = fields[15];
        mode->timing[12] = fields[16];
        mode->timing[13] = fields[17];
        mode->control = fields[18];
        mode->pll = fields[19];
        fpga->modeCount++;
    }
    fclose(file);
    return 0;
}

void fpga_configure_builtin_modes(fpga_t *fpga)
{
    video_mode_t *mode;

    reserve_modes(fpga, fpga->modeCount + 2);

    mode = &fpga->modes[fpga->modeCount];
    memset(mode, 0, sizeof(video_mode_t));
    mode->builtin = 1;
    mode->layerFormat = 1;
    mode->format = FORMAT_ARGB1555;
    fpga->modeCount++;

    mode = &fpga->modes[fpga->modeCount];
    memset(mode, 0, sizeof(video_mode_t));
    mode->builtin = 1;
    mode->format = FORMAT_ARGB8888;
    mode->layerFormat = 4;
    fpga->modeCount++;
}
