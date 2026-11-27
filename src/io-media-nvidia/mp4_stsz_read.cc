/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls */
typedef unsigned u32;
typedef unsigned char u8;
typedef unsigned long long u64;
typedef u32 __attribute__((may_alias)) gq_au32;

#define BAILWITHERROR(v) { err = (v); goto bail; }

struct gq_Stream {
    u32 available;
    u32 available_hi;
    char pad8[36];
    u32 ptr;
};

struct gq_Atom {
    u32 type;
    u8 uuid[16];
    u32 size;
    u64 size64;
    u32 bytes_read;
    u32 bytes_written;
    const char *name;
    gq_Atom *super;
    int (*create_from)(gq_Atom *self, gq_Atom *proto, gq_Stream *is);
    const char *(*get_name)(gq_Atom *self);
    int (*serialize)(gq_Atom *self, char *buf);
    int (*calc_size)(gq_Atom *self);
    void (*destroy)(gq_Atom *self);
};

struct gq_Stsz : gq_Atom {
    u32 version;
    u32 flags;
    int (*getSampleSize)(gq_Atom *self, u32 sampleNumber, u32 *outSize);
    int (*getSampleSizeAndOffset)(gq_Atom *self, u32 sampleNumber, u32 *outSize, u32 startingSampleNumber,
                                  u32 *outOffsetSize);
    int (*addSamples)(gq_Stsz *self, u32 sampleCount, char **sizesH);
    unsigned long sampleSize;
    unsigned long sampleCount;
    u32 *sizes;
};

extern const char s_082bc1a8[] __asm__("s_082bc1a8");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");
void *mp4_memcpy(void *d, const void *s, u32 n) __asm__("memcpy");
int mp4_create_full_atom(gq_Atom *a) __asm__("FUN_081365c0");
int mp4_serialize_full_fields(gq_Atom *self, char *buffer) __asm__("FUN_081373a0");
int mp4_calc_full_size(gq_Atom *self) __asm__("FUN_08137520");
int mp4_handle_size(char **h, u32 *out) __asm__("FUN_081348a0");

void gq_stsz_destroy(gq_Atom *s) __asm__("FUN_0821cf40");
int gq_stsz_add_samples(gq_Stsz *self, u32 sampleCount, char **sizesH) __asm__("FUN_0821cfc0");
int gq_stsz_get_sample_size(gq_Atom *s, u32 sampleNumber, u32 *outSize) __asm__("FUN_0821d140");
int gq_stsz_get_size_and_offset(gq_Atom *s, u32 sampleNumber, u32 *outSize, u32 startingSampleNumber,
                                u32 *outOffsetSize) __asm__("FUN_0821d1c0");
int gq_stsz_serialize(gq_Atom *s, char *buffer) __asm__("FUN_0821d280");
int gq_stsz_calc_size(gq_Atom *s) __asm__("FUN_0821d380");
int gq_stsz_read(gq_Atom *s, gq_Atom *proto, gq_Stream *is) __asm__("FUN_0821d3c0");

#define PUT32(member) \
    if (self->bytes_written + 4 > self->size) \
        BAILWITHERROR(-4) \
    *buffer++ = self->member >> 24; \
    *buffer++ = self->member >> 16; \
    *buffer++ = self->member >> 8; \
    *buffer++ = self->member; \
    self->bytes_written += 4

#define PUT32_V(v) \
    if (self->bytes_written + 4 > self->size) \
        BAILWITHERROR(-4) \
    *buffer++ = (v) >> 24; \
    *buffer++ = (v) >> 16; \
    *buffer++ = (v) >> 8; \
    *buffer++ = (v); \
    self->bytes_written += 4

int gq_stsz_serialize(gq_Atom *s, char *buffer)
{
    int err;
    u32 i;
    gq_Stsz *self = (gq_Stsz *)s;
    err = 0;
    err = mp4_serialize_full_fields(s, buffer);
    if (err)
        goto bail;
    buffer += self->bytes_written;
    PUT32(sampleSize);
    PUT32(sampleCount);
    if (self->sampleSize == 0) {
        for (i = 0; i < self->sampleCount; i++) {
            PUT32_V(self->sizes[i]);
        }
    }
bail:
    return err;
}

int gq_stsz_calc_size(gq_Atom *s)
{
    int err;
    gq_Stsz *self = (gq_Stsz *)s;
    err = 0;
    err = mp4_calc_full_size(s);
    if (err)
        goto bail;
    self->size += 8;
    if (self->sampleSize == 0)
        self->size += (4 * self->sampleCount);
bail:
    return err;
}

#define GET32(member) \
    { \
        u8 *d_ = (u8 *)&self->member; \
        d_[0] = ((u8 *)is->ptr)[3]; \
        d_[1] = ((u8 *)is->ptr)[2]; \
        d_[2] = ((u8 *)is->ptr)[1]; \
        d_[3] = ((u8 *)is->ptr)[0]; \
    } \
    is->ptr += 4; \
    is->available -= 4; \
    self->bytes_read += 4;

#define GET32_V(dst) \
    { \
        u8 *d_ = (u8 *)&dst; \
        d_[0] = ((u8 *)is->ptr)[3]; \
        d_[1] = ((u8 *)is->ptr)[2]; \
        d_[2] = ((u8 *)is->ptr)[1]; \
        d_[3] = ((u8 *)is->ptr)[0]; \
    } \
    is->ptr += 4; \
    is->available -= 4; \
    self->bytes_read += 4;

int gq_stsz_read(gq_Atom *s, gq_Atom *proto, gq_Stream *is)
{
    int err;
    u32 entries;
    gq_au32 *p;
    gq_Stsz *self = (gq_Stsz *)s;
    err = -2;
    if (self == 0)
        goto bail;
    err = self->super->create_from(s, proto, is);
    if (err)
        goto bail;
    GET32(sampleSize)
    GET32(sampleCount)
    if (self->sampleSize == 0) {
        self->sizes = (u32 *)mp4_calloc(self->sampleCount * sizeof(u32));
        if (self->sizes == 0)
            BAILWITHERROR(-3)
        for (entries = 0, p = (gq_au32 *)self->sizes; entries < self->sampleCount; entries++, p++) {
            u32 size;
            GET32_V(size)
            *p = size;
        }
    }
bail:
    return err;
}
