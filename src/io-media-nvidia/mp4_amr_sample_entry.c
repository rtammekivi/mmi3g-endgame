/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls */
/* asmtree-syms: memcpy=0x0804524c */
typedef unsigned u32;
typedef unsigned short u16;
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

typedef struct Mp4AmrSampleEntry {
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
    char reserved1[6];
    char reserved2[6];
    u16 version;
    u16 revision;
    u32 channels;
    u32 sample_size;
    u32 reserved5;
    u32 time_scale;
    u32 reserved6;
    u32 qt_samples_per_packet;
    u32 qt_bytes_per_packet;
    u32 qt_bytes_per_frame;
    u32 qt_bytes_per_sample;
    u32 qt_const_bits_per_channel;
    u32 qt_format_flags;
    u32 qt_bytes_per_audio_packet;
    u64 qt_sample_rate;
    Mp4Atom *damr;
} Mp4AmrSampleEntry;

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

extern const char s_082b33b8[] __asm__("s_082b33b8");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");
int mp4_create_base_atom(Mp4Atom *self) __asm__("FUN_08136540");

void mp4_samr_destroy(Mp4Atom *s) __asm__("FUN_0813f700");
int mp4_samr_serialize(Mp4Atom *s, char *buffer) __asm__("FUN_0813f780");
int mp4_samr_calc_size(Mp4Atom *s) __asm__("FUN_0813fc20");
int mp4_samr_read(Mp4Atom *s, Mp4Atom *proto, struct Mp4Stream *is) __asm__("FUN_0813fc80");

int mp4_create_amr_sample_entry(Mp4AmrSampleEntry **out) __asm__("FUN_0813f640");
int mp4_create_amr_sample_entry(Mp4AmrSampleEntry **out)
{
    int err;
    Mp4AmrSampleEntry *self;
    self = (Mp4AmrSampleEntry *)mp4_calloc(sizeof(Mp4AmrSampleEntry));
    if (self == 0) {
        err = -3;
        goto bail;
    }
    err = mp4_create_base_atom((Mp4Atom *)self);
    if (err) {
        mp4_free(self);
        goto bail;
    }
    self->type = 0x73616d72;
    self->name = s_082b33b8;
    self->create_from = mp4_samr_read;
    self->destroy = mp4_samr_destroy;
    self->calc_size = mp4_samr_calc_size;
    self->serialize = mp4_samr_serialize;
    self->channels = 2;
    self->sample_size = 16;
    self->time_scale = 8000;
    self->damr = 0;
    *out = self;
bail:
    return err;
}

void mp4_samr_destroy(Mp4Atom *s)
{
    Mp4AmrSampleEntry *self;
    self = (Mp4AmrSampleEntry *)s;
    if (self == 0)
        goto bail;
    if (self->damr) {
        self->damr->destroy(self->damr);
        self->damr = 0;
    }
    if (self->super)
        self->super->destroy(s);
bail:
    return;
}

int mp4_samr_serialize(Mp4Atom *s, char *buffer) __asm__("FUN_0813f780");
int mp4_samr_serialize(Mp4Atom *s, char *buffer)
{
    int err;
    Mp4AmrSampleEntry *self;
    self = (Mp4AmrSampleEntry *)s;
    err = mp4_serialize_base_fields(s, buffer);
    if (err)
        goto bail;
    buffer += self->bytes_written;
    PUTBYTES(self->reserved1, 6)
    PUT16(data_ref_index)
    PUT16(version)
    PUTBYTES(self->reserved2, 6)
    PUT16(channels)
    PUT16(sample_size)
    PUT32(reserved5)
    PUT16(time_scale)
    PUT16(reserved6)
    if (self->version == 1) {
        PUT32(qt_samples_per_packet)
        PUT32(qt_bytes_per_packet)
        PUT32(qt_bytes_per_frame)
        PUT32(qt_bytes_per_sample)
    } else if (self->version == 2) {
        PUT32(qt_samples_per_packet)
        PUT64(qt_sample_rate)
        PUT32(qt_bytes_per_packet)
        PUT32(qt_bytes_per_frame)
        PUT32(qt_bytes_per_sample)
        PUT32(qt_const_bits_per_channel)
        PUT32(qt_format_flags)
        PUT32(qt_bytes_per_audio_packet)
    }
    if (self->damr) {
        PUT_CHECK(self->damr->size)
        err = self->damr->serialize(self->damr, buffer);
        if (err)
            goto bail;
        self->bytes_written += self->damr->bytes_written;
    }
bail:
    return err;
}
