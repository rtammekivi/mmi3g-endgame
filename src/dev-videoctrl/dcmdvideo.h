#ifndef DCMDVIDEO_H
#define DCMDVIDEO_H

#include <devctl.h>

#include "videoctrl.h"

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

#define DCMD_VIDEO_STANDARD __DIOT(_DCMD_MISC, 0, Parameter)
#define DCMD_VIDEO_SOURCE __DIOT(_DCMD_MISC, 1, Parameter)
#define DCMD_VIDEO_BRIGHTNESS __DIOT(_DCMD_MISC, 2, Parameter)
#define DCMD_VIDEO_CONTRAST __DIOT(_DCMD_MISC, 3, Parameter)
#define DCMD_VIDEO_SATURATION __DIOT(_DCMD_MISC, 4, Parameter)
#define DCMD_VIDEO_HUE __DIOT(_DCMD_MISC, 5, Parameter)
#define DCMD_VIDEO_STATUS __DIOTF(_DCMD_MISC, 6, Parameter)
#define DCMD_VIDEO_UPDATE __DIOT(_DCMD_MISC, 7, int)
#define DCMD_VIDEO_RESERVED __DIOTF(_DCMD_MISC, 8, int)
#define DCMD_VIDEO_INPUT_VIEWPORT __DIOT(_DCMD_MISC, 9, InputViewport)
#define DCMD_VIDEO_INPUT_DIMENSION __DIOT(_DCMD_MISC, 10, Dimension)
#define DCMD_VIDEO_CAPTURE __DIOT(_DCMD_MISC, 11, Parameter)
#define DCMD_VIDEO_MODE __DIOT(_DCMD_MISC, 12, Parameter)

typedef enum {
    STANDARD_PAL = 1,
    STANDARD_NTSC = 2,
    STANDARD_RGB = 10
} VideoStandard;

typedef enum {
    MODE_BOB = 0,
    MODE_WEAVE = 1,
    MODE_ODD_ONLY = 2
} CaptureMode;

#define CHANGED_STANDARD 0x001
#define CHANGED_SOURCE 0x002
#define CHANGED_BRIGHTNESS 0x004
#define CHANGED_SATURATION 0x008
#define CHANGED_HUE 0x010
#define CHANGED_CONTRAST 0x020
#define CHANGED_VIEWPORT 0x040
#define CHANGED_DIMENSION 0x080
#define CHANGED_CAPTURE 0x100
#define CHANGED_MODE 0x200

#define STATUS_NO_SIGNAL 0x08000200
#define STATUS_SIGNAL 0x00000010
#define STATUS_LOCKED 0x00000020
#define STATUS_60HZ 0x00000100
#define STATUS_PAL 0x04000000
#define STATUS_NTSC 0x08000000
#define STATUS_ANY_STANDARD 0x0f000000
#define STATUS_UNAVAILABLE 0x0f0003f0

typedef struct {
    VideoStandard standard;
    CaptureMode mode;
    int source;
    int brightness;
    int saturation;
    int hue;
    int contrast;
    int x;
    int y;
    int w;
    int h;
    int width;
    int height;
    int capture;
    int changed;
} Settings;

extern Settings settings[MAX_VIDEO_PROCESSORS] __asm__("d_080483dc");

#endif
