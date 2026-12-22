#ifndef HW_SH4_MMI3G_H264_H
#define HW_SH4_MMI3G_H264_H

typedef struct MMI3GH264 MMI3GH264;

typedef struct {
    unsigned w, h, stride, cstride;
    uint32_t serial;
    const uint8_t *y, *cb, *cr;
} MMI3GPicture;

MMI3GH264 *mmi3g_h264_new(void);
void mmi3g_h264_free(MMI3GH264 *d);
void mmi3g_h264_reset(MMI3GH264 *d);
void mmi3g_h264_feed(MMI3GH264 *d, const uint8_t *p, unsigned n,
                     uint64_t *decoded_ns);
void mmi3g_h264_flush(MMI3GH264 *d, uint64_t *decoded_ns);
void mmi3g_h264_show(MMI3GH264 *d, uint64_t played_ns);

const MMI3GPicture *mmi3g_dm642_picture(void);

#endif
