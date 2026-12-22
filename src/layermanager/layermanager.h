#ifndef LAYERMANAGER_H
#define LAYERMANAGER_H

#include <pthread.h>

#include "gf.h"
#include "intmap.h"

typedef enum {
    CHIP_UNKNOWN = 0,
    CHIP_CARMINE = 1,
    CHIP_CORAL = 2,
    CHIP_FPGA = 3,
    CHIP_EMP = 4,
    CHIP_WINSIM = 5,
    CHIP_VMWARE = 6,
    CHIP_ATLAS = 7,
    CHIP_CARMINE16 = 8,
    CHIP_CARMINE24 = 9,
    CHIP_FPGA16 = 10
} Chip;

enum {
    DISPLAYABLE_VIDEO = 1,
    DISPLAYABLE_TRANSPARENT = 2,
    DISPLAYABLE_OPENGL = 4,
    DISPLAYABLE_SYNC_BUFFERS = 8,
    DISPLAYABLE_PREMULTIPLIED = 16,
    DISPLAYABLE_SYNC_UPDATES = 32
};

enum {
    BUFFER_FREE = 0,
    BUFFER_QUEUED = 3,
    BUFFER_OUTDATED = 4
};

typedef struct ListNode {
    void *data;
    struct ListNode *next;
} ListNode;

typedef struct {
    int x;
    int y;
    int w;
    int h;
} Region;

typedef struct Layer Layer;

typedef struct {
    int index;
    gf_display_t display;
    gf_display_info_t info;
    int attached;
    Layer *layers;
    int state;
    int *displayables;
    int displayableCount;
    int maxLayers;
    int firstLayer;
    int order[16];
    int refresh;
    int changed;
} Display;

struct Layer {
    int index;
    gf_layer_t layer;
    Display *display;
    gf_surface_t surfaces[3];
    int current;
    int states[3];
    gf_surface_t alphaSurfaces[3];
    int enabled;
    int attached;
    ListNode *displayables;
    int displayableCount;
    int merged;
    int transparent;
    int format;
    int x1;
    int y1;
    int x2;
    int y2;
    int overlapping;
    int video;
    int opacity;
    gf_surface_t oldSurfaces[3];
    gf_surface_t oldAlphaSurfaces[3];
    int hasOldSurfaces;
};

typedef struct {
    Display *display;
    int x;
    int y;
    int opacity;
} DisplaySettings;

typedef struct {
    int cid;
    int w;
    int h;
    int flags;
    gf_surface_t surfaces[2];
    int current;
    gf_surface_t alphaSurfaces[2];
    int valid;
    ListNode *layers;
    int videoSource;
    int buffers;
    int currentBuffer;
    int uids[3];
    ListNode *settings;
    Region source;
    int *shown;
    char *updated;
    Region damage[3];
    gf_surface_t lastSurface;
    int copied;
    gf_chroma_t chroma;
} Displayable;

extern gf_dev_t device __asm__("d_08054404");
extern Chip chip __asm__("d_08054408");
extern Display *displays __asm__("d_0805440c");
extern int pendingUpdates __asm__("d_08054410");
extern pthread_cond_t updateCondition __asm__("d_08054414");
extern int updateState __asm__("d_0805441c");
extern pthread_mutex_t updateMutex __asm__("d_08054420");
extern int updatePriority __asm__("d_08054428");
extern gf_format_t pixelFormat __asm__("d_0805442c");
extern ListNode *displayables __asm__("d_08054430");
extern int verbose __asm__("d_08054434");
extern int zone __asm__("d_08054438");
extern int maxDisplays __asm__("d_0805443c");
extern int mergeDisabled __asm__("d_08054440");
extern int dummySplash __asm__("d_08054444");
extern int backgroundDisabled __asm__("d_08054448");
extern int firstLayers[8] __asm__("d_0805444c");
extern int empOption __asm__("d_0805446c");
extern IntMap *videoSources __asm__("d_08054474");
extern gf_surface_t dummySurface __asm__("d_08054478");
extern gf_dev_info_t deviceInfo __asm__("d_0805867c");

gf_dev_t getDevice(void) __asm__("FUN_08043798");
int getNumberOfDisplays(void) __asm__("FUN_080437b0");
int getNextUid(Displayable *displayable) __asm__("FUN_080437e4");
Display *getDisplay(unsigned index) __asm__("FUN_08043830");
int hasDisplaySize(int index, int w, int h) __asm__("FUN_08043ca8");
void clearDisplay(int index) __asm__("FUN_08043ce8");
int useSecondLayerSet(Display *display) __asm__("FUN_0804402c");
Layer *getLayer(Display *display, unsigned index) __asm__("FUN_08044088");
DisplaySettings *findSettings(Displayable *displayable, Display *display) __asm__("FUN_0804416c");
int needsBlending(Layer *layer) __asm__("FUN_0804419c");
Displayable *findDisplayable(int cid) __asm__("FUN_08044210");
int isNextTransparent(int *cids, unsigned count, unsigned first) __asm__("FUN_0804423c");
int hasTransparent(int *cids, unsigned count, unsigned first) __asm__("FUN_0804429c");
int hasVideo(int *cids, unsigned count, unsigned first) __asm__("FUN_080442ec");
int isVideoLayerMoved(int index) __asm__("FUN_0804433c");
int getLayerPosition(Layer *layer) __asm__("FUN_080443ec");
int getVideoLayerPosition(int index) __asm__("FUN_08044424");
int findInt(int *values, int count, int value) __asm__("FUN_08044568");
int terminateList(int *values, int count) __asm__("FUN_08044590");
void freeAlphaSurface(Layer *layer) __asm__("FUN_080445d4");
int prepareNextBuffer(Layer *layer) __asm__("FUN_08044658");
void clearDisplayableAlphaSurface(Displayable *displayable) __asm__("FUN_08044794");
void createDummySurface(void) __asm__("FUN_08044888");

void setEmpOption(int option) __asm__("FUN_0804c9cc");
void setAlwaysCache(int enable) __asm__("FUN_0804c9e4");
void setDumpOnAllocate(int enable) __asm__("FUN_0804c9fc");
void snapshotDisplay(unsigned index, const char *filename) __asm__("FUN_0804ca14");
void snapshotDisplayable(int cid, const char *filename) __asm__("FUN_0804ca9c");
void snapshotAlpha(int cid, const char *filename) __asm__("FUN_0804caec");
void setFirstLayer(unsigned display, int layer) __asm__("FUN_0804cb2c");
void setBackgroundDisabled(int disabled) __asm__("FUN_0804cb4c");
void setDummySplash(int mode) __asm__("FUN_0804cb94");
void setMergeDisabled(int disabled) __asm__("FUN_0804cbf8");
void setMaxDisplays(int count) __asm__("FUN_0804cc40");
void setUpdatePriority(int priority) __asm__("FUN_0804cc8c");
void setZone(int number) __asm__("FUN_0804cccc");
void setVerbose(int level) __asm__("FUN_0804cd0c");
int setDisplayableUpdateReady(int cid, int value) __asm__("FUN_0804cd30");
int getDisplayableSyncState(int cid) __asm__("FUN_0804cd90");

ListNode *listPrepend(ListNode **list, void *data) __asm__("FUN_0804e470");
void listRemove(ListNode **list, void *data) __asm__("FUN_0804e4b0");

#endif
