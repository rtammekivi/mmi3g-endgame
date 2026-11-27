/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
/* asmtree-syms: memcpy=0x0804524c s_082b30d8=0x082b30d8 s_082b30fc=0x082b30fc */
typedef unsigned u32;
typedef unsigned char u8;

struct Mp4Stream {
    u32 available;
    u32 available_hi;
    u32 indent;
    char pad[24];
    int (*read_data)(Mp4Stream *is, u32 n, void *buf, const char *msg);
    void *pad2;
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

struct Mp4J2kColr {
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
    long method;
    u32 precedence;
    u32 approx;
    u32 enum_cs;
    char *profile;
    u32 profile_size;
};

extern "C" void *memcpy(void *d, const void *s, unsigned n);
extern const char s_082b30d8[] __asm__("s_082b30d8");
extern const char s_082b30fc[] __asm__("s_082b30fc");

void *mp4_malloc(u32 n) __asm__("FUN_0816fec0");
void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");
int mp4_create_base_atom(Mp4Atom *a) __asm__("FUN_08136540");
int mp4_serialize_base_fields(Mp4Atom *self, char *buffer) __asm__("FUN_08137300");
int mp4_calc_base_size(Mp4Atom *self) __asm__("FUN_08137500");

void colr_destroy(Mp4Atom *s) __asm__("FUN_081385c0");
int colr_serialize(Mp4Atom *s, char *buffer) __asm__("FUN_08138640");
int colr_calc_size(Mp4Atom *s) __asm__("FUN_08138760");
int colr_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_081387e0");

#define GET8(member) \
    *(u8 *)&self->member = *is->ptr; \
    is->ptr += 1; \
    is->available -= 1; \
    self->bytes_read += 1

int colr_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is)
{
    int err;
    Mp4J2kColr *self = (Mp4J2kColr *)s;
    err = -2;
    if (self == 0)
        goto bail;
    err = self->super->create_from(s, proto, is);
    if (err)
        goto bail;
    GET8(method);
    GET8(precedence);
    GET8(approx);
    if (self->method == 1) {
        ((u8 *)&self->enum_cs)[0] = is->ptr[3];
        ((u8 *)&self->enum_cs)[1] = is->ptr[2];
        ((u8 *)&self->enum_cs)[2] = is->ptr[1];
        ((u8 *)&self->enum_cs)[3] = is->ptr[0];
        is->ptr += 4;
        is->available -= 4;
        self->bytes_read += 4;
    } else if (self->method == 2) {
        self->profile_size = self->size - self->bytes_read;
        self->profile = (char *)mp4_malloc(self->profile_size);
        if (self->profile == 0) {
            err = -3;
            goto bail;
        }
        err = is->read_data(is, self->profile_size, self->profile, s_082b30fc);
        if (err)
            goto bail;
        self->bytes_read += self->profile_size;
    }
bail:
    return err;
}
