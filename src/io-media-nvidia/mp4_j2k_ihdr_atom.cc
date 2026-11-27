/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls */
/* asmtree-syms: s_082b3088=0x082b306c */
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

struct Mp4J2kIhdr : Mp4Atom {
    u32 height;
    u32 width;
    u32 nc;
    u32 bpc;
    u32 c;
    u32 unk_c;
    u32 ipr;
};

extern const char s_082b3088[] __asm__("s_082b3088");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");
int mp4_create_base_atom(Mp4Atom *a) __asm__("FUN_08136540");

void j2k_ihdr_destroy(Mp4Atom *s) __asm__("FUN_08137900");
int j2k_ihdr_serialize(Mp4Atom *s, char *buffer) __asm__("FUN_08137940");
int j2k_ihdr_calc_size(Mp4Atom *s) __asm__("FUN_08137a60");
int j2k_ihdr_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_08137aa0");

int mp4_create_j2k_ihdr_atom(Mp4J2kIhdr **outAtom) __asm__("FUN_08137860");
int mp4_create_j2k_ihdr_atom(Mp4J2kIhdr **outAtom)
{
    int err;
    Mp4J2kIhdr *self;
    self = (Mp4J2kIhdr *)mp4_calloc(sizeof(Mp4J2kIhdr));
    if (self == 0) {
        err = -3;
        goto bail;
    }
    err = mp4_create_base_atom(self);
    if (err) {
        mp4_free(self);
        goto bail;
    }
    self->type = 0x69686472;
    self->name = s_082b3088;
    self->destroy = j2k_ihdr_destroy;
    self->create_from = j2k_ihdr_read;
    self->calc_size = j2k_ihdr_calc_size;
    self->serialize = j2k_ihdr_serialize;
    *outAtom = self;
bail:
    return err;
}
