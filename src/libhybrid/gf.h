#ifndef GF_H
#define GF_H

#include "hg.h"

typedef void *EGLDisplay;
typedef void *EGLConfig;
typedef void *EGLSurface;
typedef void *EGLContext;
typedef int EGLint;
typedef unsigned int EGLBoolean;

typedef void *gf_dev_t;
typedef void *gf_surface_t;
typedef void *gf_display_t;
typedef void *gf_context_t;

typedef struct gf_dev_info_t {
    int unk00[2];
    const char *name;
    int unk0c[6];
} gf_dev_info_t;

typedef struct gf_display_info_t {
    int unk00[2];
    unsigned short xres;
    unsigned short yres;
    int format;
    int unk10[7];
} gf_display_info_t;

extern int gf_dev_attach(gf_dev_t *pdev, const char *name, gf_dev_info_t *info);
extern void gf_dev_detach(gf_dev_t dev);
extern int gf_surface_attach_by_sid(gf_surface_t *psurf, gf_dev_t dev, unsigned sid);
extern void gf_surface_free(gf_surface_t surf);
extern int gf_display_attach(gf_display_t *pdisp, gf_dev_t dev, int idx, gf_display_info_t *info);
extern void gf_display_detach(gf_display_t disp);
extern int gf_context_create(gf_context_t *pctx);
extern void gf_context_free(gf_context_t ctx);
extern int gf_context_set_surface(gf_context_t ctx, gf_surface_t surf);
extern void gf_context_init(gf_context_t ctx);

extern int hgfInit(void);
extern void hgfDone(void);
extern int hgfSurfaceInfo(void *s, unsigned *info);
extern int hgfSurfaceCreate(void *s, int w, int h, int flags);
extern int hgfSurfaceSync(void *s);

typedef struct HGFPlatform {
    void *ctx;
    gf_dev_t dev;
    int mode;
    int error;
} HGFPlatform;

typedef struct HGFDisplay {
    HGFPlatform *p;
    int width;
    int height;
    int format;
    EGLDisplay dpy;
    EGLConfig config;
    gf_display_t disp;
} HGFDisplay;

struct HGFContext {
    HGFPlatform *p;
    void *handle;
};

typedef struct HGFSlot {
    int id;
    unsigned age;
    EGLSurface egl;
    gf_surface_t surf;
} HGFSlot;

typedef struct HGFContext HGFContext;

typedef struct HGFTarget {
    void *src;
    int counter;
    HGFContext *context;
    int cur;
    HGFSlot slots[3];
} HGFTarget;

int hgfTargetAge(HGFTarget *t);
void hgfDisplayDestroy(HGFDisplay *d);

#endif
