/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
/* asmtree-syms: memcpy=0x0804524c memmove=0x080450d8 */
typedef unsigned u32;
typedef unsigned short u16;
typedef unsigned char u8;

extern "C" void *memcpy(void *d, const void *s, u32 n);
extern "C" void *memmove(void *d, const void *s, u32 n);

struct Mp4Dsi {
    u32 tag;
    u32 size;
    char pad8[16];
    int (*serialize)(Mp4Dsi *d, char *buf);
    int (*calc_size)(Mp4Dsi *d);
    char pad32[4];
    u32 len;
    char *data;
};

struct Mp4DecCfg {
    u32 tag;
    u32 size;
    char pad8[16];
    int (*serialize)(Mp4DecCfg *d, char *buf);
    int (*calc_size)(Mp4DecCfg *d);
    char pad32[4];
    u32 object_type;
    u32 stream_type;
    u32 upstream;
    u32 buffer_size;
    u32 max_bitrate;
    u32 avg_bitrate;
    Mp4Dsi *dsi;
};

struct Mp4EsDesc {
    char pad[64];
    Mp4DecCfg *dcd;
};

struct Mp4Esds {
    char pad[80];
    Mp4EsDesc *descriptor;
};

struct Mp4AvcC {
    char pad[75];
    u8 n75;
    u16 *sps_len;
    u8 **sps;
    u8 n84;
    u16 *pps_len;
    u8 **pps;
};

struct Mp4Entry {
    u32 type;
    char pad4[16];
    u32 size;
    char pad24[32];
    int (*serialize)(Mp4Entry *e, char *buf);
    int (*calc_size)(Mp4Entry *e);
    char pad64[4];
    u32 data_ref_index;
    Mp4Esds *esd;
    char pad76[84];
    Mp4AvcC *avcc;
};

struct Mp4Stsd {
    char pad[80];
    u32 (*count)(Mp4Stsd *s);
    int (*get)(Mp4Stsd *s, u32 index, Mp4Entry **out);
};

struct Mp4Stbl {
    char pad[100];
    Mp4Stsd *stsd;
};

struct Mp4Dref {
    char pad[76];
    int (*add)(Mp4Dref *d, void *entry);
    char pad80[12];
    u32 (*count)(Mp4Dref *d);
};

struct Mp4Dinf {
    char pad[84];
    Mp4Dref *dref;
};

struct Mp4Minf {
    char pad[96];
    int (*test_entry)(Mp4Minf *m, u32 index);
    Mp4Dinf *dinf;
    Mp4Stbl *stbl;
};

struct Mp4Media {
    char pad[88];
    void *track;
    char pad92[8];
    Mp4Minf *minf;
};

struct Mp4Moov {
    char pad[16];
    void *mdat;
};

struct Mp4Url {
    char pad[72];
    u32 flags;
    char pad76[12];
    void *mdat;
    char pad92[4];
    u32 location_len;
    char *location;
};

struct Mp4Urn {
    char pad[40];
    char *location;
    char pad44[52];
    u32 name_len;
    char *name;
    u32 location_len;
};

int mp4_set_handle_size(char **h, u32 size) __asm__("FUN_08134760");
int mp4_new_handle(u32 size, char ***h) __asm__("FUN_081346c0");
int mp4_handle_size(char **h, u32 *size) __asm__("FUN_081348a0");
void *mp4_alloc(u32 n) __asm__("FUN_0816fee0");
int mp4_track_movie(void *t, Mp4Moov **moov) __asm__("FUN_0812d200");
int mp4_create_urn(Mp4Urn **out) __asm__("FUN_0813d1e0");
int mp4_create_url(Mp4Url **out) __asm__("FUN_0813d660");

int mp4_media_data_ref_count(Mp4Media *m, u32 *count) __asm__("FUN_081322c0");
int mp4_media_data_ref_count(Mp4Media *m, u32 *count)
{
    int err;
    Mp4Minf *minf;
    Mp4Dinf *dinf;
    Mp4Dref *dref;
    err = 0;
    if (m == 0 || count == 0) {
        err = -2;
        goto bail;
    }
    minf = m->minf;
    if (minf == 0) {
        err = -8;
        goto bail;
    }
    dinf = minf->dinf;
    if (dinf == 0) {
        err = -8;
        goto bail;
    }
    dref = dinf->dref;
    if (dref == 0) {
        err = -8;
        goto bail;
    }
    *count = dref->count(dref);
bail:
    return err;
}

int mp4_media_check_data_refs(Mp4Media *m) __asm__("FUN_08132360");
int mp4_media_check_data_refs(Mp4Media *m)
{
    int err;
    Mp4Minf *minf;
    Mp4Dinf *dinf;
    Mp4Dref *dref;
    u32 count;
    u32 i;
    err = 0;
    if (m == 0) {
        err = -2;
        goto bail;
    }
    minf = m->minf;
    if (minf == 0) {
        err = -8;
        goto bail;
    }
    dinf = minf->dinf;
    if (dinf == 0) {
        err = -8;
        goto bail;
    }
    dref = dinf->dref;
    if (dref == 0) {
        err = -8;
        goto bail;
    }
    count = dref->count(dref);
    for (i = 1; i <= count; i++) {
        err = minf->test_entry(minf, i);
        if (err)
            goto bail;
    }
bail:
    return err;
}

int mp4_media_add_data_ref(Mp4Media *m, u32 *out_index, char **url_h, char **urn_h) __asm__("FUN_08132420");
int mp4_media_add_data_ref(Mp4Media *m, u32 *out_index, char **url_h, char **urn_h)
{
    int err;
    Mp4Minf *minf;
    Mp4Dinf *dinf;
    Mp4Dref *dref;
    err = 0;
    if (m == 0) {
        err = -2;
        goto bail;
    }
    minf = m->minf;
    if (minf == 0) {
        err = -8;
        goto bail;
    }
    dinf = minf->dinf;
    if (dinf == 0) {
        err = -8;
        goto bail;
    }
    dref = dinf->dref;
    if (dref == 0) {
        err = -8;
        goto bail;
    }
    if (url_h == 0) {
        Mp4Moov *moov;
        Mp4Url *url;
        Mp4Moov *rec;
        err = mp4_track_movie(m->track, &moov);
        if (err)
            goto bail;
        err = mp4_create_url(&url);
        if (err)
            goto bail;
        rec = moov;
        url->flags |= 1;
        url->mdat = rec->mdat;
        err = dref->add(dref, url);
        if (err)
            goto bail;
    } else if (urn_h == 0) {
        Mp4Url *url;
        u32 sz;
        err = mp4_create_url(&url);
        if (err)
            goto bail;
        err = mp4_handle_size(url_h, &sz);
        if (err)
            goto bail;
        url->location_len = sz;
        url->location = (char *)mp4_alloc(sz);
        memcpy(url->location, *url_h, sz);
        err = dref->add(dref, url);
        if (err)
            goto bail;
    } else {
        Mp4Urn *urn;
        u32 sz;
        err = mp4_create_urn(&urn);
        if (err)
            goto bail;
        err = mp4_handle_size(url_h, &sz);
        if (err)
            goto bail;
        urn->name_len = sz;
        urn->name = (char *)mp4_alloc(sz);
        memcpy(urn->name, *url_h, sz);
        err = mp4_handle_size(urn_h, &sz);
        if (err)
            goto bail;
        urn->location_len = sz;
        urn->location = (char *)mp4_alloc(sz);
        memcpy(urn->location, *urn_h, sz);
        err = dref->add(dref, urn);
        if (err)
            goto bail;
    }
    *out_index = dref->count(dref);
bail:
    return err;
}
