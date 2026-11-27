/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls */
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

void *memcpy(void *d, const void *s, unsigned n);
int mp4_serialize_full_fields(Mp4Atom *self, char *buffer) __asm__("FUN_081373a0");
int mp4_calc_full_size(Mp4Atom *self) __asm__("FUN_08137520");

#define PUT_CHECK(n) \
    if (self->bytes_written + (n) > self->size) { \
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

extern const char s_082bc104[] __asm__("s_082bc104");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
int mp4_create_full_atom(Mp4Atom *self) __asm__("FUN_081365c0");

void mp4_tkhd_destroy(Mp4Atom *s) __asm__("FUN_082190c0");
int mp4_tkhd_serialize(Mp4Atom *s, char *buffer) __asm__("FUN_08219100");
int mp4_tkhd_calc_size(Mp4Atom *s) __asm__("FUN_08219780");
int mp4_tkhd_read(Mp4Atom *s, Mp4Atom *proto, struct Mp4Stream *is) __asm__("FUN_082197c0");

int mp4_create_tkhd_atom(Mp4Tkhd **out) __asm__("FUN_08219020");
int mp4_create_tkhd_atom(Mp4Tkhd **out)
{
    int err;
    Mp4Tkhd *self;
    self = (Mp4Tkhd *)mp4_calloc(sizeof(Mp4Tkhd));
    if (self == 0) {
        err = -3;
        goto bail;
    }
    err = mp4_create_full_atom((Mp4Atom *)self);
    if (err)
        goto bail;
    self->type = 0x746b6864;
    self->name = s_082bc104;
    self->flags = 1;
    self->create_from = mp4_tkhd_read;
    self->destroy = mp4_tkhd_destroy;
    self->calc_size = mp4_tkhd_calc_size;
    self->serialize = mp4_tkhd_serialize;
    self->qt_matrix_a = 1 << 16;
    self->qt_matrix_d = 1 << 16;
    self->qt_matrix_w = 1 << 30;
    *out = self;
bail:
    return err;
}

void mp4_tkhd_destroy(Mp4Atom *s)
{
    if (s == 0)
        goto bail;
    if (s->super)
        s->super->destroy(s);
bail:
    return;
}

int mp4_tkhd_serialize(Mp4Atom *s, char *buffer)
{
    int err;
    Mp4Tkhd *self;
    self = (Mp4Tkhd *)s;
    err = mp4_serialize_full_fields(s, buffer);
    if (err)
        goto bail;
    buffer += self->bytes_written;
    if (self->version == 1) {
        PUT64(creation_time)
        PUT64(modification_time)
        PUT32(track_id)
        PUT32(qt_reserved1)
        PUT64(duration)
    } else {
        PUT32(creation_time)
        PUT32(modification_time)
        PUT32(track_id)
        PUT32(qt_reserved1)
        PUT32(duration)
    }
    PUTBYTES(self->qt_reserved2, 8)
    PUT16(qt_layer)
    PUT16(qt_alternate_group)
    PUT16(qt_volume)
    PUT16(qt_reserved3)
    PUT32(qt_matrix_a)
    PUT32(qt_matrix_b)
    PUT32(qt_matrix_u)
    PUT32(qt_matrix_c)
    PUT32(qt_matrix_d)
    PUT32(qt_matrix_v)
    PUT32(qt_matrix_x)
    PUT32(qt_matrix_y)
    PUT32(qt_matrix_w)
    PUT32(qt_track_width)
    PUT32(qt_track_height)
bail:
    return err;
}

int mp4_tkhd_calc_size(Mp4Atom *s)
{
    int err;
    Mp4Tkhd *self;
    self = (Mp4Tkhd *)s;
    err = mp4_calc_full_size(s);
    if (err)
        goto bail;
    self->size += 8 + 4 * 2 + 11 * 4;
    self->size += self->version == 1 ? 3 * 8 + 2 * 4 : 5 * 4;
bail:
    return err;
}
