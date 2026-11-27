/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
/* asmtree-syms: __movstr_i4_even=0x0804506c */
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
    struct Mp4Dsi *dsi;
};

struct Mp4Dsi {
    char p0[40];
    char *data;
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

struct Mp4Amr {
    char p0[76];
    u32 mode;
    u32 x80;
    u32 frame;
};

struct Mp4SamrEntry {
    char p0[148];
    Mp4Amr *amr;
};

struct Mp4VideoInfo {
    u32 width;
    u32 height;
    u32 size;
};

struct Mp4AudioInfo {
    u32 bitrate;
    u32 frame;
    u32 rate;
    u32 channels;
};

struct Mp4Rates {
    int v[16];
};

extern const Mp4Rates mp4_aac_rates __asm__("d_082b2f14");

int mp4_fn_46c0(int x) __asm__("FUN_081346c0");
int mp4_rd_1f40(void *r, void *a, u32 *b) __asm__("FUN_0812e820");
int mp4_rd_1c80(void *r, void *a, u32 *b) __asm__("FUN_0812e860");
int mp4_rd_entry(void *r, Mp4Entry **e) __asm__("FUN_0812e8a0");
int mp4_movie_iod(void *m, void *sl, void **h) __asm__("FUN_0812fcc0");

int mp4_rd_avc(void *r, void *a) __asm__("FUN_08130960");
int mp4_rd_avc(void *r, void *a)
{
    int err;
    u32 type;
    err = mp4_fn_46c0(0);
    if (err)
        return err;
    err = mp4_rd_1f40(r, a, &type);
    if (err)
        return err;
    if (type == 0x61766331)
        err = mp4_rd_1c80(r, a, &type);
    return err;
}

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

int mp4_rd_audio_info(void *r, Mp4AudioInfo *out) __asm__("FUN_08130b80");
int mp4_rd_audio_info(void *r, Mp4AudioInfo *out)
{
    Mp4Rates rates = mp4_aac_rates;
    int err;
    Mp4Entry *e;
    err = -2;
    if (out == 0)
        goto bail;
    err = mp4_rd_entry(r, &e);
    if (err)
        goto bail;
    if (e->type == 0x6d703461) {
        Mp4Mp4vEntry *a = (Mp4Mp4vEntry *)e;
        Mp4DecCfg *cfg = a->esds->esd->cfg;
        u32 br = cfg->bitrate;
        Mp4Dsi *dsi = cfg->dsi;
        char *p;
        unsigned char idx;
        if (br == 0)
            br = 3000;
        out->bitrate = br;
        p = dsi->data;
        idx = ((p[0] & 7) << 1) | ((p[1] & 0x80) >> 7);
        if (idx == 15) {
            out->channels = (p[4] & 0x78) >> 3;
            p = dsi->data + 1;
            {
                char a0 = *p++;
                char a1 = *p++;
                char a2 = *p++;
                out->rate = ((unsigned char)(a0 << 1) << 16) | (a1 << 9) | (a2 << 1) | ((*p & 0x80) >> 7);
            }
        } else {
            u32 ch = (p[1] & 0x78) >> 3;
            out->rate = rates.v[idx];
            out->channels = ch;
        }
        out->frame = 0;
    } else if (e->type == 0x73616d72) {
        Mp4Amr *amr = ((Mp4SamrEntry *)e)->amr;
        amr->frame = 16;
        out->channels = err;
        out->rate = err;
        switch (amr->mode) {
        case 0:
            out->bitrate = 4750;
            out->frame = amr->frame * 13;
            break;
        case 1:
            out->bitrate = 5150;
            out->frame = amr->frame * 14;
            break;
        case 2:
            out->bitrate = 5900;
            out->frame = amr->frame * 16;
            break;
        case 3:
            out->bitrate = 6700;
            out->frame = amr->frame * 18;
            break;
        case 4:
            out->bitrate = 7400;
            out->frame = amr->frame * 20;
            break;
        case 5:
            out->bitrate = 7950;
            out->frame = amr->frame * 21;
            break;
        case 6:
            out->bitrate = 10200;
            out->frame = amr->frame * 27;
            break;
        default:
            out->bitrate = err;
            out->frame = err;
            break;
        }
    } else {
        out->rate = 0;
        out->bitrate = 0;
        out->channels = 0;
        out->frame = 0;
    }
bail:
    return err;
}

int mp4_movie_iod_default(void *m, void **h) __asm__("FUN_08130de0");
int mp4_movie_iod_default(void *m, void **h)
{
    return mp4_movie_iod(m, 0, h);
}
