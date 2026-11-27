/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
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
    u32 data_size;
};

extern const char s_reserved[] __asm__("s_082b3244");
extern const char s_data[] __asm__("s_082b3250");

void *mp4_malloc(u32 n) __asm__("FUN_0816fec0");

#define GETBYTES(dst, n, msg) \
    err = is->read_data(is, n, dst, msg); \
    if (err) \
        goto bail; \
    self->bytes_read += n;

int mp4_generic_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_0813a2e0");
int mp4_generic_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is)
{
    int err;
    Mp4GenericSampleEntry *self;
    self = (Mp4GenericSampleEntry *)s;
    if (self == 0) {
        err = -2;
        goto bail;
    }
    err = self->super->create_from(s, proto, is);
    if (err)
        goto bail;
    GETBYTES(self->reserved, 6, s_reserved)
    {
        u8 *d_ = (u8 *)&self->data_ref_index;
        d_[0] = is->ptr[1];
        d_[1] = is->ptr[0];
    }
    is->ptr += 2;
    is->available -= 2;
    {
        u32 t = self->bytes_read + 2;
        u32 n = self->size - t;
        self->bytes_read = t;
        self->data_size = n;
    }
    self->data = (char *)mp4_malloc(self->data_size);
    if (self->data == 0) {
        err = -3;
        goto bail;
    }
    GETBYTES(self->data, self->data_size, s_data)
bail:
    return err;
}
