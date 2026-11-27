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

typedef struct Mp4VisualSampleEntry {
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
    u32 data_ref_index;
    Mp4Atom *esd;
    char reserved[6];
    char reserved2[16];
    u32 width;
    u32 height;
    u32 reserved4;
    u32 reserved5;
    u32 reserved6;
    u32 reserved7;
    char name32[32];
    u32 reserved8;
    u32 reserved9;
} Mp4VisualSampleEntry;

void *memcpy(void *d, const void *s, unsigned n);
int mp4_serialize_base_fields(Mp4Atom *self, char *buffer) __asm__("FUN_08137300");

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

#define PUTBYTES(src, n) \
    PUT_CHECK(n) \
    memcpy(buffer, src, n); \
    buffer += n; \
    self->bytes_written += n;

extern const char s_082bc068[] __asm__("s_082bc068");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");
int mp4_create_base_atom(Mp4Atom *self) __asm__("FUN_08136540");

void mp4_mp4v_destroy(Mp4Atom *s) __asm__("FUN_08217d20");
int mp4_mp4v_serialize(Mp4Atom *s, char *buffer) __asm__("FUN_08217da0");
int mp4_mp4v_calc_size(Mp4Atom *s) __asm__("FUN_08217fe0");
int mp4_mp4v_read(Mp4Atom *s, Mp4Atom *proto, struct Mp4Stream *is) __asm__("FUN_08218040");

int mp4_create_visual_sample_entry(Mp4VisualSampleEntry **out) __asm__("FUN_08217c80");
int mp4_create_visual_sample_entry(Mp4VisualSampleEntry **out)
{
    int err;
    Mp4VisualSampleEntry *self;
    self = (Mp4VisualSampleEntry *)mp4_calloc(sizeof(Mp4VisualSampleEntry));
    if (self == 0) {
        err = -3;
        goto bail;
    }
    err = mp4_create_base_atom((Mp4Atom *)self);
    if (err) {
        mp4_free(self);
        goto bail;
    }
    self->type = 0x6d703476;
    self->name = s_082bc068;
    self->create_from = mp4_mp4v_read;
    self->destroy = mp4_mp4v_destroy;
    self->calc_size = mp4_mp4v_calc_size;
    self->serialize = mp4_mp4v_serialize;
    *out = self;
bail:
    return err;
}

void mp4_mp4v_destroy(Mp4Atom *s)
{
    Mp4VisualSampleEntry *self;
    self = (Mp4VisualSampleEntry *)s;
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

int mp4_mp4v_serialize(Mp4Atom *s, char *buffer)
{
    int err;
    Mp4VisualSampleEntry *self;
    self = (Mp4VisualSampleEntry *)s;
    err = mp4_serialize_base_fields(s, buffer);
    if (err)
        goto bail;
    buffer += self->bytes_written;
    PUTBYTES(self->reserved, 6)
    PUT16(data_ref_index)
    PUTBYTES(self->reserved2, 16)
    PUT16(width)
    PUT16(height)
    PUT32(reserved4)
    PUT32(reserved5)
    PUT32(reserved6)
    PUT16(reserved7)
    PUTBYTES(self->name32, 32)
    PUT16(reserved8)
    PUT16(reserved9)
    if (self->esd) {
        PUT_CHECK(self->esd->size)
        err = self->esd->serialize(self->esd, buffer);
        if (err)
            goto bail;
        self->bytes_written += self->esd->bytes_written;
    }
bail:
    return err;
}
