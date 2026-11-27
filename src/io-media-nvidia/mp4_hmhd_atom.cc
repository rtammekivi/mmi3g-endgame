/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
/* asmtree-syms: s_082b3128=0x082b3128 */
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

struct Mp4HmhdAtom : Mp4Atom {
    u32 version;
    u32 flags;
    u32 max_pdu_size;
    u32 avg_pdu_size;
    u32 max_bitrate;
    u32 avg_bitrate;
    u32 sliding_avg_bitrate;
};

extern const char s_082b3128[] __asm__("s_082b3128");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
int mp4_create_full_atom(Mp4Atom *a) __asm__("FUN_081365c0");
int mp4_serialize_full_fields(Mp4Atom *self, char *buffer) __asm__("FUN_081373a0");
int mp4_calc_full_size(Mp4Atom *self) __asm__("FUN_08137520");

void hmhd_destroy(Mp4Atom *s) __asm__("FUN_08138d20");
int hmhd_serialize(Mp4Atom *s, char *buffer) __asm__("FUN_08138d60");
int hmhd_calc_size(Mp4Atom *s) __asm__("FUN_08138e80");
int hmhd_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_08138ec0");

int mp4_create_hmhd_atom(Mp4HmhdAtom **outAtom) __asm__("FUN_08138ca0");
int mp4_create_hmhd_atom(Mp4HmhdAtom **outAtom)
{
    int err;
    Mp4HmhdAtom *self;
    self = (Mp4HmhdAtom *)mp4_calloc(sizeof(Mp4HmhdAtom));
    if (self == 0) {
        err = -3;
        goto bail;
    }
    err = mp4_create_full_atom(self);
    if (err)
        goto bail;
    self->type = 0x686d6864;
    self->name = s_082b3128;
    self->create_from = hmhd_read;
    self->destroy = hmhd_destroy;
    self->calc_size = hmhd_calc_size;
    self->serialize = hmhd_serialize;
    *outAtom = self;
bail:
    return err;
}

void hmhd_destroy(Mp4Atom *s)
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

#define PUT16(member) \
    if (self->bytes_written + 2 > self->size) { \
        err = -4; \
        goto bail; \
    } \
    *buffer++ = self->member >> 8; \
    *buffer++ = self->member; \
    self->bytes_written += 2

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

int hmhd_serialize(Mp4Atom *s, char *buffer)
{
    int err;
    Mp4HmhdAtom *self = (Mp4HmhdAtom *)s;
    err = mp4_serialize_full_fields(s, buffer);
    if (err)
        goto bail;
    buffer += self->bytes_written;
    PUT16(max_pdu_size);
    PUT16(avg_pdu_size);
    PUT32(max_bitrate);
    PUT32(avg_bitrate);
    PUT32(sliding_avg_bitrate);
bail:
    return err;
}

int hmhd_calc_size(Mp4Atom *s)
{
    int err;
    err = mp4_calc_full_size(s);
    if (err)
        goto bail;
    s->size += 16;
bail:
    return err;
}

#define GET16(member) \
    ((u8 *)&self->member)[0] = is->ptr[1]; \
    ((u8 *)&self->member)[1] = is->ptr[0]; \
    is->ptr += 2; \
    is->available -= 2; \
    self->bytes_read += 2

#define GET32(member) \
    ((u8 *)&self->member)[0] = is->ptr[3]; \
    ((u8 *)&self->member)[1] = is->ptr[2]; \
    ((u8 *)&self->member)[2] = is->ptr[1]; \
    ((u8 *)&self->member)[3] = is->ptr[0]; \
    is->ptr += 4; \
    is->available -= 4; \
    self->bytes_read += 4

int hmhd_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is)
{
    int err;
    Mp4HmhdAtom *self = (Mp4HmhdAtom *)s;
    if (self == 0) {
        err = -2;
        goto bail;
    }
    err = self->super->create_from(s, proto, is);
    if (err)
        goto bail;
    GET16(max_pdu_size);
    GET16(avg_pdu_size);
    GET32(max_bitrate);
    GET32(avg_bitrate);
    GET32(sliding_avg_bitrate);
bail:
    return err;
}
