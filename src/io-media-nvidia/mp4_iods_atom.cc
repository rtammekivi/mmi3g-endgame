/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls */
/* asmtree-syms: s_082bc210=0x082bc210 */
typedef unsigned u32;
typedef unsigned char u8;

struct Mp4Stream;

struct Mp4Desc {
    u32 tag;
    u32 size;
    const char *name;
    u32 bytes_read;
    u32 bytes_written;
    void *create_from;
    int (*serialize)(Mp4Desc *s, char *buffer);
    int (*calculate_size)(Mp4Desc *s);
    void (*destroy)(Mp4Desc *s);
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

struct Mp4IodsAtom : Mp4Atom {
    u32 version;
    u32 flags;
    int (*set_descriptor)(Mp4Atom *s, Mp4Desc *desc);
    u32 od_size;
    Mp4Desc *descriptor;
};

extern const char s_082bc210[] __asm__("s_082bc210");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
int mp4_create_full_atom(Mp4Atom *a) __asm__("FUN_081365c0");
int mp4_serialize_full_fields(Mp4Atom *self, char *buffer) __asm__("FUN_081373a0");
int mp4_calc_full_size(Mp4Atom *self) __asm__("FUN_08137520");
int mp4_parse_desc(Mp4Stream *s, Mp4Desc **out) __asm__("FUN_08135d20");

void gr_iods_destroy(Mp4Atom *s) __asm__("FUN_0821e500");
int gr_iods_set_descriptor(Mp4Atom *s, Mp4Desc *desc) __asm__("FUN_0821e580");
int gr_iods_serialize(Mp4Atom *s, char *buffer) __asm__("FUN_0821e5c0");
int gr_iods_calc_size(Mp4Atom *s) __asm__("FUN_0821e620");
int gr_iods_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_0821e680");

int gr_create_iods_atom(Mp4IodsAtom **outAtom) __asm__("FUN_0821e480");
int gr_create_iods_atom(Mp4IodsAtom **outAtom)
{
    int err;
    Mp4IodsAtom *self;
    self = (Mp4IodsAtom *)mp4_calloc(sizeof(Mp4IodsAtom));
    if (self == 0) {
        err = -3;
        goto bail;
    }
    err = mp4_create_full_atom(self);
    if (err)
        goto bail;
    self->type = 0x696f6473;
    self->name = s_082bc210;
    self->create_from = gr_iods_read;
    self->destroy = gr_iods_destroy;
    self->calc_size = gr_iods_calc_size;
    self->serialize = gr_iods_serialize;
    self->set_descriptor = gr_iods_set_descriptor;
    *outAtom = self;
bail:
    return err;
}

void gr_iods_destroy(Mp4Atom *s)
{
    int err;
    Mp4IodsAtom *self = (Mp4IodsAtom *)s;
    err = 0;
    if (self == 0) {
        err = -2;
        goto bail;
    }
    if (self->descriptor) {
        self->descriptor->destroy(self->descriptor);
        self->descriptor = 0;
    }
    if (self->super)
        self->super->destroy(s);
bail:
    return;
}
