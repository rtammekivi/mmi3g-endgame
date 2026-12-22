#ifndef IMG_H
#define IMG_H

#include "imageformat.h"

typedef struct _img_lib *img_lib_t;

typedef struct {
    void *access;
    unsigned stride;
    unsigned w;
    unsigned h;
    img_format_t format;
    unsigned reserved[2];
    unsigned flags;
    unsigned extra[1];
} img_t;

int img_lib_attach(img_lib_t *library);
void img_lib_detach(img_lib_t library);
int img_load_file(img_lib_t library, const char *path, const void *decode, img_t *image);
int img_write_file(img_lib_t library, const char *path, const void *encode, img_t *image);

#endif
