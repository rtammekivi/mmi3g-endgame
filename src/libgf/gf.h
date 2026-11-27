#ifndef GF_H
#define GF_H

typedef unsigned gf_format_t;
typedef unsigned gf_color_t;
typedef int gf_sid_t;

typedef struct _gf_dev *gf_dev_t;
typedef struct _gf_display *gf_display_t;
typedef struct _gf_layer *gf_layer_t;
typedef struct _gf_surface *gf_surface_t;
typedef struct _gf_vcap *gf_vcap_t;

#define GF_DEVICE_INDEX(n) ((const char *)(n))

#define GF_ERR_OK 0
#define GF_ERR_MEM 1
#define GF_ERR_IODISPLAY 2
#define GF_ERR_NODEV 3
#define GF_ERR_SHMEM 4
#define GF_ERR_DLL 5
#define GF_ERR_THREAD 6
#define GF_ERR_PARM 7
#define GF_ERR_DEVFAIL 8
#define GF_ERR_NOSUPPORT 9
#define GF_ERR_DISPLAY 10

#define GF_FORMAT_BYTE 0x00000008
#define GF_FORMAT_PAL8 0x00000808
#define GF_FORMAT_BGR888 0x00001018
#define GF_FORMAT_PKLE_RGB565 0x00001110
#define GF_FORMAT_PKBE_RGB565 0x00001210
#define GF_FORMAT_RGB565 0x00001310
#define GF_FORMAT_BGRA8888 0x00001420
#define GF_FORMAT_PKLE_ARGB1555 0x00001510
#define GF_FORMAT_PKBE_ARGB1555 0x00001610
#define GF_FORMAT_ARGB1555 0x00001710
#define GF_FORMAT_PLANAR_YUV_YV12 0x01002088
#define GF_FORMAT_PKLE_YUV_UYVY 0x01002110
#define GF_FORMAT_PKBE_YUV_UYVY 0x01002210
#define GF_FORMAT_PACK_YUV_UYVY 0x01002310
#define GF_FORMAT_PLANAR_YUV_YUV420 0x02002088
#define GF_FORMAT_PKLE_YUV_YUY2 0x02002110
#define GF_FORMAT_PKBE_YUV_YUY2 0x02002210
#define GF_FORMAT_PACK_YUV_YUY2 0x02002310
#define GF_FORMAT_PLANAR_YUV_YVU9 0x03002088
#define GF_FORMAT_PKLE_YUV_YVYU 0x03002110
#define GF_FORMAT_PKBE_YUV_YVYU 0x03002210
#define GF_FORMAT_PACK_YUV_YVYU 0x03002310
#define GF_FORMAT_PKLE_YUV_V422 0x04002110
#define GF_FORMAT_PKBE_YUV_V422 0x04002210
#define GF_FORMAT_PACK_YUV_V422 0x04002310

#define GF_FORMAT_PALETTE 0x00000800

#define GF_SURFACE_CREATE_CPU_FAST_ACCESS 0x00000001
#define GF_SURFACE_CREATE_CPU_LINEAR_ACCESSIBLE 0x00000002
#define GF_SURFACE_CREATE_2D_ACCESSIBLE 0x00000004
#define GF_SURFACE_CREATE_SHAREABLE 0x00000008
#define GF_SURFACE_CREATE_PHYS_CONTIG 0x00000010
#define GF_SURFACE_CREATE_3D_ACCESSIBLE 0x00000020

#define GF_SURFACE_2D_ACCELERATED 0x00000020

#define GF_LAYER_ATTACH_PASSIVE 0x00000001
#define GF_LAYER_ATTACH_NODEFAULTS 0x00000002

#define GF_LAYER_ATTACH_EXCLUSIVE 0x00000004

#define GF_LAYER_FILTER_NONE 0
#define GF_LAYER_FILTER_SMOOTH 1
#define GF_LAYER_FILTER_SHARP 2
#define GF_LAYER_FILTER_NEAREST 3

#define GF_LAYER_REQ_RGB 1
#define GF_LAYER_REQ_RED_BITS 2
#define GF_LAYER_REQ_GREEN_BITS 3
#define GF_LAYER_REQ_BLUE_BITS 4
#define GF_LAYER_REQ_ALPHA_BITS 5

#define GF_LAYER_UPDATE_NO_WAIT_IDLE 0x00000001
#define GF_LAYER_UPDATE_NO_WAIT_VSYNC 0x00000002

#define GF_VCAP_UPDATE_NO_WAIT_IDLE 0x00000001

#define GF_DISPLAY_LAYER_ORDER_NO_WAIT_IDLE 0x00000001
#define GF_DISPLAY_LAYER_ORDER_NO_WAIT_VSYNC 0x00000002

typedef struct {
    int ndisplays;
    unsigned reserved0;
    const char *description;
    unsigned reserved[6];
} gf_dev_info_t;

typedef struct {
    unsigned total_mem;
    unsigned free_mem;
    unsigned reserved[4];
} gf_dev_meminfo_t;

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
    int xres;
    gf_format_t format;
    int yres;
    int refresh;
    unsigned timing[6];
    unsigned flags;
} gf_modeinfo_t;

typedef struct {
    unsigned horizontal;
    unsigned vertical;
} gf_layer_scaling_t;

typedef struct {
    gf_format_t format;
    unsigned caps;
    int src_width_min;
    int src_width_max;
    gf_layer_scaling_t scaling;
    int src_height_min;
    int src_height_max;
    int dst_width_min;
    int dst_height_min;
    int dst_width_max;
    int dst_height_max;
    int alpha_caps;
    int alpha_modes;
    int chroma_caps;
    int chroma_modes;
    int brightness;
    int contrast;
    int saturation;
    int hue;
    int filter;
    unsigned reserved[7];
} gf_layer_info_t;

typedef struct {
    int type;
    unsigned value;
} gf_layer_format_req_t;

typedef struct {
    unsigned ncolors;
    gf_color_t *colors;
} gf_palette_t;

typedef struct {
    gf_sid_t sid;
    int w;
    int h;
    gf_format_t format;
    int stride;
    unsigned reserved0;
    unsigned long long paddr;
    void *vaddr;
    int ncolors;
    gf_color_t *palette;
    unsigned flags;
} gf_surface_info_t;

typedef struct {
    unsigned mode;
    unsigned reserved[2];
    gf_surface_t map;
    unsigned char m1;
    unsigned char m2;
} gf_alpha_t;

typedef struct {
    unsigned mode;
    gf_color_t color0;
    gf_color_t color1;
    unsigned reserved;
} gf_chroma_t;

int gf_dev_attach(gf_dev_t *pgdev, const char *name, gf_dev_info_t *info);
void gf_dev_detach(gf_dev_t gdev);
int gf_dev_register_thread(gf_dev_t gdev);
int gf_dev_get_error(gf_dev_t gdev);
int gf_dev_get_meminfo(gf_dev_t gdev, gf_dev_meminfo_t *info);

int gf_display_query(gf_dev_t gdev, unsigned index, gf_display_info_t *info);
int gf_display_attach(gf_display_t *pdisplay, gf_dev_t gdev, unsigned index, gf_display_info_t *info);
void gf_display_detach(gf_display_t display);
int gf_display_set_layer_order(gf_display_t display, const int *order, unsigned flags);
int gf_display_set_dpms(gf_display_t display, int mode);
int gf_display_snapshot(gf_display_t display, int layer, int x1, int y1, int x2, int y2, gf_surface_t surface);
int gf_display_query_mode(gf_display_t display, int mode, gf_modeinfo_t *info);
int gf_display_set_mode(gf_display_t display, int xres, int yres, int refresh, gf_format_t format, unsigned flags);

int gf_layer_attach(gf_layer_t *player, gf_display_t display, unsigned index, unsigned flags);
void gf_layer_detach(gf_layer_t layer);
int gf_layer_query(gf_layer_t layer, int index, gf_layer_info_t *info);
void gf_layer_enable(gf_layer_t layer);
void gf_layer_disable(gf_layer_t layer);
void gf_layer_set_surfaces(gf_layer_t layer, gf_surface_t *surfaces, unsigned count);
void gf_layer_set_src_viewport(gf_layer_t layer, int x1, int y1, int x2, int y2);
void gf_layer_set_dst_viewport(gf_layer_t layer, int x1, int y1, int x2, int y2);
void gf_layer_set_chroma(gf_layer_t layer, const gf_chroma_t *chroma);
void gf_layer_set_blending(gf_layer_t layer, const gf_alpha_t *alpha);
void gf_layer_set_filter(gf_layer_t layer, unsigned filter);
void gf_layer_set_brightness(gf_layer_t layer, int brightness);
void gf_layer_set_contrast(gf_layer_t layer, int contrast);
void gf_layer_set_saturation(gf_layer_t layer, int saturation);
void gf_layer_set_hue(gf_layer_t layer, int hue);
void gf_layer_set_outputs(gf_layer_t layer, unsigned outputs);
int gf_layer_update(gf_layer_t layer, unsigned flags);
int gf_layer_update_multi(gf_layer_t *layers, unsigned count, unsigned flags);
int gf_layer_choose_format(gf_layer_t layer, gf_format_t *formats, unsigned max, const gf_layer_format_req_t *reqs);

int gf_surface_create(gf_surface_t *psurface, gf_dev_t gdev, int w, int h, gf_format_t format,
                      const gf_palette_t *palette, unsigned flags);
int gf_surface_create_layer(gf_surface_t *psurface, gf_layer_t *layers, int nlayers, unsigned hint, int w, int h,
                            gf_format_t format, const gf_palette_t *palette, unsigned flags);
int gf_surface_attach(gf_surface_t *psurface, gf_dev_t gdev, int w, int h, int stride, gf_format_t format,
                      const gf_palette_t *palette, void *vaddr, unsigned flags);
int gf_surface_reattach(gf_surface_t surface, int w, int h, int stride, const gf_palette_t *palette, void *vaddr);
int gf_surface_attach_by_sid(gf_surface_t *psurface, gf_dev_t gdev, gf_sid_t sid);
gf_surface_info_t *gf_surface_get_info(gf_surface_t surface, gf_surface_info_t *info);
void gf_surface_free(gf_surface_t surface);
void gf_surface_init_array(gf_surface_t surface);
int gf_surface_sidlist(gf_dev_t gdev, gf_sid_t *list);

int gf_vcap_attach(gf_vcap_t *pvcap, gf_dev_t gdev, int index);
void gf_vcap_detach(gf_vcap_t vcap);
void gf_vcap_enable(gf_vcap_t vcap);
void gf_vcap_disable(gf_vcap_t vcap);
void gf_vcap_set_input_source(gf_vcap_t vcap, int source);
void gf_vcap_set_input_dimensions(gf_vcap_t vcap, int w, int h);
void gf_vcap_set_input_viewport(gf_vcap_t vcap, int x1, int y1, int x2, int y2);
void gf_vcap_set_output_dimensions(gf_vcap_t vcap, int w, int h);
void gf_vcap_set_brightness(gf_vcap_t vcap, int brightness);
void gf_vcap_set_contrast(gf_vcap_t vcap, int contrast);
void gf_vcap_set_saturation(gf_vcap_t vcap, int saturation);
void gf_vcap_bind_to_layer(gf_vcap_t vcap, gf_layer_t layer);
void gf_vcap_set_flags(gf_vcap_t vcap, unsigned flags);
void gf_vcap_set_sync_values(gf_vcap_t vcap, int h_total, int h_sync, int v_total, int v_sync);
int gf_vcap_update(gf_vcap_t vcap, unsigned flags);

#endif
