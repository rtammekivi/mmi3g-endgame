/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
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
    int (*add_data)(Mp4MdatAtom *self, char **h);
    int (*write_to_file)(Mp4MdatAtom *self, void *fp);
    char *data;
    u64 data_size;
    void *fp;
    char filename[0x4100];
    u32 x415c;
};





void mp4_free(void *p) __asm__("FUN_0816ff20");

void gr_mdat_destroy(Mp4Atom *s) __asm__("FUN_08221b60");
void gr_mdat_destroy(Mp4Atom *s)
{
    Mp4MdatAtom *self = (Mp4MdatAtom *)s;
    if (self->data) {
        mp4_free(self->data);
        self->data = 0;
    }
    if (self->super)
        self->super->destroy(s);
}
