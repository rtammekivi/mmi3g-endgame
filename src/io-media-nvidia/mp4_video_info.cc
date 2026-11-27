/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
typedef unsigned u32;

struct Mp4Entry {
    u32 type;
};

struct Mp4AvcEntry {
    char p0[96];
    u32 width;
    u32 height;
};

struct Mp4DecCfg {
    char p0[52];
    u32 bitrate;
    void *x56;
    void *dsi;
};

struct Mp4Esd {
    char p0[64];
    Mp4DecCfg *cfg;
};

struct Mp4Esds {
    char p0[80];
    Mp4Esd *esd;
};

struct Mp4Mp4vEntry {
    char p0[72];
    Mp4Esds *esds;
    char p76[24];
    u32 width;
    u32 height;
};

struct Mp4VideoInfo {
    u32 width;
    u32 height;
    u32 size;
};

int mp4_rd_entry(void *r, Mp4Entry **e) __asm__("FUN_0812e8a0");

int mp4_rd_video_info(void *r, Mp4VideoInfo *out) __asm__("FUN_081309e0");
int mp4_rd_video_info(void *r, Mp4VideoInfo *out)
{
    int err;
    Mp4Entry *e;
    err = -2;
    if (out == 0)
        goto bail;
    err = mp4_rd_entry(r, &e);
    if (err)
        goto bail;
    switch (e->type) {
    case 0x61766331:
    case 0x73323633: {
        Mp4AvcEntry *v = (Mp4AvcEntry *)e;
        out->size = (u32)(v->width * v->height * 1.5);
        out->width = v->width;
        out->height = v->height;
        break;
    }
    case 0x6d703476: {
        Mp4Mp4vEntry *v = (Mp4Mp4vEntry *)e;
        u32 size = v->esds->esd->cfg->bitrate;
        if (size)
            out->size = size;
        else
            out->size = (u32)(v->width * v->height * 1.5);
        out->width = v->width;
        out->height = v->height;
        break;
    }
    default:
        out->size = 0;
        out->width = 0;
        out->height = 0;
        break;
    }
bail:
    return err;
}
