/* SPDX-License-Identifier: GPL-2.0-or-later */

#include "qemu/osdep.h"
#include "qemu/log.h"
#include "qemu/timer.h"
#include "hw/sh4/mmi3g_h264.h"
#include <libavcodec/avcodec.h>

#define QUEUE 32
#define FEED_MAX 4096
#define FPS_DEFAULT 30
#define FPS_MIN 10
#define FPS_MAX 60

struct MMI3GH264 {
    AVCodecContext *ctx;
    AVCodecParserContext *parser;
    AVPacket *pkt;
    AVFrame *q[QUEUE];
    uint64_t at[QUEUE];
    unsigned head, n;
    AVFrame *shown;
    uint64_t pictures, dropped;
};

static MMI3GH264 *showing;
static MMI3GPicture picture;
static uint32_t serial;

const MMI3GPicture *mmi3g_dm642_picture(void)
{
    return showing && showing->shown ? &picture : NULL;
}

static uint64_t frame_ns(MMI3GH264 *d)
{
    AVRational r = d->ctx->framerate;

    if (r.num > 0 && r.den > 0 && r.num / r.den >= FPS_MIN &&
        r.num / r.den <= FPS_MAX) {
        return muldiv64(NANOSECONDS_PER_SECOND, r.den, r.num);
    }
    return NANOSECONDS_PER_SECOND / FPS_DEFAULT;
}

static void queue_frame(MMI3GH264 *d, AVFrame *f, uint64_t *decoded_ns)
{
    unsigned i;

    if (f->format != AV_PIX_FMT_YUV420P && f->format != AV_PIX_FMT_YUVJ420P) {
        if (!d->dropped++) {
            qemu_log_mask(LOG_UNIMP, "dm642: h264 pixel format %d not shown\n",
                          f->format);
        }
        av_frame_unref(f);
        return;
    }
    if (d->n == QUEUE) {
        av_frame_unref(d->q[d->head]);
        d->head = (d->head + 1) % QUEUE;
        d->n--;
        d->dropped++;
    }
    if (!d->pictures++) {
        qemu_log_mask(LOG_UNIMP, "dm642: h264 %dx%d, %" PRIu64 " us per "
                      "picture\n", f->width, f->height, frame_ns(d) / 1000);
    }
    *decoded_ns += frame_ns(d);
    i = (d->head + d->n++) % QUEUE;
    av_frame_move_ref(d->q[i], f);
    d->at[i] = *decoded_ns;
}

static void receive(MMI3GH264 *d, uint64_t *decoded_ns)
{
    AVFrame *f = av_frame_alloc();

    while (avcodec_receive_frame(d->ctx, f) == 0) {
        queue_frame(d, f, decoded_ns);
    }
    av_frame_free(&f);
}

static void decode(MMI3GH264 *d, uint8_t *data, int size,
                   uint64_t *decoded_ns)
{
    d->pkt->data = data;
    d->pkt->size = size;
    if (avcodec_send_packet(d->ctx, d->pkt) == AVERROR(EAGAIN)) {
        receive(d, decoded_ns);
        avcodec_send_packet(d->ctx, d->pkt);
    }
    receive(d, decoded_ns);
}

static void parse(MMI3GH264 *d, const uint8_t *p, unsigned n,
                  uint64_t *decoded_ns)
{
    do {
        uint8_t *data;
        int size;
        int used = av_parser_parse2(d->parser, d->ctx, &data, &size, p, n,
                                    AV_NOPTS_VALUE, AV_NOPTS_VALUE, 0);

        if (used < 0) {
            return;
        }
        p += used;
        n -= used;
        if (size) {
            decode(d, data, size, decoded_ns);
        }
    } while (n);
}

void mmi3g_h264_feed(MMI3GH264 *d, const uint8_t *p, unsigned n,
                     uint64_t *decoded_ns)
{
    uint8_t buf[FEED_MAX + AV_INPUT_BUFFER_PADDING_SIZE] = { 0 };

    while (n) {
        unsigned k = MIN(n, FEED_MAX);

        memcpy(buf, p, k);
        memset(buf + k, 0, AV_INPUT_BUFFER_PADDING_SIZE);
        parse(d, buf, k, decoded_ns);
        p += k;
        n -= k;
    }
}

void mmi3g_h264_flush(MMI3GH264 *d, uint64_t *decoded_ns)
{
    parse(d, NULL, 0, decoded_ns);
    avcodec_send_packet(d->ctx, NULL);
    receive(d, decoded_ns);
    avcodec_flush_buffers(d->ctx);
}

void mmi3g_h264_show(MMI3GH264 *d, uint64_t played_ns)
{
    bool fresh = false;

    while (d->n && d->at[d->head] <= played_ns) {
        av_frame_unref(d->shown);
        av_frame_move_ref(d->shown, d->q[d->head]);
        d->head = (d->head + 1) % QUEUE;
        d->n--;
        fresh = true;
    }
    if (!fresh) {
        return;
    }
    showing = d;
    picture = (MMI3GPicture) {
        .w = d->shown->width, .h = d->shown->height,
        .stride = d->shown->linesize[0], .cstride = d->shown->linesize[1],
        .serial = ++serial,
        .y = d->shown->data[0], .cb = d->shown->data[1],
        .cr = d->shown->data[2],
    };
}

static void open_codec(MMI3GH264 *d)
{
    const AVCodec *codec = avcodec_find_decoder(AV_CODEC_ID_H264);

    d->ctx = avcodec_alloc_context3(codec);
    d->ctx->thread_count = 1;
    d->ctx->flags |= AV_CODEC_FLAG_LOW_DELAY;
    avcodec_open2(d->ctx, codec, NULL);
    d->parser = av_parser_init(AV_CODEC_ID_H264);
}

static void close_codec(MMI3GH264 *d)
{
    av_parser_close(d->parser);
    avcodec_free_context(&d->ctx);
}

void mmi3g_h264_reset(MMI3GH264 *d)
{
    while (d->n) {
        av_frame_unref(d->q[d->head]);
        d->head = (d->head + 1) % QUEUE;
        d->n--;
    }
    close_codec(d);
    open_codec(d);
}

MMI3GH264 *mmi3g_h264_new(void)
{
    MMI3GH264 *d = g_new0(MMI3GH264, 1);

    av_log_set_level(AV_LOG_FATAL);
    open_codec(d);
    d->pkt = av_packet_alloc();
    d->shown = av_frame_alloc();
    for (unsigned i = 0; i < QUEUE; i++) {
        d->q[i] = av_frame_alloc();
    }
    return d;
}

void mmi3g_h264_free(MMI3GH264 *d)
{
    if (!d) {
        return;
    }
    if (showing == d) {
        showing = NULL;
    }
    close_codec(d);
    av_packet_free(&d->pkt);
    av_frame_free(&d->shown);
    for (unsigned i = 0; i < QUEUE; i++) {
        av_frame_free(&d->q[i]);
    }
    g_free(d);
}
