/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
typedef unsigned u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned long long u64;

typedef struct Mp4Stream {
    u32 available;
    u32 available_hi;
    u32 indent;
    char pad[24];
    int (*read_data)(struct Mp4Stream *is, u32 n, char *buf, const char *msg);
    char *base;
    u8 *ptr;
} Mp4Stream;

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

typedef struct Mp4Tkhd {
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
    u32 version;
    u32 flags;
    u64 creation_time;
    u64 modification_time;
    u32 track_id;
    u32 qt_reserved1;
    u64 duration;
    char qt_reserved2[8];
    u32 qt_layer;
    u32 qt_alternate_group;
    u32 qt_volume;
    u32 qt_reserved3;
    u32 qt_matrix_a;
    u32 qt_matrix_b;
    u32 qt_matrix_u;
    u32 qt_matrix_c;
    u32 qt_matrix_d;
    u32 qt_matrix_v;
    u32 qt_matrix_x;
    u32 qt_matrix_y;
    u32 qt_matrix_w;
    u32 qt_track_width;
    u32 qt_track_height;
} Mp4Tkhd;

extern const char s_082bc114[] __asm__("s_082bc114");

#define GET32_V(v) \
    { \
        u8 *d_ = (u8 *)&v; \
        d_[0] = is->ptr[3]; \
        d_[1] = is->ptr[2]; \
        d_[2] = is->ptr[1]; \
        d_[3] = is->ptr[0]; \
    } \
    is->ptr += 4; \
    is->available -= 4; \
    self->bytes_read += 4

#define GET16(m) \
    { \
        u8 *d_ = (u8 *)&self->m; \
        d_[0] = is->ptr[1]; \
        d_[1] = is->ptr[0]; \
    } \
    is->ptr += 2; \
    is->available -= 2; \
    self->bytes_read += 2

#define GET32(m) \
    { \
        u8 *d_ = (u8 *)&self->m; \
        d_[0] = is->ptr[3]; \
        d_[1] = is->ptr[2]; \
        d_[2] = is->ptr[1]; \
        d_[3] = is->ptr[0]; \
    } \
    is->ptr += 4; \
    is->available -= 4; \
    self->bytes_read += 4

#define GET64(m) \
    { \
        u8 *d_ = (u8 *)&self->m; \
        d_[0] = is->ptr[7]; \
        d_[1] = is->ptr[6]; \
        d_[2] = is->ptr[5]; \
        d_[3] = is->ptr[4]; \
        d_[4] = is->ptr[3]; \
        d_[5] = is->ptr[2]; \
        d_[6] = is->ptr[1]; \
        d_[7] = is->ptr[0]; \
    } \
    is->ptr += 8; \
    is->available -= 8; \
    self->bytes_read += 8

int mp4_tkhd_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_082197c0");
int mp4_tkhd_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is)
{
    int err;
    Mp4Tkhd *self = (Mp4Tkhd *)s;
    if (self == 0) {
        err = -2;
        goto bail;
    }
    err = self->super->create_from(s, proto, is);
    if (err)
        goto bail;
    if (self->version == 1) {
        GET64(creation_time);
        GET64(modification_time);
        GET32(track_id);
        GET32(qt_reserved1);
        GET64(duration);
    } else {
        u32 val;
        GET32_V(val);
        self->creation_time = val;
        GET32_V(val);
        self->modification_time = val;
        GET32(track_id);
        GET32(qt_reserved1);
        GET32_V(val);
        self->duration = val;
    }
    err = is->read_data(is, 8, self->qt_reserved2, s_082bc114);
    if (err)
        goto bail;
    self->bytes_read += 8;
    GET16(qt_layer);
    GET16(qt_alternate_group);
    GET16(qt_volume);
    GET16(qt_reserved3);
    GET32(qt_matrix_a);
    GET32(qt_matrix_b);
    GET32(qt_matrix_u);
    GET32(qt_matrix_c);
    GET32(qt_matrix_d);
    GET32(qt_matrix_v);
    GET32(qt_matrix_x);
    GET32(qt_matrix_y);
    GET32(qt_matrix_w);
    GET32(qt_track_width);
    GET32(qt_track_height);
bail:
    return err;
}
