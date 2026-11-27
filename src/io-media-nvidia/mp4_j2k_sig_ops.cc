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

struct Mp4J2kSig : Mp4Atom {
    u32 signature;
};

extern "C" void *memcpy(void *d, const void *s, unsigned n);

int mp4_serialize_base_fields(Mp4Atom *self, char *buffer) __asm__("FUN_08137300");
int mp4_calc_base_size(Mp4Atom *self) __asm__("FUN_08137500");

void j2k_sig_destroy(Mp4Atom *s) __asm__("FUN_08137700");
int j2k_sig_serialize(Mp4Atom *s, char *buffer) __asm__("FUN_08137740");
int j2k_sig_calc_size(Mp4Atom *s) __asm__("FUN_081377a0");
int j2k_sig_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_081377e0");

void j2k_sig_destroy(Mp4Atom *s)
{
    int err;
    Mp4J2kSig *self;
    err = 0;
    self = (Mp4J2kSig *)s;
    if (self == 0) {
        err = -2;
        goto bail;
    }
    if (self->super)
        self->super->destroy(s);
bail:
    return;
}

int j2k_sig_serialize(Mp4Atom *s, char *buffer)
{
    int err;
    Mp4J2kSig *self = (Mp4J2kSig *)s;
    err = mp4_serialize_base_fields(s, buffer);
    if (err)
        goto bail;
    buffer += self->bytes_written;
    if (self->bytes_written + 4 > self->size) {
        err = -4;
        goto bail;
    }
    memcpy(buffer, &self->signature, 4);
    buffer += 4;
    self->bytes_written += 4;
bail:
    return err;
}

int j2k_sig_calc_size(Mp4Atom *s)
{
    int err;
    Mp4J2kSig *self = (Mp4J2kSig *)s;
    err = mp4_calc_base_size(s);
    if (err)
        goto bail;
    self->size += 4;
bail:
    return err;
}

int j2k_sig_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is)
{
    int err;
    Mp4J2kSig *self = (Mp4J2kSig *)s;
    if (self == 0) {
        err = -2;
        goto bail;
    }
    err = self->super->create_from(s, proto, is);
    ((u8 *)&self->signature)[0] = is->ptr[3];
    ((u8 *)&self->signature)[1] = is->ptr[2];
    ((u8 *)&self->signature)[2] = is->ptr[1];
    ((u8 *)&self->signature)[3] = is->ptr[0];
    is->ptr += 4;
    is->available -= 4;
    err = 0;
    self->bytes_read += 4;
bail:
    return err;
}
