/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
/* asmtree-syms: strcpy=0x08044fb8 s_082bc26c=0x082bc26c s_082bc278=0x082bc278 */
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

extern "C" char *strcpy(char *d, const char *s);

extern const char s_082bc26c[] __asm__("s_082bc26c");
extern const char s_082bc278[] __asm__("s_082bc278");
extern const char gr_mdat_hdr[] __asm__("gr_mdat_hdr");
__asm__(".set gr_mdat_hdr, d_0837a4a9 + 3");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");
int mp4_create_base_atom(Mp4Atom *a) __asm__("FUN_08136540");
void *mp4_fopen(const char *name, const char *mode) __asm__("FUN_08224480");
u64 mp4_fwrite(const void *p, u64 size, void *fp, u64 n) __asm__("FUN_082244c0");
int mp4_fclose(void *fp) __asm__("FUN_082244e0");
int mp4_fseek(void *fp, long off, int whence) __asm__("FUN_08224500");

void gr_mdat_destroy(Mp4Atom *s) __asm__("FUN_08221b60");
int gr_mdat_serialize(Mp4Atom *s, char *buffer) __asm__("FUN_08221be0");
int gr_mdat_write_to_file(Mp4MdatAtom *self, void *fp) __asm__("FUN_08221cc0");
int gr_mdat_add_data(Mp4MdatAtom *self, char **h) __asm__("FUN_08221da0");
int gr_mdat_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_08221e80");
int gr_mdat_calc_size(Mp4Atom *s) __asm__("FUN_082218c0");

static inline void gr_put32(u32 v, void *fp)
{
    int i;
    for (i = 3; i >= 0; i--)
        mp4_fwrite((char *)&v + i, 1, fp, 1);
}

int gr_mdat_finish(Mp4MdatAtom *self) __asm__("FUN_08221900");
int gr_mdat_finish(Mp4MdatAtom *self)
{
    int err;
    err = 0;
    if (self == 0 || self->fp == 0) {
        err = -2;
        goto bail;
    }
    mp4_fseek(self->fp, 24, 0);
    gr_put32(self->data_size + 8, self->fp);
    if (mp4_fclose(self->fp))
        err = -2;
bail:
    return err;
}

int gr_create_mdat_atom(Mp4MdatAtom **outAtom) __asm__("FUN_082219a0");
int gr_create_mdat_atom(Mp4MdatAtom **outAtom)
{
    int err;
    Mp4MdatAtom *self;
    self = (Mp4MdatAtom *)mp4_calloc(sizeof(Mp4MdatAtom));
    if (self == 0) {
        err = -3;
        goto bail;
    }
    err = mp4_create_base_atom(self);
    if (err) {
        mp4_free(self);
        goto bail;
    }
    self->type = 0x6d646174;
    self->name = s_082bc26c;
    self->destroy = gr_mdat_destroy;
    self->create_from = gr_mdat_read;
    self->data = 0;
    self->calc_size = gr_mdat_calc_size;
    self->serialize = gr_mdat_serialize;
    self->add_data = gr_mdat_add_data;
    self->write_to_file = gr_mdat_write_to_file;
    self->fp = 0;
    self->filename[0] = 0;
    self->x415c = 0;
    *outAtom = self;
bail:
    return err;
}

int gr_mdat_open(Mp4MdatAtom *self, const char *filename) __asm__("FUN_08221a60");
int gr_mdat_open(Mp4MdatAtom *self, const char *filename)
{
    int err;
    void *fp;
    err = 0;
    strcpy(self->filename, filename);
    fp = mp4_fopen(filename, s_082bc278);
    self->fp = fp;
    if (fp == 0) {
        err = -2;
    } else {
        mp4_fwrite(gr_mdat_hdr, 1, fp, 24);
        gr_put32(self->data_size + 8, self->fp);
        gr_put32(self->type, self->fp);
    }
    return err;
}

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
