/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
/* asmtree-syms: s_082b30bc=0x082b30bc */
typedef unsigned u32;
typedef unsigned char u8;
typedef unsigned long long u64;

struct Mp4InStream {
    u32 available;
    char pad[40];
    char *ptr;
};

struct Mp4Ftyp {
    u32 type;
    u8 uuid[16];
    u32 size;
    u64 size64;
    u32 bytes_read;
    u32 bytes_written;
    const char *name;
    Mp4Ftyp *super;
    int (*create)(Mp4Ftyp *a, Mp4Ftyp *proto, Mp4InStream *s);
    const char *(*get_name)(Mp4Ftyp *a);
    int (*serialize)(Mp4Ftyp *a, char *buf);
    int (*calc_size)(Mp4Ftyp *a);
    void (*destroy)(Mp4Ftyp *a);
    int (*add_standard)(Mp4Ftyp *a, u32 standard);
    u32 brand;
    u32 minor_version;
    u32 item_count;
    u32 *list;
};

extern const char s_082b30bc[] __asm__("s_082b30bc");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");
int mp4_create_base_atom(Mp4Ftyp *a) __asm__("FUN_08136540");

void ftyp_destroy(Mp4Ftyp *self) __asm__("FUN_08138140");
int ftyp_serialize(Mp4Ftyp *self, char *buffer) __asm__("FUN_081381c0");
int ftyp_calc_size(Mp4Ftyp *self) __asm__("FUN_08138280");
int ftyp_add_standard(Mp4Ftyp *self, u32 standard) __asm__("FUN_081382c0");
int ftyp_create(Mp4Ftyp *self, Mp4Ftyp *proto, Mp4InStream *is) __asm__("FUN_08138320");

int mp4_create_ftyp_atom(Mp4Ftyp **outAtom) __asm__("FUN_08138060");
int mp4_create_ftyp_atom(Mp4Ftyp **outAtom)
{
    int err;
    Mp4Ftyp *self;
    self = (Mp4Ftyp *)mp4_calloc(sizeof(Mp4Ftyp));
    if (self == 0) {
        err = -3;
        goto bail;
    }
    err = mp4_create_base_atom(self);
    if (err) {
        mp4_free(self);
        goto bail;
    }
    self->type = 0x66747970;
    self->name = s_082b30bc;
    self->destroy = ftyp_destroy;
    self->create = ftyp_create;
    self->calc_size = ftyp_calc_size;
    self->serialize = ftyp_serialize;
    self->add_standard = ftyp_add_standard;
    self->brand = 0x6a703220;
    self->minor_version = 0;
    self->item_count = 0;
    self->list = (u32 *)mp4_calloc(sizeof(u32));
    if (self->list == 0) {
        err = -3;
        goto bail;
    }
    self->list[0] = 0x6a703220;
    self->item_count = 1;
    *outAtom = self;
bail:
    return err;
}
