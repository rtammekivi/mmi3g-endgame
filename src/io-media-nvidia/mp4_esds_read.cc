/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls */
/* asmtree-syms: s_082b3284=0x082b3284 */
typedef unsigned u32;
typedef unsigned char u8;

struct Mp4Stream {
    u32 available;
    u32 available_hi;
    u32 indent;
    void (*msg)(Mp4Stream *s, const char *m);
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

struct Mp4Desc {
    u32 tag;
    u32 size;
};

struct Mp4EsdAtom : Mp4Atom {
    u32 version;
    u32 flags;
    u32 descriptor_length;
    Mp4Desc *descriptor;
};

extern const char s_082b3284[] __asm__("s_082b3284");

int mp4_parse_desc(Mp4Stream *in, Mp4Desc **out) __asm__("FUN_08135d20");

int esds_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_0813bb40");
int esds_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is)
{
    int err;
    Mp4EsdAtom *self = (Mp4EsdAtom *)s;
    err = -2;
    if (self == 0)
        goto bail;
    err = self->super->create_from(s, proto, is);
    if (err)
        goto bail;
    self->descriptor_length = self->size - self->bytes_read;
    if (self->descriptor_length == 0) {
        is->msg(is, s_082b3284);
    } else {
        err = mp4_parse_desc(is, &self->descriptor);
        if (err)
            goto bail;
        self->bytes_read += self->descriptor->size;
    }
bail:
    return err;
}
