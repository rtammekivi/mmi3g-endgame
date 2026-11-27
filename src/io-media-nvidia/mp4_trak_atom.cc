/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls */
typedef unsigned u32;
typedef unsigned char u8;
typedef short s16;
typedef unsigned long long u64;

#define BAILWITHERROR(v) { err = (v); goto bail; }

struct gq_Stream;

struct gq_Atom {
    u32 type;
    u8 uuid[16];
    u32 size;
    u64 size64;
    u32 bytes_read;
    u32 bytes_written;
    const char *name;
    gq_Atom *super;
    int (*create_from)(gq_Atom *self, gq_Atom *proto, gq_Stream *is);
    const char *(*get_name)(gq_Atom *self);
    int (*serialize)(gq_Atom *self, char *buf);
    int (*calc_size)(gq_Atom *self);
    void (*destroy)(gq_Atom *self);
};

struct gq_Matrix {
    u32 m[9];
};

struct gq_Tkhd : gq_Atom {
    u32 version;
    u32 flags;
    char pad76[24];
    u64 duration;
    char pad108[8];
    u32 layer;
    u32 alt_group;
    u32 volume;
    u32 reserved;
    gq_Matrix matrix;
    u32 width;
    u32 height;
};

struct gq_Mdhd : gq_Atom {
    char pad68[24];
    u32 time_scale;
    u32 duration;
};

struct gq_Edts : gq_Atom {
    int (*v68)(void);
    int (*get_effective_duration)(gq_Edts *self, u32 *out);
};

struct gq_Trak;

struct gq_Mdia : gq_Atom {
    int (*setup_new)(gq_Mdia *self, gq_Trak *trak, u32 media_type, u32 time_scale, void *url);
    int (*v72)(void);
    int (*v76)(void);
    int (*calculate_duration)(gq_Mdia *self);
    int (*mdat_arrived)(gq_Mdia *self, gq_Atom *mdat);
    int (*v88)(void);
    gq_Mdhd *media_header;
};

struct gq_Trak : gq_Atom {
    void *moov;
    int (*add_atom)(gq_Trak *self, gq_Atom *atom);
    int (*set_moov)(gq_Trak *self, void *moov);
    int (*set_mdat)(gq_Trak *self, gq_Atom *mdat);
    int (*new_media)(gq_Trak *self, gq_Mdia **out, u32 media_type, u32 time_scale, void *url);
    int (*set_enabled)(gq_Trak *self, u32 enabled);
    int (*get_enabled)(gq_Trak *self, u32 *out);
    int (*calculate_duration)(gq_Trak *self, u32 movie_time_scale);
    int (*get_duration)(gq_Trak *self, u32 *out);
    int (*set_matrix)(gq_Trak *self, u32 *m);
    int (*get_matrix)(gq_Trak *self, u32 *m);
    int (*set_layer)(gq_Trak *self, s16 layer);
    int (*get_layer)(gq_Trak *self, s16 *out);
    int (*set_dimensions)(gq_Trak *self, u32 w, u32 h);
    int (*get_dimensions)(gq_Trak *self, u32 *w, u32 *h);
    int (*set_volume)(gq_Trak *self, s16 v);
    int (*get_volume)(gq_Trak *self, s16 *out);
    int (*mdat_arrived)(gq_Trak *self, gq_Atom *mdat);
    u32 new_track_flags;
    gq_Atom *mdat;
    gq_Tkhd *track_header;
    gq_Mdia *track_media;
    gq_Edts *track_edit_atom;
    gq_Atom *track_references;
    void *atom_list;
};

int mp4_serialize_base_fields(gq_Atom *self, char *buffer) __asm__("FUN_08137300");
int mp4_calc_base_size(gq_Atom *self) __asm__("FUN_08137500");
int mp4_parse_atom(gq_Stream *is, gq_Atom **outAtom) __asm__("FUN_081374e0");
int mp4_list_destroy(void *list) __asm__("FUN_08133840");
int mp4_list_entry(void *list, u32 index, void **out) __asm__("FUN_081338a0");
int mp4_list_count(void *list, u32 *out) __asm__("FUN_08133960");
int mp4_create_media_atom(gq_Mdia **out) __asm__("FUN_08221f40");
int gq_trak_add_atom(gq_Trak *self, gq_Atom *atom) __asm__("FUN_08219ec0");

void gq_trak_destroy(gq_Atom *s) __asm__("FUN_0821a100");
void gq_trak_destroy(gq_Atom *s)
{
    int err;
    gq_Trak *self;
    u32 i;
    err = 0;
    self = (gq_Trak *)s;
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
            gq_Atom *a;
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

int gq_trak_set_mdat(gq_Trak *self, gq_Atom *mdat) __asm__("FUN_0821a1e0");
int gq_trak_set_mdat(gq_Trak *self, gq_Atom *mdat)
{
    self->mdat = mdat;
    return 0;
}

int gq_trak_set_moov(gq_Trak *self, void *moov) __asm__("FUN_0821a200");
int gq_trak_set_moov(gq_Trak *self, void *moov)
{
    self->moov = moov;
    return 0;
}

int gq_trak_new_media(gq_Trak *self, gq_Mdia **outMedia, u32 mediaType, u32 timeScale, void *dataURL) __asm__("FUN_0821a220");
int gq_trak_new_media(gq_Trak *self, gq_Mdia **outMedia, u32 mediaType, u32 timeScale, void *dataURL)
{
    int err;
    gq_Mdia *media;
    gq_Mdia *mdia;
    err = 0;
    err = mp4_create_media_atom(&mdia);
    if (err)
        goto bail;
    media = mdia;
    err = mdia->setup_new(mdia, self, mediaType, timeScale, dataURL);
    if (err)
        goto bail;
    err = gq_trak_add_atom(self, mdia);
    if (err)
        goto bail;
    *outMedia = media;
bail:
    return err;
}

int gq_trak_mdat_arrived(gq_Trak *self, gq_Atom *mdat) __asm__("FUN_0821a2a0");
int gq_trak_mdat_arrived(gq_Trak *self, gq_Atom *mdat)
{
    int err;
    gq_Mdia *mdia;
    mdia = self->track_media;
    err = -8;
    if (mdia == 0)
        goto bail;
    err = mdia->mdat_arrived(mdia, mdat);
bail:
    return err;
}

static inline int gq_adjusted_duration(u32 mediaDuration, u32 mediaTimeScale, u32 movieTimeScale, u32 *outDuration)
{
    int err;
    err = 0;
    if (mediaTimeScale == 0) {
        err = -2;
        goto bail;
    }
    *outDuration = (u32)(((u64)mediaDuration * (u64)movieTimeScale) / (u64)mediaTimeScale);
bail:
    return err;
}

int gq_trak_calculate_duration(gq_Trak *self, u32 movieTimeScale) __asm__("FUN_0821a2c0");
int gq_trak_calculate_duration(gq_Trak *self, u32 movieTimeScale)
{
    int err;
    gq_Tkhd *tkhd;
    gq_Edts *edts;
    gq_Mdia *mdia;
    gq_Mdhd *mhdr;
    u32 mediaDuration;
    u32 mediaTimeScale;
    u32 trackDuration;
    tkhd = self->track_header;
    edts = self->track_edit_atom;
    err = -8;
    if (tkhd == 0)
        goto bail;
    mdia = self->track_media;
    if (mdia == 0)
        goto bail;
    mhdr = mdia->media_header;
    mdia->calculate_duration(mdia);
    mediaDuration = mhdr->duration;
    mediaTimeScale = mhdr->time_scale;
    if (edts)
        err = edts->get_effective_duration(edts, &trackDuration);
    else
        err = gq_adjusted_duration(mediaDuration, mediaTimeScale, movieTimeScale, &trackDuration);
    if (err)
        goto bail;
    tkhd->duration = trackDuration;
bail:
    return err;
}

int gq_trak_get_duration(gq_Trak *self, u32 *outDuration) __asm__("FUN_0821a380");
int gq_trak_get_duration(gq_Trak *self, u32 *outDuration)
{
    int err;
    gq_Tkhd *tkhd;
    tkhd = self->track_header;
    err = 0;
    if (outDuration == 0)
        BAILWITHERROR(-2);
    if (tkhd == 0)
        BAILWITHERROR(-8);
    *outDuration = (u32)tkhd->duration;
bail:
    return err;
}

int gq_trak_set_matrix(gq_Trak *self, u32 *matrix) __asm__("FUN_0821a3e0");
int gq_trak_set_matrix(gq_Trak *self, u32 *matrix)
{
    gq_Tkhd *tkhd;
    int err;
    err = 0;
    tkhd = self->track_header;
    if (tkhd == 0)
        BAILWITHERROR(-8);
    __builtin_memcpy(&tkhd->matrix, matrix, sizeof(gq_Matrix));
bail:
    return err;
}

int gq_trak_get_matrix(gq_Trak *self, u32 *outMatrix) __asm__("FUN_0821a440");
int gq_trak_get_matrix(gq_Trak *self, u32 *outMatrix)
{
    gq_Tkhd *tkhd;
    int err;
    err = 0;
    tkhd = self->track_header;
    if (tkhd == 0)
        BAILWITHERROR(-8);
    __builtin_memcpy(outMatrix, &tkhd->matrix, sizeof(gq_Matrix));
bail:
    return err;
}

int gq_trak_set_layer(gq_Trak *self, s16 layer) __asm__("FUN_0821a4a0");
int gq_trak_set_layer(gq_Trak *self, s16 layer)
{
    gq_Tkhd *tkhd;
    int err;
    err = 0;
    tkhd = self->track_header;
    if (tkhd == 0)
        BAILWITHERROR(-8);
    tkhd->layer = layer;
bail:
    return err;
}

int gq_trak_get_layer(gq_Trak *self, s16 *outLayer) __asm__("FUN_0821a4e0");
int gq_trak_get_layer(gq_Trak *self, s16 *outLayer)
{
    gq_Tkhd *tkhd;
    int err;
    err = 0;
    tkhd = self->track_header;
    if (tkhd == 0)
        BAILWITHERROR(-8);
    *outLayer = (s16)tkhd->layer;
bail:
    return err;
}

int gq_trak_set_dimensions(gq_Trak *self, u32 width, u32 height) __asm__("FUN_0821a520");
int gq_trak_set_dimensions(gq_Trak *self, u32 width, u32 height)
{
    gq_Tkhd *tkhd;
    int err;
    err = 0;
    tkhd = self->track_header;
    if (tkhd == 0)
        BAILWITHERROR(-8);
    tkhd->width = width;
    tkhd->height = height;
bail:
    return err;
}

int gq_trak_get_dimensions(gq_Trak *self, u32 *outWidth, u32 *outHeight) __asm__("FUN_0821a560");
int gq_trak_get_dimensions(gq_Trak *self, u32 *outWidth, u32 *outHeight)
{
    gq_Tkhd *tkhd;
    int err;
    err = 0;
    tkhd = self->track_header;
    if (tkhd == 0)
        BAILWITHERROR(-8);
    *outWidth = tkhd->width;
    *outHeight = tkhd->height;
bail:
    return err;
}

int gq_trak_set_volume(gq_Trak *self, s16 volume) __asm__("FUN_0821a5a0");
int gq_trak_set_volume(gq_Trak *self, s16 volume)
{
    gq_Tkhd *tkhd;
    int err;
    err = 0;
    tkhd = self->track_header;
    if (tkhd == 0)
        BAILWITHERROR(-8);
    tkhd->volume = volume;
bail:
    return err;
}

int gq_trak_get_volume(gq_Trak *self, s16 *outVolume) __asm__("FUN_0821a5e0");
int gq_trak_get_volume(gq_Trak *self, s16 *outVolume)
{
    gq_Tkhd *tkhd;
    int err;
    err = 0;
    tkhd = self->track_header;
    if (tkhd == 0)
        BAILWITHERROR(-8);
    *outVolume = (s16)tkhd->volume;
bail:
    return err;
}

int gq_trak_set_enabled(gq_Trak *self, u32 enabled) __asm__("FUN_0821a620");
int gq_trak_set_enabled(gq_Trak *self, u32 enabled)
{
    gq_Tkhd *tkhd;
    int err;
    err = 0;
    tkhd = self->track_header;
    if (tkhd == 0) {
        err = -8;
        goto bail;
    }
    if (enabled)
        tkhd->flags |= 1;
    else
        tkhd->flags &= ~1;
bail:
    return err;
}

int gq_trak_get_enabled(gq_Trak *self, u32 *outEnabled) __asm__("FUN_0821a680");
int gq_trak_get_enabled(gq_Trak *self, u32 *outEnabled)
{
    gq_Tkhd *tkhd;
    tkhd = self->track_header;
    *outEnabled = tkhd->flags & 1;
    return 0;
}

int gq_trak_serialize(gq_Atom *s, char *buffer) __asm__("FUN_0821a6a0");
int gq_trak_serialize(gq_Atom *s, char *buffer)
{
    int err;
    gq_Trak *self = (gq_Trak *)s;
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
            gq_Atom *a;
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

int gq_trak_calc_size(gq_Atom *s) __asm__("FUN_0821a760");
int gq_trak_calc_size(gq_Atom *s)
{
    int err;
    gq_Trak *self = (gq_Trak *)s;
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
            gq_Atom *a;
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

int gq_trak_read(gq_Atom *s, gq_Atom *proto, gq_Stream *is) __asm__("FUN_0821a820");
int gq_trak_read(gq_Atom *s, gq_Atom *proto, gq_Stream *is)
{
    int err;
    gq_Atom *self = s;
    err = -2;
    if (self == 0)
        goto bail;
    err = self->super->create_from(s, proto, is);
    if (err)
        goto bail;
next:
    if (self->bytes_read < self->size) {
        gq_Atom *atom;
        err = mp4_parse_atom(is, &atom);
        if (err)
            goto bail;
        self->bytes_read += atom->size;
        err = gq_trak_add_atom((gq_Trak *)self, atom);
        if (err)
            goto bail;
        goto next;
    }
    if (self->bytes_read != self->size)
        err = -6;
bail:
    return err;
}
