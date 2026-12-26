#ifndef HWGDISPLAY_H
#define HWGDISPLAY_H

typedef struct HWGPathNode {
    char *path;
    struct HWGPathNode *next;
} HWGPathNode;

typedef struct HWGPathList {
    HWGPathNode *head;
    HWGPathNode *tail;
    void *ctx;
} HWGPathList;

typedef struct HWGImageBackend {
    void *(*create)(void *ctx);
    void (*destroy)(void *lib);
    HWGImageCodec codec;
} HWGImageBackend;

typedef struct HWGSurface {
    void *ctx;
    int unk04;
    int refs;
    int unk0c;
    HWGDisplay *display;
    void *target;
} HWGSurface;

extern int hgObjectLink(void *a, void *b) __asm__("hgRefAdd");
extern char *hgjStringUTFDefault(HGJString *s);
extern void hgjStringRelease(HGJString *s);

HWGPathList *HWGPlatform_createPathList(void *ctx);
void HWGPlatform_destroyPathList(HWGPathList *l);
void HWGPlatform_destroy(HWGPlatform *p);
HWGDisplay *HWGDisplay_create(int id, HWGPlatform *p);
void HWGDisplay_destroy(HWGDisplay *d);

#endif
