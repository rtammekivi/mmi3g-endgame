/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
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

extern const char s_082bc07c[] __asm__("s_082bc07c");
extern const char s_082bc088[] __asm__("s_082bc088");
extern const char s_082bc094[] __asm__("s_082bc094");

int mp4_parse_atom(Mp4Stream *is, Mp4Atom **outAtom) __asm__("FUN_081374e0");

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


int mp4_mp4v_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_08218040");
int mp4_mp4v_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is)
{
    int err;
    Mp4VisualSampleEntry *self = (Mp4VisualSampleEntry *)s;
    if (self == 0) {
        err = -2;
        goto bail;
    }
    err = self->super->create_from(s, proto, is);
    if (err)
        goto bail;
    err = is->read_data(is, 6, self->reserved, s_082bc07c);
    if (err)
        goto bail;
    self->bytes_read += 6;
    GET16(data_ref_index);
    err = is->read_data(is, 16, self->reserved2, s_082bc088);
    if (err)
        goto bail;
    self->bytes_read += 16;
    GET16(width);
    GET16(height);
    GET32(reserved4);
    GET32(reserved5);
    GET32(reserved6);
    GET16(reserved7);
    err = is->read_data(is, 32, self->name32, s_082bc094);
    if (err)
        goto bail;
    self->bytes_read += 32;
    GET16(reserved8);
    GET16(reserved9);
    err = mp4_parse_atom(is, &self->esd);
    if (err)
        goto bail;
    self->bytes_read += self->esd->size;
bail:
    return err;
}
