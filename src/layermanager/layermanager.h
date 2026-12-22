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

#define NEXT_BUFFER(layer) (((layer)->current + 1) % 3)

#define LAYER_SURFACE(layer, index) \
    ((index) == 0 ? (layer)->surface0 : (index) == 1 ? (layer)->surface1 : (layer)->surface2)

#define LAYER_ALPHA_SURFACE(layer, index) \
    ((index) == 0 ? (layer)->alphaSurface0 : (index) == 1 ? (layer)->alphaSurface1 : (layer)->alphaSurface2)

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

typedef struct {
    unsigned mode;
    gf_color_t color0;
    gf_color_t color1;
} ChromaKey;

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
    int terminated;
    int changed;
} Display;

struct Layer {
    int index;
    gf_layer_t layer;
    Display *display;
    gf_surface_t surface0;
    gf_surface_t surface1;
    gf_surface_t surface2;
    int current;
    int states[3];
    gf_surface_t alphaSurface0;
    gf_surface_t alphaSurface1;
    gf_surface_t alphaSurface2;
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
    gf_surface_t surface0;
    gf_surface_t surface1;
    int current;
    gf_surface_t alphaSurface0;
    gf_surface_t alphaSurface1;
    int valid;
    ListNode *layers;
    int videoSource;
    int buffers;
    int currentBuffer;
    int uids[3];
    ListNode *settings;
    Region source;
    char *shown;
    char *updated;
    Region damage[3];
    gf_surface_t lastSurface;
    int copied;
    ChromaKey chroma;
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
void makeDisplayableAlphaSurfaces(Displayable *displayable) __asm__("FUN_080449e8");
void clearLayerAlphaSurface(Layer *layer) __asm__("FUN_08045c38");
void clearLayerSurface(Layer *layer) __asm__("FUN_08045d8c");
void makeLayerAlphaSurface(Layer *layer) __asm__("FUN_08045f64");
void makeLayerSurface(Layer *layer, int w, int h) __asm__("FUN_08046150");
int isNextBufferFree(Layer *layer, int buffer) __asm__("FUN_080465d8");
int calculateBounds(Layer *layer, int *x1, int *y1, int *x2, int *y2) __asm__("FUN_0804636c");
void mergeDisplayable(Layer *layer, Displayable *displayable, int x, int y, int index) __asm__("FUN_08044bfc");
void insertDisplayable(int index, int position, Displayable *displayable) __asm__("FUN_08046cf4");
void assignSurfaces(int index) __asm__("FUN_08046da0");
void flipBackground(int terminated, int index) __asm__("FUN_080466ec");
void assignLayers(int *cids, unsigned count, int index) __asm__("FUN_080478c8");
void freeDummySurface(void) __asm__("FUN_080482ec");
void setChip(Chip type) __asm__("FUN_08048364");
void setVideoSource(int cid, int source) __asm__("FUN_080483e8");
int initGF(void) __asm__("FUN_0804842c");
void triggerUpdate(void) __asm__("FUN_08048b10");
void updateLayer(Layer *layer, int trigger) __asm__("FUN_08048b54");
void updateDisplay(int index) __asm__("FUN_080495f0");
void showDisplayable(Displayable *displayable) __asm__("FUN_080497d4");
int initDisplayable(Displayable *displayable) __asm__("FUN_08046864");
int addDisplayable(int cid, int w, int h, int flags) __asm__("FUN_080498c8");
void removeDisplayable(int cid, int noCache) __asm__("FUN_08049c04");
void terminateGF(void) __asm__("FUN_0804a000");
void resizeDisplayable(int cid, int w, int h) __asm__("FUN_0804a2c8");
void swapBuffers(Displayable *displayable) __asm__("FUN_0804a7e0");
void flushDisplayable(int cid) __asm__("FUN_0804a90c");
void flushDisplayableRegion(int cid, int x, int y, int w, int h) __asm__("FUN_0804a958");
int getVirtualFrameBufferId(int cid, int *alphaSid, int *uid) __asm__("FUN_0804aa94");
void createDummySplash(int index) __asm__("FUN_0804b1c0");
void showDisplayables(int *cids, unsigned count, int index) __asm__("FUN_0804b36c");
void mergeAll(int index) __asm__("FUN_0804b730");
void separateLayers(int index) __asm__("FUN_0804b79c");
void setDisplayableOpacity(int cid, unsigned opacity, int index) __asm__("FUN_0804b80c");
void setDisplayableChroma(int cid, unsigned mode, gf_color_t color0, gf_color_t color1) __asm__("FUN_0804ba34");
int setDisplayRefresh(int refresh, int index) __asm__("FUN_0804bac0");
void setDisplayableDestinationViewport(int cid, int x, int y, int w, int h, int index) __asm__("FUN_0804bba0");
void setDisplayableSourceViewport(int cid, int x, int y, int w, int h) __asm__("FUN_0804bd48");
void getDisplayableSize(int cid, int *w, int *h) __asm__("FUN_0804be78");
int appendString(char *buffer, const char *text, unsigned size) __asm__("FUN_0804becc");
void dumpAll(char *buffer, int size) __asm__("FUN_0804bf2c");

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
