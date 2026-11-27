/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
typedef unsigned u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;

struct Mp4Stts {
    char pad[76];
    int (*time_for_sample)(Mp4Stts *s, u32 num, u64 *dts, s32 *dur);
    int (*find)(Mp4Stts *s, u64 t, s64 *prior, s64 *exact, s64 *next, u32 *num, s32 *dur);
};

struct Mp4Ctts {
    char pad[80];
    int (*get_offset)(Mp4Ctts *c, u32 num, s32 *off);
};

struct Mp4Stss {
    char pad[80];
    int (*is_sync)(Mp4Stss *s, u32 num, u32 *sync);
};

struct Mp4Stsz {
    char pad[80];
    int (*size_and_offset)(Mp4Stsz *s, u32 num, u32 *size, u32 first, u32 *offset);
};

struct Mp4Stsc {
    char pad[76];
    int (*lookup)(Mp4Stsc *s, u32 num, u32 *chunk, u32 *desc, u32 *first);
};

struct Mp4Stco {
    char pad[76];
    int (*chunk_offset)(Mp4Stco *s, u32 chunk, u64 *offset);
};

struct Mp4Stbl {
    char pad[88];
    Mp4Stts *stts;
    Mp4Ctts *ctts;
    Mp4Stss *stss;
    void *stsd;
    Mp4Stsz *stsz;
    Mp4Stsc *stsc;
    Mp4Stco *stco;
};

struct Mp4Dhlr {
    char pad[8];
    int (*copy)(Mp4Dhlr *d, u64 offset, char *dst, u32 size, u32 *pad);
};

struct Mp4Minf {
    char pad[72];
    int (*open_data)(Mp4Minf *m, u32 index);
    char pad76[28];
    Mp4Stbl *stbl;
    char pad108[8];
    Mp4Dhlr *dhlr;
};

struct Mp4Media {
    char pad[100];
    Mp4Minf *minf;
};


int mp4_set_handle_size(char **h, u32 size) __asm__("FUN_08134760");
int mp4_media_sample_desc(Mp4Media *m, u32 index, char **h, u32 *data_ref) __asm__("FUN_08131ae0");

int mp4_media_sample(Mp4Media *m, char **sample, u32 *out_size, u64 *out_dts, u64 t, u64 *out_cts, u64 *out_dur,
                     char **desc_h, u32 *out_desc, u32 *out_flags) __asm__("FUN_081329c0");
int mp4_media_sample(Mp4Media *m, char **sample, u32 *out_size, u64 *out_dts, u64 t, u64 *out_cts, u64 *out_dur,
                     char **desc_h, u32 *out_desc, u32 *out_flags)
{
    int err;
    Mp4Minf *minf;
    Mp4Stbl *stbl;
    Mp4Stts *stts;
    Mp4Ctts *ctts;
    Mp4Stss *stss;
    Mp4Stsz *stsz;
    Mp4Stsc *stsc;
    Mp4Stco *stco;
    Mp4Dhlr *dhlr;
    s64 prior;
    s64 exact;
    s64 next;
    u32 num;
    s32 dur;
    s32 off;
    u32 size;
    u32 chunk;
    u32 desc;
    u32 first;
    u64 chunk_offset;
    u32 offset;
    u32 data_ref;
    u32 pad;
    err = 0;
    if (m == 0 || sample == 0) {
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
    stts = stbl->stts;
    if (stts == 0) {
        err = -8;
        goto bail;
    }
    ctts = stbl->ctts;
    stss = stbl->stss;
    stsz = stbl->stsz;
    if (stsz == 0) {
        err = -8;
        goto bail;
    }
    stsc = stbl->stsc;
    if (stsc == 0) {
        err = -8;
        goto bail;
    }
    stco = stbl->stco;
    if (stco == 0) {
        err = -8;
        goto bail;
    }
    pad = 0;
    if (out_flags) {
        pad = *out_flags;
        *out_flags = 0;
    }
    err = stts->find(stbl->stts, t, &prior, &exact, &next, &num, &dur);
    if (err)
        goto bail;
    if (ctts) {
        if (out_flags)
            *out_flags |= 2;
        if (out_cts) {
            err = ctts->get_offset(ctts, num, &off);
            if (err)
                goto bail;
            *out_cts = exact + off;
        }
    }
    err = stsc->lookup(stbl->stsc, num, &chunk, &desc, &first);
    if (err)
        goto bail;
    if (out_desc)
        *out_desc = desc;
    err = stsz->size_and_offset(stbl->stsz, num, &size, first, &offset);
    if (err)
        goto bail;
    *out_size = size;
    err = stco->chunk_offset(stbl->stco, chunk, &chunk_offset);
    if (err)
        goto bail;
    err = mp4_media_sample_desc(m, desc, desc_h, &data_ref);
    if (err)
        goto bail;
    err = minf->open_data(minf, data_ref);
    if (err)
        goto bail;
    dhlr = minf->dhlr;
    if (dhlr == 0) {
        err = -8;
        goto bail;
    }
    err = mp4_set_handle_size(sample, size);
    if (err)
        goto bail;
    err = dhlr->copy(dhlr, chunk_offset + offset, *sample, size, &pad);
    if (err)
        goto bail;
    if (out_flags) {
        if (stss) {
            u32 sync;
            err = stss->is_sync(stbl->stss, num, &sync);
            if (err)
                goto bail;
            *out_flags |= sync ? 0 : 1;
        }
    }
    if (out_dts)
        *out_dts = exact ? exact : next;
    if (out_dur)
        *out_dur = dur;
bail:
    return err;
}

int mp4_media_ind_sample(Mp4Media *m, u32 num, char **sample, u32 *out_size, u64 *out_dts, s32 *out_cts,
                         u64 *out_dur, u32 *out_flags, u32 *out_desc) __asm__("FUN_08132cc0");
int mp4_media_ind_sample(Mp4Media *m, u32 num, char **sample, u32 *out_size, u64 *out_dts, s32 *out_cts,
                         u64 *out_dur, u32 *out_flags, u32 *out_desc)
{
    int err;
    Mp4Minf *minf;
    Mp4Stbl *stbl;
    Mp4Stts *stts;
    Mp4Ctts *ctts;
    Mp4Stss *stss;
    Mp4Stsz *stsz;
    Mp4Stsc *stsc;
    Mp4Stco *stco;
    Mp4Dhlr *dhlr;
    u32 size;
    u32 chunk;
    u32 desc;
    u32 first;
    u64 chunk_offset;
    u32 offset;
    u64 dts;
    s32 dur;
    s32 off;
    u32 data_ref;
    u32 pad;
    err = 0;
    if (m == 0 || sample == 0) {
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
    stts = stbl->stts;
    if (stts == 0) {
        err = -8;
        goto bail;
    }
    ctts = stbl->ctts;
    stss = stbl->stss;
    stsz = stbl->stsz;
    if (stsz == 0) {
        err = -8;
        goto bail;
    }
    stsc = stbl->stsc;
    if (stsc == 0) {
        err = -8;
        goto bail;
    }
    stco = stbl->stco;
    if (stco == 0) {
        err = -8;
        goto bail;
    }
    pad = 0;
    if (out_flags) {
        pad = *out_flags;
        *out_flags = 0;
    }
    err = stts->time_for_sample(stbl->stts, num, &dts, &dur);
    if (err)
        goto bail;
    if (ctts) {
        if (out_flags)
            *out_flags |= 2;
        if (out_cts) {
            err = ctts->get_offset(ctts, num, &off);
            if (err)
                goto bail;
            *out_cts = off;
        }
    }
    err = stsc->lookup(stbl->stsc, num, &chunk, &desc, &first);
    if (err)
        goto bail;
    err = stsz->size_and_offset(stbl->stsz, num, &size, first, &offset);
    if (err)
        goto bail;
    *out_size = size;
    err = stco->chunk_offset(stbl->stco, chunk, &chunk_offset);
    if (err)
        goto bail;
    err = mp4_media_sample_desc(m, desc, 0, &data_ref);
    if (err)
        goto bail;
    err = minf->open_data(minf, data_ref);
    if (err)
        goto bail;
    dhlr = minf->dhlr;
    if (dhlr == 0) {
        err = -8;
        goto bail;
    }
    err = mp4_set_handle_size(sample, size);
    if (err)
        goto bail;
    if (size) {
        err = dhlr->copy(dhlr, chunk_offset + offset, *sample, size, &pad);
        if (err)
            goto bail;
    }
    if (out_desc)
        *out_desc = desc;
    if (out_flags) {
        if (stss) {
            u32 sync;
            err = stss->is_sync(stbl->stss, num, &sync);
            if (err)
                goto bail;
            *out_flags |= sync ? 0 : 1;
        }
    }
    if (out_dts)
        *out_dts = dts;
    if (out_dur)
        *out_dur = dur;
bail:
    return err;
}
