/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls */
/* asmtree-syms: s_082bc25c=0x082bc25c */
typedef unsigned u32;
typedef unsigned char u8;
typedef unsigned long long u64;

struct Mp4Stream {
    u32 available;
    u32 available_hi;
    u32 indent;
    char pad[24];
    int (*read_data)(Mp4Stream *is, u32 n, char *buf, const char *msg);
    u32 x40;
    u8 *ptr;
};

struct Mp4Atom {
    u32 type;
    u8 uuid[16];
    u32 size;
    u64 size64;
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

struct Mp4MdhdAtom : Mp4Atom {
    u32 version;
    u32 flags;
    u64 creation_time;
    u64 modification_time;
    u32 time_scale;
    u64 duration;
    u32 packed_language;
    u32 qt_quality;
};

extern const char s_082bc25c[] __asm__("s_082bc25c");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
int mp4_create_full_atom(Mp4Atom *a) __asm__("FUN_081365c0");
int mp4_serialize_full_fields(Mp4Atom *self, char *buffer) __asm__("FUN_081373a0");
int mp4_calc_full_size(Mp4Atom *self) __asm__("FUN_08137520");

void gr_mdhd_destroy(Mp4Atom *s) __asm__("FUN_082211c0");
int gr_mdhd_serialize(Mp4Atom *s, char *buffer) __asm__("FUN_08221200");
int gr_mdhd_calc_size(Mp4Atom *s) __asm__("FUN_08221560");
int gr_mdhd_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_082215a0");

int gr_create_mdhd_atom(Mp4MdhdAtom **outAtom) __asm__("FUN_08221140");
int gr_create_mdhd_atom(Mp4MdhdAtom **outAtom)
{
    int err;
    Mp4MdhdAtom *self;
    self = (Mp4MdhdAtom *)mp4_calloc(sizeof(Mp4MdhdAtom));
    if (self == 0) {
        err = -3;
        goto bail;
    }
    err = mp4_create_full_atom(self);
    if (err)
        goto bail;
    self->type = 0x6d646864;
    self->name = s_082bc25c;
    self->create_from = gr_mdhd_read;
    self->destroy = gr_mdhd_destroy;
    self->calc_size = gr_mdhd_calc_size;
    self->serialize = gr_mdhd_serialize;
    *outAtom = self;
bail:
    return err;
}

void gr_mdhd_destroy(Mp4Atom *s)
{
    int err;
    err = 0;
    if (s == 0) {
        err = -2;
        goto bail;
    }
    if (s->super)
        s->super->destroy(s);
bail:
    return;
}
