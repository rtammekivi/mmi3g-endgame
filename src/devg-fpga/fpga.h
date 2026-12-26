#ifndef FPGA_H
#define FPGA_H

#include <stddef.h>
#include <string.h>

typedef struct fpga fpga_t;

typedef struct disp_adapter {
    fpga_t *fpga;
    fpga_t *hw;
    fpga_t *ext;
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
} vcap_props_t;

typedef struct vcap_input {
    int reserved0;
    int offsetX;
    int offsetY;
    int maxX;
    int maxY;
    int reserved5;
    int startX;
    int startY;
    int reserved8;
    int reserved9;
} vcap_input_t;

struct vcap_regs {
    unsigned control;
    unsigned reserved[3];
    unsigned source;
    unsigned reserved14[3];
    unsigned window;
    unsigned scale;
    unsigned position;
    unsigned size;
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
    char pad214[0x28];
    vcap_input_t vcapInput;
    char pad264[0x10];
    int queue3d;
};

#define DISP_ADD_FUNC(functable, functype, member, func, tablesize) \
    if (tablesize >= offsetof(functype, member) + sizeof(void *)) \
        (functable)->member = func

void fpga_queue_send_commands(fpga_t *fpga, unsigned *cmds, int count);

#endif
