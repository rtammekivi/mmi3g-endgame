/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
/* asmtree-syms: memcpy=0x0804524c */
typedef unsigned u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;

extern "C" void *memcpy(void *d, const void *s, u32 n);

struct Mp4DataEntry {
    u32 type;
    char pad4[68];
    u32 flags;
    char pad76[20];
    u32 len;
    char *data;
    u32 len2;
};

struct Mp4Dref {
    char pad[92];
    u32 (*count)(Mp4Dref *d);
    int (*get)(Mp4Dref *d, u32 index, Mp4DataEntry **out);
};

struct Mp4Dinf {
    char pad[84];
    Mp4Dref *dref;
};

struct Mp4Stts {
    char pad[80];
    int (*find)(Mp4Stts *s, u64 t, s64 *prior, s64 *exact, s64 *next, u32 *num, s32 *dur);
};

struct Mp4Ctts {
    char pad[80];
    int (*get_offset)(Mp4Ctts *c, u32 num, s32 *off);
};

struct Mp4Stsc {
    char pad[76];
    int (*lookup)(Mp4Stsc *s, u32 num, u32 *chunk, u32 *desc, u32 *first);
};

struct Mp4Stbl {
    char pad[88];
    Mp4Stts *stts;
    Mp4Ctts *ctts;
    void *stss;
    void *stsd;
    void *stsz;
    Mp4Stsc *stsc;
};

struct Mp4Minf {
    char pad[100];
    Mp4Dinf *dinf;
    Mp4Stbl *stbl;
};

struct Mp4Hdlr {
    char pad[80];
    u32 name_len;
    char pad84[4];
    u32 type;
    char pad92[12];
    char *name;
};

struct Mp4Media {
    char pad[96];
    Mp4Hdlr *hdlr;
    Mp4Minf *minf;
};

int mp4_set_handle_size(char **h, u32 size) __asm__("FUN_08134760");
int mp4_new_handle(u32 size, char ***h) __asm__("FUN_081346c0");

int mp4_media_data_ref(Mp4Media *m, u32 index, char **url_h, char **urn_h, u32 *type, u32 *flags) __asm__("FUN_081325e0");
int mp4_media_data_ref(Mp4Media *m, u32 index, char **url_h, char **urn_h, u32 *type, u32 *flags)
{
    int err;
    Mp4Minf *minf;
    Mp4Dinf *dinf;
    Mp4Dref *dref;
    Mp4DataEntry *entry;
    Mp4DataEntry *e;
    u32 rtype;
    u32 rflags;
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
    if (index > dref->count(dref)) {
        err = -2;
        goto bail;
    }
    err = dref->get(dref, index, &entry);
    if (err)
        goto bail;
    if (entry == 0) {
        err = -8;
        goto bail;
    }
    e = entry;
    rtype = e->type;
    rflags = e->flags;
    if (type)
        *type = rtype;
    if (flags)
        *flags = rflags;
    if (url_h || urn_h) {
        if (rtype == 0x75726c20) {
            if (url_h) {
                err = mp4_set_handle_size(url_h, e->len);
                if (err)
                    goto bail;
                if (e->len)
                    memcpy(*url_h, e->data, e->len);
            }
        } else if (rtype == 0x75726e20) {
            if (url_h) {
                err = mp4_set_handle_size(url_h, e->len);
                if (err)
                    goto bail;
                if (e->len)
                    memcpy(*url_h, e->data, e->len);
            }
            if (urn_h) {
                e = entry;
                err = mp4_set_handle_size(url_h, e->len2);
                if (err)
                    goto bail;
                if (e->len2)
                    memcpy(*url_h, e->data, e->len2);
            }
        } else {
            err = -8;
        }
    }
bail:
    return err;
}

int mp4_media_handler(Mp4Media *m, u32 *type, char ***name) __asm__("FUN_08132760");
int mp4_media_handler(Mp4Media *m, u32 *type, char ***name)
{
    int err;
    Mp4Hdlr *hdlr;
    char **h;
    err = 0;
    if (m == 0 || (type == 0 && name == 0)) {
        err = -2;
        goto bail;
    }
    hdlr = m->hdlr;
    if (hdlr == 0) {
        err = -8;
        goto bail;
    }
    if (type)
        *type = hdlr->type;
    if (name) {
        err = mp4_new_handle(hdlr->name_len, &h);
        if (err)
            goto bail;
        memcpy(*h, hdlr->name, hdlr->name_len);
        *name = h;
    }
bail:
    return err;
}

int mp4_media_next_time(Mp4Media *m, u32 flags, u64 from, u32 dir, u64 *out_time, u64 *out_dur) __asm__("FUN_08132820");
int mp4_media_next_time(Mp4Media *m, u32 flags, u64 from, u32 dir, u64 *out_time, u64 *out_dur)
{
    int err;
    Mp4Minf *minf;
    Mp4Stbl *stbl;
    Mp4Stts *stts;
    s64 prior;
    s64 exact;
    s64 next;
    u32 num;
    s32 dur;
    err = 0;
    if (m == 0 || flags == 0) {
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
    err = stts->find(stbl->stts, from, &prior, &exact, &next, &num, &dur);
    if (err)
        goto bail;
    if (out_time) {
        if (dir == 0) {
            if (exact >= 0 && (flags & 16))
                *out_time = exact;
            else
                *out_time = next;
        } else {
            if (exact >= 0 && (flags & 16))
                *out_time = exact;
            else
                *out_time = prior;
        }
    }
    if (out_dur)
        *out_dur = dur;
bail:
    return err;
}

int mp4_media_desc_index(Mp4Media *m, u64 t, u32 *out) __asm__("FUN_08132900");
int mp4_media_desc_index(Mp4Media *m, u64 t, u32 *out)
{
    int err;
    Mp4Minf *minf;
    Mp4Stbl *stbl;
    Mp4Stts *stts;
    Mp4Stsc *stsc;
    s64 prior;
    s64 exact;
    s64 next;
    u32 num;
    s32 dur;
    u32 chunk;
    u32 desc;
    u32 first;
    err = 0;
    if (m == 0 || out == 0) {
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
    if (stbl->stsz == 0) {
        err = -8;
        goto bail;
    }
    stsc = stbl->stsc;
    if (stsc == 0) {
        err = -8;
        goto bail;
    }
    err = stts->find(stbl->stts, t, &prior, &exact, &next, &num, &dur);
    if (err)
        goto bail;
    err = stsc->lookup(stbl->stsc, num, &chunk, &desc, &first);
    if (err)
        goto bail;
    *out = desc;
bail:
    return err;
}
