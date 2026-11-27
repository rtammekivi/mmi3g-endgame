/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
/* asmtree-syms: s_082bc25c=0x082bc25c */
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

struct Mp4MdhdAtom : Mp4Atom {
    u32 version;
    u32 flags;
    u64 creation_time;
    u64 modification_time;
    u32 time_scale;
    u64 duration;
    u32 packed_language;
    u32 qt_quality;
};

extern const char s_082bc25c[] __asm__("s_082bc25c");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
int mp4_create_full_atom(Mp4Atom *a) __asm__("FUN_081365c0");
int mp4_serialize_full_fields(Mp4Atom *self, char *buffer) __asm__("FUN_081373a0");
int mp4_calc_full_size(Mp4Atom *self) __asm__("FUN_08137520");

void gr_mdhd_destroy(Mp4Atom *s) __asm__("FUN_082211c0");
int gr_mdhd_serialize(Mp4Atom *s, char *buffer) __asm__("FUN_08221200");
int gr_mdhd_calc_size(Mp4Atom *s) __asm__("FUN_08221560");
int gr_mdhd_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_082215a0");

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
int gr_mdhd_serialize(Mp4Atom *s, char *buffer)
{
    int err;
    Mp4MdhdAtom *self = (Mp4MdhdAtom *)s;
    err = mp4_serialize_full_fields(s, buffer);
    if (err)
        goto bail;
    buffer += self->bytes_written;
    if (self->version == 1) {
        PUT64(creation_time)
        PUT64(modification_time)
        PUT32(time_scale)
        PUT64(duration)
    } else {
        PUT32(creation_time)
        PUT32(modification_time)
        PUT32(time_scale)
        PUT32(duration)
    }
    PUT16(packed_language)
    PUT16(qt_quality)
bail:
    return err;
}

int gr_mdhd_calc_size(Mp4Atom *s)
{
    int err;
    Mp4MdhdAtom *self = (Mp4MdhdAtom *)s;
    err = mp4_calc_full_size(s);
    if (err)
        goto bail;
    self->size += 4;
    self->size += self->version == 1 ? 28 : 16;
bail:
    return err;
}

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

int gr_mdhd_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is)
{
    int err;
    Mp4MdhdAtom *self = (Mp4MdhdAtom *)s;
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
        self->creation_time = val;
        GET32_V(val);
        self->modification_time = val;
        GET32(time_scale);
        GET32_V(val);
        self->duration = val;
    }
    GET16(packed_language);
    GET16(qt_quality);
bail:
    return err;
}
