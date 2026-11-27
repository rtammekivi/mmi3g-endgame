/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls */
/* asmtree-syms: s_082b3104=0x082b3104 */
typedef unsigned u32;
typedef unsigned char u8;

struct Mp4Stream {
    u32 available;
    u32 available_hi;
    u32 indent;
    char pad[32];
    u32 ptr;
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

struct Mp4J2kBpcc : Mp4Atom {
    int (*add_bits)(Mp4J2kBpcc *self, u8 bits);
    long count;
    u32 *bits;
};

extern const char s_082b3104[] __asm__("s_082b3104");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void *mp4_realloc(void *p, u32 n) __asm__("FUN_0816ff00");
void mp4_free(void *p) __asm__("FUN_0816ff20");
int mp4_create_base_atom(Mp4Atom *a) __asm__("FUN_08136540");
int mp4_serialize_base_fields(Mp4Atom *self, char *buffer) __asm__("FUN_08137300");
int mp4_calc_base_size(Mp4Atom *self) __asm__("FUN_08137500");

void bpcc_destroy(Mp4Atom *s) __asm__("FUN_08138a00");
int bpcc_serialize(Mp4Atom *s, char *buffer) __asm__("FUN_08138a80");
int bpcc_calc_size(Mp4Atom *s) __asm__("FUN_08138b00");
int bpcc_add_bits(Mp4J2kBpcc *self, u8 bits) __asm__("FUN_08138b40");
int bpcc_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_08138ba0");

void bpcc_destroy(Mp4Atom *s)
{
    int err;
    Mp4J2kBpcc *self;
    err = 0;
    self = (Mp4J2kBpcc *)s;
    if (self == 0) {
        err = -2;
        goto bail;
    }
    if (self->bits) {
        mp4_free(self->bits);
        self->bits = 0;
    }
    if (self->super)
        self->super->destroy(s);
bail:
    return;
}

int bpcc_serialize(Mp4Atom *s, char *buffer)
{
    int err;
    u32 i;
    Mp4J2kBpcc *self = (Mp4J2kBpcc *)s;
    err = mp4_serialize_base_fields(s, buffer);
    if (err)
        goto bail;
    buffer += self->bytes_written;
    for (i = 0; i < self->count; i++) {
        if (self->bytes_written + 1 > self->size) {
            err = -4;
            goto bail;
        }
        *buffer++ = self->bits[i];
        self->bytes_written += 1;
    }
bail:
    return err;
}

int bpcc_calc_size(Mp4Atom *s)
{
    int err;
    Mp4J2kBpcc *self = (Mp4J2kBpcc *)s;
    err = mp4_calc_base_size(s);
    if (err)
        goto bail;
    self->size += self->count;
bail:
    return err;
}

int bpcc_add_bits(Mp4J2kBpcc *self, u8 bits)
{
    int err;
    err = 0;
    self->count++;
    self->bits = (u32 *)mp4_realloc(self->bits, self->count);
    if (self->bits == 0) {
        err = -3;
        goto bail;
    }
    self->bits[self->count - 1] = bits;
bail:
    return err;
}
