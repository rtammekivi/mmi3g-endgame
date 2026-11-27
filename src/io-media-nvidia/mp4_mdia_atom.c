/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
/* asmtree-syms: memcpy=0x0804524c */
typedef unsigned u32;
typedef unsigned char u8;
typedef unsigned long long u64;

struct Mp4Stream;

typedef struct Mp4Atom {
    u32 type;
    u8 uuid[16];
    u32 size;
    u64 size64;
    u32 bytes_read;
    u32 bytes_written;
    const char *name;
    struct Mp4Atom *super;
    int (*create_from)(struct Mp4Atom *self, struct Mp4Atom *proto, struct Mp4Stream *is);
    const char *(*get_name)(struct Mp4Atom *self);
    int (*serialize)(struct Mp4Atom *self, char *buf);
    int (*calc_size)(struct Mp4Atom *self);
    void (*destroy)(struct Mp4Atom *self);
} Mp4Atom;

#define MP4_BASE_ATOM \
    u32 type; \
    u8 uuid[16]; \
    u32 size; \
    u64 size64; \
    u32 bytes_read; \
    u32 bytes_written; \
    const char *name; \
    struct Mp4Atom *super; \
    int (*create_from)(struct Mp4Atom *self, struct Mp4Atom *proto, struct Mp4Stream *is); \
    const char *(*get_name)(struct Mp4Atom *self); \
    int (*serialize)(struct Mp4Atom *self, char *buf); \
    int (*calc_size)(struct Mp4Atom *self); \
    void (*destroy)(struct Mp4Atom *self);

typedef struct gs_Mdhd {
    MP4_BASE_ATOM
    u32 version;
    u32 flags;
    u64 creation_time;
    u64 modification_time;
    u32 time_scale;
    u64 duration;
    u32 packed_language;
} gs_Mdhd;

typedef struct gs_Hdlr {
    MP4_BASE_ATOM
    u32 version;
    u32 flags;
    u32 pad76;
    u32 name_length;
    u32 pad84;
    u32 handler_type;
    u32 pad92[3];
    char *name_utf8;
} gs_Hdlr;

typedef struct gs_Minf {
    MP4_BASE_ATOM
    u32 pad68[2];
    int (*setup_new_media)(struct gs_Minf *self, u32 media_type, void *dh, Mp4Atom *mdat);
    int (*get_media_duration)(struct gs_Minf *self, u32 *out);
    int (*add_sample_reference)(struct gs_Minf *self, u64 offset, u32 count, void *durations, void *sizes,
                                void *entry, void *offsets, void *syncs);
    int (*add_samples)(struct gs_Minf *self, void *samples, u32 count, void *durations, void *sizes,
                       void *entry, void *offsets, void *syncs);
    int (*mdat_moved)(struct gs_Minf *self, u32 base, u32 end, int offset);
} gs_Minf;

typedef struct gs_Trak {
    MP4_BASE_ATOM
    char pad68[76];
    Mp4Atom *mdat;
} gs_Trak;

typedef struct gs_Mdia {
    MP4_BASE_ATOM
    int (*setup_new)(struct gs_Mdia *self, Mp4Atom *track, u32 media_type, u32 time_scale, void *dh);
    int (*add_sample_reference)(struct gs_Mdia *self, u64 offset, u32 count, void *durations, void *sizes,
                                void *entry, void *offsets, void *syncs);
    int (*add_samples)(struct gs_Mdia *self, void *samples, u32 count, void *durations, void *sizes,
                       void *entry, void *offsets, void *syncs);
    int (*calculate_duration)(struct gs_Mdia *self);
    int (*mdat_moved)(struct gs_Mdia *self, u32 base, u32 end, int offset);
    Mp4Atom *media_track;
    gs_Mdhd *media_header;
    gs_Hdlr *handler;
    gs_Minf *information;
    void *atom_list;
} gs_Mdia;

void *memcpy(void *d, const void *s, unsigned n);
void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
int mp4_serialize_base_fields(Mp4Atom *self, char *buffer) __asm__("FUN_08137300");
int mp4_calc_base_size(Mp4Atom *self) __asm__("FUN_08137500");
int mp4_parse_atom(struct Mp4Stream *is, Mp4Atom **outAtom) __asm__("FUN_081374e0");
void mp4_type_to_string(u32 inType, char *ioStr) __asm__("FUN_08137480");
int mp4_get_current_time(u64 *out) __asm__("FUN_081303e0");
int mp4_create_mdhd_atom(gs_Mdhd **out) __asm__("FUN_08221140");
int mp4_create_minf_atom(gs_Minf **out) __asm__("FUN_082204c0");
int mp4_create_hdlr_atom(gs_Hdlr **out) __asm__("FUN_08139000");
int mp4_list_add(void *item, void *list) __asm__("FUN_08133780");
int mp4_list_destroy(void *list) __asm__("FUN_08133840");
int mp4_list_entry(void *list, u32 index, void **out) __asm__("FUN_081338a0");
int mp4_list_count(void *list, u32 *out) __asm__("FUN_08133960");
int gs_parse_od_frame(gs_Mdia *self, void *sampleH, void *sizesH) __asm__("FUN_08222020");

void gs_mdia_destroy(Mp4Atom *s) __asm__("FUN_08222580");
int gs_mdia_calculate_duration(gs_Mdia *self) __asm__("FUN_08222660");
int gs_mdia_mdat_moved(gs_Mdia *self, u32 base, u32 end, int offset) __asm__("FUN_082226a0");
int gs_mdia_setup_new(gs_Mdia *self, Mp4Atom *track, u32 media_type, u32 time_scale, void *dh) __asm__("FUN_082226c0");
int gs_mdia_add_sample_reference(gs_Mdia *self, u64 offset, u32 count, void *durations, void *sizes,
                                 void *entry, void *offsets, void *syncs) __asm__("FUN_08222800");
int gs_mdia_add_samples(gs_Mdia *self, void *samples, u32 count, void *durations, void *sizes,
                        void *entry, void *offsets, void *syncs) __asm__("FUN_08222840");
int gs_mdia_serialize(Mp4Atom *s, char *buffer) __asm__("FUN_082228e0");
int gs_mdia_calc_size(Mp4Atom *s) __asm__("FUN_082229a0");
int gs_mdia_read(Mp4Atom *s, Mp4Atom *proto, struct Mp4Stream *is) __asm__("FUN_08222a60");
int gs_mdia_add_atom(gs_Mdia *self, Mp4Atom *atom) __asm__("FUN_08222ae0");

void gs_mdia_destroy(Mp4Atom *s)
{
    int err;
    gs_Mdia *self;
    u32 i;
    err = 0;
    self = (gs_Mdia *)s;
    if (self == 0) {
        err = -2;
        goto bail;
    }
    if (self->atom_list) {
        u32 count;
        err = mp4_list_count(self->atom_list, &count);
        if (err)
            goto bail;
        for (i = 0; i < count; i++) {
            Mp4Atom *a;
            err = mp4_list_entry(self->atom_list, i, (void **)&a);
            if (err)
                goto bail;
            if (a)
                a->destroy(a);
        }
        err = mp4_list_destroy(self->atom_list);
        if (err)
            goto bail;
    }
    if (self->super)
        self->super->destroy(s);
bail:
    return;
}

int gs_mdia_calculate_duration(gs_Mdia *self)
{
    int err;
    u32 media_duration;
    gs_Minf *minf;
    gs_Mdhd *mdhd;
    err = 0;
    minf = self->information;
    if (minf == 0) {
        err = -8;
        goto bail;
    }
    mdhd = self->media_header;
    if (mdhd == 0) {
        err = -8;
        goto bail;
    }
    err = minf->get_media_duration(minf, &media_duration);
    if (err)
        goto bail;
    mdhd->duration = media_duration;
bail:
    return err;
}

int gs_mdia_mdat_moved(gs_Mdia *self, u32 base, u32 end, int offset)
{
    int err;
    gs_Minf *minf;
    err = 0;
    minf = self->information;
    if (minf == 0) {
        err = -8;
        goto bail;
    }
    err = minf->mdat_moved(minf, base, end, offset);
    if (err)
        goto bail;
bail:
    return err;
}

int gs_mdia_setup_new(gs_Mdia *self, Mp4Atom *track, u32 media_type, u32 time_scale, void *dh)
{
    char name[8];
    int err;
    u64 current_time;
    gs_Mdhd *mdhd;
    gs_Minf *minf;
    gs_Hdlr *hdlr;
    Mp4Atom *mdat;
    err = 0;
    self->media_track = track;
    mdat = ((gs_Trak *)track)->mdat;
    err = mp4_get_current_time(&current_time);
    if (err)
        goto bail;
    err = mp4_create_mdhd_atom(&mdhd);
    if (err)
        goto bail;
    err = gs_mdia_add_atom(self, (Mp4Atom *)mdhd);
    if (err)
        goto bail;
    err = mp4_create_minf_atom(&minf);
    if (err)
        goto bail;
    err = gs_mdia_add_atom(self, (Mp4Atom *)minf);
    if (err)
        goto bail;
    err = mp4_create_hdlr_atom(&hdlr);
    if (err)
        goto bail;
    err = gs_mdia_add_atom(self, (Mp4Atom *)hdlr);
    if (err)
        goto bail;
    mdhd->time_scale = time_scale;
    mdhd->creation_time = current_time;
    mdhd->modification_time = current_time;
    mdhd->packed_language = 21956;
    hdlr->handler_type = media_type;
    mp4_type_to_string(media_type, name);
    hdlr->name_length = 5;
    hdlr->name_utf8 = (char *)mp4_calloc(hdlr->name_length);
    if (hdlr->name_utf8 == 0) {
        err = -3;
        goto bail;
    }
    memcpy(hdlr->name_utf8, name, hdlr->name_length);
    err = minf->setup_new_media(minf, media_type, dh, mdat);
    if (err)
        goto bail;
bail:
    return err;
}

int gs_mdia_add_sample_reference(gs_Mdia *self, u64 offset, u32 count, void *durations, void *sizes,
                                 void *entry, void *offsets, void *syncs)
{
    int err;
    gs_Minf *minf;
    err = 0;
    minf = self->information;
    err = minf->add_sample_reference(minf, offset, count, durations, sizes, entry, offsets, syncs);
    if (err)
        goto bail;
bail:
    return err;
}

int gs_mdia_add_samples(gs_Mdia *self, void *samples, u32 count, void *durations, void *sizes,
                        void *entry, void *offsets, void *syncs)
{
    int err;
    gs_Minf *minf;
    err = 0;
    minf = self->information;
    if (self->handler->handler_type == 0x6f64736d) {
        if (count != 1) {
            err = -1000;
            goto bail;
        }
        err = gs_parse_od_frame(self, samples, sizes);
        if (err)
            goto bail;
    }
    err = minf->add_samples(minf, samples, count, durations, sizes, entry, offsets, syncs);
    if (err)
        goto bail;
bail:
    return err;
}

int gs_mdia_serialize(Mp4Atom *s, char *buffer)
{
    int err;
    gs_Mdia *self = (gs_Mdia *)s;
    err = mp4_serialize_base_fields(s, buffer);
    if (err)
        goto bail;
    buffer += self->bytes_written;
    if (self->atom_list) {
        u32 n;
        u32 i;
        err = mp4_list_count(self->atom_list, &n);
        if (err)
            goto bail;
        for (i = 0; i < n; i++) {
            Mp4Atom *a;
            err = mp4_list_entry(self->atom_list, i, (void **)&a);
            if (err)
                goto bail;
            if (a) {
                if (self->bytes_written + a->size > self->size) {
                    err = -4;
                    goto bail;
                }
                err = a->serialize(a, buffer);
                if (err)
                    goto bail;
                self->bytes_written += a->bytes_written;
                buffer += a->bytes_written;
            }
        }
    }
bail:
    return err;
}

int gs_mdia_calc_size(Mp4Atom *s)
{
    int err;
    gs_Mdia *self = (gs_Mdia *)s;
    err = mp4_calc_base_size(s);
    if (err)
        goto bail;
    if (self->atom_list) {
        u32 n;
        u32 i;
        err = mp4_list_count(self->atom_list, &n);
        if (err)
            goto bail;
        for (i = 0; i < n; i++) {
            Mp4Atom *a;
            err = mp4_list_entry(self->atom_list, i, (void **)&a);
            if (err)
                goto bail;
            if (a) {
                err = a->calc_size(a);
                if (err)
                    goto bail;
                self->size += a->size;
            }
        }
    }
bail:
    return err;
}

int gs_mdia_read(Mp4Atom *s, Mp4Atom *proto, struct Mp4Stream *is)
{
    int err;
    gs_Mdia *self = (gs_Mdia *)s;
    if (self == 0) {
        err = -2;
        goto bail;
    }
    err = self->super->create_from(s, proto, is);
    if (err)
        goto bail;
next:
    if (self->bytes_read < self->size) {
        Mp4Atom *atom;
        err = mp4_parse_atom(is, &atom);
        if (err)
            goto bail;
        self->bytes_read += atom->size;
        err = gs_mdia_add_atom(self, atom);
        if (err)
            goto bail;
        goto next;
    }
    if (self->bytes_read != self->size)
        err = -6;
bail:
    return err;
}

int gs_mdia_add_atom(gs_Mdia *self, Mp4Atom *atom)
{
    int err;
    err = 0;
    if (atom == 0) {
        err = -2;
        goto bail;
    }
    err = mp4_list_add(atom, self->atom_list);
    if (err)
        goto bail;
    switch (atom->type) {
    case 0x6d646864:
        if (self->media_header) {
            err = -6;
            goto bail;
        }
        self->media_header = (gs_Mdhd *)atom;
        break;
    case 0x68646c72:
        if (self->handler) {
            err = -6;
            goto bail;
        }
        self->handler = (gs_Hdlr *)atom;
        break;
    case 0x6d696e66:
        if (self->information) {
            err = -6;
            goto bail;
        }
        self->information = (gs_Minf *)atom;
        break;
    }
bail:
    return err;
}
