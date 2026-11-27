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

struct Mp4H263SampleEntry : Mp4Atom {
    u32 data_ref_index;
    char reserved_6[6];
    char reserved_16[16];
    u32 width;
    u32 height;
    char reserved_4_0[4];
    char reserved_4_1[4];
    char reserved_4_2[4];
    char reserved_2_0[2];
    char reserved_32[32];
    char reserved_2_1[2];
    char reserved_2_2[2];
    Mp4Atom *d263;
};

extern const char s_reserved_6[] __asm__("s_082b31a8");
extern const char s_reserved_16[] __asm__("s_082b31b4");
extern const char s_reserved_4_0[] __asm__("s_082b31c0");
extern const char s_reserved_4_1[] __asm__("s_082b31d0");
extern const char s_reserved_4_2[] __asm__("s_082b31e0");
extern const char s_reserved_2_0[] __asm__("s_082b31f0");
extern const char s_reserved_32[] __asm__("s_082b3200");
extern const char s_reserved_2_1[] __asm__("s_082b320c");
extern const char s_reserved_2_2[] __asm__("s_082b321c");

int mp4_parse_atom(Mp4Stream *is, Mp4Atom **out) __asm__("FUN_081374e0");

#define GET16(dst) \
    { \
        u8 *d_ = (u8 *)&(dst); \
        d_[0] = is->ptr[1]; \
        d_[1] = is->ptr[0]; \
    } \
    is->ptr += 2; \
    is->available -= 2; \
    self->bytes_read += 2;

#define GETBYTES(dst, n, msg) \
    err = is->read_data(is, n, dst, msg); \
    if (err) \
        goto bail; \
    self->bytes_read += n;

int mp4_h263_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_08139f00");
int mp4_h263_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is)
{
    int err;
    Mp4H263SampleEntry *self;
    self = (Mp4H263SampleEntry *)s;
    if (self == 0) {
        err = -2;
        goto bail;
    }
    err = self->super->create_from(s, proto, is);
    if (err)
        goto bail;
    GETBYTES(self->reserved_6, 6, s_reserved_6)
    GET16(self->data_ref_index)
    GETBYTES(self->reserved_16, 16, s_reserved_16)
    GET16(self->width)
    GET16(self->height)
    GETBYTES(self->reserved_4_0, 4, s_reserved_4_0)
    GETBYTES(self->reserved_4_1, 4, s_reserved_4_1)
    GETBYTES(self->reserved_4_2, 4, s_reserved_4_2)
    GETBYTES(self->reserved_2_0, 2, s_reserved_2_0)
    GETBYTES(self->reserved_32, 32, s_reserved_32)
    GETBYTES(self->reserved_2_1, 2, s_reserved_2_1)
    GETBYTES(self->reserved_2_2, 2, s_reserved_2_2)
    err = mp4_parse_atom(is, &self->d263);
    if (err)
        goto bail;
    self->bytes_read += self->d263->size;
bail:
    return err;
}
