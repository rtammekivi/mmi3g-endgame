/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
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

struct gq_Smhd : gq_Atom {
    u32 version;
    u32 flags;
    u32 balance;
    u32 reserved;
};

extern const char s_082bc148[] __asm__("s_082bc148");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
int mp4_create_full_atom(gq_Atom *a) __asm__("FUN_081365c0");
int mp4_serialize_full_fields(gq_Atom *self, char *buffer) __asm__("FUN_081373a0");
int mp4_calc_full_size(gq_Atom *self) __asm__("FUN_08137520");

void gq_smhd_destroy(gq_Atom *s) __asm__("FUN_0821b780");
int gq_smhd_serialize(gq_Atom *s, char *buffer) __asm__("FUN_0821b7c0");
int gq_smhd_calc_size(gq_Atom *s) __asm__("FUN_0821b860");
int gq_smhd_read(gq_Atom *s, gq_Atom *proto, gq_Stream *is) __asm__("FUN_0821b8a0");

int mp4_create_smhd_atom(gq_Smhd **outAtom) __asm__("FUN_0821b700");
int mp4_create_smhd_atom(gq_Smhd **outAtom)
{
    int err;
    gq_Smhd *self;
    self = (gq_Smhd *)mp4_calloc(sizeof(gq_Smhd));
    if (self == 0)
        BAILWITHERROR(-3)
    err = mp4_create_full_atom(self);
    if (err)
        goto bail;
    self->type = 0x736d6864;
    self->name = s_082bc148;
    self->create_from = gq_smhd_read;
    self->destroy = gq_smhd_destroy;
    self->calc_size = gq_smhd_calc_size;
    self->serialize = gq_smhd_serialize;
    *outAtom = self;
bail:
    return err;
}

void gq_smhd_destroy(gq_Atom *s)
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

#define PUT16(member) \
    if (self->bytes_written + 2 > self->size) \
        BAILWITHERROR(-4) \
    *buffer++ = self->member >> 8; \
    *buffer++ = self->member; \
    self->bytes_written += 2

int gq_smhd_serialize(gq_Atom *s, char *buffer)
{
    int err;
    gq_Smhd *self = (gq_Smhd *)s;
    err = 0;
    err = mp4_serialize_full_fields(s, buffer);
    if (err)
        goto bail;
    buffer += self->bytes_written;
    PUT16(balance);
    PUT16(reserved);
bail:
    return err;
}

int gq_smhd_calc_size(gq_Atom *s)
{
    int err;
    gq_Smhd *self = (gq_Smhd *)s;
    err = 0;
    err = mp4_calc_full_size(s);
    if (err)
        goto bail;
    self->size += 4;
bail:
    return err;
}

#define GET16(member) \
    ((u8 *)&self->member)[0] = is->ptr[1]; \
    ((u8 *)&self->member)[1] = is->ptr[0]; \
    is->ptr += 2; \
    is->available -= 2; \
    self->bytes_read += 2

int gq_smhd_read(gq_Atom *s, gq_Atom *proto, gq_Stream *is)
{
    int err;
    gq_Smhd *self = (gq_Smhd *)s;
    err = 0;
    if (self == 0)
        BAILWITHERROR(-2)
    err = self->super->create_from(s, proto, is);
    if (err)
        goto bail;
    GET16(balance);
    GET16(reserved);
bail:
    return err;
}
