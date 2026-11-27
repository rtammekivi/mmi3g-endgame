/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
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

struct Mp4Dinf;

int mp4_parse_atom(Mp4Stream *is, Mp4Atom **outAtom) __asm__("FUN_081374e0");
int dinf_add_atom(Mp4Dinf *self, Mp4Atom *atom) __asm__("FUN_0813cf60");

int dinf_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_0813d160");
int dinf_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is)
{
    int err;
    Mp4Atom *self = s;
    err = -2;
    if (self == 0)
        goto bail;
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
        err = dinf_add_atom((Mp4Dinf *)self, atom);
        if (err)
            goto bail;
        goto next;
    }
    if (self->bytes_read != self->size)
        err = -6;
bail:
    return err;
}
