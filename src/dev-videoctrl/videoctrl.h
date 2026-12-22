#ifndef VIDEOCTRL_H
#define VIDEOCTRL_H

#include <hw/pci.h>
#include <stdint.h>
#include <sys/iofunc.h>
#include <sys/resmgr.h>

#include "gf.h"

#define MAX_VIDEO_PROCESSORS 6
#define DEVICE_NAME_SIZE 256
#define MAX_INPUTS 10

typedef enum {
    VP_SAA7113 = 0,
    VP_SAA7118 = 1,
    VP_ADV7179 = 2,
    VP_ADV7180 = 3,
    VP_GF = 4,
    VP_FPGA = 5,
    VP_NONE = 255
} VideoProcessorType;

typedef struct {
    int address;
    char device[DEVICE_NAME_SIZE];
    int fd;
    uint8_t registers[96];
    int sources;
    int8_t inputs[MAX_INPUTS][2];
} Saa7113;

typedef struct {
    int address;
    char device[DEVICE_NAME_SIZE];
    int fd;
    uint8_t registers[240];
    int sources;
    uint8_t inputs[MAX_INPUTS][5];
} Saa7118;

typedef struct {
    int address;
    char device[DEVICE_NAME_SIZE];
    int fd;
    int16_t registers[33];
    int16_t pal[33];
    int16_t ntsc[33];
    volatile unsigned *fpga;
} Adv7179;

typedef struct {
    int address;
    char device[DEVICE_NAME_SIZE];
    int fd;
    int16_t registers[257];
    int sources;
    int8_t processor;
    int8_t source;
    uint8_t inputs[MAX_INPUTS][2];
} Adv7180;

typedef struct {
    int sources;
    int index;
    gf_vcap_t vcap;
} GfCapture;

typedef struct {
    unsigned sources;
    uint8_t index;
    volatile unsigned *control;
} FpgaCapture;

typedef struct {
    VideoProcessorType type;
    union {
        Saa7113 saa7113;
        Saa7118 saa7118;
        Adv7179 adv7179;
        Adv7180 adv7180;
        GfCapture gf;
        FpgaCapture fpga;
        uint8_t reserved[808];
    } u;
} VideoProcessor;

typedef struct {
    int verbose;
    char name[DEVICE_NAME_SIZE];
    int reserved[3];
    unsigned count;
    VideoProcessor processors[MAX_VIDEO_PROCESSORS];
    int priority;
} Config;

typedef struct {
    int processor;
    int value;
} Parameter;

extern Config config __asm__("d_080487a0");
extern gf_dev_t gfDevice __asm__("d_080486c8");
extern volatile unsigned *fpgaMemory __asm__("d_080486c0");
extern void *pciHandle __asm__("d_080486c4");
extern int pciServer __asm__("d_080486cc");
extern struct pci_dev_info pciInfo __asm__("d_080486d0");

void logDebug(const char *fmt, ...) __asm__("FUN_08041d20");
void logError(const char *fmt, ...) __asm__("FUN_08041da0");
void terminate(int code) __asm__("FUN_08041e20");
void signalHandler(int number) __asm__("FUN_08041e40");
const char *getVersionInfo(const char *key) __asm__("FUN_08041e80");
int attachFpga(void) __asm__("FUN_08041f40");
int isInRange(int value, int min, int max) __asm__("FUN_080422a0");
Parameter *checkParameter(Parameter *parameter, int size, int min, int max) __asm__("FUN_080422c0");
Parameter *checkSource(Parameter *parameter, int size) __asm__("FUN_08042320");
int unblock(resmgr_context_t *ctp, io_pulse_t *msg, RESMGR_OCB_T *ocb) __asm__("FUN_08042400");
int handleDevctl(resmgr_context_t *ctp, io_devctl_t *msg, RESMGR_OCB_T *ocb) __asm__("FUN_08042420");
int readConfig(const char *filename) __asm__("FUN_080438e0");

#endif
