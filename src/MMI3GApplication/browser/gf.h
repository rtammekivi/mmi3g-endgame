#ifndef BROWSER_GF_H
#define BROWSER_GF_H

typedef unsigned gf_format_t;
typedef unsigned gf_color_t;
typedef int gf_sid_t;

typedef struct _gf_dev *gf_dev_t;
typedef struct _gf_surface *gf_surface_t;
typedef struct _gf_context *gf_context_t;

typedef struct {
    int ndisplays;
    unsigned reserved0;
    const char *description;
    unsigned reserved[6];
} gf_dev_info_t;

typedef struct {
    unsigned nlayers;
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
} __attribute__((packed)) gf_palette_t;

typedef struct {
    unsigned mode;
    unsigned reserved0[2];
    gf_surface_t map;
    unsigned char m1;
    unsigned char m2;
    unsigned reserved[4];
} gf_alpha_t;

typedef struct {
    int x;
    int y;
} __attribute__((packed)) gf_point_t;

extern "C" {
int gf_dev_attach(gf_dev_t *device, const char *name, gf_dev_info_t *info);
void gf_dev_detach(gf_dev_t device);
int gf_display_query(gf_dev_t device, int index, gf_display_info_t *info);

int gf_surface_attach(gf_surface_t *surface, gf_dev_t device, int width, int height, int stride, gf_format_t format,
                      const gf_palette_t *palette, void *address, unsigned flags);
int gf_surface_attach_by_sid(gf_surface_t *surface, gf_dev_t device, gf_sid_t sid);
void gf_surface_free(gf_surface_t surface);

int gf_context_create(gf_context_t *context);
void gf_context_free(gf_context_t context);
int gf_context_set_surface(gf_context_t context, gf_surface_t surface);
int gf_context_set_clipping(gf_context_t context, int x1, int y1, int x2, int y2);
void gf_context_disable_clipping(gf_context_t context);
int gf_context_set_fgcolor(gf_context_t context, gf_color_t color);
int gf_context_set_penwidth(gf_context_t context, int width);
void gf_context_set_alpha(gf_context_t context, const gf_alpha_t *alpha);
void gf_context_disable_alpha(gf_context_t context);

int gf_draw_begin(gf_context_t context);
void gf_draw_end(gf_context_t context);
int gf_draw_flush(gf_context_t context);
int gf_draw_rect(gf_context_t context, int x1, int y1, int x2, int y2);
int gf_draw_polyline(gf_context_t context, const gf_point_t *points, int count, int closed);
int gf_draw_poly_fill(gf_context_t context, const gf_point_t *points, int count);
int gf_draw_blit1(gf_context_t context, int x1, int y1, int x2, int y2, int x, int y);
int gf_draw_blit2(gf_context_t context, gf_surface_t source, gf_surface_t target, int x1, int y1, int x2, int y2,
                  int x, int y);
int gf_draw_blitscaled(gf_context_t context, gf_surface_t source, gf_surface_t target, int sourceX1, int sourceY1,
                       int sourceX2, int sourceY2, int targetX1, int targetY1, int targetX2, int targetY2);
}

#endif
