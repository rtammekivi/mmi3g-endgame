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

int mp4_create_stsz_atom(gq_Stsz **outAtom) __asm__("FUN_0821cea0");
int mp4_create_stsz_atom(gq_Stsz **outAtom)
{
    int err;
    gq_Stsz *self;
    self = (gq_Stsz *)mp4_calloc(sizeof(gq_Stsz));
    if (self == 0)
        BAILWITHERROR(-3)
    err = mp4_create_full_atom(self);
    if (err)
        goto bail;
    self->type = 0x7374737a;
    self->name = s_082bc1a8;
    self->create_from = gq_stsz_read;
    self->destroy = gq_stsz_destroy;
    self->getSampleSize = gq_stsz_get_sample_size;
    self->getSampleSizeAndOffset = gq_stsz_get_size_and_offset;
    self->calc_size = gq_stsz_calc_size;
    self->serialize = gq_stsz_serialize;
    self->addSamples = gq_stsz_add_samples;
    *outAtom = self;
bail:
    return err;
}

void gq_stsz_destroy(gq_Atom *s)
{
    int err;
    gq_Stsz *self;
    err = 0;
    self = (gq_Stsz *)s;
    if (self == 0)
        BAILWITHERROR(-2)
    if (self->sizes) {
        mp4_free(self->sizes);
        self->sizes = 0;
    }
    if (self->super)
        self->super->destroy(s);
bail:
    return;
}
