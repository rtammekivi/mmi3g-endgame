#ifndef GLAYERMANAGERRESOURCEMANAGER_H
#define GLAYERMANAGERRESOURCEMANAGER_H

#include <devctl.h>

#define LMGR_DEVICE "/dev/layermanager"
#define LMGR_MAJOR_VERSION 1
#define LMGR_MINOR_VERSION 1

#define DCMD_LMGR_REGISTER_DISPLAYABLE __DIOTF(_DCMD_MISC, 0, tRegisterDisplayable)
#define DCMD_LMGR_UNREGISTER_DISPLAYABLE __DIOT(_DCMD_MISC, 1, int)
#define DCMD_LMGR_RESIZE_DISPLAYABLE __DIOT(_DCMD_MISC, 2, tResizeDisplayable)
#define DCMD_LMGR_GET_VFB __DIOTF(_DCMD_MISC, 3, tGetVfb)
#define DCMD_LMGR_UPDATE_VFB __DIOT(_DCMD_MISC, 4, int)
#define DCMD_LMGR_SHOW_DISPLAYABLES __DIOT(_DCMD_MISC, 5, tShowDisplayables)
#define DCMD_LMGR_GET_VERSION __DIOTF(_DCMD_MISC, 6, tVersion)
#define DCMD_LMGR_LOCK_DISPLAY __DIOT(_DCMD_MISC, 7, unsigned int)
#define DCMD_LMGR_UNLOCK_DISPLAY __DIOT(_DCMD_MISC, 8, unsigned int)
#define DCMD_LMGR_SET_OPACITY __DIOT(_DCMD_MISC, 9, tValue)
#define DCMD_LMGR_SET_DESTINATION_VIEWPORT __DIOT(_DCMD_MISC, 10, tDestinationViewport)
#define DCMD_LMGR_SET_SOURCE_VIEWPORT __DIOT(_DCMD_MISC, 11, tSourceViewport)
#define DCMD_LMGR_GET_DIMENSION __DIOTF(_DCMD_MISC, 12, tDimension)
#define DCMD_LMGR_SCREENSHOT __DIOT(_DCMD_MISC, 13, tScreenshot)
#define DCMD_LMGR_UPDATE_VFB_RECT __DIOT(_DCMD_MISC, 14, tUpdateRect)
#define DCMD_LMGR_DEBUG_UPDATE_VFB __DIOT(_DCMD_MISC, 15, int)
#define DCMD_LMGR_SET_CHROMA __DIOT(_DCMD_MISC, 16, tChroma)
#define DCMD_LMGR_SET_REFRESH_RATE __DIOTF(_DCMD_MISC, 17, tRefreshRate)

typedef struct {
    int cid;
    int w;
    int h;
    unsigned int flags;
    int success;
} tRegisterDisplayable;

typedef struct {
    unsigned int displayNumber;
    unsigned int size;
    int cids[1];
} tShowDisplayables;

typedef struct {
    int cid;
    int w;
    int h;
} tResizeDisplayable;

typedef struct {
    int cid;
    int sid;
    int alpha_sid;
    int uniqueId;
} tGetVfb;

typedef struct {
    unsigned int majorVersion;
    unsigned int minorVersion;
    unsigned int patchVersion;
} tVersion;

typedef struct {
    int cid;
    unsigned int value;
    unsigned int displayNumber;
} tValue;

typedef struct {
    int cid;
    int dvx;
    int dvy;
    int dvw;
    int dvh;
    unsigned int displayNumber;
} tDestinationViewport;

typedef struct {
    int cid;
    int svx;
    int svy;
    int svw;
    int svh;
} tSourceViewport;

typedef struct {
    int cid;
    int w;
    int h;
} tDimension;

typedef struct {
    unsigned int displayNumber;
    char filename[1];
} tScreenshot;

typedef struct {
    int cid;
    int x;
    int y;
    int w;
    int h;
} tUpdateRect;

typedef struct {
    int cid;
    unsigned int mode;
    unsigned int color0;
    unsigned int color1;
} tChroma;

typedef struct {
    unsigned int displayNumber;
    unsigned int refresh;
    int success;
} tRefreshRate;

#endif
