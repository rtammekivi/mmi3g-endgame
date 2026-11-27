/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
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

struct Mp4DamrAtom : Mp4Atom {
    u32 vendor;
    u32 decoder_version;
    u32 mode_set;
    u32 mode_change_period;
    u32 frames_per_sample;
};

#define GET8(member) \
    { \
        u8 *d_ = (u8 *)&self->member; \
        d_[0] = is->ptr[0]; \
    } \
    is->ptr += 1; \
    is->available -= 1; \
    self->bytes_read += 1

#define GET16(member) \
    { \
        u8 *d_ = (u8 *)&self->member; \
        d_[0] = is->ptr[1]; \
        d_[1] = is->ptr[0]; \
    } \
    is->ptr += 2; \
    is->available -= 2; \
    self->bytes_read += 2

#define GET32(member) \
    { \
        u8 *d_ = (u8 *)&self->member; \
        d_[0] = is->ptr[3]; \
        d_[1] = is->ptr[2]; \
        d_[2] = is->ptr[1]; \
        d_[3] = is->ptr[0]; \
    } \
    is->ptr += 4; \
    is->available -= 4; \
    self->bytes_read += 4

int damr_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_0813f540");
int damr_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is)
{
    int err;
    Mp4DamrAtom *self = (Mp4DamrAtom *)s;
    if (self == 0) {
        err = -2;
        goto bail;
    }
    err = self->super->create_from(s, proto, is);
    if (err)
        goto bail;
    GET32(vendor);
    GET8(decoder_version);
    GET16(mode_set);
    GET8(mode_change_period);
    GET8(frames_per_sample);
bail:
    return err;
}
