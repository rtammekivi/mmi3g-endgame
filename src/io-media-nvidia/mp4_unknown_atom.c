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

typedef struct Mp4Unknown {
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
    char *data;
    u32 data_size;
} Mp4Unknown;

void *memcpy(void *d, const void *s, unsigned n);
int mp4_serialize_base_fields(Mp4Atom *self, char *buffer) __asm__("FUN_08137300");
int mp4_calc_base_size(Mp4Atom *self) __asm__("FUN_08137500");

#define PUT_CHECK(n) \
    if (self->bytes_written + (n) > self->size) { \
        err = -4; \
        goto bail; \
    }

#define PUTBYTES(src, n) \
    PUT_CHECK(n) \
    memcpy(buffer, src, n); \
    buffer += n; \
    self->bytes_written += n;

extern const char s_082bc0b8[] __asm__("s_082bc0b8");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");
int mp4_create_base_atom(Mp4Atom *self) __asm__("FUN_08136540");

void mp4_unknown_destroy(Mp4Atom *s) __asm__("FUN_08218620");
int mp4_unknown_serialize(Mp4Atom *s, char *buffer) __asm__("FUN_082186a0");
int mp4_unknown_calc_size(Mp4Atom *s) __asm__("FUN_08218700");
int mp4_unknown_read(Mp4Atom *s, Mp4Atom *proto, struct Mp4Stream *is) __asm__("FUN_08218740");

int mp4_create_unknown_atom(Mp4Unknown **out) __asm__("FUN_08218580");
int mp4_create_unknown_atom(Mp4Unknown **out)
{
    int err;
    Mp4Unknown *self;
    self = (Mp4Unknown *)mp4_calloc(sizeof(Mp4Unknown));
    if (self == 0) {
        err = -3;
        goto bail;
    }
    err = mp4_create_base_atom((Mp4Atom *)self);
    if (err) {
        mp4_free(self);
        goto bail;
    }
    self->name = s_082bc0b8;
    self->destroy = mp4_unknown_destroy;
    self->create_from = mp4_unknown_read;
    self->data = 0;
    self->calc_size = mp4_unknown_calc_size;
    self->serialize = mp4_unknown_serialize;
    *out = self;
bail:
    return err;
}

void mp4_unknown_destroy(Mp4Atom *s)
{
    Mp4Unknown *self;
    self = (Mp4Unknown *)s;
    if (self->data) {
        mp4_free(self->data);
        self->data = 0;
    }
    if (self->super)
        self->super->destroy(s);
}

int mp4_unknown_serialize(Mp4Atom *s, char *buffer)
{
    int err;
    Mp4Unknown *self;
    self = (Mp4Unknown *)s;
    err = mp4_serialize_base_fields(s, buffer);
    if (err)
        goto bail;
    buffer += self->bytes_written;
    PUTBYTES(self->data, self->data_size)
bail:
    return err;
}

int mp4_unknown_calc_size(Mp4Atom *s)
{
    int err;
    Mp4Unknown *self;
    self = (Mp4Unknown *)s;
    err = mp4_calc_base_size(s);
    if (err)
        goto bail;
    self->size += self->data_size;
bail:
    return err;
}
