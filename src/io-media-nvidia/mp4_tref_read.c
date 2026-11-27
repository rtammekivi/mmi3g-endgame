/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
typedef unsigned u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned long long u64;

typedef struct Mp4Stream {
    u32 available;
    u32 available_hi;
    u32 indent;
    char pad[24];
    int (*read_data)(struct Mp4Stream *is, u32 n, char *buf, const char *msg);
    char *base;
    u8 *ptr;
} Mp4Stream;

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

typedef struct Mp4Tref {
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
    int (*add_atom)(struct Mp4Tref *self, Mp4Atom *atom);
    int (*find_atom_of_type)(struct Mp4Tref *self, u32 atom_type, Mp4Atom **out);
    void *atom_list;
} Mp4Tref;

int mp4_list_add(void *item, void *list) __asm__("FUN_08133780");
int mp4_parse_atom(Mp4Stream *is, Mp4Atom **outAtom) __asm__("FUN_081374e0");

static inline int tref_add_atom(Mp4Tref *self, Mp4Atom *atom)
{
    int err;
    if (self == 0) {
        err = -2;
        goto bail;
    }
    err = mp4_list_add(atom, self->atom_list);
bail:
    return err;
}

int tref_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_08218fa0");
int tref_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is)
{
    int err;
    Mp4Tref *self = (Mp4Tref *)s;
    if (self == 0) {
        err = -2;
        goto bail;
    }
    err = self->super->create_from(s, proto, is);
    if (err)
        goto bail;
next:
    if (self->bytes_read < self->size) {
        Mp4Atom *atom;
        err = mp4_parse_atom(is, &atom);
        if (err)
            goto bail;
        self->bytes_read += atom->size;
        err = tref_add_atom(self, atom);
        if (err)
            goto bail;
        goto next;
    }
    if (self->bytes_read != self->size)
        err = -6;
bail:
    return err;
}
