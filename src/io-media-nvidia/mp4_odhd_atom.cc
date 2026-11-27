/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
/* asmtree-syms: s_082bc1f0=0x082bc1f0 */
typedef unsigned u32;
typedef unsigned char u8;

struct Mp4Stream;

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

struct Mp4OdhdAtom : Mp4Atom {
    u32 version;
    u32 flags;
};

extern const char s_082bc1f0[] __asm__("s_082bc1f0");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
int mp4_create_full_atom(Mp4Atom *a) __asm__("FUN_081365c0");
int mp4_serialize_full_fields(Mp4Atom *self, char *buffer) __asm__("FUN_081373a0");
int mp4_calc_full_size(Mp4Atom *self) __asm__("FUN_08137520");

void gr_odhd_destroy(Mp4Atom *s) __asm__("FUN_0821e3e0");
int gr_odhd_serialize(Mp4Atom *s, char *buffer) __asm__("FUN_0821e420");
int gr_odhd_calc_size(Mp4Atom *s) __asm__("FUN_0821e440");
int gr_odhd_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_0821e460");

int gr_create_odhd_atom(Mp4OdhdAtom **outAtom) __asm__("FUN_0821e360");
int gr_create_odhd_atom(Mp4OdhdAtom **outAtom)
{
    int err;
    Mp4OdhdAtom *self;
    self = (Mp4OdhdAtom *)mp4_calloc(sizeof(Mp4OdhdAtom));
    if (self == 0) {
        err = -3;
        goto bail;
    }
    err = mp4_create_full_atom(self);
    if (err)
        goto bail;
    self->type = 0x6f646864;
    self->name = s_082bc1f0;
    self->create_from = gr_odhd_read;
    self->destroy = gr_odhd_destroy;
    self->calc_size = gr_odhd_calc_size;
    self->serialize = gr_odhd_serialize;
    *outAtom = self;
bail:
    return err;
}

void gr_odhd_destroy(Mp4Atom *s)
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

int gr_odhd_serialize(Mp4Atom *s, char *buffer)
{
    int err;
    err = mp4_serialize_full_fields(s, buffer);
    if (err)
        goto bail;
bail:
    return err;
}

int gr_odhd_calc_size(Mp4Atom *s)
{
    int err;
    err = mp4_calc_full_size(s);
    if (err)
        goto bail;
bail:
    return err;
}

int gr_odhd_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is)
{
    int err;
    if (s == 0) {
        err = -2;
        goto bail;
    }
    err = s->super->create_from(s, proto, is);
    if (err)
        goto bail;
bail:
    return err;
}
