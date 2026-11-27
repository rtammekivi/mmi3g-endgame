/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls */
typedef unsigned u32;
typedef unsigned char u8;
typedef unsigned long long u64;

struct Mp4Stream;

struct Mp4Atom {
    u32 type;
    u8 uuid[16];
    u32 size;
    u64 size64;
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

struct Mp4MdatAtom : Mp4Atom {
    void *add_data;
    void *write_to_file;
    char *data;
    u64 data_size;
};

int mp4_calc_base_size(Mp4Atom *self) __asm__("FUN_08137500");

int gr_mdat_calc_size(Mp4Atom *s) __asm__("FUN_082218c0");
int gr_mdat_calc_size(Mp4Atom *s)
{
    int err;
    Mp4MdatAtom *self = (Mp4MdatAtom *)s;
    err = mp4_calc_base_size(s);
    if (err)
        goto bail;
    self->size += self->data_size;
bail:
    return err;
}
