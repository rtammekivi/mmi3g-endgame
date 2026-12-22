#include "hblog.h"
#include "layermanager.h"
#include "snapshot.h"
#include "surfacecache.h"
#include "synchronizer.h"

void setEmpOption(int option)
{
    empOption = option;
}

void setAlwaysCache(int enable)
{
    alwaysCache = enable;
}

void setDumpOnAllocate(int enable)
{
    dumpOnAllocate = enable;
}

void snapshotDisplay(unsigned index, const char *filename)
{
    if (index >= deviceInfo.ndisplays)
        return;
    if (filename == NULL)
        return;
    if (filename[0] == '\0')
        return;
    if (displays->attached == 1)
        saveDisplay(&displays[index], filename, device, chip);
}

void snapshotDisplayable(int cid, const char *filename)
{
    Displayable *displayable = findDisplayable(cid);

    if (displayable == NULL)
        return;
    if (filename == NULL)
        return;
    if (filename[0] != '\0')
        saveDisplayable(displayable, filename, device, chip);
}

void snapshotAlpha(int cid, const char *filename)
{
    Displayable *displayable = findDisplayable(cid);

    if (displayable == NULL)
        return;
    if (filename == NULL)
        return;
    if (filename[0] != '\0')
        saveDisplayableAlpha(displayable, filename);
}

void setFirstLayer(unsigned display, int layer)
{
    if (display < 8)
        firstLayers[display] = layer;
}

void setBackgroundDisabled(int disabled)
{
    backgroundDisabled = disabled;
    if (verbose) {
        if (disabled)
            hb_info("Background disabled.\n");
        else
            hb_info("Background enabled.\n");
    }
}

void setDummySplash(int mode)
{
    dummySplash = mode;
    if (verbose) {
        if (mode == 0)
            hb_info("Do not create dummy splash screen.\n");
        else if (mode == 1)
            hb_info("Create dummy splash screen ONLY for display 0.\n");
        else if (mode == 2)
            hb_info("Create dummy splash screen for display 0 AND display 1.\n");
    }
}

void setMergeDisabled(int disabled)
{
    mergeDisabled = disabled;
    if (verbose) {
        if (disabled)
            hb_info("Merge disabled.\n");
        else
            hb_info("Merge enabled.\n");
    }
}

void setMaxDisplays(int count)
{
    if (count == -1 || count > 0) {
        maxDisplays = count;
        hb_info("Max display number: %d\n", count);
    } else {
        hb_error("Invalid max display number: %d\n", count);
    }
}

void setUpdatePriority(int priority)
{
    if (priority >= 0 && priority <= 255) {
        updatePriority = priority;
        hb_info("Update Priority: %d\n", priority);
    } else {
        hb_error("Invalid update priority: %d\n", priority);
    }
}

void setZone(int number)
{
    if (number >= -1) {
        zone = number;
        hb_info("Zone: %d\n", number);
    } else {
        hb_error("Invalid zone: %d\n", number);
    }
}

void setVerbose(int level)
{
    verbose = level;
    hb_info("Verbose level is %d", level);
}

int setDisplayableUpdateReady(int cid, int value)
{
    int result = 0;
    Displayable *displayable;

    pthread_mutex_lock(&updateMutex);
    displayable = findDisplayable(cid);
    if (displayable != NULL && (displayable->flags & DISPLAYABLE_SYNC_UPDATES)) {
        syncSetPending(cid, value);
        result = 1;
    }
    pthread_mutex_unlock(&updateMutex);
    return result;
}

int getDisplayableSyncState(int cid)
{
    int result = -1;
    Displayable *displayable;

    pthread_mutex_lock(&updateMutex);
    displayable = findDisplayable(cid);
    if (displayable != NULL && (displayable->flags & DISPLAYABLE_SYNC_UPDATES))
        result = syncGetState(cid);
    pthread_mutex_unlock(&updateMutex);
    return result;
}
