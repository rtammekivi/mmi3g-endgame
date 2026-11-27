#ifndef GF_PRIV_H
#define GF_PRIV_H

#include "qnx.h"
#include "gf.h"

#define DISP_SURFACE_FORMAT_BYTES 0x08000000
#define DISP_SURFACE_FORMAT_PAL8 0x08000001
#define DISP_SURFACE_FORMAT_ARGB1555 0x10000002
#define DISP_SURFACE_FORMAT_RGB565 0x10000003
#define DISP_SURFACE_FORMAT_RGB888 0x18000004
#define DISP_SURFACE_FORMAT_ARGB8888 0x20000005
#define DISP_SURFACE_FORMAT_PACK_YUV_UYVY 0x1040000c
#define DISP_SURFACE_FORMAT_PACK_YUV_YUY2 0x1040000d
#define DISP_SURFACE_FORMAT_PACK_YUV_YVYU 0x1040000e
#define DISP_SURFACE_FORMAT_PACK_YUV_V422 0x1040000f

#define DISP_LAYER_FORMAT_PAL8 0x00000
#define DISP_LAYER_FORMAT_ARGB1555 0x00001
#define DISP_LAYER_FORMAT_RGB565 0x00002
#define DISP_LAYER_FORMAT_RGB888 0x00003
#define DISP_LAYER_FORMAT_ARGB8888 0x00004
#define DISP_LAYER_FORMAT_BYTES 0x00006
#define DISP_LAYER_FORMAT_YUY2 0x10000
#define DISP_LAYER_FORMAT_UYVY 0x10001
#define DISP_LAYER_FORMAT_YVYU 0x10002
#define DISP_LAYER_FORMAT_V422 0x10003
#define DISP_LAYER_FORMAT_YV12 0x20000
#define DISP_LAYER_FORMAT_YUV420 0x20001
#define DISP_LAYER_FORMAT_YVU9 0x20002

#define GF_FORMAT_ENDIAN_MASK 0x0300
#define GF_FORMAT_PKLE 0x0100
#define GF_FORMAT_PKBE 0x0200

#define DISP_SURFACE_2D_READABLE 0x00000002
#define DISP_SURFACE_2D_WRITEABLE 0x00000004
#define DISP_SURFACE_CPU_LINEAR_READABLE 0x00000010
#define DISP_SURFACE_2D_TARGETABLE 0x00000020
#define DISP_SURFACE_CPU_LINEAR_WRITEABLE 0x00000040
#define DISP_SURFACE_3D_TARGETABLE 0x00000400
#define DISP_SURFACE_PAGE_ALIGNED 0x00000800
#define DISP_SURFACE_BYTES_REVERSED 0x00001000
#define DISP_SURFACE_PHYS_CONTIG 0x00008000
#define DISP_SURFACE_NON_CACHEABLE 0x00000400
#define DISP_SURFACE_LOCAL 0x00010000

#define DISP_ADAPTER_CAP_LINEAR_ACCESS 0x00000004

#define DISP_CALLBACK_WAIT_IDLE 3
#define DISP_CALLBACK_ALLOC_SURFACE 4
#define DISP_CALLBACK_FREE_SURFACE 5

#define MAP_PHYS_NOCACHE 0x00080000
#define MAP_PHYS_CONTIG 0x00010000

typedef struct disp_adapter {
    unsigned reserved0[6];
    void *(*callback)(void *handle, unsigned reason, void *arg);
    void *callback_handle;
    unsigned reserved1[3];
    void **hook_context;
    int hook_index;
    unsigned reserved2[7];
    unsigned short pci_vendor_id;
    unsigned short pci_device_id;
    unsigned short pci_index;
    unsigned short reserved3;
    unsigned reserved4[26];
    unsigned caps;
    unsigned reserved5[3];
    void *shmem;
    unsigned reserved6[11];
} disp_adapter_t;

typedef struct disp_surface {
    int size;
    unsigned pixel_format;
    unsigned offset;
    unsigned char *vidptr;
    unsigned long long paddr;
    unsigned stride;
    unsigned flags;
    int width;
    int height;
    gf_color_t *palette;
    int palette_valid_entries;
    disp_adapter_t *adapter;
    void *rows;
    unsigned reserved[8];
} disp_surface_t;

typedef struct {
    unsigned ddk_version;
    const char *description;
    unsigned reserved[16];
} disp_module_info_t;

typedef struct {
    int (*wait_idle)(disp_adapter_t *adapter);
    void (*reserved[29])(void);
} disp_draw_corefuncs_t;

typedef struct {
    void (*reserved[24])(void);
} disp_draw_contextfuncs_t;

typedef struct {
    void (*reserved0[2])(void);
    void (*module_info)(disp_adapter_t *adapter, disp_module_info_t *info);
    void (*reserved1[8])(void);
    int (*get_corefuncs_sw)(disp_adapter_t *adapter, unsigned pixel_format, disp_draw_corefuncs_t *funcs, int tabsize);
    int (*get_contextfuncs_sw)(disp_adapter_t *adapter, disp_draw_contextfuncs_t *funcs, int tabsize);
    void (*reserved2[2])(void);
    int (*init)(disp_adapter_t *adapter, void *regions);
    void (*fini)(disp_adapter_t *adapter);
    void (*reserved3[11])(void);
} disp_draw_miscfuncs_t;

typedef struct {
    void *(*init)(disp_adapter_t *adapter, char *options);
    void (*reserved[40])(void);
} disp_render_funcs_t;

typedef int (*get_miscfuncs_t)(disp_adapter_t *adapter, disp_draw_miscfuncs_t *funcs, int tabsize);
typedef int (*get_contextfuncs_t)(disp_adapter_t *adapter, disp_draw_contextfuncs_t *funcs, int tabsize);
typedef int (*get_corefuncs_t)(disp_adapter_t *adapter, unsigned pixel_format, disp_draw_corefuncs_t *funcs,
                               int tabsize);
typedef int (*get_rendfuncs_t)(disp_adapter_t *adapter, disp_render_funcs_t *funcs, int tabsize);

typedef struct gf_corefuncs {
    disp_draw_corefuncs_t hw;
    disp_draw_corefuncs_t sw;
    unsigned pixel_format;
    struct gf_corefuncs *next;
} gf_corefuncs_t;

typedef struct {
    unsigned reserved0[2];
    size_t size;
    void *ptr;
    unsigned reserved1[6];
} iod_region_t;

struct _gf_dev {
    gf_dev_info_t info;
    unsigned reserved0;
    disp_adapter_t adapter;
    get_corefuncs_t get_corefuncs;
    gf_corefuncs_t *corefuncs;
    disp_draw_contextfuncs_t contextfuncs;
    disp_draw_contextfuncs_t contextfuncs_sw;
    disp_draw_miscfuncs_t miscfuncs;
    disp_render_funcs_t rendfuncs;
    gf_surface_t surfaces;
    gf_display_t displays;
    gf_vcap_t vcaps;
    void *dll;
    void *render_ctx;
    char *dll_options;
    char *hook_names;
    void *render_dll;
    void **hooks;
    int nhooks;
    int fd;
    pthread_mutex_t *shmem;
    size_t shmem_size;
    int nregions;
    iod_region_t *regions;
    pid_t pid;
    pthread_mutex_t mutex;
    pthread_key_t error_key;
    int need_io_privity;
    unsigned reserved1;
};

struct _gf_display {
    gf_dev_t gdev;
    gf_display_info_t info;
    int index;
    gf_layer_t layers;
    gf_display_t next;
};

typedef struct {
    unsigned dirty;
    int enabled;
    unsigned layer_format;
    gf_sid_t sids[4];
    unsigned nsurfaces;
    int src_x1, src_y1, src_x2, src_y2;
    int dst_x1, dst_y1, dst_x2, dst_y2;
    unsigned alpha_mode;
    unsigned alpha_m1;
    unsigned alpha_m2;
    gf_sid_t alpha_map;
    unsigned chroma_mode;
    gf_color_t chroma_color0;
    gf_color_t chroma_color1;
    unsigned chroma_reserved;
    int brightness;
    int contrast;
    int saturation;
    int hue;
    int filter_valid;
    unsigned filter;
    unsigned outputs;
} gf_layer_state_t;

struct _gf_layer {
    gf_display_t display;
    int index;
    unsigned reserved;
    gf_layer_state_t state;
    unsigned flags;
    gf_layer_t next;
};

struct _gf_surface {
    disp_surface_t surf;
    gf_format_t format;
    gf_dev_t gdev;
    disp_draw_corefuncs_t *corefuncs;
    disp_draw_corefuncs_t *corefuncs_sw;
    disp_draw_contextfuncs_t *contextfuncs;
    gf_sid_t sid;
    void *map;
    void *mem;
    size_t map_size;
    unsigned reserved;
    void *priv;
    gf_surface_t next;
    gf_surface_t prev;
    unsigned server_flags;
    gf_color_t palette[1];
};

typedef struct {
    unsigned dirty;
    int enabled;
    int input_source;
    int input_w, input_h;
    int input_x1, input_y1, input_x2, input_y2;
    int output_w, output_h;
    int h_total, h_sync, v_total, v_sync;
    int brightness;
    int contrast;
    int saturation;
    unsigned flags;
    int display;
    int layer;
} gf_vcap_state_t;

struct _gf_vcap {
    gf_dev_t gdev;
    int index;
    gf_vcap_state_t state;
    unsigned reserved;
    gf_vcap_t next;
};

#define IOD_QUERY 1
#define IOD_DISPLAY_QUERY 2
#define IOD_REGISTER 3
#define IOD_UNREGISTER 4
#define IOD_GET_STRINGS 6
#define IOD_SURFACE_ALLOC 7
#define IOD_SURFACE_ALLOC_LAYER 8
#define IOD_SURFACE_FREE 9
#define IOD_LAYER_UPDATE 10
#define IOD_DISPLAY_SET_LAYER_ORDER 11
#define IOD_SURFACE_GET_BY_SID 13
#define IOD_LAYER_QUERY 14
#define IOD_WAIT_IDLE 15
#define IOD_LAYER_ATTACH 19
#define IOD_LAYER_DETACH 20
#define IOD_VCAP_UPDATE 24
#define IOD_DISPLAY_SET_DPMS 25
#define IOD_DISPLAY_SNAPSHOT 26
#define IOD_DISPLAY_QUERY_MODE 27
#define IOD_DISPLAY_SET_MODE 28
#define IOD_SURFACE_SIDLIST 29
#define IOD_MEM_INFO 30

#define IOD_REGISTER_VERSION 3
#define IOD_MAX_REGIONS 8
#define IOD_MAX_LAYERS 16
#define IOD_REGION_NOCACHE 0x00000001

#define IOD_SURFACE_SERVER 0
#define IOD_SURFACE_LOCAL 1
#define IOD_SURFACE_SHARED 2

typedef union {
    struct _io_msg hdr;
    struct {
        struct _io_msg hdr;
        int version;
        unsigned owner;
    } reg;
    struct {
        struct _io_msg hdr;
        int index;
    } display;
    struct {
        struct _io_msg hdr;
        int display;
        int mode;
    } dpms;
    struct {
        struct _io_msg hdr;
        int display;
        int layer;
        gf_sid_t sid;
        int x1, y1, x2, y2;
    } snapshot;
    struct {
        struct _io_msg hdr;
        int display;
        int mode;
    } query_mode;
    struct {
        struct _io_msg hdr;
        int display;
        int xres;
        int yres;
        int refresh;
        unsigned sfmt;
        unsigned flags;
    } set_mode;
    struct {
        struct _io_msg hdr;
        int index;
        int wait_idle;
        gf_vcap_state_t state;
    } vcap;
    struct {
        struct _io_msg hdr;
        unsigned reserved;
        unsigned flags;
        unsigned flags2;
        unsigned sfmt;
        int w;
        int h;
        int is_driver;
    } alloc;
    struct {
        struct _io_msg hdr;
        unsigned reserved;
        unsigned flags;
        unsigned flags2;
        int w;
        int h;
        int displays[IOD_MAX_LAYERS];
        int layers[IOD_MAX_LAYERS];
        unsigned nlayers;
        unsigned lfmt;
        unsigned hint;
        int is_driver;
    } alloc_layer;
    struct {
        struct _io_msg hdr;
        gf_sid_t sid;
        int is_driver;
    } surface;
    struct {
        struct _io_msg hdr;
        int start;
    } sidlist;
    struct {
        struct _io_msg hdr;
        int display;
        int layer;
        unsigned exclusive;
        int defaults;
    } layer_attach;
    struct {
        struct _io_msg hdr;
        int display;
        int layer;
        int index;
    } layer;
    unsigned char raw[0x218];
} iod_msg_t;

typedef struct {
    struct _io_msg hdr;
    int display;
    int wait_idle;
    int wait_vsync;
    int order[1];
} iod_layer_order_msg_t;

typedef struct {
    struct _io_msg hdr;
    int display;
    unsigned nlayers;
    int wait_idle;
    int wait_vsync;
    int layers[1];
} iod_layer_update_msg_t;

typedef union {
    struct {
        int nregions;
        int strsize;
        int pci_vendor_id;
        int pci_device_id;
        int pci_index;
        struct {
            char name[32];
            unsigned flags;
        } regions[IOD_MAX_REGIONS];
        int need_io_privity;
    } reg;
    struct {
        unsigned ndisplays;
        unsigned reserved;
    } query;
    struct {
        unsigned total;
        unsigned free;
    } meminfo;
    struct {
        int xres;
        int yres;
        int refresh;
        unsigned sfmt;
        int nlayers;
        int main_layer;
    } display;
    struct {
        int xres;
        unsigned sfmt;
        int yres;
        int refresh;
        unsigned timing[6];
    } mode;
    struct {
        unsigned type;
        gf_sid_t sid;
        disp_surface_t surf;
        int region;
        unsigned offset;
        unsigned reserved[6];
        unsigned server_flags;
        unsigned reserved2;
    } surface;
    struct {
        unsigned type;
        gf_sid_t sid;
        char name[32];
        unsigned align;
        unsigned stride;
        unsigned flags;
        int prot;
        int mapflags;
        unsigned pixel_format;
    } shm;
    struct {
        unsigned type;
        gf_sid_t sid;
        struct iod_surface_mem {
            unsigned align;
            unsigned extra;
            unsigned stride;
            unsigned reserved[2];
            int prot;
            int mapflags;
            unsigned flags;
        } mem;
    } local;
    struct {
        gf_sid_t sids[10];
        int count;
        int next;
    } sidlist;
    struct {
        unsigned reserved;
        unsigned sfmt;
        unsigned caps;
        int src_width_min;
        int src_width_max;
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
        gf_layer_scaling_t scaling;
        int hue;
        int filter;
        unsigned reserved1[10];
    } layer;
    unsigned char raw[0x200];
} iod_reply_t;

#define GF_SURFACE_SIZE (sizeof(struct _gf_surface) - sizeof(gf_color_t))

void _gf_dev_set_error(gf_dev_t gdev, int err);
int _gf_dev_get_corefuncs(gf_dev_t gdev, unsigned pixel_format, disp_draw_corefuncs_t **hw,
                          disp_draw_corefuncs_t **sw);
unsigned _gf_get_disp_format(gf_format_t format, unsigned *sfmt, unsigned *lfmt);
gf_format_t _gf_get_format(unsigned sfmt);
void *_gf_driver_callback(void *handle, unsigned reason, void *arg);
void _gf_surface_free(gf_surface_t surface);
void _gf_display_detach(gf_display_t display);
void _gf_layer_detach(gf_layer_t layer);
void _gf_vcap_detach(gf_vcap_t vcap);

int iod_msg(int fd, struct _io_msg *msg, int len, void *reply, int rlen, int type);
int iod_register(gf_dev_t gdev, char **dll, char **options, char **hooks);
void iod_unregister(gf_dev_t gdev);
int iod_query(int fd, unsigned *ndisplays);
int iod_wait_idle(int fd);
int iod_vcap_update(int fd, int index, gf_vcap_state_t *state, int wait_idle);
int iod_mem_info(int fd, unsigned *total, unsigned *free);
int iod_display_query(int fd, int index, int *xres, int *yres, int *refresh, unsigned *sfmt, int *nlayers,
                      int *main_layer);
int iod_display_set_layer_order(int fd, int display, int nlayers, const int *order, int wait_idle,
                                int wait_vsync);
int iod_surface_alloc(gf_dev_t gdev, const int *displays, const int *layers, unsigned nlayers, unsigned hint,
                      gf_surface_t surface, int w, int h, gf_format_t format, unsigned flags, unsigned flags2,
                      int is_driver);
int iod_surface_get_by_sid(gf_dev_t gdev, gf_surface_t surface, gf_sid_t sid);
void iod_surface_free(int fd, gf_surface_t surface, int is_driver);
int iod_layer_attach(int fd, int display, int layer, unsigned flags);
int iod_layer_detach(int fd, int display, int layer);
int iod_layer_query(int fd, int display, int layer, int index, gf_layer_info_t *info);
int iod_layer_update(int fd, int display, const int *layers, gf_layer_state_t **states, unsigned n,
                     int wait_idle, int wait_vsync);

#endif
