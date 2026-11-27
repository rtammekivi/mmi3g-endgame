/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls */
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

struct Mp4DamrAtom : Mp4Atom {
    u32 vendor;
    u32 decoder_version;
    u32 mode_set;
    u32 mode_change_period;
    u32 frames_per_sample;
};

extern const char s_damr_name[] __asm__("s_082b33a4");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");
int mp4_create_base_atom(Mp4Atom *self) __asm__("FUN_08136540");
int mp4_serialize_base_fields(Mp4Atom *self, char *buffer) __asm__("FUN_08137300");
int mp4_calc_base_size(Mp4Atom *self) __asm__("FUN_08137500");

void damr_destroy(Mp4Atom *s) __asm__("FUN_0813f3e0");
int damr_serialize(Mp4Atom *s, char *buffer) __asm__("FUN_0813f420");
int damr_calc_size(Mp4Atom *s) __asm__("FUN_0813f500");
int damr_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_0813f540");

int mp4_create_damr_atom(Mp4DamrAtom **outAtom) __asm__("FUN_0813f340");
int mp4_create_damr_atom(Mp4DamrAtom **outAtom)
{
    int err;
    Mp4DamrAtom *self;
    self = (Mp4DamrAtom *)mp4_calloc(sizeof(Mp4DamrAtom));
    if (self == 0) {
        err = -3;
        goto bail;
    }
    err = mp4_create_base_atom(self);
    if (err) {
        mp4_free(self);
        goto bail;
    }
    self->type = 0x64616d72;
    self->name = s_damr_name;
    self->create_from = damr_read;
    self->destroy = damr_destroy;
    self->calc_size = damr_calc_size;
    self->serialize = damr_serialize;
    *outAtom = self;
bail:
    return err;
}

void damr_destroy(Mp4Atom *s)
{
    if (s == 0)
        goto bail;
    if (s->super)
        s->super->destroy(s);
bail:
    return;
}

#define PUT_CHECK(n) \
    if (self->bytes_written + (n) > self->size) { \
        err = -4; \
        goto bail; \
    }

int damr_serialize(Mp4Atom *s, char *buffer)
{
    int err;
    Mp4DamrAtom *self = (Mp4DamrAtom *)s;
    err = mp4_serialize_base_fields(s, buffer);
    if (err)
        goto bail;
    buffer += self->bytes_written;
    PUT_CHECK(4)
    *buffer++ = self->vendor >> 24;
    *buffer++ = self->vendor >> 16;
    *buffer++ = self->vendor >> 8;
    *buffer++ = *(u8 *)&self->vendor;
    self->bytes_written += 4;
    PUT_CHECK(1)
    *buffer++ = *(u8 *)&self->decoder_version;
    self->bytes_written += 1;
    PUT_CHECK(2)
    *buffer++ = self->mode_set >> 8;
    *buffer++ = *(u8 *)&self->mode_set;
    self->bytes_written += 2;
    PUT_CHECK(1)
    *buffer++ = *(u8 *)&self->mode_change_period;
    self->bytes_written += 1;
    PUT_CHECK(1)
    *buffer++ = *(u8 *)&self->frames_per_sample;
    self->bytes_written += 1;
bail:
    return err;
}

int damr_calc_size(Mp4Atom *s)
{
    int err;
    err = mp4_calc_base_size(s);
    if (err)
        goto bail;
    s->size += 9;
bail:
    return err;
}
