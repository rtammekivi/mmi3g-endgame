/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memcpy=0x0804524c */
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

struct Mp4H263SampleEntry : Mp4Atom {
    u32 data_ref_index;
    char reserved_6[6];
    char reserved_16[16];
    u32 width;
    u32 height;
    char reserved_4_0[4];
    char reserved_4_1[4];
    char reserved_4_2[4];
    char reserved_2_0[2];
    char reserved_32[32];
    char reserved_2_1[2];
    char reserved_2_2[2];
    Mp4Atom *d263;
};

extern const char s_h263_name[] __asm__("s_082b3198");

extern "C" void *memcpy(void *d, const void *s, u32 n);
void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");
int mp4_create_base_atom(Mp4Atom *self) __asm__("FUN_08136540");
int mp4_serialize_base_fields(Mp4Atom *self, char *buffer) __asm__("FUN_08137300");
int mp4_calc_base_size(Mp4Atom *self) __asm__("FUN_08137500");

void mp4_h263_destroy(Mp4Atom *s) __asm__("FUN_08139c20");
int mp4_h263_serialize(Mp4Atom *s, char *buffer) __asm__("FUN_08139ca0");
int mp4_h263_calc_size(Mp4Atom *s) __asm__("FUN_08139ea0");
int mp4_h263_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_08139f00");

int mp4_create_h263_sample_entry(Mp4H263SampleEntry **out) __asm__("FUN_08139b80");
int mp4_create_h263_sample_entry(Mp4H263SampleEntry **out)
{
    int err;
    Mp4H263SampleEntry *self;
    self = (Mp4H263SampleEntry *)mp4_calloc(sizeof(Mp4H263SampleEntry));
    if (self == 0) {
        err = -3;
        goto bail;
    }
    err = mp4_create_base_atom(self);
    if (err) {
        mp4_free(self);
        goto bail;
    }
    self->type = 0x73323633;
    self->name = s_h263_name;
    self->create_from = mp4_h263_read;
    self->destroy = mp4_h263_destroy;
    self->calc_size = mp4_h263_calc_size;
    self->serialize = mp4_h263_serialize;
    *out = self;
bail:
    return err;
}

void mp4_h263_destroy(Mp4Atom *s)
{
    Mp4H263SampleEntry *self;
    self = (Mp4H263SampleEntry *)s;
    if (self == 0)
        goto bail;
    if (self->d263) {
        self->d263->destroy(self->d263);
        self->d263 = 0;
    }
    if (self->super)
        self->super->destroy(s);
bail:
    return;
}

#define PUT_CHECK(n) \
    if (self->bytes_written + (n) > self->size) { \
        err = -4; \
        goto bail; \
    }

#define PUT16(m) \
    PUT_CHECK(2) \
    *buffer++ = (self->m >> 8) & 0xff; \
    *buffer++ = self->m & 0xff; \
    self->bytes_written += 2;

#define PUTBYTES(src, n) \
    PUT_CHECK(n) \
    memcpy(buffer, src, n); \
    buffer += n; \
    self->bytes_written += n;

int mp4_h263_serialize(Mp4Atom *s, char *buffer)
{
    int err;
    Mp4H263SampleEntry *self;
    self = (Mp4H263SampleEntry *)s;
    err = mp4_serialize_base_fields(s, buffer);
    if (err)
        goto bail;
    buffer += self->bytes_written;
    PUTBYTES(self->reserved_6, 6)
    PUT16(data_ref_index)
    PUTBYTES(self->reserved_16, 16)
    PUT16(width)
    PUT16(height)
    PUTBYTES(self->reserved_4_0, 4)
    PUTBYTES(self->reserved_4_1, 4)
    PUTBYTES(self->reserved_4_2, 4)
    PUTBYTES(self->reserved_2_0, 2)
    PUTBYTES(self->reserved_32, 32)
    PUTBYTES(self->reserved_2_1, 2)
    PUTBYTES(self->reserved_2_2, 2)
    if (self->d263) {
        PUT_CHECK(self->d263->size)
        err = self->d263->serialize(self->d263, buffer);
        if (err)
            goto bail;
        self->bytes_written += self->d263->bytes_written;
    }
bail:
    return err;
}

int mp4_h263_calc_size(Mp4Atom *s)
{
    int err;
    Mp4H263SampleEntry *self;
    self = (Mp4H263SampleEntry *)s;
    err = mp4_calc_base_size(s);
    if (err)
        goto bail;
    self->size += 64;
    if (self->d263) {
        err = self->d263->calc_size(self->d263);
        if (err)
            goto bail;
        self->size += self->d263->size;
    }
bail:
    return err;
}
