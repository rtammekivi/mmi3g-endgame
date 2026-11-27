/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
/* asmtree-syms: __movstr_i4_odd=0x0804527c */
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
    int (*create)(Mp4Atom *a, Mp4Atom *proto, Mp4Stream *s);
    const char *(*get_name)(Mp4Atom *a);
    int (*serialize)(Mp4Atom *a, char *buf);
    int (*calc_size)(Mp4Atom *a);
    void (*destroy)(Mp4Atom *a);
};

struct Mp4FullAtom {
    u32 type;
    u8 uuid[16];
    u32 size;
    u64 size64;
    u32 bytes_read;
    u32 bytes_written;
    const char *name;
    Mp4Atom *super;
    int (*create)(Mp4Atom *a, Mp4Atom *proto, Mp4Stream *s);
    const char *(*get_name)(Mp4Atom *a);
    int (*serialize)(Mp4Atom *a, char *buf);
    int (*calc_size)(Mp4Atom *a);
    void (*destroy)(Mp4Atom *a);
    u32 version;
    u32 flags;
};

extern const char s_full[] __asm__("s_082b305c");

extern Mp4FullAtom *full_class __asm__("d_08381fd0");
extern Mp4FullAtom full_atom __asm__("d_08382018");

void mp4_full_destroy(Mp4Atom *a) __asm__("FUN_081375c0");
int mp4_full_read(Mp4Atom *a, Mp4Atom *proto, Mp4Stream *s) __asm__("FUN_081375e0");

int mp4_create_base_atom(Mp4Atom *self) __asm__("FUN_08136540");
int mp4_create_full_atom(Mp4Atom *s) __asm__("FUN_081365c0");
int mp4_create_full_atom(Mp4Atom *s)
{
    int err;
    Mp4FullAtom *self;
    self = (Mp4FullAtom *)s;
    err = 0;
    if (full_class == 0) {
        full_class = &full_atom;
        err = mp4_create_base_atom((Mp4Atom *)full_class);
        if (err)
            goto bail;
        full_class->create = mp4_full_read;
        full_class->destroy = mp4_full_destroy;
        full_class->super = (Mp4Atom *)full_class;
        full_class->name = s_full;
        full_class->version = 0;
        full_class->flags = 0;
    }
    *self = *full_class;
bail:
    return err;
}
