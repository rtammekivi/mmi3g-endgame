/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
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
    u32 sampleSize;
    u32 sampleCount;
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

int gq_stsz_add_samples(gq_Stsz *self, u32 sampleCount, char **sizesH)
{
    int err;
    u32 *sampleSizes;
    u32 sizesCount;
    err = 0;
    sampleSizes = (u32 *)*sizesH;
    err = mp4_handle_size(sizesH, &sizesCount);
    if (err)
        goto bail;
    sizesCount /= sizeof(u32);
    if ((sizesCount > 1) || (*sampleSizes == 0) || ((self->sampleCount > 0) && (*sampleSizes != self->sampleSize))) {
        u32 *newsizes;
        if ((self->sizes == 0) && self->sampleCount) {
            u32 i;
            self->sizes = (u32 *)mp4_calloc(self->sampleCount * sizeof(u32));
            if (self->sizes == 0)
                BAILWITHERROR(-3)
            for (i = 0; i < self->sampleCount; i++)
                self->sizes[i] = self->sampleSize;
        }
        newsizes = (u32 *)mp4_calloc((sampleCount + self->sampleCount) * sizeof(u32));
        if (newsizes == 0)
            BAILWITHERROR(-3)
        mp4_memcpy(newsizes, self->sizes, self->sampleCount * sizeof(u32));
        if (sizesCount > 1)
            mp4_memcpy(newsizes + self->sampleCount, sampleSizes, sizesCount * sizeof(u32));
        else {
            u32 i;
            u32 *p;
            p = newsizes + self->sampleCount;
            for (i = 0; i < sampleCount; i++)
                *p++ = *sampleSizes;
        }
        mp4_free(self->sizes);
        self->sizes = newsizes;
        self->sampleSize = 0;
    } else {
        self->sampleSize = *sampleSizes;
    }
    self->sampleCount += sampleCount;
bail:
    return err;
}

int gq_stsz_get_sample_size(gq_Atom *s, u32 sampleNumber, u32 *outSize)
{
    int err;
    gq_Stsz *self = (gq_Stsz *)s;
    err = 0;
    if ((self == 0) || (outSize == 0) || (sampleNumber > self->sampleCount) || (sampleNumber == 0))
        BAILWITHERROR(-2)
    if (self->sampleSize) {
        *outSize = self->sampleSize;
    } else {
        *outSize = self->sizes[sampleNumber - 1];
    }
bail:
    return err;
}

int gq_stsz_get_size_and_offset(gq_Atom *s, u32 sampleNumber, u32 *outSize, u32 startingSampleNumber,
                                u32 *outOffsetSize)
{
    int err;
    gq_Stsz *self = (gq_Stsz *)s;
    err = 0;
    if ((self == 0) || (outSize == 0) || (sampleNumber > self->sampleCount) || (sampleNumber == 0))
        BAILWITHERROR(-2)
    if ((startingSampleNumber == 0) || (startingSampleNumber > sampleNumber) || (outOffsetSize == 0))
        BAILWITHERROR(-2)
    if (self->sampleSize) {
        *outSize = self->sampleSize;
        *outOffsetSize = (sampleNumber - startingSampleNumber) * self->sampleSize;
    } else {
        u32 i;
        u32 offset;
        offset = 0;
        *outSize = self->sizes[sampleNumber - 1];
        for (i = startingSampleNumber - 1; i < sampleNumber - 1; i++)
            offset += self->sizes[i];
        *outOffsetSize = offset;
    }
bail:
    return err;
}
