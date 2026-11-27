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

extern const char s_base[] __asm__("s_082b3054");

extern Mp4Atom *base_class __asm__("d_08381fcc");
extern Mp4Atom base_atom __asm__("d_08381fd4");

const char *mp4_base_get_name(Mp4Atom *a) __asm__("FUN_08137540");
void mp4_base_destroy(Mp4Atom *a) __asm__("FUN_08137560");
int mp4_base_read(Mp4Atom *a, Mp4Atom *proto, Mp4Stream *s) __asm__("FUN_08137580");

int mp4_create_base_atom(Mp4Atom *self) __asm__("FUN_08136540");
int mp4_create_base_atom(Mp4Atom *self)
{
    int err;
    err = 0;

    if (self == 0) { err = -2; goto bail; }
    if (base_class == 0) {
        base_class = &base_atom;

        base_class->name = (char *)s_base;
        base_class->create = mp4_base_read;
        base_class->get_name = mp4_base_get_name;
        base_class->destroy = mp4_base_destroy;
        base_class->super = base_class;
    }
    *self = *base_class;
bail:
    return err;
}
