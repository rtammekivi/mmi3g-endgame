/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls */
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

struct Mp4Co64Atom : Mp4Atom {
    u32 version;
    u32 flags;
    int (*get_chunk_offset)(Mp4Co64Atom *self, u32 index, unsigned long long *out);
    int (*add_offset)(Mp4Co64Atom *self, unsigned long long offset);
    unsigned long entry_count;
    unsigned long long *offsets;
};

extern const char s_co64_name[] __asm__("s_082b3364");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");
int mp4_create_full_atom(Mp4Atom *a) __asm__("FUN_081365c0");
int mp4_serialize_full_fields(Mp4Atom *self, char *buffer) __asm__("FUN_081373a0");
int mp4_calc_full_size(Mp4Atom *self) __asm__("FUN_08137520");

void co64_destroy(Mp4Atom *s) __asm__("FUN_0813e240");
int co64_serialize(Mp4Atom *s, char *buffer) __asm__("FUN_0813e2c0");
int co64_calc_size(Mp4Atom *s) __asm__("FUN_0813e400");
int co64_add_offset(Mp4Co64Atom *self, unsigned long long offset) __asm__("FUN_0813e440");
int co64_get_chunk_offset(Mp4Co64Atom *self, u32 index, unsigned long long *out) __asm__("FUN_0813e4c0");
int co64_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_0813e520");

int mp4_create_co64_atom(Mp4Co64Atom **outAtom) __asm__("FUN_0813e1c0");
int mp4_create_co64_atom(Mp4Co64Atom **outAtom)
{
    int err;
    Mp4Co64Atom *self;
    self = (Mp4Co64Atom *)mp4_calloc(sizeof(Mp4Co64Atom));
    if (self == 0) {
        err = -3;
        goto bail;
    }
    err = mp4_create_full_atom(self);
    if (err)
        goto bail;
    self->type = 0x636f3634;
    self->name = s_co64_name;
    self->create_from = co64_read;
    self->destroy = co64_destroy;
    self->get_chunk_offset = co64_get_chunk_offset;
    self->calc_size = co64_calc_size;
    self->serialize = co64_serialize;
    self->add_offset = co64_add_offset;
    *outAtom = self;
bail:
    return err;
}

void co64_destroy(Mp4Atom *s)
{
    int err;
    Mp4Co64Atom *self = (Mp4Co64Atom *)s;
    err = 0;
    if (self == 0) {
        err = -2;
        goto bail;
    }
    if (self->offsets) {
        mp4_free(self->offsets);
        self->offsets = 0;
    }
    if (self->super)
        self->super->destroy(s);
bail:
    return;
}

int co64_serialize(Mp4Atom *s, char *buffer)
{
    int err;
    u32 i;
    Mp4Co64Atom *self = (Mp4Co64Atom *)s;
    err = mp4_serialize_full_fields(s, buffer);
    if (err)
        goto bail;
    buffer += self->bytes_written;
    if (self->bytes_written + 4 > self->size) {
        err = -4;
        goto bail;
    }
    *buffer++ = self->entry_count >> 24;
    *buffer++ = self->entry_count >> 16;
    *buffer++ = self->entry_count >> 8;
    *buffer++ = self->entry_count;
    self->bytes_written += 4;
    for (i = 0; i < self->entry_count; i++) {
        if (self->bytes_written + 8 > self->size) {
            err = -4;
            goto bail;
        }
        *buffer++ = self->offsets[i] >> 56;
        *buffer++ = self->offsets[i] >> 48;
        *buffer++ = self->offsets[i] >> 40;
        *buffer++ = self->offsets[i] >> 32;
        *buffer++ = self->offsets[i] >> 24;
        *buffer++ = self->offsets[i] >> 16;
        *buffer++ = self->offsets[i] >> 8;
        *buffer++ = self->offsets[i];
        self->bytes_written += 8;
    }
bail:
    return err;
}

int co64_calc_size(Mp4Atom *s)
{
    int err;
    Mp4Co64Atom *self = (Mp4Co64Atom *)s;
    err = mp4_calc_full_size(s);
    if (err)
        goto bail;
    self->size += 8 * self->entry_count;
bail:
    return err;
}
