/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
/* asmtree-syms: s_082bc280=0x082bc280 */
typedef unsigned u32;
typedef unsigned char u8;
typedef unsigned long long u64;

struct Mp4Stream {
    char pad[36];
    int (*read_data)(Mp4Stream *is, u32 n, char *buf, const char *msg);
};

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
    int (*add_data)(Mp4MdatAtom *self, char **h);
    int (*write_to_file)(Mp4MdatAtom *self, void *fp);
    char *data;
    u64 data_size;
    void *fp;
    char filename[0x4100];
    u32 x415c;
};





extern const char s_082bc280[] __asm__("s_082bc280");

void *mp4_malloc(u32 n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");

int gr_mdat_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_08221e80");
int gr_mdat_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is)
{
    int err;
    long bytes_to_read;
    Mp4MdatAtom *self = (Mp4MdatAtom *)s;
    err = 0;
    if (self == 0) {
        err = -2;
        goto bail;
    }
    self->super->create_from(s, proto, is);
    bytes_to_read = self->size - self->bytes_read;
    self->data = (char *)mp4_malloc(bytes_to_read);
    if (self->data == 0) {
        err = -3;
        goto bail;
    }
    err = is->read_data(is, bytes_to_read, self->data, s_082bc280);
    if (err)
        goto bail;
    self->bytes_read += bytes_to_read;
    self->data_size = bytes_to_read;
bail:
    if (err && self && self->data)
        mp4_free(self->data);
    return err;
}
