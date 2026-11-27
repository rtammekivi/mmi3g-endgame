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

int mp4_media_entry(Mp4Media *m, u32 index, Mp4Entry **out) __asm__("FUN_08132060");

int mp4_media_dcd(Mp4Media *m, u32 index, char ***hp, u32 *type) __asm__("FUN_08131e20");
int mp4_media_dcd(Mp4Media *m, u32 index, char ***hp, u32 *type)
{
    int err;
    Mp4Entry *entry;
    Mp4Esds *esd;
    Mp4EsDesc *desc;
    Mp4DecCfg *dcd;
    *type = 0;
    err = mp4_media_entry(m, index, &entry);
    if (err)
        goto bail;
    *type = entry->type;
    if (entry->type == 0x73616d72 || entry->type == 0x73617762)
        goto bail;
    if (entry->type == 0x73323633)
        goto bail;
    if (entry->type == 0x61766331)
        goto bail;
    if (*hp == 0) {
        err = mp4_new_handle(0, hp);
        if (err)
            goto bail;
    }
    esd = entry->esd;
    if (esd == 0) {
        err = -8;
        goto bail;
    }
    desc = esd->descriptor;
    if (desc == 0) {
        err = -8;
        goto bail;
    }
    dcd = desc->dcd;
    if (dcd == 0) {
        err = mp4_set_handle_size(*hp, 0);
        goto bail;
    }
    err = dcd->calc_size(dcd);
    if (err)
        goto bail;
    err = mp4_set_handle_size(*hp, dcd->size);
    if (err)
        goto bail;
    if (dcd->size)
        err = dcd->serialize(dcd, **hp);
bail:
    return err;
}

int mp4_media_dsi(Mp4Media *m, u32 index, char ***hp, u32 *type) __asm__("FUN_08131f40");
int mp4_media_dsi(Mp4Media *m, u32 index, char ***hp, u32 *type)
{
    int err;
    Mp4Entry *entry;
    Mp4Esds *esd;
    Mp4EsDesc *desc;
    Mp4DecCfg *dcd;
    Mp4Dsi *dsi;
    *type = 0;
    err = mp4_media_entry(m, index, &entry);
    if (err)
        goto bail;
    *type = entry->type;
    if (entry->type == 0x73616d72 || entry->type == 0x73323633)
        goto bail;
    if (entry->type == 0x61766331)
        goto bail;
    if (*hp == 0) {
        err = mp4_new_handle(0, hp);
        if (err)
            goto bail;
    }
    esd = entry->esd;
    if (esd == 0) {
        err = -8;
        goto bail;
    }
    desc = esd->descriptor;
    if (desc == 0) {
        err = -8;
        goto bail;
    }
    dcd = desc->dcd;
    if (dcd) {
        dsi = dcd->dsi;
        err = mp4_set_handle_size(*hp, dsi->len);
        if (dsi->len)
            memcpy(**hp, dsi->data, dsi->len);
    } else {
        err = mp4_set_handle_size(*hp, 0);
    }
bail:
    return err;
}

int mp4_media_entry(Mp4Media *m, u32 index, Mp4Entry **out)
{
    int err;
    Mp4Minf *minf;
    Mp4Stbl *stbl;
    Mp4Stsd *stsd;
    Mp4Entry *entry;
    *out = 0;
    err = 0;
    if (m == 0 || index == 0) {
        err = -2;
        goto bail;
    }
    minf = m->minf;
    if (minf == 0) {
        err = -8;
        goto bail;
    }
    stbl = minf->stbl;
    if (stbl == 0) {
        err = -8;
        goto bail;
    }
    stsd = stbl->stsd;
    if (stsd == 0) {
        err = -8;
        goto bail;
    }
    if (index > stsd->count(stsd)) {
        err = -2;
        goto bail;
    }
    err = stsd->get(stsd, index, &entry);
    if (err)
        goto bail;
    if (entry == 0) {
        err = -8;
        goto bail;
    }
    *out = entry;
bail:
    return err;
}
