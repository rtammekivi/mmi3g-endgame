#include <string.h>
#include <stdio.h>
#include "hg.h"

extern void *hglGetFunctions(void);

typedef void *EGLDisplay;
typedef void *EGLConfig;
typedef void *EGLSurface;
typedef int EGLint;
typedef unsigned int EGLBoolean;

extern EGLDisplay eglGetDisplay(void *dev);
extern EGLBoolean eglInitialize(EGLDisplay dpy, EGLint *major, EGLint *minor);
extern EGLBoolean eglTerminate(EGLDisplay dpy);
extern EGLBoolean eglChooseConfig(EGLDisplay dpy, const EGLint *attribs, EGLConfig *configs, EGLint size,
                                  EGLint *num);
extern EGLSurface eglCreatePixmapSurface(EGLDisplay dpy, EGLConfig config, void *pixmap, const EGLint *attribs);
extern EGLBoolean eglDestroySurface(EGLDisplay dpy, EGLSurface surface);
extern EGLint eglGetError(void);

typedef void *gf_dev_t;
typedef void *gf_surface_t;
typedef void *gf_display_t;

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

extern int hgfInit(void) __asm__("FUN_00046d3c");
extern void hgfDone(void) __asm__("FUN_00046d50");
extern int hgfSurfaceInfo(void *s, unsigned *info) __asm__("FUN_00046f84");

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

typedef struct HGFSlot {
    int id;
    unsigned age;
    EGLSurface egl;
    gf_surface_t surf;
} HGFSlot;

typedef struct HGFTarget {
    void *src;
    int counter;
    int unk08;
    int cur;
    HGFSlot slots[3];
} HGFTarget;

static int hgfTargetAge(HGFTarget *t)
{
    int order[3];
    int used[3];
    int i, j;

    if (t->counter == -1) {
        for (i = 0; i < 3; i++)
            used[i] = 0;
        for (i = 0; i < 3; i++) {
            unsigned best = -1;
            int bi = -1;

            for (j = 0; j < 3; j++) {
                unsigned a = t->slots[j].age;

                if (!used[j] && a < best) {
                    best = a;
                    bi = j;
                }
            }
            used[bi] = 1;
            order[i] = bi;
        }
        for (i = 0; i < 3; i++)
            t->slots[order[i]].age = i;
        t->counter = 3;
    }
    return t->counter++;
}

static int hgfTargetSelect(HGFDisplay *d, HGFTarget *t, int id, unsigned sid)
{
    HGFSlot *s;
    unsigned best;
    int i, bi, r;

    for (i = 0; i < 3; i++) {
        if (id == t->slots[i].id) {
            t->cur = i;
            t->slots[i].age = hgfTargetAge(t);
            return 0;
        }
    }
    best = -1;
    bi = 0;
    for (i = 0; i < 3; i++) {
        if (t->slots[i].age < best) {
            bi = i;
            best = t->slots[i].age;
        }
    }
    s = &t->slots[bi];
    if (s->id != -1) {
        if (d->p->mode == 1 && s->egl != 0) {
            eglDestroySurface(d->dpy, s->egl);
            s->egl = 0;
        }
        if (s->surf != 0) {
            gf_surface_free(s->surf);
            s->surf = 0;
        }
    }
    r = gf_surface_attach_by_sid(&s->surf, d->p->dev, sid);
    if (r != 0)
        return r;
    if (d->p->mode == 1) {
        s->egl = eglCreatePixmapSurface(d->dpy, d->config, s->surf, 0);
        if (s->egl == 0)
            return eglGetError();
    }
    s->id = id;
    s->age = hgfTargetAge(t);
    t->cur = bi;
    return 0;
}

int hgfTargetBind(HGFDisplay *d, HGFTarget *t)
{
    unsigned info[3];
    int r;

    r = hgfSurfaceInfo(t->src, info);
    if (r != 0)
        return r;
    r = hgfTargetSelect(d, t, info[2], info[0]);
    if (r != 0)
        return r;
    return 0;
}

static __inline__ int hgfStartsWith(const char *s, const char *prefix)
{
    return strstr(s, prefix) == s;
}

static int hgfOpen(void *unused, gf_dev_t *dev, int *mode)
{
    gf_dev_info_t info;
    int r;

    r = gf_dev_attach(dev, 0, &info);
    if (r != 0)
        return r;
    r = hgfInit();
    if (r != 0) {
        gf_dev_detach(*dev);
        *dev = 0;
        return r;
    }
    if (hgfStartsWith(info.name, "nv")) {
        *mode = 1;
        puts("Using NVIDIA driver");
    } else if (hgfStartsWith(info.name, "TI Jacinto")) {
        *mode = 2;
        puts("Using TI Jacinto driver");
    } else {
        *mode = 0;
        puts("Using HB FPGA driver");
    }
    return 0;
}

static void hgfClose(gf_dev_t dev)
{
    hgfDone();
    gf_dev_detach(dev);
}

HGFPlatform *hgfCreate(void *ctx)
{
    HGFPlatform *p = hgAlloc(ctx, sizeof(HGFPlatform), 0, 0, 0);

    if (p == 0)
        return 0;
    p->ctx = ctx;
    if (hgfOpen(0, &p->dev, &p->mode) != 0) {
        hgFree(ctx, p);
        return 0;
    }
    p->error = 0;
    return p;
}

void *hgfGetGL(HGFPlatform *p)
{
    if (p->mode == 1)
        return hglGetFunctions();
    return 0;
}

void hgfDestroy(HGFPlatform *p)
{
    if (p->dev != 0)
        hgfClose(p->dev);
    hgFree(p->ctx, p);
}

int hgfGetError(HGFPlatform *p)
{
    return p->error;
}

static EGLint hgfConfigAttribs[] = {
    0x302e, 0, 0x3024, 1, 0x3023, 1, 0x3022, 1, 0x3021, 1, 0x3026, 1, 0x3025, 0, 0x3038,
};

static void hgfDisplayDestroy(HGFDisplay *d);

HGFDisplay *hgfDisplayCreate(HGFPlatform *p, int idx)
{
    gf_display_info_t info;
    EGLint n;
    HGFDisplay *d = hgAlloc(p->ctx, sizeof(HGFDisplay), 0, 0, 0);
    int r;

    if (d == 0)
        return 0;
    d->width = 0;
    d->height = 0;
    d->format = 0;
    d->dpy = 0;
    d->config = 0;
    d->disp = 0;
    d->p = p;
    r = gf_display_attach(&d->disp, p->dev, idx, &info);
    if (r != 0) {
        p->error = r;
        hgfDisplayDestroy(d);
        return 0;
    }
    d->width = info.xres;
    d->height = info.yres;
    d->format = info.format;
    if (p->mode == 1) {
        d->dpy = eglGetDisplay(p->dev);
        if (d->dpy == 0) {
            p->error = eglGetError();
            hgfDisplayDestroy(d);
            return 0;
        }
        if (eglInitialize(d->dpy, 0, 0) != 1) {
            p->error = eglGetError();
            hgfDisplayDestroy(d);
            return 0;
        }
        hgfConfigAttribs[1] = d->format;
        eglChooseConfig(d->dpy, hgfConfigAttribs, &d->config, 1, &n);
        if (n <= 0) {
            p->error = 1;
            hgfDisplayDestroy(d);
            return 0;
        }
    }
    return d;
}

static void hgfDisplayDestroy(HGFDisplay *d)
{
    if (d->dpy != 0)
        eglTerminate(d->dpy);
    if (d->disp != 0)
        gf_display_detach(d->disp);
    hgFree(d->p->ctx, d);
}
