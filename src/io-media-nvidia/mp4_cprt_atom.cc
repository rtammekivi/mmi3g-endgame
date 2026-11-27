/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls */
/* asmtree-syms: strlen=0x08045d20 memcpy=0x0804524c */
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

struct Mp4MdatAtom : Mp4Atom {
    int (*add_data)(Mp4MdatAtom *self, void *h);
    void *write_to_file;
    void *add_mdat;
    u32 data_offset;
};

struct Mp4DataEntry : Mp4Atom {
    u32 version;
    u32 flags;
    int (*get_offset)(Mp4DataEntry *self, u32 *out);
    int (*add_sample_ref)(Mp4DataEntry *self);
    int (*add_samples)(Mp4DataEntry *self, void *h);
    Mp4MdatAtom *mdat;
    u32 offset;
    u32 location_length;
    char *location;
};

struct Mp4CprtAtom : Mp4Atom {
    u32 version;
    u32 flags;
    u32 language;
    char *notice;
};

extern const char s_cprt_name[] __asm__("s_082b3320");
extern const char s_notice[] __asm__("s_082b332c");

extern "C" u32 strlen(const char *s);
extern "C" void *memcpy(void *d, const void *s, u32 n);
void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");
int mp4_create_full_atom(Mp4Atom *a) __asm__("FUN_081365c0");
int mp4_serialize_full_fields(Mp4Atom *self, char *buffer) __asm__("FUN_081373a0");
int mp4_calc_full_size(Mp4Atom *self) __asm__("FUN_08137520");

void cprt_destroy(Mp4Atom *s) __asm__("FUN_0813da80");
int cprt_serialize(Mp4Atom *s, char *buffer) __asm__("FUN_0813db00");
int cprt_calc_size(Mp4Atom *s) __asm__("FUN_0813dbc0");
int cprt_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_0813dc00");

int mp4_create_cprt_atom(Mp4CprtAtom **outAtom) __asm__("FUN_0813da00");
int mp4_create_cprt_atom(Mp4CprtAtom **outAtom)
{
    int err;
    Mp4CprtAtom *self;
    self = (Mp4CprtAtom *)mp4_calloc(sizeof(Mp4CprtAtom));
    if (self == 0) {
        err = -3;
        goto bail;
    }
    err = mp4_create_full_atom(self);
    if (err)
        goto bail;
    self->type = 0x63707274;
    self->name = s_cprt_name;
    self->create_from = cprt_read;
    self->destroy = cprt_destroy;
    self->calc_size = cprt_calc_size;
    self->serialize = cprt_serialize;
    *outAtom = self;
bail:
    return err;
}

void cprt_destroy(Mp4Atom *s)
{
    int err;
    Mp4CprtAtom *self = (Mp4CprtAtom *)s;
    err = 0;
    if (self == 0) {
        err = -2;
        goto bail;
    }
    if (self->notice) {
        mp4_free(self->notice);
        self->notice = 0;
    }
    if (self->super)
        self->super->destroy(s);
bail:
    return;
}

int cprt_serialize(Mp4Atom *s, char *buffer)
{
    int err;
    u32 len;
    Mp4CprtAtom *self = (Mp4CprtAtom *)s;
    err = mp4_serialize_full_fields(s, buffer);
    if (err)
        goto bail;
    buffer += self->bytes_written;
    if (self->bytes_written + 2 > self->size) {
        err = -4;
        goto bail;
    }
    *buffer++ = self->language >> 8;
    *buffer++ = self->language;
    self->bytes_written += 2;
    len = strlen(self->notice) + 1;
    if (self->bytes_written + len > self->size) {
        err = -4;
        goto bail;
    }
    memcpy(buffer, self->notice, len);
    self->bytes_written += len;
bail:
    return err;
}

int cprt_calc_size(Mp4Atom *s)
{
    int err;
    Mp4CprtAtom *self = (Mp4CprtAtom *)s;
    err = mp4_calc_full_size(s);
    if (err)
        goto bail;
    self->size += 3 + strlen(self->notice);
bail:
    return err;
}
