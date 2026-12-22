#ifndef GF_H
#define GF_H

typedef unsigned gf_format_t;
typedef unsigned gf_color_t;
typedef int gf_sid_t;

typedef struct _gf_dev *gf_dev_t;
typedef struct _gf_display *gf_display_t;
typedef struct _gf_layer *gf_layer_t;
typedef struct _gf_surface *gf_surface_t;
typedef struct _gf_context *gf_context_t;
typedef struct _gf_vcap *gf_vcap_t;

#define GF_ERR_OK 0

#define GF_FORMAT_BYTE 0x00000008
#define GF_FORMAT_PACK_RGB565 0x00001310
#define GF_FORMAT_BGRA8888 0x00001420
#define GF_FORMAT_PACK_ARGB1555 0x00001710

#define GF_LAYER_ATTACH_PASSIVE 0x00000001

typedef struct {
    int ndisplays;
    unsigned reserved0;
    const char *description;
    unsigned reserved[6];
} __attribute__((packed)) gf_dev_info_t;

typedef struct {
    unsigned nlayers;
    int main_layer_index;
    unsigned short xres;
    unsigned short yres;
    gf_format_t format;
    int refresh;
    unsigned reserved[6];
} __attribute__((packed)) gf_display_info_t;

typedef struct {
    unsigned ncolors;
    gf_color_t *colors;
} gf_palette_t;

typedef struct {
    gf_sid_t sid;
    int w;
    int h;
    gf_format_t format;
    unsigned stride;
    void *vaddr;
    unsigned long long paddr;
    int ncolors;
    gf_color_t *palette;
    unsigned flags;
    unsigned reserved[6];
} gf_surface_info_t;

typedef struct {
    unsigned mode;
    unsigned reserved0[2];
    gf_surface_t map;
    unsigned char m1;
    unsigned char m2;
    unsigned reserved[4];
} gf_alpha_t;

typedef struct {
    unsigned mode;
    gf_color_t color0;
    gf_color_t color1;
    unsigned reserved[5];
} gf_chroma_t;

int gf_dev_attach(gf_dev_t *pgdev, const char *name, gf_dev_info_t *info);
void gf_dev_detach(gf_dev_t gdev);
int gf_dev_select_zone(gf_dev_t gdev, int zone);

int gf_display_attach(gf_display_t *pdisplay, gf_dev_t gdev, unsigned index, gf_display_info_t *info);
void gf_display_detach(gf_display_t display);
int gf_display_set_layer_order(gf_display_t display, const int *order, unsigned flags);
int gf_display_snapshot(gf_display_t display, int layer, int x1, int y1, int x2, int y2, gf_surface_t surface);
int gf_display_set_mode(gf_display_t display, int xres, int yres, int refresh, gf_format_t format, unsigned flags);

int gf_layer_attach(gf_layer_t *player, gf_display_t display, unsigned index, unsigned flags);
void gf_layer_detach(gf_layer_t layer);
void gf_layer_enable(gf_layer_t layer);
void gf_layer_disable(gf_layer_t layer);
void gf_layer_set_surfaces(gf_layer_t layer, gf_surface_t *surfaces, unsigned count);
void gf_layer_set_src_viewport(gf_layer_t layer, int x1, int y1, int x2, int y2);
void gf_layer_set_dst_viewport(gf_layer_t layer, int x1, int y1, int x2, int y2);
void gf_layer_set_chroma(gf_layer_t layer, const gf_chroma_t *chroma);
void gf_layer_set_blending(gf_layer_t layer, const gf_alpha_t *alpha);
int gf_layer_update(gf_layer_t layer, unsigned flags);
int gf_layer_update_multi(gf_layer_t *layers, unsigned count, unsigned flags);

int gf_surface_create(gf_surface_t *psurface, gf_dev_t gdev, int w, int h, gf_format_t format,
                      const gf_palette_t *palette, unsigned flags);
int gf_surface_create_layer(gf_surface_t *psurface, gf_layer_t *layers, int nlayers, unsigned hint, int w, int h,
                            gf_format_t format, const gf_palette_t *palette, unsigned flags);
int gf_surface_attach(gf_surface_t *psurface, gf_dev_t gdev, int w, int h, int stride, gf_format_t format,
                      const gf_palette_t *palette, void *vaddr, unsigned flags);
int gf_surface_attach_by_sid(gf_surface_t *psurface, gf_dev_t gdev, gf_sid_t sid);
int gf_surface_get_info(gf_surface_t surface, gf_surface_info_t *info);
void gf_surface_free(gf_surface_t surface);

int gf_context_create(gf_context_t *pcontext);
void gf_context_free(gf_context_t context);
int gf_context_set_surface(gf_context_t context, gf_surface_t surface);
void gf_context_unset_surface(gf_context_t context);
int gf_context_set_fgcolor(gf_context_t context, gf_color_t color);
void gf_context_set_fgcolor_native(gf_context_t context, gf_color_t color);
void gf_context_set_alpha(gf_context_t context, const gf_alpha_t *alpha);
void gf_context_disable_alpha(gf_context_t context);
void gf_context_set_chroma(gf_context_t context, const gf_chroma_t *chroma);
void gf_context_disable_chroma(gf_context_t context);
void gf_context_set_rop(gf_context_t context, int rop);

int gf_draw_begin(gf_context_t context);
void gf_draw_end(gf_context_t context);
int gf_draw_flush(gf_context_t context);
int gf_draw_finish(gf_context_t context);
int gf_draw_rect(gf_context_t context, int x1, int y1, int x2, int y2);
int gf_draw_blit2(gf_context_t context, gf_surface_t src, gf_surface_t dst, int sx1, int sy1, int sx2, int sy2,
                  int dx, int dy);

int gf_vcap_attach(gf_vcap_t *pvcap, gf_dev_t gdev, int index, unsigned flags);
void gf_vcap_detach(gf_vcap_t vcap);
void gf_vcap_enable(gf_vcap_t vcap);
void gf_vcap_disable(gf_vcap_t vcap);
void gf_vcap_set_output_dimensions(gf_vcap_t vcap, int w, int h);
void gf_vcap_bind_to_layer(gf_vcap_t vcap, gf_layer_t layer);
int gf_vcap_update(gf_vcap_t vcap, unsigned flags);

#endif
