#ifndef GF_H
#define GF_H

#ifdef __cplusplus
extern "C" {
#endif

typedef struct _gf_dev* gf_dev_t;
typedef struct _gf_display* gf_display_t;
typedef struct _gf_layer* gf_layer_t;
typedef struct _gf_surface* gf_surface_t;
typedef struct _gf_context* gf_context_t;
typedef unsigned gf_format_t;
typedef unsigned gf_color_t;

typedef struct
{
    int ndisplays;
    unsigned reserved[8];
} gf_dev_info_t;

typedef struct
{
    int nlayers;
    int main_layer_index;
    unsigned short xres;
    unsigned short yres;
    gf_format_t format;
    int refresh;
    unsigned reserved[6];
} gf_display_info_t;

typedef struct
{
    int sid;
    int w;
    int h;
    gf_format_t format;
    int stride;
    unsigned char* vaddr;
    unsigned reserved[11];
} gf_surface_info_t;

typedef struct
{
    int x;
    int y;
} gf_point_t;

typedef struct
{
    unsigned mode;
    unsigned reserved[2];
    gf_surface_t map;
    unsigned char m1;
    unsigned char m2;
    unsigned reserved1[4];
} gf_alpha_t;

int gf_dev_attach(gf_dev_t* pgdev, char const* name, gf_dev_info_t* info);
void gf_dev_detach(gf_dev_t gdev);
int gf_display_attach(gf_display_t* pdisplay, gf_dev_t gdev, unsigned index, gf_display_info_t* info);
int gf_layer_attach(gf_layer_t* player, gf_display_t display, unsigned index, unsigned flags);
void gf_layer_detach(gf_layer_t layer);
void gf_layer_set_surfaces(gf_layer_t layer, gf_surface_t* surfaces, unsigned count);
int gf_layer_update(gf_layer_t layer, unsigned flags);
int gf_layer_choose_format(gf_layer_t layer, gf_format_t* formats, unsigned max, int const* reqs);
int gf_surface_create_layer(gf_surface_t* psurface, gf_layer_t* layers, int nlayers, unsigned hint, int w, int h,
    gf_format_t format, void const* palette, unsigned flags);
int gf_surface_attach(gf_surface_t* psurface, gf_dev_t gdev, int w, int h, int stride, gf_format_t format,
    void const* palette, void* vaddr, unsigned flags);
int gf_surface_reattach(gf_surface_t surface, int w, int h, int stride, void const* palette, void* vaddr,
    unsigned flags);
int gf_surface_get_info(gf_surface_t surface, gf_surface_info_t* info);
int gf_context_create(gf_context_t* context);
int gf_context_set_surface(gf_context_t context, gf_surface_t surface);
int gf_context_set_fgcolor(gf_context_t context, gf_color_t color);
int gf_context_set_bgcolor(gf_context_t context, gf_color_t color);
void gf_context_set_alpha(gf_context_t context, gf_alpha_t const* alpha);
void gf_context_disable_alpha(gf_context_t context);
int gf_draw_begin(gf_context_t context);
int gf_draw_rect(gf_context_t context, int x1, int y1, int x2, int y2);
int gf_draw_bitmap(gf_context_t context, unsigned char const* data, int stride, int bitoffset, int x, int y, int w,
    int h, int transparent);
int gf_draw_flush(gf_context_t context);
int gf_draw_finish(gf_context_t context);
void gf_draw_end(gf_context_t context);

#ifdef __cplusplus
}
#endif

#endif
