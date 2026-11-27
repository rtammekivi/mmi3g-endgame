/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls */
/* asmtree-syms: s_082b30a4=0x082b306c */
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

struct Mp4J2kHdr : Mp4Atom {
    int (*add_atom)(Mp4J2kHdr *self, Mp4Atom *atom);
    Mp4Atom *ihdr;
    Mp4Atom *bpcc;
    Mp4Atom *colr;
    u32 pad[3];
    void *atom_list;
};

extern const char s_082b30a4[] __asm__("s_082b30a4");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");
int mp4_create_base_atom(Mp4Atom *a) __asm__("FUN_08136540");

void j2k_hdr_destroy(Mp4Atom *s) __asm__("FUN_08137cc0");
int j2k_hdr_serialize(Mp4Atom *s, char *buffer) __asm__("FUN_08137da0");
int j2k_hdr_calc_size(Mp4Atom *s) __asm__("FUN_08137e60");
int j2k_hdr_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_08137fe0");
int j2k_hdr_add_atom(Mp4J2kHdr *self, Mp4Atom *atom) __asm__("FUN_08137f20");
int mp4_list_create(void **out) __asm__("FUN_08133900");

int mp4_create_j2k_hdr_atom(Mp4J2kHdr **outAtom) __asm__("FUN_08137c00");
int mp4_create_j2k_hdr_atom(Mp4J2kHdr **outAtom)
{
    int err;
    Mp4J2kHdr *self;
    self = (Mp4J2kHdr *)mp4_calloc(sizeof(Mp4J2kHdr));
    if (self == 0) {
        err = -3;
        goto bail;
    }
    err = mp4_create_base_atom(self);
    if (err) {
        mp4_free(self);
        goto bail;
    }
    self->type = 0x6a703268;
    self->name = s_082b30a4;
    self->destroy = j2k_hdr_destroy;
    self->create_from = j2k_hdr_read;
    err = mp4_list_create(&self->atom_list);
    if (err)
        goto bail;
    self->calc_size = j2k_hdr_calc_size;
    self->serialize = j2k_hdr_serialize;
    self->add_atom = j2k_hdr_add_atom;
    *outAtom = self;
bail:
    return err;
}
