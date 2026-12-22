#include "imageformat.h"

typedef struct {
    unsigned from;
    unsigned to;
} FormatMapping;

static const FormatMapping gfToImg[] = {
    {0x00000008, 0x00000008}, {0x00000808, 0x00000808}, {0x00001310, 0x01001110}, {0x00001110, 0x01001110},
    {0x00001210, 0x01001210}, {0x00001710, 0x00001510}, {0x00001510, 0x00001510}, {0x00001610, 0x00001610},
    {0x00001018, 0x00001018}, {0x00001420, 0x00001520},
};

static const FormatMapping imgToGf[] = {
    {0x00000001, 0x00000000}, {0x00000008, 0x00000808}, {0x00000801, 0x00000000}, {0x00000804, 0x00000000},
    {0x00000808, 0x00000808}, {0x01001110, 0x00001110}, {0x01001210, 0x00001210}, {0x00001510, 0x00001510},
    {0x00001610, 0x00001610}, {0x00001110, 0x00001510}, {0x00001210, 0x00001610}, {0x00001018, 0x00001018},
    {0x01001018, 0x00001018}, {0x00001520, 0x00001420}, {0x00001620, 0x00000000}, {0x00001120, 0x00001420},
    {0x00001220, 0x00000000}, {0x01001520, 0x00001420},
};

gf_format_t imgFormatToGf(img_format_t format)
{
    unsigned i;

    for (i = 0; i < sizeof(imgToGf) / sizeof(imgToGf[0]); i++)
    {
        if (imgToGf[i].from == format)
            return imgToGf[i].to;
    }

    return 0;
}

img_format_t gfFormatToImg(gf_format_t format)
{
    unsigned i;

    for (i = 0; i < sizeof(gfToImg) / sizeof(gfToImg[0]); i++)
    {
        if (gfToImg[i].from == format)
            return gfToImg[i].to;
    }

    return 0;
}
