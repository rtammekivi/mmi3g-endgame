/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
/* asmtree-syms: memcpy=0x0804524c s_082bc240=0x082bc240 */
typedef unsigned u32;
typedef short s16;
typedef unsigned char u8;
typedef unsigned long long u64;

struct Mp4Stream;

struct Mp4Atom {
    u32 type;
    u8 uuid[16];
    u32 size;
    u64 size64;
    u32 bytes_read;
    u32 bytes_written;
    const char *name;
    Mp4Atom *super;
    int (*create_from)(Mp4Atom *self, Mp4Atom *proto, Mp4Stream *is);
    const char *(*get_name)(Mp4Atom *self);
    int (*serialize)(Mp4Atom *self, char *buf);
    int (*calc_size)(Mp4Atom *self);
    void (*destroy)(Mp4Atom *self);
};

struct Mp4MvhdAtom : Mp4Atom {
    u32 version;
    u32 flags;
    u64 creation_time;
    u64 modification_time;
    u32 time_scale;
    u64 duration;
    u32 qt_preferred_rate;
    u32 qt_preferred_volume;
    char qt_reserved[10];
    u32 qt_matrix_a;
    u32 qt_matrix_b;
    u32 qt_matrix_u;
    u32 qt_matrix_c;
    u32 qt_matrix_d;
    u32 qt_matrix_v;
    u32 qt_matrix_x;
    u32 qt_matrix_y;
    u32 qt_matrix_w;
    u32 qt_preview_time;
    u32 qt_preview_duration;
    u32 qt_poster_time;
    u32 qt_selection_time;
    u32 qt_selection_duration;
    u32 qt_current_time;
    u32 next_track_id;
};

struct Mp4TkhdAtom : Mp4Atom {
    u32 version;
    u32 flags;
    u64 creation_time;
    u64 modification_time;
    u32 track_id;
    char pad96[28];
    u32 qt_volume;
    char pad128[40];
    u32 qt_track_width;
    u32 qt_track_height;
};

struct Mp4TrakAtom : Mp4Atom {
    void *moov;
    int (*add_atom)(Mp4TrakAtom *self, Mp4Atom *atom);
    char pad76[20];
    int (*calculate_duration)(Mp4TrakAtom *self, u32 movie_time_scale);
    int (*get_duration)(Mp4TrakAtom *self, u32 *out);
    char pad104[32];
    int (*mdat_moved)(Mp4TrakAtom *self, u32 offset);
    u32 new_track_flags;
    u32 x144;
    Mp4TkhdAtom *tkhd;
};

struct Mp4MoovAtom : Mp4Atom {
    int (*setup_tracks)(Mp4MoovAtom *self, void *moov);
    u32 (*get_track_count)(Mp4MoovAtom *self);
    int (*get_ind_track)(Mp4MoovAtom *self, u32 n, Mp4Atom **out);
    int (*add_atom)(Mp4MoovAtom *self, Mp4Atom *atom);
    int (*get_next_track_id)(Mp4MoovAtom *self, u32 *out);
    int (*add_track)(Mp4MoovAtom *self, Mp4Atom *track);
    int (*new_track)(Mp4MoovAtom *self, u32 flags, Mp4Atom **out);
    int (*new_track_with_id)(Mp4MoovAtom *self, u32 flags, u32 id, Mp4Atom **out);
    int (*calculate_duration)(Mp4MoovAtom *self);
    int (*set_time_scale)(Mp4MoovAtom *self, u32 ts);
    int (*get_time_scale)(Mp4MoovAtom *self, u32 *out);
    int (*set_matrix)(Mp4MoovAtom *self, u32 *matrix);
    int (*get_matrix)(Mp4MoovAtom *self, u32 *matrix);
    int (*set_preferred_rate)(Mp4MoovAtom *self, u32 rate);
    int (*get_preferred_rate)(Mp4MoovAtom *self, u32 *out);
    int (*set_preferred_volume)(Mp4MoovAtom *self, s16 volume);
    int (*get_preferred_volume)(Mp4MoovAtom *self, s16 *out);
    int (*mdat_moved)(Mp4MoovAtom *self, u32 offset);
    Mp4Atom *mvhd;
    Mp4Atom *iods;
    Mp4Atom *a148;
    Mp4Atom *a152;
    Mp4Atom *a156;
    void *moov;
    void *atom_list;
    void *track_list;
};

extern "C" void *memcpy(void *d, const void *s, unsigned n);

extern const char s_082bc240[] __asm__("s_082bc240");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");
int mp4_create_base_atom(Mp4Atom *a) __asm__("FUN_08136540");
int mp4_serialize_base_fields(Mp4Atom *self, char *buffer) __asm__("FUN_08137300");
int mp4_calc_base_size(Mp4Atom *self) __asm__("FUN_08137500");
int mp4_parse_atom(Mp4Stream *is, Mp4Atom **outAtom) __asm__("FUN_081374e0");
int mp4_list_add(void *item, void *list) __asm__("FUN_08133780");
int mp4_list_destroy(void *list) __asm__("FUN_08133840");
int mp4_list_entry(void *list, u32 index, void **out) __asm__("FUN_081338a0");
int mp4_list_create(void **out) __asm__("FUN_08133900");
int mp4_list_count(void *list, u32 *out) __asm__("FUN_08133960");
int mp4_create_trak(Mp4TrakAtom **out) __asm__("FUN_08219fc0");
int mp4_create_tkhd(Mp4TkhdAtom **out) __asm__("FUN_08219020");
int mp4_get_current_time(u64 *out) __asm__("FUN_081303e0");

int gr_moov_add_atom(Mp4MoovAtom *self, Mp4Atom *atom) __asm__("FUN_0821f660");
void gr_moov_destroy(Mp4Atom *s) __asm__("FUN_0821f8a0");
int gr_moov_get_next_track_id(Mp4MoovAtom *self, u32 *out) __asm__("FUN_0821fa00");
int gr_moov_new_track_with_id(Mp4MoovAtom *self, u32 flags, u32 id, Mp4Atom **out) __asm__("FUN_0821fa40");
int gr_moov_new_track(Mp4MoovAtom *self, u32 flags, Mp4Atom **out) __asm__("FUN_0821fb60");
int gr_moov_set_time_scale(Mp4MoovAtom *self, u32 ts) __asm__("FUN_0821fba0");
int gr_moov_get_time_scale(Mp4MoovAtom *self, u32 *out) __asm__("FUN_0821fbe0");
int gr_moov_set_matrix(Mp4MoovAtom *self, u32 *matrix) __asm__("FUN_0821fc20");
int gr_moov_get_matrix(Mp4MoovAtom *self, u32 *matrix) __asm__("FUN_0821fc80");
int gr_moov_set_preferred_rate(Mp4MoovAtom *self, u32 rate) __asm__("FUN_0821fce0");
int gr_moov_get_preferred_rate(Mp4MoovAtom *self, u32 *out) __asm__("FUN_0821fd20");
int gr_moov_set_preferred_volume(Mp4MoovAtom *self, s16 volume) __asm__("FUN_0821fd80");
int gr_moov_get_preferred_volume(Mp4MoovAtom *self, s16 *out) __asm__("FUN_0821fdc0");
int gr_moov_add_track(Mp4MoovAtom *self, Mp4Atom *track) __asm__("FUN_0821fe20");
u32 gr_moov_get_track_count(Mp4MoovAtom *self) __asm__("FUN_0821fe40");
int gr_moov_setup_tracks(Mp4MoovAtom *self, void *moov) __asm__("FUN_0821fe80");
int gr_moov_get_ind_track(Mp4MoovAtom *self, u32 n, Mp4Atom **out) __asm__("FUN_0821ff00");
int gr_moov_calculate_duration(Mp4MoovAtom *self) __asm__("FUN_0821ff80");
int gr_moov_mdat_moved(Mp4MoovAtom *self, u32 offset) __asm__("FUN_08220060");
int gr_moov_serialize(Mp4Atom *s, char *buffer) __asm__("FUN_08220100");
int gr_moov_calc_size(Mp4Atom *s) __asm__("FUN_082201c0");
int gr_moov_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_08220280");
int gr_moov_is_track_id_available(Mp4MoovAtom *self, u32 id, int *out) __asm__("FUN_08220300");
#define TRACK_COUNT(self) ({ u32 c_ = 0; u32 r_; if (mp4_list_count((self)->track_list, &c_)) r_ = 0; else r_ = c_; r_; })

int gr_moov_setup_tracks(Mp4MoovAtom *self, void *moov)
{
    u32 i;
    int err;
    u32 count;
    err = 0;
    self->moov = moov;
    count = TRACK_COUNT(self);
    for (i = 0; i < count; i++) {
        Mp4TrakAtom *trak;
        err = mp4_list_entry(self->track_list, i, (void **)&trak);
        if (err)
            goto bail;
        trak->moov = self->moov;
    }
bail:
    return err;
}

int gr_moov_get_ind_track(Mp4MoovAtom *self, u32 n, Mp4Atom **out)
{
    int err;
    err = 0;
    if (n == 0 || out == 0 || n > TRACK_COUNT(self)) {
        err = -2;
        goto bail;
    }
    err = mp4_list_entry(self->track_list, n - 1, (void **)out);
bail:
    return err;
}

int gr_moov_calculate_duration(Mp4MoovAtom *self)
{
    u32 i;
    u32 count;
    u32 max_duration;
    int err;
    Mp4MvhdAtom *mvhd;
    u32 time_scale;
    err = 0;
    max_duration = 0;
    mvhd = (Mp4MvhdAtom *)self->mvhd;
    if (mvhd == 0) {
        err = -8;
        goto bail;
    }
    time_scale = mvhd->time_scale;
    count = TRACK_COUNT(self);
    for (i = 0; i < count; i++) {
        Mp4TrakAtom *trak;
        u32 duration;
        err = mp4_list_entry(self->track_list, i, (void **)&trak);
        if (err)
            goto bail;
        if (trak == 0) {
            err = -8;
            goto bail;
        }
        err = trak->calculate_duration(trak, time_scale);
        if (err)
            goto bail;
        err = trak->get_duration(trak, &duration);
        if (err)
            goto bail;
        if (duration > max_duration)
            max_duration = duration;
    }
    mvhd->duration = max_duration;
bail:
    return err;
}

int gr_moov_mdat_moved(Mp4MoovAtom *self, u32 offset)
{
    u32 i;
    u32 count;
    int err;
    err = 0;
    count = TRACK_COUNT(self);
    for (i = 0; i < count; i++) {
        Mp4TrakAtom *trak;
        err = mp4_list_entry(self->track_list, i, (void **)&trak);
        if (err)
            goto bail;
        if (trak == 0) {
            err = -8;
            goto bail;
        }
        err = trak->mdat_moved(trak, offset);
        if (err)
            goto bail;
    }
bail:
    return err;
}

int gr_moov_serialize(Mp4Atom *s, char *buffer)
{
    int err;
    Mp4MoovAtom *self = (Mp4MoovAtom *)s;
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

int gr_moov_calc_size(Mp4Atom *s)
{
    int err;
    Mp4MoovAtom *self = (Mp4MoovAtom *)s;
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

int gr_moov_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is)
{
    int err;
    Mp4Atom *self = s;
    err = -2;
    if (self == 0)
        goto bail;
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
        err = gr_moov_add_atom((Mp4MoovAtom *)self, atom);
        if (err)
            goto bail;
        goto next;
    }
    if (self->bytes_read != self->size)
        err = -6;
bail:
    return err;
}

int gr_moov_is_track_id_available(Mp4MoovAtom *self, u32 id, int *out)
{
    int err;
    Mp4MvhdAtom *mvhd;
    err = 0;
    if (out == 0 || id == 0) {
        err = -2;
        goto bail;
    }
    mvhd = (Mp4MvhdAtom *)self->mvhd;
    *out = 0;
    if (mvhd == 0) {
        err = -8;
        goto bail;
    }
    if (id >= mvhd->next_track_id) {
        mvhd->next_track_id = id + 1;
    } else {
        u32 i;
        u32 count = 0;
        err = mp4_list_count(self->track_list, &count);
        if (err)
            goto bail;
        for (i = 0; i < count; i++) {
            Mp4TrakAtom *trak;
            Mp4TkhdAtom *tkhd;
            err = mp4_list_entry(self->track_list, i, (void **)&trak);
            if (err)
                goto bail;
            if (trak == 0) {
                err = -8;
                goto bail;
            }
            tkhd = trak->tkhd;
            if (tkhd == 0) {
                err = -8;
                goto bail;
            }
            if (tkhd->track_id == id)
                goto bail;
        }
    }
    *out = 1;
bail:
    return err;
}
