/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
/* asmtree-syms: strlen=0x08045d20 */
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

struct Mp4UrnEntry {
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
    void *get_offset;
    void *add_sample_ref;
    void *add_samples;
    void *mdat;
    u32 offset;
    u32 location_length;
    char *location;
    u32 name_length;
    char *name_urn;
};


extern "C" u32 strlen(const char *s);
int mp4_calc_full_size(Mp4Atom *self) __asm__("FUN_08137520");

int urn_calc_size(Mp4Atom *s) __asm__("FUN_0813d4a0");
int urn_calc_size(Mp4Atom *s)
{
    int err;
    Mp4UrnEntry *self = (Mp4UrnEntry *)s;
    err = mp4_calc_full_size(s);
    if (err)
        goto bail;
    if ((self->flags & 1) == 0) {
        if (self->location)
            self->size += 1 + strlen(self->location);
        if (self->name)
            self->size += 1 + strlen(self->name);
    }
bail:
    return err;
}
