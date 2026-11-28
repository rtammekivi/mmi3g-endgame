/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
/* asmtree-syms: memcpy=0x0804524c s_082bc224=0x082bc224 s_082bc234=0x082bc234 */
typedef unsigned u32;
typedef unsigned char u8;
typedef unsigned long long u64;

struct Mp4Stream {
    u32 available;
    u32 available_hi;
    u32 indent;
    char pad[24];
    int (*read_data)(Mp4Stream *is, u32 n, char *buf, const char *msg);
    u32 x40;
    u8 *ptr;
};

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

struct Mp4MvhdAtom {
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

extern "C" void *memcpy(void *d, const void *s, unsigned n);

extern const char s_082bc224[] __asm__("s_082bc224");
extern const char s_082bc234[] __asm__("s_082bc234");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
int mp4_create_full_atom(Mp4Atom *a) __asm__("FUN_081365c0");
int mp4_serialize_full_fields(Mp4Atom *self, char *buffer) __asm__("FUN_081373a0");
int mp4_calc_full_size(Mp4Atom *self) __asm__("FUN_08137520");

void gr_mvhd_destroy(Mp4Atom *s) __asm__("FUN_0821e780");
int gr_mvhd_serialize(Mp4Atom *s, char *buffer) __asm__("FUN_0821e7c0");
int gr_mvhd_calc_size(Mp4Atom *s) __asm__("FUN_0821eea0");
int gr_mvhd_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_0821ef00");


#define PUT_CHECK(n) \
    if (self->bytes_written + n > self->size) { \
        err = -4; \
        goto bail; \
    }

#define PUT16(m) \
    PUT_CHECK(2) \
    *buffer++ = (self->m >> 8) & 0xff; \
    *buffer++ = self->m & 0xff; \
    self->bytes_written += 2;

#define PUT32(m) \
    PUT_CHECK(4) \
    *buffer++ = (self->m >> 24) & 0xff; \
    *buffer++ = (self->m >> 16) & 0xff; \
    *buffer++ = (self->m >> 8) & 0xff; \
    *buffer++ = self->m & 0xff; \
    self->bytes_written += 4;

#define PUT64(m) \
    PUT_CHECK(8) \
    *buffer++ = (self->m >> 56) & 0xff; \
    *buffer++ = (self->m >> 48) & 0xff; \
    *buffer++ = (self->m >> 40) & 0xff; \
    *buffer++ = (self->m >> 32) & 0xff; \
    *buffer++ = (self->m >> 24) & 0xff; \
    *buffer++ = (self->m >> 16) & 0xff; \
    *buffer++ = (self->m >> 8) & 0xff; \
    *buffer++ = self->m & 0xff; \
    self->bytes_written += 8;

#define PUTBYTES(src, n) \
    PUT_CHECK(n) \
    memcpy(buffer, src, n); \
    buffer += n; \
    self->bytes_written += n;

#define GET16(m) \
    { \
        u8 *d_ = (u8 *)&self->m; \
        d_[0] = is->ptr[1]; \
        d_[1] = is->ptr[0]; \
    } \
    is->ptr += 2; \
    is->available -= 2; \
    self->bytes_read += 2

#define GET32_V(x) \
    { \
        u8 *d_ = (u8 *)&(x); \
        d_[0] = is->ptr[3]; \
        d_[1] = is->ptr[2]; \
        d_[2] = is->ptr[1]; \
        d_[3] = is->ptr[0]; \
    } \
    is->ptr += 4; \
    is->available -= 4; \
    self->bytes_read += 4

#define GET32(m) GET32_V(self->m)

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
int gr_mvhd_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is)
{
    int err;
    Mp4MvhdAtom *self = (Mp4MvhdAtom *)s;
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
        GET32(time_scale);
        GET64(duration);
    } else {
        u32 val;
        GET32_V(val);
        self->creation_time = (u64)val;
        GET32_V(val);
        self->modification_time = val;
        GET32(time_scale);
        GET32_V(val);
        self->duration = val;
    }
    GET32(qt_preferred_rate);
    GET16(qt_preferred_volume);
    err = is->read_data(is, 10, self->qt_reserved, s_082bc234);
    if (err)
        goto bail;
    self->bytes_read += 10;
    GET32(qt_matrix_a);
    GET32(qt_matrix_b);
    GET32(qt_matrix_u);
    GET32(qt_matrix_c);
    GET32(qt_matrix_d);
    GET32(qt_matrix_v);
    GET32(qt_matrix_x);
    GET32(qt_matrix_y);
    GET32(qt_matrix_w);
    GET32(qt_preview_time);
    GET32(qt_preview_duration);
    GET32(qt_poster_time);
    GET32(qt_selection_time);
    GET32(qt_selection_duration);
    GET32(qt_current_time);
    GET32(next_track_id);
bail:
    return err;
}
