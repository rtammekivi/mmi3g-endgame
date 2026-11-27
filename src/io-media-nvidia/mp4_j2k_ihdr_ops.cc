/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
/* asmtree-syms: memcpy=0x0804524c */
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

struct Mp4J2kIhdr : Mp4Atom {
    u32 height;
    u32 width;
    u32 nc;
    u32 bpc;
    u32 c;
    u32 unk_c;
    u32 ipr;
};

extern "C" void *memcpy(void *d, const void *s, unsigned n);

int mp4_serialize_base_fields(Mp4Atom *self, char *buffer) __asm__("FUN_08137300");
int mp4_calc_base_size(Mp4Atom *self) __asm__("FUN_08137500");

void j2k_ihdr_destroy(Mp4Atom *s) __asm__("FUN_08137900");
int j2k_ihdr_serialize(Mp4Atom *s, char *buffer) __asm__("FUN_08137940");
int j2k_ihdr_calc_size(Mp4Atom *s) __asm__("FUN_08137a60");
int j2k_ihdr_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_08137aa0");

void j2k_ihdr_destroy(Mp4Atom *s)
{
    int err;
    Mp4J2kIhdr *self;
    err = 0;
    self = (Mp4J2kIhdr *)s;
    if (self == 0) {
        err = -2;
        goto bail;
    }
    if (self->super)
        self->super->destroy(s);
bail:
    return;
}

#define PUTN(f, n)                                                                                                     \
    if (self->bytes_written + n > self->size) {                                                                        \
        err = -4;                                                                                                      \
        goto bail;                                                                                                     \
    }                                                                                                                  \
    memcpy(buffer, &self->f, n);                                                                                       \
    buffer += n;                                                                                                       \
    self->bytes_written += n;

#define PUT8(f)                                                                                                        \
    if (self->bytes_written + 1 > self->size) {                                                                        \
        err = -4;                                                                                                      \
        goto bail;                                                                                                     \
    }                                                                                                                  \
    *buffer = self->f & 0xff;                                                                                          \
    buffer += 1;                                                                                                       \
    self->bytes_written += 1;

#define GET8(f)                                                                                                        \
    *(u8 *)&self->f = *is->ptr;                                                                                        \
    is->ptr++;                                                                                                         \
    is->available--;                                                                                                   \
    self->bytes_read++;

#define GET16(f)                                                                                                       \
    ((u8 *)&self->f)[0] = is->ptr[1];                                                                                  \
    ((u8 *)&self->f)[1] = is->ptr[0];                                                                                  \
    is->ptr += 2;                                                                                                      \
    is->available -= 2;                                                                                                \
    self->bytes_read += 2;

#define GET32(f)                                                                                                       \
    ((u8 *)&self->f)[0] = is->ptr[3];                                                                                  \
    ((u8 *)&self->f)[1] = is->ptr[2];                                                                                  \
    ((u8 *)&self->f)[2] = is->ptr[1];                                                                                  \
    ((u8 *)&self->f)[3] = is->ptr[0];                                                                                  \
    is->ptr += 4;                                                                                                      \
    is->available -= 4;                                                                                                \
    self->bytes_read += 4;

int j2k_ihdr_serialize(Mp4Atom *s, char *buffer)
{
    int err;
    Mp4J2kIhdr *self = (Mp4J2kIhdr *)s;
    err = mp4_serialize_base_fields(s, buffer);
    if (err)
        goto bail;
    buffer += self->bytes_written;
    PUTN(height, 4);
    PUTN(width, 4);
    PUTN(nc, 2);
    PUT8(bpc);
    PUT8(c);
    PUT8(unk_c);
    PUT8(ipr);
bail:
    return err;
}

int j2k_ihdr_calc_size(Mp4Atom *s)
{
    int err;
    Mp4J2kIhdr *self = (Mp4J2kIhdr *)s;
    err = mp4_calc_base_size(s);
    if (err)
        goto bail;
    self->size += 14;
bail:
    return err;
}

int j2k_ihdr_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is)
{
    int err;
    Mp4J2kIhdr *self = (Mp4J2kIhdr *)s;
    if (self == 0) {
        err = -2;
        goto bail;
    }
    err = self->super->create_from(s, proto, is);
    if (err)
        goto bail;
    GET32(height);
    GET32(width);
    GET16(nc);
    GET8(bpc);
    GET8(c);
    GET8(unk_c);
    GET8(ipr);
bail:
    return err;
}
