/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls */
/* asmtree-syms: s_082b3280=0x082b3280 */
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

struct Mp4Desc {
    u32 tag;
    u32 size;
    char *name;
    u32 bytes_read;
    u32 bytes_written;
    int (*create)(Mp4Desc *d, Mp4Stream *s);
    int (*serialize)(Mp4Desc *d, char *buffer);
    int (*calc_size)(Mp4Desc *d);
    void (*destroy)(Mp4Desc *d);
};

struct Mp4EsdAtom : Mp4Atom {
    u32 version;
    u32 flags;
    u32 descriptor_length;
    Mp4Desc *descriptor;
};

extern const char s_082b3280[] __asm__("s_082b3280");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");
int mp4_create_full_atom(Mp4Atom *a) __asm__("FUN_081365c0");
int mp4_serialize_full_fields(Mp4Atom *self, char *buffer) __asm__("FUN_081373a0");
int mp4_calc_full_size(Mp4Atom *self) __asm__("FUN_08137520");

void esds_destroy(Mp4Atom *s) __asm__("FUN_0813ba00");
int esds_serialize(Mp4Atom *s, char *buffer) __asm__("FUN_0813ba80");
int esds_calc_size(Mp4Atom *s) __asm__("FUN_0813bae0");
int esds_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_0813bb40");

int mp4_create_esds_atom(Mp4EsdAtom **outAtom) __asm__("FUN_0813b960");
int mp4_create_esds_atom(Mp4EsdAtom **outAtom)
{
    int err;
    Mp4EsdAtom *self;
    self = (Mp4EsdAtom *)mp4_calloc(sizeof(Mp4EsdAtom));
    if (self == 0) {
        err = -3;
        goto bail;
    }
    err = mp4_create_full_atom(self);
    if (err) {
        mp4_free(self);
        goto bail;
    }
    self->type = 0x65736473;
    self->name = s_082b3280;
    self->create_from = esds_read;
    self->destroy = esds_destroy;
    self->calc_size = esds_calc_size;
    self->serialize = esds_serialize;
    *outAtom = self;
bail:
    return err;
}

void esds_destroy(Mp4Atom *s)
{
    int err;
    Mp4EsdAtom *self;
    err = 0;
    self = (Mp4EsdAtom *)s;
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

int esds_serialize(Mp4Atom *s, char *buffer)
{
    int err;
    Mp4EsdAtom *self = (Mp4EsdAtom *)s;
    err = mp4_serialize_full_fields(s, buffer);
    if (err)
        goto bail;
    buffer += self->bytes_written;
    if (self->descriptor) {
        if (self->bytes_written + self->descriptor->size > self->size) {
            err = -4;
            goto bail;
        }
        err = self->descriptor->serialize(self->descriptor, buffer);
        if (err)
            goto bail;
        {
            u32 n = self->descriptor->bytes_written;
            self->bytes_written += n;
        }
    }
bail:
    return err;
}

int esds_calc_size(Mp4Atom *s)
{
    int err;
    Mp4EsdAtom *self = (Mp4EsdAtom *)s;
    err = mp4_calc_full_size(s);
    if (err)
        goto bail;
    if (self->descriptor) {
        err = self->descriptor->calc_size(self->descriptor);
        if (err)
            goto bail;
        self->size += self->descriptor->size;
    }
bail:
    return err;
}
