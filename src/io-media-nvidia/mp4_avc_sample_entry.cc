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

struct Mp4AvcSampleEntry : Mp4Atom {
    u32 data_ref_index;
    char reserved1[6];
    char reserved2[16];
    u32 width;
    u32 height;
    u32 hres;
    u32 vres;
    u32 reserved3;
    u32 frame_count;
    char compressor_name[32];
    u32 depth;
    u32 reserved4;
    Mp4Atom *avcc;
    char pad[144];
};

extern const char s_avc_name[] __asm__("s_082b3160");

extern "C" void *memcpy(void *d, const void *s, u32 n);
void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");
int mp4_create_base_atom(Mp4Atom *self) __asm__("FUN_08136540");
int mp4_serialize_base_fields(Mp4Atom *self, char *buffer) __asm__("FUN_08137300");
int mp4_calc_base_size(Mp4Atom *self) __asm__("FUN_08137500");

void mp4_avc_destroy(Mp4Atom *s) __asm__("FUN_081395c0");
int mp4_avc_serialize(Mp4Atom *s, char *buffer) __asm__("FUN_08139640");
int mp4_avc_calc_size(Mp4Atom *s) __asm__("FUN_08139880");
int mp4_avc_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_081398e0");

int mp4_create_avc_sample_entry(Mp4AvcSampleEntry **out) __asm__("FUN_08139520");
int mp4_create_avc_sample_entry(Mp4AvcSampleEntry **out)
{
    int err;
    Mp4AvcSampleEntry *self;
    self = (Mp4AvcSampleEntry *)mp4_calloc(sizeof(Mp4AvcSampleEntry));
    if (self == 0) {
        err = -3;
        goto bail;
    }
    err = mp4_create_base_atom(self);
    if (err) {
        mp4_free(self);
        goto bail;
    }
    self->type = 0x61766331;
    self->name = s_avc_name;
    self->create_from = mp4_avc_read;
    self->destroy = mp4_avc_destroy;
    self->calc_size = mp4_avc_calc_size;
    self->serialize = mp4_avc_serialize;
    *out = self;
bail:
    return err;
}

void mp4_avc_destroy(Mp4Atom *s)
{
    Mp4AvcSampleEntry *self;
    self = (Mp4AvcSampleEntry *)s;
    if (self == 0)
        goto bail;
    if (self->avcc) {
        self->avcc->destroy(self->avcc);
        self->avcc = 0;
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

int mp4_avc_serialize(Mp4Atom *s, char *buffer)
{
    int err;
    Mp4AvcSampleEntry *self;
    self = (Mp4AvcSampleEntry *)s;
    err = mp4_serialize_base_fields(s, buffer);
    if (err)
        goto bail;
    buffer += self->bytes_written;
    PUTBYTES(self->reserved1, 6)
    PUT16(data_ref_index)
    PUTBYTES(self->reserved2, 16)
    PUT16(width)
    PUT16(height)
    PUT32(hres)
    PUT32(vres)
    PUT32(reserved3)
    PUT16(frame_count)
    PUTBYTES(self->compressor_name, 32)
    PUT16(depth)
    PUT16(reserved4)
    if (self->avcc) {
        PUT_CHECK(self->avcc->size)
        err = self->avcc->serialize(self->avcc, buffer);
        if (err)
            goto bail;
        self->bytes_written += self->avcc->bytes_written;
    }
bail:
    return err;
}

int mp4_avc_calc_size(Mp4Atom *s)
{
    int err;
    Mp4AvcSampleEntry *self;
    self = (Mp4AvcSampleEntry *)s;
    err = mp4_calc_base_size(s);
    if (err)
        goto bail;
    self->size += 78;
    if (self->avcc) {
        err = self->avcc->calc_size(self->avcc);
        if (err)
            goto bail;
        self->size += self->avcc->size;
    }
bail:
    return err;
}
