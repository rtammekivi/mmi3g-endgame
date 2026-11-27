/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
typedef unsigned u32;
typedef unsigned char u8;
typedef unsigned long long u64;

#define BAILWITHERROR(v) { err = (v); goto bail; }

struct gs_Stream;

typedef struct gs_Atom {
    u32 type;
    u8 uuid[16];
    u32 size;
    u64 size64;
    u32 bytes_read;
    u32 bytes_written;
    const char *name;
    struct gs_Atom *super;
    int (*create_from)(struct gs_Atom *self, struct gs_Atom *proto, struct gs_Stream *is);
    const char *(*get_name)(struct gs_Atom *self);
    int (*serialize)(struct gs_Atom *self, char *buf);
    int (*calc_size)(struct gs_Atom *self);
    void (*destroy)(struct gs_Atom *self);
} gs_Atom;

typedef struct gs_Nmhd {
    u32 type;
    u8 uuid[16];
    u32 size;
    u64 size64;
    u32 bytes_read;
    u32 bytes_written;
    const char *name;
    struct gs_Atom *super;
    int (*create_from)(struct gs_Atom *self, struct gs_Atom *proto, struct gs_Stream *is);
    const char *(*get_name)(struct gs_Atom *self);
    int (*serialize)(struct gs_Atom *self, char *buf);
    int (*calc_size)(struct gs_Atom *self);
    void (*destroy)(struct gs_Atom *self);
    u32 version;
    u32 flags;
} gs_Nmhd;

extern const char s_082bc2b0[] __asm__("s_082bc2b0");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
int mp4_create_full_atom(gs_Atom *a) __asm__("FUN_081365c0");
int mp4_serialize_full_fields(gs_Atom *self, char *buffer) __asm__("FUN_081373a0");
int mp4_calc_full_size(gs_Atom *self) __asm__("FUN_08137520");

void gs_nmhd_destroy(gs_Atom *s) __asm__("FUN_08223020");
int gs_nmhd_serialize(gs_Atom *s, char *buffer) __asm__("FUN_08223060");
int gs_nmhd_calc_size(gs_Atom *s) __asm__("FUN_08223080");
int gs_nmhd_read(gs_Atom *s, gs_Atom *proto, struct gs_Stream *is) __asm__("FUN_082230a0");

int mp4_create_nmhd_atom(gs_Nmhd **outAtom) __asm__("FUN_08222fa0");
int mp4_create_nmhd_atom(gs_Nmhd **outAtom)
{
    int err;
    gs_Nmhd *self;
    self = (gs_Nmhd *)mp4_calloc(sizeof(gs_Nmhd));
    if (self == 0)
        BAILWITHERROR(-3)
    err = mp4_create_full_atom((gs_Atom *)self);
    if (err)
        goto bail;
    self->type = 0x6e6d6864;
    self->name = s_082bc2b0;
    self->create_from = gs_nmhd_read;
    self->destroy = gs_nmhd_destroy;
    self->calc_size = gs_nmhd_calc_size;
    self->serialize = gs_nmhd_serialize;
    *outAtom = self;
bail:
    return err;
}

void gs_nmhd_destroy(gs_Atom *s)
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

int gs_nmhd_serialize(gs_Atom *s, char *buffer)
{
    int err;
    gs_Nmhd *self = (gs_Nmhd *)s;
    err = 0;
    err = mp4_serialize_full_fields(s, buffer);
    if (err)
        goto bail;
    buffer += self->bytes_written;
bail:
    return err;
}

int gs_nmhd_calc_size(gs_Atom *s)
{
    int err;
    err = 0;
    err = mp4_calc_full_size(s);
    if (err)
        goto bail;
bail:
    return err;
}

int gs_nmhd_read(gs_Atom *s, gs_Atom *proto, struct gs_Stream *is)
{
    int err;
    gs_Nmhd *self = (gs_Nmhd *)s;
    err = 0;
    if (self == 0)
        BAILWITHERROR(-2)
    err = self->super->create_from(s, proto, is);
    if (err)
        goto bail;
bail:
    return err;
}
