/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls */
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

struct Mp4J2kColr : Mp4Atom {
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

int mp4_create_j2k_colr_atom(Mp4J2kColr **outAtom) __asm__("FUN_08138520");
int mp4_create_j2k_colr_atom(Mp4J2kColr **outAtom)
{
    int err;
    Mp4J2kColr *self;
    self = (Mp4J2kColr *)mp4_calloc(sizeof(Mp4J2kColr));
    if (self == 0) {
        err = -3;
        goto bail;
    }
    err = mp4_create_base_atom(self);
    if (err) {
        mp4_free(self);
        goto bail;
    }
    self->type = 0x636f6c72;
    self->name = s_082b30d8;
    self->destroy = colr_destroy;
    self->create_from = colr_read;
    self->calc_size = colr_calc_size;
    self->serialize = colr_serialize;
    self->method = 1;
    *outAtom = self;
bail:
    return err;
}

void colr_destroy(Mp4Atom *s)
{
    int err;
    Mp4J2kColr *self;
    err = 0;
    self = (Mp4J2kColr *)s;
    if (self == 0) {
        err = -2;
        goto bail;
    }
    if (self->profile) {
        mp4_free(self->profile);
        self->profile = 0;
    }
    if (self->super)
        self->super->destroy(s);
bail:
    return;
}

#define PUT8(member) \
    if (self->bytes_written + 1 > self->size) { \
        err = -4; \
        goto bail; \
    } \
    *buffer++ = self->member; \
    self->bytes_written += 1

int colr_serialize(Mp4Atom *s, char *buffer)
{
    int err;
    Mp4J2kColr *self = (Mp4J2kColr *)s;
    err = mp4_serialize_base_fields(s, buffer);
    if (err)
        goto bail;
    buffer += self->bytes_written;
    PUT8(method);
    PUT8(precedence);
    PUT8(approx);
    if (self->method == 1) {
        if (self->bytes_written + 4 > self->size) {
            err = -4;
            goto bail;
        }
        *buffer++ = self->enum_cs >> 24;
        *buffer++ = self->enum_cs >> 16;
        *buffer++ = self->enum_cs >> 8;
        *buffer++ = *(u8 *)&self->enum_cs;
        self->bytes_written += 4;
    } else if (self->method == 2) {
        if (self->bytes_written + self->profile_size > self->size) {
            err = -4;
            goto bail;
        }
        memcpy(buffer, self->profile, self->profile_size);
        buffer += self->profile_size;
        self->bytes_written += self->profile_size;
    }
bail:
    return err;
}

int colr_calc_size(Mp4Atom *s)
{
    int err;
    Mp4J2kColr *self = (Mp4J2kColr *)s;
    err = mp4_calc_base_size(s);
    if (err)
        goto bail;
    self->size += 3;
    if (self->method == 1)
        self->size += 4;
    else if (self->method == 2)
        self->size += self->profile_size;
bail:
    return err;
}
