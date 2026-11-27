/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls */
/* asmtree-syms: s_082b306c=0x082b306c */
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

struct Mp4J2kSig : Mp4Atom {
    u32 signature;
};

extern const char s_082b306c[] __asm__("s_082b306c");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");
int mp4_create_base_atom(Mp4Atom *a) __asm__("FUN_08136540");

void j2k_sig_destroy(Mp4Atom *s) __asm__("FUN_08137700");
int j2k_sig_serialize(Mp4Atom *s, char *buffer) __asm__("FUN_08137740");
int j2k_sig_calc_size(Mp4Atom *s) __asm__("FUN_081377a0");
int j2k_sig_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_081377e0");

int mp4_create_j2k_sig_atom(Mp4J2kSig **outAtom) __asm__("FUN_08137660");
int mp4_create_j2k_sig_atom(Mp4J2kSig **outAtom)
{
    int err;
    Mp4J2kSig *self;
    self = (Mp4J2kSig *)mp4_calloc(sizeof(Mp4J2kSig));
    if (self == 0) {
        err = -3;
        goto bail;
    }
    err = mp4_create_base_atom(self);
    if (err) {
        mp4_free(self);
        goto bail;
    }
    self->type = 0x6a502020;
    self->name = s_082b306c;
    self->destroy = j2k_sig_destroy;
    self->create_from = j2k_sig_read;
    self->calc_size = j2k_sig_calc_size;
    self->serialize = j2k_sig_serialize;
    self->signature = 0x0d0a870a;
    *outAtom = self;
bail:
    return err;
}
