#ifndef GF_H
#define GF_H

typedef unsigned gf_format_t;

typedef struct _gf_dev *gf_dev_t;
typedef struct _gf_display *gf_display_t;
typedef struct _gf_layer *gf_layer_t;
typedef struct _gf_vcap *gf_vcap_t;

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
    unsigned mode;
    unsigned reserved0[2];
    void *map;
    unsigned char m1;
    unsigned char m2;
    unsigned reserved[4];
} gf_alpha_t;

int gf_dev_attach(gf_dev_t *pgdev, const char *name, void *info);
int gf_display_attach(gf_display_t *pdisplay, gf_dev_t gdev, unsigned index, gf_display_info_t *info);

int gf_layer_attach(gf_layer_t *player, gf_display_t display, unsigned index, unsigned flags);
void gf_layer_detach(gf_layer_t layer);
void gf_layer_enable(gf_layer_t layer);
void gf_layer_disable(gf_layer_t layer);
void gf_layer_set_dst_viewport(gf_layer_t layer, int x1, int y1, int x2, int y2);
void gf_layer_set_blending(gf_layer_t layer, const gf_alpha_t *alpha);
int gf_layer_update(gf_layer_t layer, unsigned flags);

int gf_vcap_attach(gf_vcap_t *pvcap, gf_dev_t gdev, int index, unsigned flags);
void gf_vcap_detach(gf_vcap_t vcap);
void gf_vcap_enable(gf_vcap_t vcap);
void gf_vcap_disable(gf_vcap_t vcap);
void gf_vcap_set_output_dimensions(gf_vcap_t vcap, int w, int h);
void gf_vcap_bind_to_layer(gf_vcap_t vcap, gf_layer_t layer);
int gf_vcap_update(gf_vcap_t vcap, unsigned flags);

#endif
