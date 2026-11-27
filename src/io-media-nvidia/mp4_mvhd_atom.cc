/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls */
/* asmtree-syms: memcpy=0x0804524c s_082bc224=0x082bc224 s_082bc234=0x082bc234 */
typedef unsigned u32;
typedef unsigned char u8;
typedef unsigned long long u64;

struct Mp4Stream {
    u32 available;
    u32 available_hi;
    u32 indent;
    char pad[24];
    int (*read_data)(Mp4Stream *is, u32 n, char *buf, const char *msg);
    u32 x40;
    u8 *ptr;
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

struct Mp4MvhdAtom : Mp4Atom {
    u32 version;
    u32 flags;
    u64 creation_time;
    u64 modification_time;
    u32 time_scale;
    u64 duration;
    u32 qt_preferred_rate;
    u32 qt_preferred_volume;
    char qt_reserved[10];
    u32 qt_matrix_a;
    u32 qt_matrix_b;
    u32 qt_matrix_u;
    u32 qt_matrix_c;
    u32 qt_matrix_d;
    u32 qt_matrix_v;
    u32 qt_matrix_x;
    u32 qt_matrix_y;
    u32 qt_matrix_w;
    u32 qt_preview_time;
    u32 qt_preview_duration;
    u32 qt_poster_time;
    u32 qt_selection_time;
    u32 qt_selection_duration;
    u32 qt_current_time;
    u32 next_track_id;
};

extern "C" void *memcpy(void *d, const void *s, unsigned n);

extern const char s_082bc224[] __asm__("s_082bc224");
extern const char s_082bc234[] __asm__("s_082bc234");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
int mp4_create_full_atom(Mp4Atom *a) __asm__("FUN_081365c0");
int mp4_serialize_full_fields(Mp4Atom *self, char *buffer) __asm__("FUN_081373a0");
int mp4_calc_full_size(Mp4Atom *self) __asm__("FUN_08137520");

void gr_mvhd_destroy(Mp4Atom *s) __asm__("FUN_0821e780");
int gr_mvhd_serialize(Mp4Atom *s, char *buffer) __asm__("FUN_0821e7c0");
int gr_mvhd_calc_size(Mp4Atom *s) __asm__("FUN_0821eea0");
int gr_mvhd_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_0821ef00");

int gr_create_mvhd_atom(Mp4MvhdAtom **outAtom) __asm__("FUN_0821e6e0");
int gr_create_mvhd_atom(Mp4MvhdAtom **outAtom)
{
    int err;
    Mp4MvhdAtom *self;
    self = (Mp4MvhdAtom *)mp4_calloc(sizeof(Mp4MvhdAtom));
    if (self == 0) {
        err = -3;
        goto bail;
    }
    err = mp4_create_full_atom(self);
    if (err)
        goto bail;
    self->type = 0x6d766864;
    self->name = s_082bc224;
    self->create_from = gr_mvhd_read;
    self->destroy = gr_mvhd_destroy;
    self->calc_size = gr_mvhd_calc_size;
    self->serialize = gr_mvhd_serialize;
    self->qt_preferred_rate = 1 << 16;
    self->qt_preferred_volume = 1 << 8;
    self->qt_matrix_a = 1 << 16;
    self->qt_matrix_d = 1 << 16;
    self->qt_matrix_w = 1 << 30;
    *outAtom = self;
bail:
    return err;
}

void gr_mvhd_destroy(Mp4Atom *s)
{
    int err;
    err = 0;
    if (s == 0) {
        err = -2;
        goto bail;
    }
    if (s->super)
        s->super->destroy(s);
bail:
    return;
}
