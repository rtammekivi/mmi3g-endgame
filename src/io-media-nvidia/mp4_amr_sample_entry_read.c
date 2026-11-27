/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
/* asmtree-syms: memmove=0x080450d8 */
typedef unsigned u32;
typedef unsigned short u16;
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

extern const char s_082b33cc[] __asm__("s_082b33cc");
extern const char s_082b33d8[] __asm__("s_082b33d8");

void *memmove(void *d, const void *s, unsigned n);
int mp4_create_damr_atom(Mp4Atom **out) __asm__("FUN_0813f340");

#define GET16(m) \
    { \
        u8 *d_ = (u8 *)&self->m; \
        d_[0] = is->ptr[1]; \
        d_[1] = is->ptr[0]; \
    } \
    is->ptr += 2; \
    is->available -= 2; \
    self->bytes_read += 2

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
    self->bytes_read += 4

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

int mp4_samr_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_0813fc80");
int mp4_samr_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is)
{
    int err;
    char buf[8];
    Mp4Atom *damr;
    Mp4AmrSampleEntry *self = (Mp4AmrSampleEntry *)s;
    if (self == 0) {
        err = -2;
        goto bail;
    }
    err = self->super->create_from(s, proto, is);
    if (err)
        goto bail;
    err = is->read_data(is, 6, self->reserved1, s_082b33cc);
    if (err)
        goto bail;
    self->bytes_read += 6;
    GET16(data_ref_index);
    GET16(version);
    err = is->read_data(is, 6, self->reserved2, s_082b33d8);
    if (err)
        goto bail;
    self->bytes_read += 6;
    GET16(channels);
    GET16(sample_size);
    GET32(reserved5);
    GET16(time_scale);
    GET16(reserved6);
    if (self->version == 1) {
        GET32(qt_samples_per_packet);
        GET32(qt_bytes_per_packet);
        GET32(qt_bytes_per_frame);
        GET32(qt_bytes_per_sample);
    } else if (self->version == 2) {
        GET32(qt_samples_per_packet);
        GET64(qt_sample_rate);
        GET32(qt_bytes_per_packet);
        GET32(qt_bytes_per_frame);
        GET32(qt_bytes_per_sample);
        GET32(qt_const_bits_per_channel);
        GET32(qt_format_flags);
        GET32(qt_bytes_per_audio_packet);
    }
    if (self->bytes_read + 8 < self->size) {
        err = is->read_data(is, 8, buf, 0);
        if (err)
            goto bail;
        self->bytes_read += 8;
        while (self->bytes_read < self->size) {
            if (buf[4] == 'd' && buf[5] == 'a' && buf[6] == 'm' && buf[7] == 'r') {
                err = mp4_create_damr_atom(&damr);
                if (err)
                    goto bail;
                self->damr = damr;
                damr->size = (buf[0] << 24) | (buf[1] << 16) | (buf[2] << 8) | buf[3];
                err = damr->create_from(damr, damr, is);
                goto bail;
            }
            memmove(buf, buf + 1, 7);
            err = is->read_data(is, 1, buf + 7, 0);
            if (err)
                goto bail;
            self->bytes_read += 1;
        }
    }
bail:
    return err;
}

