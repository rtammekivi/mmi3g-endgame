/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls */
typedef unsigned u32;
typedef unsigned char u8;
typedef unsigned long long u64;

#define BAILWITHERROR(v) { err = (v); goto bail; }

struct gq_Stream {
    u32 available;
    u32 available_hi;
    char pad8[36];
    u8 *ptr;
};

struct gq_Atom {
    u32 type;
    u8 uuid[16];
    u32 size;
    u64 size64;
    u32 bytes_read;
    u32 bytes_written;
    const char *name;
    gq_Atom *super;
    int (*create_from)(gq_Atom *self, gq_Atom *proto, gq_Stream *is);
    const char *(*get_name)(gq_Atom *self);
    int (*serialize)(gq_Atom *self, char *buf);
    int (*calc_size)(gq_Atom *self);
    void (*destroy)(gq_Atom *self);
};

struct gq_Sdhd : gq_Atom {
    u32 version;
    u32 flags;
};

extern const char s_082bc168[] __asm__("s_082bc168");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
int mp4_create_full_atom(gq_Atom *a) __asm__("FUN_081365c0");
int mp4_serialize_full_fields(gq_Atom *self, char *buffer) __asm__("FUN_081373a0");
int mp4_calc_full_size(gq_Atom *self) __asm__("FUN_08137520");

void gq_sdhd_destroy(gq_Atom *s) __asm__("FUN_0821bd40");
int gq_sdhd_serialize(gq_Atom *s, char *buffer) __asm__("FUN_0821bd80");
int gq_sdhd_calc_size(gq_Atom *s) __asm__("FUN_0821bda0");
int gq_sdhd_read(gq_Atom *s, gq_Atom *proto, gq_Stream *is) __asm__("FUN_0821bdc0");

int mp4_create_sdhd_atom(gq_Sdhd **outAtom) __asm__("FUN_0821bcc0");
int mp4_create_sdhd_atom(gq_Sdhd **outAtom)
{
    int err;
    gq_Sdhd *self;
    self = (gq_Sdhd *)mp4_calloc(sizeof(gq_Sdhd));
    if (self == 0)
        BAILWITHERROR(-3)
    err = mp4_create_full_atom(self);
    if (err)
        goto bail;
    self->type = 0x73646864;
    self->name = s_082bc168;
    self->create_from = gq_sdhd_read;
    self->destroy = gq_sdhd_destroy;
    self->calc_size = gq_sdhd_calc_size;
    self->serialize = gq_sdhd_serialize;
    *outAtom = self;
bail:
    return err;
}

void gq_sdhd_destroy(gq_Atom *s)
{
    int err;
    err = 0;
    if (s == 0)
        BAILWITHERROR(-2)
    if (s->super)
        s->super->destroy(s);
bail:
    return;
}

int gq_sdhd_serialize(gq_Atom *s, char *buffer)
{
    int err;
    err = 0;
    err = mp4_serialize_full_fields(s, buffer);
    if (err)
        goto bail;
bail:
    return err;
}

int gq_sdhd_calc_size(gq_Atom *s)
{
    int err;
    err = 0;
    err = mp4_calc_full_size(s);
    if (err)
        goto bail;
bail:
    return err;
}

int gq_sdhd_read(gq_Atom *s, gq_Atom *proto, gq_Stream *is)
{
    int err;
    gq_Sdhd *self = (gq_Sdhd *)s;
    err = 0;
    if (self == 0)
        BAILWITHERROR(-2)
    err = self->super->create_from(s, proto, is);
    if (err)
        goto bail;
bail:
    return err;
}
