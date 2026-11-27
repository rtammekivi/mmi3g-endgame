/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls */
/* asmtree-syms: memcpy=0x0804524c s_082b313c=0x082b313c */
typedef unsigned u32;
typedef unsigned char u8;

struct Mp4Stream;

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
    int (*set_name)(Mp4HandlerAtom *self, char *name);
    long name_length;
    u32 component_type;
    u32 handler_type;
    u32 manufacturer;
    u32 component_flags;
    u32 component_flags_mask;
    char *name_utf8;
};

extern const char s_082b313c[] __asm__("s_082b313c");

extern "C" void *memcpy(void *d, const void *s, u32 n);
void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");
int mp4_create_full_atom(Mp4Atom *a) __asm__("FUN_081365c0");
int mp4_serialize_full_fields(Mp4Atom *self, char *buffer) __asm__("FUN_081373a0");

void hdlr_destroy(Mp4Atom *s) __asm__("FUN_08139080");
int hdlr_serialize(Mp4Atom *s, char *buffer) __asm__("FUN_08139100");
int hdlr_calc_size(Mp4Atom *s) __asm__("FUN_08139260");
int hdlr_set_name(Mp4HandlerAtom *self, char *name) __asm__("FUN_081392a0");
int hdlr_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_08139360");

int mp4_create_hdlr_atom(Mp4HandlerAtom **outAtom) __asm__("FUN_08139000");
int mp4_create_hdlr_atom(Mp4HandlerAtom **outAtom)
{
    int err;
    Mp4HandlerAtom *self;
    self = (Mp4HandlerAtom *)mp4_calloc(sizeof(Mp4HandlerAtom));
    if (self == 0) {
        err = -3;
        goto bail;
    }
    err = mp4_create_full_atom(self);
    if (err)
        goto bail;
    self->type = 0x68646c72;
    self->name = s_082b313c;
    self->create_from = hdlr_read;
    self->destroy = hdlr_destroy;
    self->calc_size = hdlr_calc_size;
    self->serialize = hdlr_serialize;
    self->set_name = hdlr_set_name;
    *outAtom = self;
bail:
    return err;
}

void hdlr_destroy(Mp4Atom *s)
{
    int err;
    Mp4HandlerAtom *self;
    err = 0;
    self = (Mp4HandlerAtom *)s;
    if (self == 0) {
        err = -2;
        goto bail;
    }
    if (self->name_utf8) {
        mp4_free(self->name_utf8);
        self->name_utf8 = 0;
    }
    if (self->super)
        self->super->destroy(s);
bail:
    return;
}

#define PUT32(member) \
    if (self->bytes_written + 4 > self->size) { \
        err = -4; \
        goto bail; \
    } \
    *buffer++ = self->member >> 24; \
    *buffer++ = self->member >> 16; \
    *buffer++ = self->member >> 8; \
    *buffer++ = self->member; \
    self->bytes_written += 4

int hdlr_serialize(Mp4Atom *s, char *buffer)
{
    int err;
    Mp4HandlerAtom *self = (Mp4HandlerAtom *)s;
    err = mp4_serialize_full_fields(s, buffer);
    if (err)
        goto bail;
    buffer += self->bytes_written;
    PUT32(component_type);
    PUT32(handler_type);
    PUT32(manufacturer);
    PUT32(component_flags);
    PUT32(component_flags_mask);
    if (self->bytes_written + self->name_length > self->size) {
        err = -4;
        goto bail;
    }
    memcpy(buffer, self->name_utf8, self->name_length);
    buffer += self->name_length;
    self->bytes_written += self->name_length;
bail:
    return err;
}
