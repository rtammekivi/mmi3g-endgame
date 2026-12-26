#ifndef FPGA_H
#define FPGA_H

#include <stddef.h>
#include <string.h>

typedef struct fpga fpga_t;

typedef struct disp_adapter {
    fpga_t *fpga;
    fpga_t *hw;
    fpga_t *ext;
    int reserved0c[2];
    fpga_t *vcapExt;
} disp_adapter_t;

typedef struct vcap_props {
    int flags;
    int field;
    int srcWidth;
    int srcHeight;
    int x1;
    int y1;
    int x2;
    int y2;
    int width;
    int height;
    int reserved[10];
} vcap_props_t;

typedef struct vcap_funcs {
    int (*init)();
    void (*fini)();
    int (*module_info)();
    int (*set_props)();
    void *reserved10;
    int (*bind_layer)();
    int (*set_enabled)();
    void (*wait_vsync)();
} vcap_funcs_t;

struct vcap_regs {
    unsigned control;
    unsigned reserved[3];
    unsigned source;
    unsigned reserved14[3];
    unsigned start;
    unsigned size;
    unsigned end;
    unsigned max;
};

struct fpga {
    char pad000[0x5c];
    volatile struct vcap_regs *vcapRegs;
    char pad060[0x80];
    int blitter;
    int engine2d;
    char pad0e8[0x4];
    int vcap;
    char pad0f0[0x78];
    int invertPlanemask;
    char pad16c[0x80];
    int vcapEnabled;
    vcap_props_t vcapProps;
    int vcapOffsetX;
    int vcapOffsetY;
    int vcapMaxX;
    int vcapMaxY;
    char pad250[0x4];
    int vcapStartX;
    int vcapStartY;
    char pad25c[0x18];
    int queue3d;
};

#define DISP_ADD_FUNC(functable, functype, member, func, tablesize) \
    if (tablesize >= offsetof(functype, member) + sizeof(void *)) \
        (functable)->member = func

int clamp(int value, int min, int max);
int fpga_module_info(disp_adapter_t *adapter, int unit, char *info);
void fpga_queue_send_commands(fpga_t *fpga, unsigned *cmds, int count);

#endif
