/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
typedef unsigned u32;
typedef unsigned char u8;

struct Mp4Stream {
    u32 available;
    u32 available_hi;
    u32 indent;
    char pad[32];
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

struct Mp4DataEntry : Mp4Atom {
    u32 version;
    u32 flags;
};

struct Mp4Dref {
    u32 type;
    u8 uuid[16];
    u32 size;
    unsigned long long size64;
    u32 bytes_read;
    u32 bytes_written;
    const char *name;
    Mp4Atom *super;
    void *methods[13];
    void *atom_list;
};

int mp4_parse_atom(Mp4Stream *is, Mp4Atom **outAtom) __asm__("FUN_081374e0");
int mp4_list_add(void *item, void *list) __asm__("FUN_08133780");
int mp4_create_url(Mp4DataEntry **out) __asm__("FUN_0813d660");

#define GET32(dst) \
    { \
        u8 *d_ = (u8 *)&dst; \
        d_[0] = is->ptr[3]; \
        d_[1] = is->ptr[2]; \
        d_[2] = is->ptr[1]; \
        d_[3] = is->ptr[0]; \
    } \
    is->ptr += 4; \
    is->available -= 4; \
    self->bytes_read += 4;

int dref_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_0813cbe0");
int dref_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is)
{
    int err;
    u32 count;
    u32 i;
    Mp4Dref *self = (Mp4Dref *)s;
    err = -2;
    if (self == 0)
        goto bail;
    err = self->super->create_from(s, proto, is);
    if (err)
        goto bail;
    GET32(count)
    for (i = 0; i < count; i++) {
        Mp4Atom *atom;
        err = mp4_parse_atom(is, &atom);
        if (err)
            goto bail;
        self->bytes_read += atom->size;
        if (atom->type != 0x75726c20) {
            Mp4DataEntry *url;
            atom->destroy(atom);
            err = mp4_create_url(&url);
            if (err)
                goto bail;
            url->flags = 1;
            atom = url;
        }
        err = mp4_list_add(atom, self->atom_list);
        if (err)
            goto bail;
    }
    if (self->bytes_read != self->size)
        err = -6;
bail:
    return err;
}
