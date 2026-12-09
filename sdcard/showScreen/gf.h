#ifndef GF_H
#define GF_H

typedef unsigned gf_format_t;
typedef unsigned gf_color_t;
typedef int gf_sid_t;

typedef struct _gf_dev *gf_dev_t;
typedef struct _gf_display *gf_display_t;
typedef struct _gf_surface *gf_surface_t;
typedef struct _gf_context *gf_context_t;

#define GF_FORMAT_BGRA8888 0x00001420

#define GF_SURFACE_CREATE_2D_ACCESSIBLE 0x00000004
#define GF_SURFACE_CREATE_SHAREABLE 0x00000008

typedef struct {
    int ndisplays;
    unsigned reserved0;
    const char *description;
    unsigned reserved[6];
} gf_dev_info_t;

typedef struct {
    int nlayers;
    int main_layer_index;
    unsigned short xres;
    unsigned short yres;
    gf_format_t format;
    int refresh;
    unsigned reserved[6];
} gf_display_info_t;

typedef struct {
    unsigned ncolors;
    gf_color_t *colors;
} gf_palette_t;

int gf_dev_attach(gf_dev_t *pgdev, const char *name, gf_dev_info_t *info);
int gf_display_attach(gf_display_t *pdisplay, gf_dev_t gdev, unsigned index, gf_display_info_t *info);
int gf_surface_create(gf_surface_t *psurface, gf_dev_t gdev, int w, int h, gf_format_t format,
                      const gf_palette_t *palette, unsigned flags);
int gf_surface_attach(gf_surface_t *psurface, gf_dev_t gdev, int w, int h, int stride, gf_format_t format,
                      const gf_palette_t *palette, void *vaddr, unsigned flags);
int gf_surface_attach_by_sid(gf_surface_t *psurface, gf_dev_t gdev, gf_sid_t sid);
void gf_surface_free(gf_surface_t surface);
int gf_context_create(gf_context_t *pcontext);
void gf_context_free(gf_context_t context);
int gf_context_set_surface(gf_context_t context, gf_surface_t surface);
int gf_context_set_fgcolor(gf_context_t context, gf_color_t color);
int gf_draw_begin(gf_context_t context);
void gf_draw_end(gf_context_t context);
int gf_draw_finish(gf_context_t context);
int gf_draw_rect(gf_context_t context, int x1, int y1, int x2, int y2);
int gf_draw_blit2(gf_context_t context, gf_surface_t src1, gf_surface_t src2, int sx1, int sy1, int sx2, int sy2,
                   int dx, int dy);

#endif
