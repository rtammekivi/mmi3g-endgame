/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls */
/* asmtree-syms: s_082bc288=0x082bc288 */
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

struct Mp4MdiaAtom : Mp4Atom {
    void *f68;
    void *f72;
    void *f76;
    void *f80;
    void *f84;
    char pad88[16];
    void *atom_list;
};

extern const char s_082bc288[] __asm__("s_082bc288");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");
int mp4_create_base_atom(Mp4Atom *a) __asm__("FUN_08136540");
int mp4_list_create(void **out) __asm__("FUN_08133900");

void gr_mdia_destroy(Mp4Atom *s) __asm__("FUN_08222580");
int gr_mdia_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_08222a60");
int gr_mdia_calc_size(Mp4Atom *s) __asm__("FUN_082229a0");
int gr_mdia_serialize(Mp4Atom *s, char *buffer) __asm__("FUN_082228e0");
int gr_mdia_f68(Mp4MdiaAtom *self) __asm__("FUN_082226c0");
int gr_mdia_f72(Mp4MdiaAtom *self) __asm__("FUN_08222800");
int gr_mdia_f76(Mp4MdiaAtom *self) __asm__("FUN_08222840");
int gr_mdia_f80(Mp4MdiaAtom *self) __asm__("FUN_08222660");
int gr_mdia_f84(Mp4MdiaAtom *self) __asm__("FUN_082226a0");

int gr_create_mdia_atom(Mp4MdiaAtom **outAtom) __asm__("FUN_08221f40");
int gr_create_mdia_atom(Mp4MdiaAtom **outAtom)
{
    int err;
    Mp4MdiaAtom *self;
    self = (Mp4MdiaAtom *)mp4_calloc(sizeof(Mp4MdiaAtom));
    if (self == 0) {
        err = -3;
        goto bail;
    }
    err = mp4_create_base_atom(self);
    if (err) {
        mp4_free(self);
        goto bail;
    }
    self->type = 0x6d646961;
    self->name = s_082bc288;
    self->create_from = gr_mdia_read;
    self->destroy = gr_mdia_destroy;
    err = mp4_list_create(&self->atom_list);
    if (err) {
        mp4_free(self);
        goto bail;
    }
    self->calc_size = gr_mdia_calc_size;
    self->serialize = gr_mdia_serialize;
    self->f76 = (void *)gr_mdia_f76;
    self->f80 = (void *)gr_mdia_f80;
    self->f68 = (void *)gr_mdia_f68;
    self->f84 = (void *)gr_mdia_f84;
    self->f72 = (void *)gr_mdia_f72;
    *outAtom = self;
bail:
    return err;
}
