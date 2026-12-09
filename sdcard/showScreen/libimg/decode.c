#include <stdlib.h>
#include <string.h>
#include "img.h"

__SRCVERSION("$IQ: decode.c,v 1.12 $");

struct decoder {
    img_decode_callouts_t callouts;
    img_t img;
    unsigned flags;
    const img_decode_callouts_t *user;
    img_t *uimg;
    uint8_t *tmp;
    uint8_t *pal;
    void (*convert)();
    uint8_t *dst;
    int step;
};

static void img_decode_access(uintptr_t data, unsigned x, unsigned y, unsigned n, const uint8_t *pixels)
{
    struct decoder *d = (struct decoder *)data;
    img_t *img = d->uimg;
    uint8_t *dst;
    unsigned over;

    if (y >= img->h)
        return;
    if ((over = x + n) > img->w) {
        if ((over -= img->w) >= n)
            return;
        n -= over;
    }
    if (img->flags & IMG_DIRECT) {
        if ((dst = d->dst) != NULL)
            d->dst += d->step;
        else
            dst = img->access.direct.data + y * img->access.direct.stride;
        if (x != 0)
            dst += (IMG_FMT_BPP(img->format) * x + 7) >> 3;
        if (d->flags & 8)
            d->convert(pixels, dst, n, d->pal);
        else
            d->convert(pixels, dst, n);
    } else {
        if (d->flags & 8)
            d->convert(pixels, d->tmp, n, d->pal);
        else
            d->convert(pixels, d->tmp, n);
        img->access.indirect.access_f(img->access.indirect.data, x, y, n, d->tmp);
    }
}

static unsigned img_decode_dflt_choose_format(uintptr_t data, img_t *img, const img_format_t *formats,
                                              unsigned nformats)
{
    unsigned i, best, score, bestscore, diff;

    if (!(img->flags & IMG_FORMAT)) {
        struct decoder *d = (struct decoder *)data;
        unsigned index;
        img_t *u;

        if (d->user->choose_format_f != NULL) {
            index = d->user->choose_format_f(d->user->data, d->uimg, formats, nformats);
            if (index >= nformats && ((u = d->uimg)->flags & IMG_FORMAT)) {
                img->format = u->format;
                img->flags |= IMG_FORMAT;
            } else
                return index;
        }
    }
    if (img->flags & IMG_FORMAT) {
        bestscore = 0;
        best = nformats;
        for (i = 0; i < nformats; i++)
            if (img->format == formats[i])
                return i;
        for (i = 0; i < nformats; i++) {
            if (((formats[i] & IMG_FMT_PALETTE) && !(img->format & IMG_FMT_PALETTE) &&
                 img_expand_getfunc(formats[i], img->format) != NULL) ||
                img_convert_getfunc(formats[i], img->format) != NULL) {
                score = 1;
                diff = formats[i] ^ img->format;
                if (!IMG_FMT_BPP(diff))
                    score = 3;
                if (!(diff & 0x3800) || (diff & 0x3800) == 0x1800)
                    score |= 4;
                if (!(diff & IMG_FMT_ALPHA))
                    score |= 8;
                if (score > bestscore) {
                    bestscore = score;
                    best = i;
                }
            }
        }
        return best;
    }
    return 0;
}

static int img_decode_dflt_setup(uintptr_t data, img_t *img, unsigned flags)
{
    struct decoder *d = (struct decoder *)data;
    img_t *uimg = d->uimg;
    unsigned missing, alloc, n, srcsize, expsize, f;
    int rc;

    if (d->flags & 4)
        return 0;
    missing = img->flags & (img->flags ^ uimg->flags);
    if (missing & IMG_FORMAT) {
        uimg->format = img->format;
        uimg->flags |= IMG_FORMAT;
    } else {
        unsigned t = img->format;
        f = uimg->format;
        if (!(t & f & IMG_FMT_ALPHA))
            uimg->format &= ~IMG_FMT_ALPHA;
    }
    if (missing & IMG_W) {
        uimg->w = img->w;
        uimg->flags |= IMG_W;
    }
    if (missing & IMG_H) {
        uimg->h = img->h;
        uimg->flags |= IMG_H;
    }
    if (uimg->format & IMG_FMT_PALETTE)
        uimg->npalette = img->npalette;
    rc = d->user->setup_f != NULL ? d->user->setup_f(d->user->data, uimg, flags) : 0;
    if (rc != 0)
        return rc;
    d->flags |= 4;
    if ((rc = img_alloc(uimg, &alloc)) != 0)
        return rc;
    n = d->flags;
    f = alloc;
    n |= f;
    d->flags = n;
    if (img->format == uimg->format && img->w <= uimg->w && img->h <= uimg->h) {
        img->access = uimg->access;
        img->flags = (img->flags & ~(IMG_DIRECT | IMG_INDIRECT)) | (uimg->flags & (IMG_DIRECT | IMG_INDIRECT));
        return 0;
    }
    srcsize = 0;
    expsize = 0;
    d->convert = (void (*)())img_convert_getfunc(img->format, uimg->format);
    if (uimg->flags & IMG_INDIRECT) {
        srcsize = IMG_FMT_BPP(uimg->format);
        srcsize *= img->w > uimg->w ? uimg->w : img->w;
        srcsize = ((srcsize + 7) >> 3) + 3 & ~3;
    } else if (flags & 2) {
        d->step = uimg->access.direct.stride;
        d->dst = uimg->access.direct.data;
    } else if (flags & 4) {
        n = img->h;
        if (n > uimg->h)
            n = uimg->h;
        d->step = -uimg->access.direct.stride;
        d->dst = uimg->access.direct.data + (n - 1) * uimg->access.direct.stride;
    }
    if ((img->format & IMG_FMT_PALETTE) && !(uimg->format & IMG_FMT_PALETTE)) {
        expsize = IMG_FMT_BPP(uimg->format);
        expsize *= img->npalette;
        expsize = (expsize + 7) >> 3;
        d->convert = (void (*)())img_expand_getfunc(img->format, uimg->format);
        d->flags |= 8;
    }
    if (srcsize != 0 || expsize != 0) {
        if ((d->tmp = malloc(srcsize + expsize)) == NULL)
            return 6;
    }
    if (expsize != 0) {
        d->pal = d->tmp + srcsize;
        img->flags |= IMG_PALETTE;
    }
    img->flags = (img->flags & ~IMG_DIRECT) | IMG_INDIRECT;
    img->access.indirect.access_f = img_decode_access;
    img->access.indirect.data = data;
    return 0;
}

static void img_decode_dflt_abort(uintptr_t data, img_t *img)
{
    struct decoder *d = (struct decoder *)data;
    img_t *uimg = d->uimg;

    if (d->flags & 4) {
        d->flags &= ~4;
        if (d->user->abort_f != NULL)
            d->user->abort_f(d->user->data, uimg);
        if (d->flags & 1) {
            free(uimg->access.direct.data);
            uimg->flags &= ~(IMG_DIRECT | IMG_PALETTE);
        } else if (d->flags & 2) {
            free(uimg->palette);
            uimg->flags &= ~IMG_PALETTE;
        }
        if (d->tmp != NULL)
            free(d->tmp);
    }
}

static int img_decode_dflt_set_palette(uintptr_t data, img_t *img, const uint8_t *palette, img_format_t format)
{
    struct decoder *d = (struct decoder *)data;
    img_t *uimg = d->uimg;
    int rc = 0;

    if (uimg->format & IMG_FMT_PALETTE) {
        rc = d->user->set_palette_f != NULL ? d->user->set_palette_f(d->user->data, uimg, palette, format) : -1;
        if (rc != 0 && (uimg->flags & IMG_PALETTE))
            rc = img_convert_data(format, palette, IMG_FMT_PKHE_ARGB8888, (uint8_t *)uimg->palette, uimg->npalette);
        else
            rc = 0;
    } else if (img->format & IMG_FMT_PALETTE) {
        rc = img_convert_data(format, palette, uimg->format, d->pal, img->npalette);
    }
    return rc;
}

static void img_decode_dflt_set_transparency(uintptr_t data, img_t *img, img_color_t color)
{
    struct decoder *d = (struct decoder *)data;
    img_t *uimg = d->uimg;

    if (d->flags & 8) {
        d->convert(&color, &uimg->transparency, 1, d->pal);
        if (IMG_FMT_BPP(uimg->format) > 16)
            img_convert_data(uimg->format, (uint8_t *)&uimg->transparency, IMG_FMT_PKHE_ARGB8888,
                             (uint8_t *)&uimg->transparency, 1);
    } else {
        img_convert_data(img->format, (uint8_t *)&color,
                         IMG_FMT_BPP(uimg->format) > 16 ? IMG_FMT_PKHE_ARGB8888 : uimg->format,
                         (uint8_t *)&uimg->transparency, 1);
    }
    uimg->flags |= IMG_TRANSPARENCY;
    if (d->user->set_transparency_f != NULL) {
        switch (IMG_FMT_BPP(uimg->format)) {
        case 24:
        case 32:
            color = uimg->transparency.rgb32;
            break;
        case 16:
            color = uimg->transparency.rgb16;
            break;
        default:
            color = uimg->transparency.index;
            break;
        }
        d->user->set_transparency_f(d->user->data, uimg, color);
    }
}

static int img_decode_dflt_scanline(uintptr_t data, img_t *img, unsigned row, unsigned npass, unsigned pass)
{
    struct decoder *d = (struct decoder *)data;

    return d->user->scanline_f(d->user->data, d->uimg, row, npass, pass);
}

static void img_decode_dflt_frame(uintptr_t data, img_t *img)
{
    struct decoder *d = (struct decoder *)data;

    if (d->user->frame_f != NULL)
        d->user->frame_f(d->user->data, d->uimg);
    if (d->tmp != NULL) {
        free(d->tmp);
        d->tmp = NULL;
    }
}

static void img_decode_dflt_set_value(uintptr_t data, img_t *img, unsigned type, uintptr_t value)
{
    struct decoder *d = (struct decoder *)data;

    d->user->set_value_f(d->user->data, d->uimg, type, value);
}

int img_decode_validate(const img_codec_t *codecs, size_t ncodecs, io_stream_t *input, unsigned *index)
{
    int rc = 3;
    const img_codec_t *p = codecs;
    unsigned i;
    struct codec *c;

    for (i = 0; i < ncodecs; i++, p++) {
        if ((rc = codec_init(*p)) != 0)
            continue;
        c = *p;
        rc = c->funcs.decode_validate != NULL ? c->funcs.decode_validate(input) : 12;
        if (rc == 0)
            break;
    }
    if (rc == 0 && index != NULL)
        *index = i;
    return rc;
}

int img_decode_frame(img_codec_t c, io_stream_t *input, const img_decode_callouts_t *callouts, img_t *img,
                     uintptr_t *decode_data)
{
    img_decode_callouts_t none;
    struct decoder d;
    int rc;

    if (!(c->flags & 1) && (rc = codec_init(c)) != 0)
        return rc;
    if (c->funcs.decode_frame == NULL)
        return 8;
    if (callouts == NULL) {
        none = (img_decode_callouts_t){ 0 };
        callouts = &none;
    }
    memset(&d, 0, sizeof d);
    d.callouts.choose_format_f = img_decode_dflt_choose_format;
    d.callouts.setup_f = img_decode_dflt_setup;
    d.callouts.abort_f = img_decode_dflt_abort;
    if (callouts->scanline_f != NULL)
        d.callouts.scanline_f = img_decode_dflt_scanline;
    d.callouts.set_palette_f = img_decode_dflt_set_palette;
    d.callouts.set_transparency_f = img_decode_dflt_set_transparency;
    d.callouts.frame_f = img_decode_dflt_frame;
    if (callouts->set_value_f != NULL)
        d.callouts.set_value_f = img_decode_dflt_set_value;
    d.callouts.data = (uintptr_t)&d;
    d.img = *img;
    d.user = callouts;
    d.uimg = img;
    callouts = &d.callouts;
    img = &d.img;
    if ((rc = c->funcs.decode_frame(input, callouts, img, decode_data)) == 0)
        callouts->frame_f(callouts->data, img);
    else
        callouts->abort_f(callouts->data, img);
    return rc;
}

int img_decode_begin(img_codec_t c, io_stream_t *input, uintptr_t *decode_data)
{
    int rc;

    if ((c->flags & 1) || (rc = codec_init(c)) == 0) {
        if (c->funcs.decode_frame != NULL)
            rc = c->funcs.decode_begin != NULL ? c->funcs.decode_begin(input, decode_data) : 0;
        else
            rc = 12;
    }
    return rc;
}

int img_decode_finish(img_codec_t c, io_stream_t *input, uintptr_t *decode_data)
{
    if ((c->flags & 1) && c->funcs.decode_finish != NULL)
        return c->funcs.decode_finish(input, decode_data);
    return 0;
}
