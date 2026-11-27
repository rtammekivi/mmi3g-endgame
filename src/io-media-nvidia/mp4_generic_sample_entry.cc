/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memcpy=0x0804524c */
typedef unsigned u32;
typedef unsigned char u8;

struct Mp4Stream {
    u32 available;
    u32 available_hi;
    u32 indent;
    void (*msg)(Mp4Stream *s, const char *m);
    void *get_mapping;
    void *destroy;
    int (*read8)(Mp4Stream *s, u32 *out, const char *m);
    int (*read16)(Mp4Stream *s, u32 *out, const char *m);
    int (*read32)(Mp4Stream *s, u32 *out, const char *m);
    int (*read_data)(Mp4Stream *s, u32 n, char *out, const char *m);
    char *base;
    u8 *ptr;
};

struct Mp4Atom {
    u32 type;
    u8 uuid[16];
    u32 size;
    unsigned long long size64;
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

struct Mp4GenericSampleEntry : Mp4Atom {
    u32 data_ref_index;
    char reserved[6];
    char *data;
    unsigned long data_size;
};

extern const char s_generic_name[] __asm__("s_082b322c");

extern "C" void *memcpy(void *d, const void *s, u32 n);
void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");
int mp4_create_base_atom(Mp4Atom *self) __asm__("FUN_08136540");
int mp4_serialize_base_fields(Mp4Atom *self, char *buffer) __asm__("FUN_08137300");
int mp4_calc_base_size(Mp4Atom *self) __asm__("FUN_08137500");

void mp4_generic_destroy(Mp4Atom *s) __asm__("FUN_0813a180");
int mp4_generic_serialize(Mp4Atom *s, char *buffer) __asm__("FUN_0813a200");
int mp4_generic_calc_size(Mp4Atom *s) __asm__("FUN_0813a2a0");
int mp4_generic_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_0813a2e0");

int mp4_create_generic_sample_entry(Mp4GenericSampleEntry **out) __asm__("FUN_0813a0e0");
int mp4_create_generic_sample_entry(Mp4GenericSampleEntry **out)
{
    int err;
    Mp4GenericSampleEntry *self;
    self = (Mp4GenericSampleEntry *)mp4_calloc(sizeof(Mp4GenericSampleEntry));
    if (self == 0) {
        err = -3;
        goto bail;
    }
    err = mp4_create_base_atom(self);
    if (err) {
        mp4_free(self);
        goto bail;
    }
    self->type = 0x21676e72;
    self->name = s_generic_name;
    self->create_from = mp4_generic_read;
    self->destroy = mp4_generic_destroy;
    self->calc_size = mp4_generic_calc_size;
    self->serialize = mp4_generic_serialize;
    *out = self;
bail:
    return err;
}

void mp4_generic_destroy(Mp4Atom *s)
{
    Mp4GenericSampleEntry *self;
    self = (Mp4GenericSampleEntry *)s;
    if (self == 0)
        goto bail;
    if (self->data) {
        mp4_free(self->data);
        self->data = 0;
    }
    if (self->super)
        self->super->destroy(s);
bail:
    return;
}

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

int mp4_generic_serialize(Mp4Atom *s, char *buffer)
{
    int err;
    Mp4GenericSampleEntry *self;
    self = (Mp4GenericSampleEntry *)s;
    err = mp4_serialize_base_fields(s, buffer);
    if (err)
        goto bail;
    buffer += self->bytes_written;
    PUTBYTES(self->reserved, 6)
    PUT16(data_ref_index)
    PUTBYTES(self->data, self->data_size)
bail:
    return err;
}

int mp4_generic_calc_size(Mp4Atom *s)
{
    int err;
    Mp4GenericSampleEntry *self;
    self = (Mp4GenericSampleEntry *)s;
    err = mp4_calc_base_size(s);
    if (err)
        goto bail;
    self->size += 8 + self->data_size;
bail:
    return err;
}
