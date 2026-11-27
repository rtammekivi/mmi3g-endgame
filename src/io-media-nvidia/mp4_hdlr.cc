/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
/* asmtree-syms: strlen=0x08045d20 memcpy=0x0804524c */
typedef unsigned u32;
typedef unsigned char u8;

struct Mp4Stream {
    u32 available;
    u32 available_hi;
    u32 indent;
    void (*msg)(Mp4Stream *s, const char *m);
    void *get_mapping;
    void *destroy;
    int (*read8)(Mp4Stream *s, u32 *out, const char *m);
    int (*read16)(Mp4Stream *s, u32 *out, const char *m);
    int (*read32)(Mp4Stream *s, u32 *out, const char *m);
    int (*read_data)(Mp4Stream *s, u32 n, char *out, const char *m);
    char *base;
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

struct Mp4HandlerAtom : Mp4Atom {
    u32 version;
    u32 flags;
    void *set_name;
    u32 name_length;
    u32 component_type;
    u32 handler_type;
    u32 manufacturer;
    u32 component_flags;
    u32 component_flags_mask;
    char *name_utf8;
};

extern const char s_handler_name[] __asm__("s_082b3150");

extern "C" u32 strlen(const char *s);
extern "C" void *memcpy(void *d, const void *s, u32 n);
void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");
int mp4_calc_full_size(Mp4Atom *self) __asm__("FUN_08137520");

#define GET32(dst) \
    ((u8 *)&(dst))[0] = is->ptr[3]; \
    ((u8 *)&(dst))[1] = is->ptr[2]; \
    ((u8 *)&(dst))[2] = is->ptr[1]; \
    ((u8 *)&(dst))[3] = is->ptr[0]; \
    is->ptr += 4; \
    is->available -= 4; \
    self->bytes_read += 4;

int mp4_hdlr_calc_size(Mp4Atom *s) __asm__("FUN_08139260");
int mp4_hdlr_calc_size(Mp4Atom *s)
{
    int err;
    Mp4HandlerAtom *self;
    self = (Mp4HandlerAtom *)s;
    err = mp4_calc_full_size(s);
    if (err)
        goto bail;
    self->size += 20 + self->name_length;
bail:
    return err;
}

int mp4_hdlr_set_name(Mp4Atom *s, char *name) __asm__("FUN_081392a0");
int mp4_hdlr_set_name(Mp4Atom *s, char *name)
{
    int err;
    Mp4HandlerAtom *self;
    self = (Mp4HandlerAtom *)s;
    err = 0;
    if (name == 0) {
        err = -2;
        goto bail;
    }
    if (self->name_utf8) {
        mp4_free(self->name_utf8);
        self->name_utf8 = 0;
    }
    self->name_length = strlen(name);
    self->name_utf8 = (char *)mp4_calloc(self->name_length);
    if (self->name_utf8 == 0) {
        err = -3;
        goto bail;
    }
    memcpy(self->name_utf8, name, self->name_length);
bail:
    return err;
}

int mp4_hdlr_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_08139360");
int mp4_hdlr_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is)
{
    int err;
    int bytes_to_read;
    Mp4HandlerAtom *self;
    self = (Mp4HandlerAtom *)s;
    err = 0;
    if (self == 0) {
        err = -2;
        goto bail;
    }
    err = self->super->create_from(s, proto, is);
    if (err)
        goto bail;
    GET32(self->component_type)
    GET32(self->handler_type)
    GET32(self->manufacturer)
    GET32(self->component_flags)
    GET32(self->component_flags_mask)
    bytes_to_read = self->size - self->bytes_read;
    if (bytes_to_read < 0) {
        err = -6;
        goto bail;
    }
    self->name_utf8 = (char *)mp4_calloc(bytes_to_read);
    if (self->name_utf8 == 0) {
        err = -3;
        goto bail;
    }
    err = is->read_data(is, bytes_to_read, self->name_utf8, s_handler_name);
    if (err)
        goto bail;
    {
        u32 t = self->bytes_read;
        self->name_length = bytes_to_read;
        self->bytes_read = t + bytes_to_read;
    }
bail:
    return err;
}
