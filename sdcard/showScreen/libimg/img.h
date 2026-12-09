#ifndef LIBIMG_IMG_H
#define LIBIMG_IMG_H

#include <stddef.h>
#include <stdint.h>
#include <stdarg.h>

typedef struct codec *img_codec_t;
typedef struct img_lib *img_lib_t;
typedef struct io_stream io_stream_t;

struct io_stream {
    void *ctx;
    int (*ctl)(void *ctx, int cmd, void *arg);
    size_t (*read)(void *ctx, void *buf, size_t n);
    int (*skip)(void *ctx, size_t n);
    int (*unread)(void *ctx, const void *buf, size_t n);
};
typedef unsigned img_format_t;
typedef uint32_t img_color_t;

typedef struct {
    union {
        struct {
            uint8_t *data;
            unsigned stride;
        } direct;
        struct {
            void (*access_f)(uintptr_t data, unsigned x, unsigned y, unsigned n, const uint8_t *pixels);
            uintptr_t data;
        } indirect;
    } access;
    unsigned w, h;
    img_format_t format;
    unsigned npalette;
    img_color_t *palette;
    unsigned flags;
    union {
        uint8_t index;
        uint16_t rgb16;
        img_color_t rgb32;
    } transparency;
} img_t;

typedef struct {
    unsigned (*choose_format_f)(uintptr_t data, img_t *img, const img_format_t *formats, unsigned nformats);
    int (*setup_f)(uintptr_t data, img_t *img, unsigned flags);
    void (*abort_f)(uintptr_t data, img_t *img);
    int (*scanline_f)(uintptr_t data, img_t *img, unsigned row, unsigned npass, unsigned pass);
    int (*set_palette_f)(uintptr_t data, img_t *img, const uint8_t *palette, img_format_t format);
    void (*set_transparency_f)(uintptr_t data, img_t *img, img_color_t color);
    void (*frame_f)(uintptr_t data, img_t *img);
    void (*set_value_f)(uintptr_t data, img_t *img, unsigned type, uintptr_t value);
    uintptr_t data;
} img_decode_callouts_t;

#define IMG_TRANSPARENCY 0x0001
#define IMG_FORMAT 0x0002
#define IMG_W 0x0004
#define IMG_H 0x0008
#define IMG_DIRECT 0x0010
#define IMG_INDIRECT 0x0020
#define IMG_PALETTE 0x0080

#define IMG_FMT_BPP(f) ((f) & 0x7f)
#define IMG_FMT_ALPHA 0x0400
#define IMG_FMT_PALETTE 0x0800
#define IMG_FMT_G8 0x8
#define IMG_FMT_A8 0x408
#define IMG_FMT_PAL1 0x801
#define IMG_FMT_PAL4 0x804
#define IMG_FMT_PAL8 0x808
#define IMG_FMT_BGR888 0x1018
#define IMG_FMT_PKHE_XRGB1555 0x1110
#define IMG_FMT_PKHE_XRGB8888 0x1120
#define IMG_FMT_PKOE_XRGB1555 0x1210
#define IMG_FMT_PKOE_XRGB8888 0x1220
#define IMG_FMT_PKHE_ARGB1555 0x1510
#define IMG_FMT_PKHE_ARGB8888 0x1520
#define IMG_FMT_PKOE_ARGB1555 0x1610
#define IMG_FMT_PKOE_ARGB8888 0x1620
#define IMG_FMT_RGB888 0x1001018
#define IMG_FMT_PKHE_RGB565 0x1001110
#define IMG_FMT_PKHE_XBGR8888 0x1001120
#define IMG_FMT_PKOE_RGB565 0x1001210
#define IMG_FMT_PKOE_XBGR8888 0x1001220
#define IMG_FMT_PKHE_ABGR8888 0x1001520
#define IMG_FMT_PKOE_ABGR8888 0x1001620

struct img_lib {
    struct codec *codecs;
};

struct codec_funcs {
    int (*decode_validate)(io_stream_t *input);
    int (*decode_begin)(io_stream_t *input, uintptr_t *decode_data);
    int (*decode_frame)(io_stream_t *input, const img_decode_callouts_t *callouts, img_t *img,
                        uintptr_t *decode_data);
    int (*decode_finish)(io_stream_t *input, uintptr_t *decode_data);
    void *encode[3];
};

struct codec {
    unsigned flags;
    char *exts;
    char *mimes;
    char *dll;
    void *handle;
    struct codec_funcs funcs;
    struct codec *next;
};

int img_cfg_read(img_lib_t ilib, const char *cfgfile);
img_codec_t img_codec_register_dll(img_lib_t ilib, const char *dll, const char *exts, const char *mimes);
img_codec_t img_codec_register(img_lib_t ilib, int (*getfuncs)(struct codec_funcs *funcs, size_t size),
                               const char *exts, const char *mimes);
void img_codec_deregister(img_lib_t ilib, img_codec_t codec);
int codec_init(struct codec *c);
void codec_release(struct codec *c);

struct stream;
int IO_FD(struct stream *s, va_list ap);
enum io_mode { IO_READ = 1, IO_WRITE = 2 };
io_stream_t *io_open(int (*fn)(struct stream *, va_list), enum io_mode mode, ...);
void io_close(io_stream_t *io);

size_t img_codec_list(img_lib_t ilib, img_codec_t *codecs, size_t ncodecs, const img_codec_t *exclude,
                      size_t nexclude);
size_t img_codec_list_byext(img_lib_t ilib, const char *ext, img_codec_t *codecs, size_t ncodecs);
int img_decode_validate(const img_codec_t *codecs, size_t ncodecs, io_stream_t *input, unsigned *index);
int img_decode_begin(img_codec_t codec, io_stream_t *input, uintptr_t *decode_data);
int img_decode_frame(img_codec_t codec, io_stream_t *input, const img_decode_callouts_t *callouts, img_t *img,
                     uintptr_t *decode_data);
int img_decode_finish(img_codec_t codec, io_stream_t *input, uintptr_t *decode_data);

typedef void img_convert_f(const uint8_t *src, uint8_t *dst, unsigned n);
typedef void img_expand_f(const uint8_t *src, uint8_t *dst, unsigned n, const uint8_t *palette);

img_convert_f *img_convert_getfunc(img_format_t sformat, img_format_t dformat);
img_expand_f *img_expand_getfunc(img_format_t sformat, img_format_t dformat);
int img_convert_data(img_format_t sformat, const uint8_t *src, img_format_t dformat, uint8_t *dst, unsigned n);

img_convert_f img_cvt_copy8, img_cvt_copy16, img_cvt_copy24, img_cvt_copy32;
img_convert_f img_cvt_swab16, img_cvt_swab24, img_cvt_swab32, img_cvt_msb32, img_cvt_lsb32;
img_convert_f *cvt_a8_getfunc(img_format_t sformat, img_format_t dformat);
img_convert_f *cvt_abgr8888_getfunc(img_format_t sformat, img_format_t dformat);
img_convert_f *cvt_argb1555_getfunc(img_format_t sformat, img_format_t dformat);
img_convert_f *cvt_argb8888_getfunc(img_format_t sformat, img_format_t dformat);
img_convert_f *cvt_bgr888_getfunc(img_format_t sformat, img_format_t dformat);
img_convert_f *cvt_g8_getfunc(img_format_t sformat, img_format_t dformat);
img_convert_f *cvt_pal8_getfunc(img_format_t sformat, img_format_t dformat);
img_convert_f *cvt_rgb565_getfunc(img_format_t sformat, img_format_t dformat);
img_convert_f *cvt_rgb888_getfunc(img_format_t sformat, img_format_t dformat);
int img_alloc(img_t *img, unsigned *flags);

#endif
