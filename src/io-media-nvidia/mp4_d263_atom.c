/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
typedef unsigned u32;
typedef unsigned char u8;
typedef unsigned long long u64;

typedef struct gs_Stream {
    u32 available;
    u32 available_hi;
    u32 indent;
    char pad[24];
    int (*read_data)(struct gs_Stream *is, u32 n, char *buf, const char *msg);
    char *base;
    u8 *ptr;
} gs_Stream;

typedef struct gs_Atom {
    u32 type;
    u8 uuid[16];
    u32 size;
    u64 size64;
    u32 bytes_read;
    u32 bytes_written;
    const char *name;
    struct gs_Atom *super;
    int (*create_from)(struct gs_Atom *self, struct gs_Atom *proto, gs_Stream *is);
    const char *(*get_name)(struct gs_Atom *self);
    int (*serialize)(struct gs_Atom *self, char *buf);
    int (*calc_size)(struct gs_Atom *self);
    void (*destroy)(struct gs_Atom *self);
} gs_Atom;

typedef struct gs_D263 {
    u32 type;
    u8 uuid[16];
    u32 size;
    u64 size64;
    u32 bytes_read;
    u32 bytes_written;
    const char *name;
    struct gs_Atom *super;
    int (*create_from)(struct gs_Atom *self, struct gs_Atom *proto, gs_Stream *is);
    const char *(*get_name)(struct gs_Atom *self);
    int (*serialize)(struct gs_Atom *self, char *buf);
    int (*calc_size)(struct gs_Atom *self);
    void (*destroy)(struct gs_Atom *self);
    u32 vendor;
    u8 decoder_version;
    u8 h263_level;
    u8 h263_profile;
    gs_Atom *bitrate;
} gs_D263;

#define PUT_CHECK(n) \
    if (self->bytes_written + (n) > self->size) { \
        err = -4; \
        goto bail; \
    }

#define PUT8(m) \
    PUT_CHECK(1) \
    *(u8 *)buffer = (u8)self->m; \
    buffer += 1; \
    self->bytes_written += 1;

#define PUT32(m) \
    PUT_CHECK(4) \
    *buffer++ = (self->m >> 24) & 0xff; \
    *buffer++ = (self->m >> 16) & 0xff; \
    *buffer++ = (self->m >> 8) & 0xff; \
    *buffer++ = self->m & 0xff; \
    self->bytes_written += 4;

#define GET8(m) \
    *(u8 *)&self->m = *is->ptr; \
    is->ptr++; \
    is->available--; \
    self->bytes_read++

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
    err = 0; \
    self->bytes_read += 4

extern const char s_082bc2ec[] __asm__("s_082bc2ec");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");
int mp4_create_base_atom(gs_Atom *self) __asm__("FUN_08136540");
int mp4_serialize_base_fields(gs_Atom *self, char *buffer) __asm__("FUN_08137300");
int mp4_calc_base_size(gs_Atom *self) __asm__("FUN_08137500");
int mp4_parse_atom(gs_Stream *is, gs_Atom **outAtom) __asm__("FUN_081374e0");

void gs_d263_destroy(gs_Atom *s) __asm__("FUN_082249a0");
int gs_d263_serialize(gs_Atom *s, char *buffer) __asm__("FUN_082249e0");
int gs_d263_calc_size(gs_Atom *s) __asm__("FUN_08224ae0");
int gs_d263_read(gs_Atom *s, gs_Atom *proto, gs_Stream *is) __asm__("FUN_08224b40");

int mp4_create_d263_atom(gs_D263 **out) __asm__("FUN_08224900");
int mp4_create_d263_atom(gs_D263 **out)
{
    int err;
    gs_D263 *self;
    self = (gs_D263 *)mp4_calloc(sizeof(gs_D263));
    if (self == 0) {
        err = -3;
        goto bail;
    }
    err = mp4_create_base_atom((gs_Atom *)self);
    if (err) {
        mp4_free(self);
        goto bail;
    }
    self->type = 0x64323633;
    self->name = s_082bc2ec;
    self->destroy = gs_d263_destroy;
    self->create_from = gs_d263_read;
    self->calc_size = gs_d263_calc_size;
    self->serialize = gs_d263_serialize;
    *out = self;
bail:
    return err;
}

void gs_d263_destroy(gs_Atom *s)
{
    if (s->super)
        s->super->destroy(s);
}

int gs_d263_serialize(gs_Atom *s, char *buffer)
{
    int err;
    gs_D263 *self;
    self = (gs_D263 *)s;
    err = mp4_serialize_base_fields(s, buffer);
    if (err)
        goto bail;
    PUT32(vendor)
    PUT8(decoder_version)
    PUT8(h263_level)
    PUT8(h263_profile)
    if (self->bitrate) {
        PUT_CHECK(self->bitrate->size)
        err = self->bitrate->serialize(self->bitrate, buffer);
        if (err)
            goto bail;
        {
            u32 w = self->bitrate->bytes_written;
            self->bytes_written += w;
        }
    }
bail:
    return err;
}

int gs_d263_calc_size(gs_Atom *s)
{
    int err;
    gs_D263 *self;
    self = (gs_D263 *)s;
    err = mp4_calc_base_size(s);
    if (err)
        goto bail;
    self->size += 7;
    if (self->bitrate) {
        err = self->bitrate->calc_size(self->bitrate);
        if (err)
            goto bail;
        self->size += self->bitrate->size;
    }
bail:
    return err;
}

int gs_d263_read(gs_Atom *s, gs_Atom *proto, gs_Stream *is)
{
    int err;
    gs_D263 *self = (gs_D263 *)s;
    if (self == 0) {
        err = -2;
        goto bail;
    }
    err = self->super->create_from(s, proto, is);
    GET32(vendor);
    GET8(decoder_version);
    GET8(h263_level);
    GET8(h263_profile);
    if (self->size > 15) {
        err = mp4_parse_atom(is, &self->bitrate);
        if (err)
            goto bail;
        self->bytes_read += self->bitrate->size;
    }
bail:
    return err;
}
