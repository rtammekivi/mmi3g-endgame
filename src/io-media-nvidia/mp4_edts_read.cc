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

struct Mp4EditAtom : Mp4Atom {
    int (*add_atom)(Mp4EditAtom *self, Mp4Atom *atom);
    int (*get_effective_duration)(Mp4EditAtom *self, u32 *out);
    void *atom_list;
    Mp4Atom *edit_list;
};

int mp4_parse_atom(Mp4Stream *is, Mp4Atom **outAtom) __asm__("FUN_081374e0");
int mp4_list_add(void *item, void *list) __asm__("FUN_08133780");

static inline int edts_add_atom(Mp4EditAtom *self, Mp4Atom *atom)
{
    int err;
    err = mp4_list_add(atom, self->atom_list);
    if (atom->type == 0x656c7374) {
        if (self->edit_list) {
            err = -8;
            goto bail;
        }
        self->edit_list = atom;
    }
bail:
    return err;
}

int edts_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_0813b880");
int edts_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is)
{
    int err;
    Mp4EditAtom *self = (Mp4EditAtom *)s;
    err = 0;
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
        err = edts_add_atom(self, atom);
        if (err)
            goto bail;
        goto next;
    }
    if (self->bytes_read != self->size) {
        err = -6;
        goto bail;
    }
bail:
    return err;
}
