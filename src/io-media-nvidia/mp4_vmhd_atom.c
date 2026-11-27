/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls */
typedef unsigned u32;
typedef unsigned char u8;
typedef unsigned long long u64;

struct Mp4Stream;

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

typedef struct Mp4Vmhd {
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
    u32 version;
    u32 flags;
    u32 graphics_mode;
    u32 op_color_red;
    u32 op_color_green;
    u32 op_color_blue;
} Mp4Vmhd;

int mp4_serialize_full_fields(Mp4Atom *self, char *buffer) __asm__("FUN_081373a0");
int mp4_calc_full_size(Mp4Atom *self) __asm__("FUN_08137520");

#define PUT_CHECK(n) \
    if (self->bytes_written + (n) > self->size) { \
        err = -4; \
        goto bail; \
    }

#define PUT16(m) \
    PUT_CHECK(2) \
    *buffer++ = (self->m >> 8) & 0xff; \
    *buffer++ = self->m & 0xff; \
    self->bytes_written += 2;

extern const char s_082bc0a4[] __asm__("s_082bc0a4");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
int mp4_create_full_atom(Mp4Atom *self) __asm__("FUN_081365c0");

void mp4_vmhd_destroy(Mp4Atom *s) __asm__("FUN_08218320");
int mp4_vmhd_serialize(Mp4Atom *s, char *buffer) __asm__("FUN_08218360");
int mp4_vmhd_calc_size(Mp4Atom *s) __asm__("FUN_08218440");
int mp4_vmhd_read(Mp4Atom *s, Mp4Atom *proto, struct Mp4Stream *is) __asm__("FUN_08218480");

int mp4_create_vmhd_atom(Mp4Vmhd **out) __asm__("FUN_082182a0");
int mp4_create_vmhd_atom(Mp4Vmhd **out)
{
    int err;
    Mp4Vmhd *self;
    self = (Mp4Vmhd *)mp4_calloc(sizeof(Mp4Vmhd));
    if (self == 0) {
        err = -3;
        goto bail;
    }
    err = mp4_create_full_atom((Mp4Atom *)self);
    if (err)
        goto bail;
    self->type = 0x766d6864;
    self->name = s_082bc0a4;
    self->create_from = mp4_vmhd_read;
    self->destroy = mp4_vmhd_destroy;
    self->calc_size = mp4_vmhd_calc_size;
    self->serialize = mp4_vmhd_serialize;
    *out = self;
bail:
    return err;
}

void mp4_vmhd_destroy(Mp4Atom *s)
{
    if (s == 0)
        goto bail;
    if (s->super)
        s->super->destroy(s);
bail:
    return;
}

int mp4_vmhd_serialize(Mp4Atom *s, char *buffer)
{
    int err;
    Mp4Vmhd *self;
    self = (Mp4Vmhd *)s;
    err = mp4_serialize_full_fields(s, buffer);
    if (err)
        goto bail;
    buffer += self->bytes_written;
    PUT16(graphics_mode)
    PUT16(op_color_red)
    PUT16(op_color_green)
    PUT16(op_color_blue)
bail:
    return err;
}

int mp4_vmhd_calc_size(Mp4Atom *s)
{
    int err;
    Mp4Vmhd *self;
    self = (Mp4Vmhd *)s;
    err = mp4_calc_full_size(s);
    if (err)
        goto bail;
    self->size += 8;
bail:
    return err;
}
