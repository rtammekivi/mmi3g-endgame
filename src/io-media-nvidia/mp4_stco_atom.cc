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

struct Mp4StcoAtom : Mp4Atom {
    u32 version;
    u32 flags;
    int (*get_chunk_offset)(Mp4StcoAtom *self, u32 index, unsigned long long *out);
    int (*add_offset)(Mp4StcoAtom *self, u32 offset);
    unsigned long entry_count;
    u32 *offsets;
};

extern const char s_stco_name[] __asm__("s_082b3354");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void *mp4_realloc(void *p, u32 n) __asm__("FUN_0816ff00");
void mp4_free(void *p) __asm__("FUN_0816ff20");
int mp4_create_full_atom(Mp4Atom *a) __asm__("FUN_081365c0");
int mp4_serialize_full_fields(Mp4Atom *self, char *buffer) __asm__("FUN_081373a0");
int mp4_calc_full_size(Mp4Atom *self) __asm__("FUN_08137520");

void stco_destroy(Mp4Atom *s) __asm__("FUN_0813de60");
int stco_serialize(Mp4Atom *s, char *buffer) __asm__("FUN_0813dee0");
int stco_add_offset(Mp4StcoAtom *self, u32 offset) __asm__("FUN_0813dfc0");
int stco_calc_size(Mp4Atom *s) __asm__("FUN_0813e020");
int stco_get_chunk_offset(Mp4StcoAtom *self, u32 index, unsigned long long *out) __asm__("FUN_0813e060");
int stco_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_0813e0c0");

int mp4_create_stco_atom(Mp4StcoAtom **outAtom) __asm__("FUN_0813dde0");
int mp4_create_stco_atom(Mp4StcoAtom **outAtom)
{
    int err;
    Mp4StcoAtom *self;
    self = (Mp4StcoAtom *)mp4_calloc(sizeof(Mp4StcoAtom));
    if (self == 0) {
        err = -3;
        goto bail;
    }
    err = mp4_create_full_atom(self);
    if (err)
        goto bail;
    self->type = 0x7374636f;
    self->name = s_stco_name;
    self->create_from = stco_read;
    self->destroy = stco_destroy;
    self->get_chunk_offset = stco_get_chunk_offset;
    self->calc_size = stco_calc_size;
    self->serialize = stco_serialize;
    self->add_offset = stco_add_offset;
    *outAtom = self;
bail:
    return err;
}

void stco_destroy(Mp4Atom *s)
{
    int err;
    Mp4StcoAtom *self = (Mp4StcoAtom *)s;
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

int stco_serialize(Mp4Atom *s, char *buffer)
{
    int err;
    u32 i;
    Mp4StcoAtom *self = (Mp4StcoAtom *)s;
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
        if (self->bytes_written + 4 > self->size) {
            err = -4;
            goto bail;
        }
        *buffer++ = self->offsets[i] >> 24;
        *buffer++ = self->offsets[i] >> 16;
        *buffer++ = self->offsets[i] >> 8;
        *buffer++ = self->offsets[i];
        self->bytes_written += 4;
    }
bail:
    return err;
}

int stco_add_offset(Mp4StcoAtom *self, u32 offset)
{
    int err;
    err = 0;
    self->entry_count++;
    self->offsets = (u32 *)mp4_realloc(self->offsets, self->entry_count * sizeof(u32));
    if (self->offsets == 0) {
        err = -3;
        goto bail;
    }
    self->offsets[self->entry_count - 1] = offset;
bail:
    return err;
}

int stco_calc_size(Mp4Atom *s)
{
    int err;
    Mp4StcoAtom *self = (Mp4StcoAtom *)s;
    err = mp4_calc_full_size(s);
    if (err)
        goto bail;
    self->size += 4 + 4 * self->entry_count;
bail:
    return err;
}
