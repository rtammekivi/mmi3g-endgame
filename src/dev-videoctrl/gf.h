#ifndef GF_H
#define GF_H

typedef struct _gf_dev *gf_dev_t;
typedef struct _gf_vcap *gf_vcap_t;

int gf_dev_attach(gf_dev_t *pgdev, const char *name, void *info);

int gf_i2c_write(gf_dev_t gdev, int index, int address, const void *data, unsigned length);
int gf_i2c_writeread(gf_dev_t gdev, int index, int address, const void *data, unsigned length, void *reply,
                     unsigned replyLength);

int gf_vcap_attach(gf_vcap_t *pvcap, gf_dev_t gdev, int index, unsigned flags);
void gf_vcap_enable(gf_vcap_t vcap);
void gf_vcap_disable(gf_vcap_t vcap);
void gf_vcap_set_input_source(gf_vcap_t vcap, int source);
void gf_vcap_set_input_dimensions(gf_vcap_t vcap, int w, int h);
void gf_vcap_set_input_viewport(gf_vcap_t vcap, int x1, int y1, int x2, int y2);
void gf_vcap_set_output_dimensions(gf_vcap_t vcap, int w, int h);
int gf_vcap_update(gf_vcap_t vcap, unsigned flags);

#endif
