#ifndef VIDEOTEST_H
#define VIDEOTEST_H

#include <devctl.h>
#include <stdint.h>

#include "gf.h"

typedef struct {
    int w;
    int h;
} Size;

typedef struct {
    int processor;
    int value;
} Parameter;

typedef struct {
    int processor;
    int w;
    int h;
} Dimension;

typedef struct {
    int processor;
    int x;
    int y;
    int w;
    int h;
} InputViewport;

typedef struct {
    int x;
    int y;
    int w;
    int h;
} OutputViewport;

#define DCMD_VIDEO_STANDARD __DIOT(_DCMD_MISC, 0, Parameter)
#define DCMD_VIDEO_SOURCE __DIOT(_DCMD_MISC, 1, Parameter)
#define DCMD_VIDEO_BRIGHTNESS __DIOT(_DCMD_MISC, 2, Parameter)
#define DCMD_VIDEO_CONTRAST __DIOT(_DCMD_MISC, 3, Parameter)
#define DCMD_VIDEO_SATURATION __DIOT(_DCMD_MISC, 4, Parameter)
#define DCMD_VIDEO_HUE __DIOT(_DCMD_MISC, 5, Parameter)
#define DCMD_VIDEO_STATUS __DIOTF(_DCMD_MISC, 6, Parameter)
#define DCMD_VIDEO_UPDATE __DIOT(_DCMD_MISC, 7, int)
#define DCMD_VIDEO_INPUT_VIEWPORT __DIOT(_DCMD_MISC, 9, InputViewport)
#define DCMD_VIDEO_INPUT_DIMENSION __DIOT(_DCMD_MISC, 10, Dimension)
#define DCMD_VIDEO_CAPTURE __DIOT(_DCMD_MISC, 11, Parameter)
#define DCMD_VIDEO_MODE __DIOT(_DCMD_MISC, 12, Parameter)

extern const char openFailed[] __asm__("s_08043a84");
extern const char devctlError[] __asm__("s_08043adc");
extern char deviceName[] __asm__("d_08045210");
extern int64_t devctlTimeout __asm__("d_08045220");
extern int deviceFd __asm__("d_08045228");
extern int duration __asm__("d_08045270");
extern int layerEnabled __asm__("d_08045274");
extern int layerIndex __asm__("d_08045278");
extern int askViewport __asm__("d_08045498");
extern int forceUpdate __asm__("d_0804549c");
extern int standardSet __asm__("d_080454a0");
extern int inputSet __asm__("d_080454a4");
extern int outputSet __asm__("d_080454a8");
extern int initialized __asm__("d_080454ac");
extern int displayIndex __asm__("d_080454b0");
extern int processorIndex __asm__("d_080454b4");
extern int displayWidth __asm__("d_080454b8");
extern int displayHeight __asm__("d_080454bc");
extern gf_vcap_t vcap __asm__("d_080454c0");
extern gf_layer_t layer __asm__("d_080454c4");
extern Parameter standard __asm__("d_080454c8");
extern Parameter mode __asm__("d_080454d0");
extern Dimension inputDimension __asm__("d_080454d8");
extern InputViewport inputViewport __asm__("d_080454e4");
extern OutputViewport outputViewport __asm__("d_080454f8");

void printUsage(void) __asm__("FUN_08041200");
uint64_t getTimeout(int64_t milliseconds) __asm__("FUN_080413e0");
int openDevice(const char *name) __asm__("FUN_08041480");
int closeDevice(void) __asm__("FUN_08041500");
int devctlVideoCtrl(int command, void *data, int size) __asm__("FUN_08041580");
void updateLayer(void) __asm__("FUN_08041660");
void setInputViewport(int print, InputViewport viewport) __asm__("FUN_08041700");
void setOutputViewport(OutputViewport viewport, int print) __asm__("FUN_080417c0");
void initGF(void) __asm__("FUN_08041900");
void rampParameter(int command) __asm__("FUN_08041c60");
void testRamps(void) __asm__("FUN_08041d20");
void moveViewport(void) __asm__("FUN_08041dc0");
void enterViewport(void) __asm__("FUN_08042000");
void fadeVideo(void) __asm__("FUN_08042400");

#endif
