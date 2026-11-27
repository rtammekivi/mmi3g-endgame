/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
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

struct Mp4StcoAtom {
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

int stco_get_chunk_offset(Mp4StcoAtom *self, u32 index, unsigned long long *out)
{
    int err;
    err = 0;
    if (self == 0 || out == 0) {
        err = -2;
        goto bail;
    }
    if (index == 0 || index > self->entry_count) {
        err = -2;
        goto bail;
    }
    *out = self->offsets[index - 1];
bail:
    return err;
}

int stco_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is)
{
    int err;
    u32 i;
    u32 *p;
    Mp4StcoAtom *self = (Mp4StcoAtom *)s;
    if (self == 0) {
        err = -2;
        goto bail;
    }
    err = self->super->create_from(s, proto, is);
    if (err)
        goto bail;
    ((u8 *)&self->entry_count)[0] = is->ptr[3];
    ((u8 *)&self->entry_count)[1] = is->ptr[2];
    ((u8 *)&self->entry_count)[2] = is->ptr[1];
    ((u8 *)&self->entry_count)[3] = is->ptr[0];
    is->ptr += 4;
    is->available -= 4;
    self->bytes_read += 4;
    self->offsets = (u32 *)mp4_calloc(self->entry_count * sizeof(u32));
    if (self->offsets == 0) {
        err = -3;
        goto bail;
    }
    p = self->offsets;
    for (i = 0; i < self->entry_count; i++) {
        u32 offset;
        u8 *d_ = (u8 *)&offset;
        d_[0] = is->ptr[3];
        d_[1] = is->ptr[2];
        d_[2] = is->ptr[1];
        d_[3] = is->ptr[0];
        is->ptr += 4;
        is->available -= 4;
        self->bytes_read += 4;
        *p++ = offset;
    }
bail:
    return err;
}
