/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
typedef unsigned u32;

struct Mp4Rd {
    int (*destroy)(Mp4Rd *r);
    void *get_cur;
    void *set_cur;
    void *seek;
    int (*read)(Mp4Rd *r, void *buf, u32 *len, u32 *flags, u32 *cts, u32 *dts, u32 *dur);
    int (*read_prev)(Mp4Rd *r, void *buf, u32 *len, u32 *flags, u32 *cts, u32 *dts, u32 *dur);
    int (*read_frame)(Mp4Rd *r, unsigned char **out, u32 *len);
};

struct Mp4List {
    char pad[8];
    u32 count;
};

struct Mp4DecCfg {
    char pad[52];
    u32 buf_size;
};

struct Mp4Esd {
    char pad[64];
    Mp4DecCfg *cfg;
};

struct Mp4Esds {
    char pad[64];
    void *x64;
    void *x68;
    void *x72;
    void *x76;
    Mp4Esd *esd;
};

struct Mp4AvcC {
    char pad[69];
    unsigned char profile;
    char pad2[3];
    unsigned char level;
};

struct Mp4Entry {
    u32 type;
    char pad[68];
    Mp4Esds *esds;
    char pad2[20];
    u32 x96;
    u32 x100;
    u32 x104;
    char pad3[52];
    Mp4AvcC *avcc;
};

struct Mp4Stsd {
    char pad[88];
    Mp4List *entries;
};

struct Mp4Stbl {
    char pad[100];
    Mp4Stsd *stsd;
};

struct Mp4Minf {
    char pad[104];
    Mp4Stbl *stbl;
};

struct Mp4Media {
    char pad[100];
    Mp4Minf *minf;
};

struct Mp4Trk {
    char pad[40];
    Mp4Media *media;
};

int mp4_rd_ed60(Mp4Rd *r) __asm__("FUN_0812ed60");
int mp4_list_entry(Mp4List *l, u32 i, Mp4Entry **e) __asm__("FUN_081338a0");

int mp4_rd_read_chk(Mp4Rd *r, void *buf, u32 *len, u32 *flags, u32 *cts, u32 *dts, u32 *dur) __asm__("FUN_0812dac0");
int mp4_rd_read_chk(Mp4Rd *r, void *buf, u32 *len, u32 *flags, u32 *cts, u32 *dts, u32 *dur)
{
    int err = 0;

    if (!r || !buf) {
        err = -2;
        goto bail;
    }
    *len = err;
    err = r->read(r, buf, len, flags, cts, dts, dur);
bail:
    return err;
}

int mp4_rd_read_prev_chk(Mp4Rd *r, void *buf, u32 *len, u32 *flags, u32 *cts, u32 *dts, u32 *dur) __asm__("FUN_0812db00");
int mp4_rd_read_prev_chk(Mp4Rd *r, void *buf, u32 *len, u32 *flags, u32 *cts, u32 *dts, u32 *dur)
{
    int err = 0;

    if (!r || !buf) {
        err = -2;
        goto bail;
    }
    *len = err;
    err = r->read_prev(r, buf, len, flags, cts, dts, dur);
bail:
    return err;
}

int mp4_rd_read_frame_chk(Mp4Rd *r, unsigned char **out, u32 *len) __asm__("FUN_0812db40");
int mp4_rd_read_frame_chk(Mp4Rd *r, unsigned char **out, u32 *len)
{
    int err = 0;

    if (!r || !out) {
        err = -2;
        goto bail;
    }
    *len = err;
    err = r->read_frame(r, out, len);
bail:
    return err;
}

int mp4_rd_close(Mp4Rd *r) __asm__("FUN_0812db80");
int mp4_rd_close(Mp4Rd *r)
{
    int err;

    if (!r) {
        err = -2;
        goto bail;
    }
    err = mp4_rd_ed60(r);
    if (err)
        goto bail;
    err = r->destroy(r);
bail:
    return err;
}

int mp4_track_video_info(Mp4Trk *t, u32 *w, u32 *h, u32 *size, int *codec, u32 *level) __asm__("FUN_0812dbc0");
int mp4_track_video_info(Mp4Trk *t, u32 *w, u32 *h, u32 *size, int *codec, u32 *level)
{
    int err = 0;
    Mp4Media *media;
    Mp4Minf *minf;
    Mp4Stbl *stbl;
    Mp4Stsd *stsd;
    Mp4Entry *e;
    Mp4DecCfg *cfg;
    Mp4AvcC *avcc;
    u32 i;

    *level = 0;
    if (!t || !(media = t->media)) {
        err = -2;
        goto bail;
    }
    if (!(minf = media->minf) || !(stbl = minf->stbl) || !(stsd = stbl->stsd)) {
        err = -8;
        goto bail;
    }
    for (i = 0; i < stsd->entries->count; i++) {
        err = mp4_list_entry(stsd->entries, i, &e);
        if (err)
            goto bail;
        if (e->type == 0x6d703476) {
            *codec = err;
            *h = e->x104;
            *w = e->x100;
            cfg = e->esds->esd->cfg;
            *size = cfg->buf_size;
            if (!cfg->buf_size)
                *size = (u32)(1.5 * (double)(e->x104 * e->x100));
            break;
        }
        if (e->type == 0x73323633) {
            *codec = 2;
            *h = e->x100;
            *w = e->x96;
            *size = (u32)(1.5 * (double)(e->x100 * e->x96));
            break;
        }
        if (e->type == 0x61766331) {
            *h = e->x100;
            *w = e->x96;
            *size = (u32)(1.5 * (double)(e->x100 * e->x96));
            avcc = e->avcc;
            *level = avcc->level;
            if (avcc->profile != 66)
                *codec = 5;
            else
                *codec = 3;
            break;
        }
    }
    if (i == stsd->entries->count)
        err = -1;
bail:
    return err;
}
