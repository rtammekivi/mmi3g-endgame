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

extern const char s_reserved1[] __asm__("s_082b3170");
extern const char s_reserved2[] __asm__("s_082b317c");
extern const char s_compressor_name[] __asm__("s_082b3188");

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

#define GET32(dst) \
    ((u8 *)&(dst))[0] = is->ptr[3]; \
    ((u8 *)&(dst))[1] = is->ptr[2]; \
    ((u8 *)&(dst))[2] = is->ptr[1]; \
    ((u8 *)&(dst))[3] = is->ptr[0]; \
    is->ptr += 4; \
    is->available -= 4; \
    self->bytes_read += 4;

#define GETBYTES(dst, n, msg) \
    err = is->read_data(is, n, dst, msg); \
    if (err) \
        goto bail; \
    self->bytes_read += n;

int mp4_avc_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_081398e0");
int mp4_avc_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is)
{
    int err;
    Mp4AvcSampleEntry *self;
    Mp4Atom *atom;
    self = (Mp4AvcSampleEntry *)s;
    if (self == 0) {
        err = -2;
        goto bail;
    }
    err = self->super->create_from(s, proto, is);
    if (err)
        goto bail;
    GETBYTES(self->reserved1, 6, s_reserved1)
    GET16(self->data_ref_index)
    GETBYTES(self->reserved2, 16, s_reserved2)
    GET16(self->width)
    GET16(self->height)
    GET32(self->hres)
    GET32(self->vres)
    GET32(self->reserved3)
    GET16(self->frame_count)
    GETBYTES(self->compressor_name, 32, s_compressor_name)
    GET16(self->depth)
    GET16(self->reserved4)
    while (self->bytes_read < self->size) {
        err = mp4_parse_atom(is, &atom);
        if (err)
            goto bail;
        self->bytes_read += atom->size;
        if (*(volatile u32 *)&atom->type == 0x61766343) {
            self->avcc = atom;
            break;
        }
        atom->destroy(atom);
    }
bail:
    return err;
}
