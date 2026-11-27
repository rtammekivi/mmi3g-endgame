/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
/* asmtree-syms: memcpy=0x0804524c */
typedef unsigned u32;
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
    int (*create_from)(struct Mp4Atom *self, struct Mp4Atom *proto, Mp4Stream *is);
    const char *(*get_name)(struct Mp4Atom *self);
    int (*serialize)(struct Mp4Atom *self, char *buf);
    int (*calc_size)(struct Mp4Atom *self);
    void (*destroy)(struct Mp4Atom *self);
} Mp4Atom;

typedef struct gs_Mp4s {
    u32 type;
    u8 uuid[16];
    u32 size;
    u64 size64;
    u32 bytes_read;
    u32 bytes_written;
    const char *name;
    struct Mp4Atom *super;
    int (*create_from)(struct Mp4Atom *self, struct Mp4Atom *proto, Mp4Stream *is);
    const char *(*get_name)(struct Mp4Atom *self);
    int (*serialize)(struct Mp4Atom *self, char *buf);
    int (*calc_size)(struct Mp4Atom *self);
    void (*destroy)(struct Mp4Atom *self);
    u32 data_ref_index;
    Mp4Atom *esd;
    char reserved[6];
} gs_Mp4s;

void *memcpy(void *d, const void *s, unsigned n);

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

extern const char s_082bc290[] __asm__("s_082bc290");
extern const char s_082bc2a4[] __asm__("s_082bc2a4");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");
int mp4_create_base_atom(Mp4Atom *self) __asm__("FUN_08136540");
int mp4_serialize_base_fields(Mp4Atom *self, char *buffer) __asm__("FUN_08137300");
int mp4_calc_base_size(Mp4Atom *self) __asm__("FUN_08137500");
int mp4_parse_atom(Mp4Stream *is, Mp4Atom **outAtom) __asm__("FUN_081374e0");

void gs_mp4s_destroy(Mp4Atom *s) __asm__("FUN_08222d60");
int gs_mp4s_serialize(Mp4Atom *s, char *buffer) __asm__("FUN_08222de0");
int gs_mp4s_calc_size(Mp4Atom *s) __asm__("FUN_08222ea0");
int gs_mp4s_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_08222f00");

int mp4_create_mpeg_sample_entry(gs_Mp4s **out) __asm__("FUN_08222cc0");
int mp4_create_mpeg_sample_entry(gs_Mp4s **out)
{
    int err;
    gs_Mp4s *self;
    self = (gs_Mp4s *)mp4_calloc(sizeof(gs_Mp4s));
    if (self == 0) {
        err = -3;
        goto bail;
    }
    err = mp4_create_base_atom((Mp4Atom *)self);
    if (err) {
        mp4_free(self);
        goto bail;
    }
    self->type = 0x6d703473;
    self->name = s_082bc290;
    self->create_from = gs_mp4s_read;
    self->destroy = gs_mp4s_destroy;
    self->calc_size = gs_mp4s_calc_size;
    self->serialize = gs_mp4s_serialize;
    *out = self;
bail:
    return err;
}

void gs_mp4s_destroy(Mp4Atom *s)
{
    gs_Mp4s *self;
    self = (gs_Mp4s *)s;
    if (self == 0)
        goto bail;
    if (self->esd) {
        self->esd->destroy(self->esd);
        self->esd = 0;
    }
    if (self->super)
        self->super->destroy(s);
bail:
    return;
}

int gs_mp4s_serialize(Mp4Atom *s, char *buffer)
{
    int err;
    gs_Mp4s *self;
    self = (gs_Mp4s *)s;
    err = mp4_serialize_base_fields(s, buffer);
    if (err)
        goto bail;
    buffer += self->bytes_written;
    PUTBYTES(self->reserved, 6)
    PUT16(data_ref_index)
    if (self->esd) {
        PUT_CHECK(self->esd->size)
        err = self->esd->serialize(self->esd, buffer);
        if (err)
            goto bail;
        u32 w = self->esd->bytes_written;
        self->bytes_written += w;
    }
bail:
    return err;
}

int gs_mp4s_calc_size(Mp4Atom *s)
{
    int err;
    gs_Mp4s *self;
    self = (gs_Mp4s *)s;
    err = mp4_calc_base_size(s);
    if (err)
        goto bail;
    self->size += 8;
    if (self->esd) {
        err = self->esd->calc_size(self->esd);
        if (err)
            goto bail;
        self->size += self->esd->size;
    }
bail:
    return err;
}

int gs_mp4s_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is)
{
    int err;
    gs_Mp4s *self = (gs_Mp4s *)s;
    if (self == 0) {
        err = -2;
        goto bail;
    }
    err = self->super->create_from(s, proto, is);
    if (err)
        goto bail;
    err = is->read_data(is, 6, self->reserved, s_082bc2a4);
    if (err)
        goto bail;
    self->bytes_read += 6;
    GET16(data_ref_index);
    err = mp4_parse_atom(is, &self->esd);
    if (err)
        goto bail;
    self->bytes_read += self->esd->size;
bail:
    return err;
}
