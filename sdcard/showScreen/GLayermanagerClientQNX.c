#include "GLayermanagerComponent.h"
#include "GLayermanagerHMI.h"
#include "GLayermanagerResourcemanager.h"
#include "GLayermanagerClientResourcemanagerClient.h"
#include <pthread.h>
#include <stdlib.h>
#include <string.h>

static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

static int initialized = 0;

static pthread_key_t key;

void destructValue(void *value)
{
    if (value != NULL)
    {
        free(value);
        pthread_setspecific(key, NULL);
    }
}

int lmgrConnect(void)
{
    tVersion version = {0, 0, 0};
    int *fileDescriptor = NULL;

    pthread_mutex_lock(&mutex);
    if (initialized == 0)
    {
        if (pthread_key_create(&key, destructValue) != 0)
            return LMGR_ERR_OPEN;

        initialized = 1;
    }

    pthread_mutex_unlock(&mutex);

    fileDescriptor = (int *)pthread_getspecific(key);

    if ((fileDescriptor == NULL) || (*fileDescriptor == -1))
    {
        fileDescriptor = (int *)malloc(sizeof(int));

        if (fileDescriptor == NULL)
            return LMGR_ERR_NO_MEMORY;

        *fileDescriptor = openCtrl(LMGR_DEVICE);

        pthread_setspecific(key, fileDescriptor);
    }

    if (*fileDescriptor == -1)
        return LMGR_ERR_OPEN;

    if (sendReceiveCtrl(*fileDescriptor, DCMD_LMGR_GET_VERSION, &version, sizeof(version)) == FALSE)
        return LMGR_ERR_COMMUNICATION;

    if ((version.majorVersion != LMGR_MAJOR_VERSION) || (version.minorVersion != LMGR_MINOR_VERSION))
        return LMGR_ERR_VERSION;

    return LMGR_OK;
}

int lmgrDisconnect(void)
{
    int *fileDescriptor = (int *)pthread_getspecific(key);

    if ((fileDescriptor == NULL) || (*fileDescriptor == -1))
        return LMGR_ERR_NOT_CONNECTED;

    if (closeCtrl(*fileDescriptor) == FALSE)
        return LMGR_ERR_CLOSE;

    free(fileDescriptor);
    pthread_setspecific(key, NULL);

    return LMGR_OK;
}

int lmgrComponentConnect(void)
{
    return lmgrConnect();
}

int lmgrComponentDisconnect(void)
{
    return lmgrDisconnect();
}

int lmgrHMIConnect(void)
{
    return lmgrConnect();
}

int lmgrHMIDisconnect(void)
{
    return lmgrDisconnect();
}

int lmgrRegisterDisplayable(int cid, int w, int h, unsigned int flags)
{
    int *fileDescriptor = (int *)pthread_getspecific(key);
    tRegisterDisplayable registerDisplayable;
    registerDisplayable.cid = cid;
    registerDisplayable.w = w;
    registerDisplayable.h = h;
    registerDisplayable.flags = flags;
    registerDisplayable.success = 0;

    if ((fileDescriptor == NULL) || (*fileDescriptor == -1))
        return LMGR_ERR_NOT_CONNECTED;
    if (sendReceiveCtrl(*fileDescriptor, DCMD_LMGR_REGISTER_DISPLAYABLE, &registerDisplayable, sizeof(registerDisplayable)) == FALSE)
        return LMGR_ERR_COMMUNICATION;
    if (registerDisplayable.success == 0)
        return LMGR_ERR_FAILED;

    return LMGR_OK;
}

int lmgrShowDisplayables(const int *cids, unsigned int size, unsigned int displayNumber)
{
    int *fileDescriptor = (int *)pthread_getspecific(key);
    unsigned int i;
    tShowDisplayables *showDisplayables = NULL;
    int memorySize = (size != 0) ? (sizeof(tShowDisplayables) + (size - 1) * sizeof(int)) : sizeof(tShowDisplayables);

    if ((cids == NULL) && (size != 0))
        return LMGR_ERR_NO_MEMORY;

    showDisplayables = (tShowDisplayables *)malloc(memorySize);
    if (showDisplayables == NULL)
        return LMGR_ERR_NO_MEMORY;

    showDisplayables->displayNumber = displayNumber;
    showDisplayables->size = size;

    for (i = 0; i < size; i++)
    {
        showDisplayables->cids[i] = cids[i];
    }

    if ((fileDescriptor == NULL) || (*fileDescriptor == -1))
    {
        free(showDisplayables);
        return LMGR_ERR_NOT_CONNECTED;
    }
    if (sendReceiveCtrl(*fileDescriptor, DCMD_LMGR_SHOW_DISPLAYABLES, showDisplayables, memorySize) == FALSE)
    {
        free(showDisplayables);
        return LMGR_ERR_COMMUNICATION;
    }
    free(showDisplayables);

    return LMGR_OK;
}

int lmgrUnregisterDisplayable(int cid)
{
    int *fileDescriptor = (int *)pthread_getspecific(key);

    if ((fileDescriptor == NULL) || (*fileDescriptor == -1))
        return LMGR_ERR_NOT_CONNECTED;
    if (sendReceiveCtrl(*fileDescriptor, DCMD_LMGR_UNREGISTER_DISPLAYABLE, &cid, sizeof(cid)) == FALSE)
        return LMGR_ERR_COMMUNICATION;

    return LMGR_OK;
}

int lmgrResizeDisplayable(int cid, int w, int h)
{
    int *fileDescriptor = (int *)pthread_getspecific(key);
    tResizeDisplayable resizeDisplayable;
    resizeDisplayable.cid = cid;
    resizeDisplayable.w = w;
    resizeDisplayable.h = h;

    if ((fileDescriptor == NULL) || (*fileDescriptor == -1))
        return LMGR_ERR_NOT_CONNECTED;
    if (sendReceiveCtrl(*fileDescriptor, DCMD_LMGR_RESIZE_DISPLAYABLE, &resizeDisplayable, sizeof(resizeDisplayable)) == FALSE)
        return LMGR_ERR_COMMUNICATION;

    return LMGR_OK;
}

int lmgrGetVfb(int cid, tLmgrSurfaceData *pSurfaceData)
{
    int *fileDescriptor = (int *)pthread_getspecific(key);
    tGetVfb getVfb;
    getVfb.cid = cid;
    getVfb.sid = -1;
    getVfb.alpha_sid = -1;
    getVfb.uniqueId = -1;

    if (pSurfaceData == NULL)
        return LMGR_ERR_NO_MEMORY;

    if ((fileDescriptor == NULL) || (*fileDescriptor == -1))
        return LMGR_ERR_NOT_CONNECTED;
    if (sendReceiveCtrl(*fileDescriptor, DCMD_LMGR_GET_VFB, &getVfb, sizeof(getVfb)) == FALSE)
        return LMGR_ERR_COMMUNICATION;

    pSurfaceData->sid = getVfb.sid;
    pSurfaceData->alpha_sid = getVfb.alpha_sid;
    pSurfaceData->uniqueId = getVfb.uniqueId;

    return LMGR_OK;
}

int lmgrUpdateVfb(int cid)
{
    int *fileDescriptor = (int *)pthread_getspecific(key);

    if ((fileDescriptor == NULL) || (*fileDescriptor == -1))
        return LMGR_ERR_NOT_CONNECTED;
    if (sendReceiveCtrl(*fileDescriptor, DCMD_LMGR_UPDATE_VFB, &cid, sizeof(cid)) == FALSE)
        return LMGR_ERR_COMMUNICATION;

    return LMGR_OK;
}

int lmgrLockDisplay(unsigned int displayNumber)
{
    int *fileDescriptor = (int *)pthread_getspecific(key);

    if ((fileDescriptor == NULL) || (*fileDescriptor == -1))
        return LMGR_ERR_NOT_CONNECTED;
    if (sendReceiveCtrl(*fileDescriptor, DCMD_LMGR_LOCK_DISPLAY, &displayNumber, sizeof(displayNumber)) == FALSE)
        return LMGR_ERR_COMMUNICATION;

    return LMGR_OK;
}

int lmgrUnlockDisplay(unsigned int displayNumber)
{
    int *fileDescriptor = (int *)pthread_getspecific(key);

    if ((fileDescriptor == NULL) || (*fileDescriptor == -1))
        return LMGR_ERR_NOT_CONNECTED;
    if (sendReceiveCtrl(*fileDescriptor, DCMD_LMGR_UNLOCK_DISPLAY, &displayNumber, sizeof(displayNumber)) == FALSE)
        return LMGR_ERR_COMMUNICATION;

    return LMGR_OK;
}

int lmgrSetOpacity(int cid, unsigned int opacity, unsigned int displayNumber)
{
    int *fileDescriptor = (int *)pthread_getspecific(key);
    tValue opacitySettings;

    if (opacity > 255)
        opacity = 255;

    opacitySettings.cid = cid;
    opacitySettings.value = opacity;
    opacitySettings.displayNumber = displayNumber;

    if ((fileDescriptor == NULL) || (*fileDescriptor == -1))
        return LMGR_ERR_NOT_CONNECTED;
    if (sendReceiveCtrl(*fileDescriptor, DCMD_LMGR_SET_OPACITY, &opacitySettings, sizeof(opacitySettings)) == FALSE)
        return LMGR_ERR_COMMUNICATION;

    return LMGR_OK;
}

int lmgrSetDestinationViewport(int cid, int dvx, int dvy, int dvw, int dvh, unsigned int displayNumber)
{
    int *fileDescriptor = (int *)pthread_getspecific(key);
    tDestinationViewport viewport;

    viewport.cid = cid;
    viewport.dvx = dvx;
    viewport.dvy = dvy;
    viewport.dvw = dvw;
    viewport.dvh = dvh;
    viewport.displayNumber = displayNumber;

    if ((fileDescriptor == NULL) || (*fileDescriptor == -1))
        return LMGR_ERR_NOT_CONNECTED;
    if (sendReceiveCtrl(*fileDescriptor, DCMD_LMGR_SET_DESTINATION_VIEWPORT, &viewport, sizeof(viewport)) == FALSE)
        return LMGR_ERR_COMMUNICATION;

    return LMGR_OK;
}

int lmgrSetSourceViewport(int cid, int svx, int svy, int svw, int svh)
{
    int *fileDescriptor = (int *)pthread_getspecific(key);
    tSourceViewport viewport;

    viewport.cid = cid;
    viewport.svx = svx;
    viewport.svy = svy;
    viewport.svw = svw;
    viewport.svh = svh;

    if ((fileDescriptor == NULL) || (*fileDescriptor == -1))
        return LMGR_ERR_NOT_CONNECTED;
    if (sendReceiveCtrl(*fileDescriptor, DCMD_LMGR_SET_SOURCE_VIEWPORT, &viewport, sizeof(viewport)) == FALSE)
        return LMGR_ERR_COMMUNICATION;

    return LMGR_OK;
}

int lmgrGetDimension(int cid, tLmgrDisplayableData *pDisplayableData)
{
    int *fileDescriptor = (int *)pthread_getspecific(key);
    tDimension dimension;
    dimension.cid = cid;
    dimension.w = -1;
    dimension.h = -1;

    if (pDisplayableData == NULL)
        return LMGR_ERR_NO_MEMORY;

    if ((fileDescriptor == NULL) || (*fileDescriptor == -1))
        return LMGR_ERR_NOT_CONNECTED;
    if (sendReceiveCtrl(*fileDescriptor, DCMD_LMGR_GET_DIMENSION, &dimension, sizeof(dimension)) == FALSE)
        return LMGR_ERR_COMMUNICATION;

    pDisplayableData->w = dimension.w;
    pDisplayableData->h = dimension.h;

    return LMGR_OK;
}

int lmgrScreenshot(unsigned int displayNumber, const char *const filename)
{
    int *fileDescriptor = (int *)pthread_getspecific(key);
    tScreenshot *screenshot = NULL;
    int memorySize = sizeof(tScreenshot);

    if (filename == NULL)
        return LMGR_ERR_NO_MEMORY;

    if ((fileDescriptor == NULL) || (*fileDescriptor == -1))
        return LMGR_ERR_NOT_CONNECTED;

    memorySize += strlen(filename);

    screenshot = (tScreenshot *)malloc(memorySize);
    if (screenshot == NULL)
        return LMGR_ERR_NO_MEMORY;

    screenshot->displayNumber = displayNumber;
    strcpy(screenshot->filename, filename);

    if (sendReceiveCtrl(*fileDescriptor, DCMD_LMGR_SCREENSHOT, screenshot, memorySize) == FALSE)
    {
        free(screenshot);
        return LMGR_ERR_COMMUNICATION;
    }

    free(screenshot);
    return LMGR_OK;
}

int lmgrUpdateVfbRect(int cid, int x, int y, int w, int h)
{
    int *fileDescriptor = (int *)pthread_getspecific(key);
    tUpdateRect rectangle;

    rectangle.cid = cid;
    rectangle.x = x;
    rectangle.y = y;
    rectangle.w = w;
    rectangle.h = h;

    if ((fileDescriptor == NULL) || (*fileDescriptor == -1))
        return LMGR_ERR_NOT_CONNECTED;
    if (sendReceiveCtrl(*fileDescriptor, DCMD_LMGR_UPDATE_VFB_RECT, &rectangle, sizeof(rectangle)) == FALSE)
        return LMGR_ERR_COMMUNICATION;

    return LMGR_OK;
}

int lmgrDebugUpdateVFB(int cid)
{
    int *fileDescriptor = (int *)pthread_getspecific(key);

    if ((fileDescriptor == NULL) || (*fileDescriptor == -1))
        return LMGR_ERR_NOT_CONNECTED;
    if (sendReceiveCtrl(*fileDescriptor, DCMD_LMGR_DEBUG_UPDATE_VFB, &cid, sizeof(cid)) == FALSE)
        return LMGR_ERR_COMMUNICATION;

    return LMGR_OK;
}

int lmgrSetChroma(int cid, unsigned int mode, unsigned int color0, unsigned int color1)
{
    int *fileDescriptor = (int *)pthread_getspecific(key);
    tChroma chroma;

    chroma.cid = cid;
    chroma.mode = mode;
    chroma.color0 = color0;
    chroma.color1 = color1;

    if ((fileDescriptor == NULL) || (*fileDescriptor == -1))
        return LMGR_ERR_NOT_CONNECTED;
    if (sendReceiveCtrl(*fileDescriptor, DCMD_LMGR_SET_CHROMA, &chroma, sizeof(chroma)) == FALSE)
        return LMGR_ERR_COMMUNICATION;

    return LMGR_OK;
}

int lmgrSetRefreshRate(unsigned int refresh, unsigned int displayNumber)
{
    int *fileDescriptor = (int *)pthread_getspecific(key);
    tRefreshRate refreshRate;

    refreshRate.displayNumber = displayNumber;
    refreshRate.refresh = refresh;
    refreshRate.success = 0;

    if ((fileDescriptor == NULL) || (*fileDescriptor == -1))
        return LMGR_ERR_NOT_CONNECTED;
    if (sendReceiveCtrl(*fileDescriptor, DCMD_LMGR_SET_REFRESH_RATE, &refreshRate, sizeof(refreshRate)) == FALSE)
        return LMGR_ERR_COMMUNICATION;
    if (refreshRate.success == 0)
        return LMGR_ERR_REFRESH_RATE;

    return LMGR_OK;
}
