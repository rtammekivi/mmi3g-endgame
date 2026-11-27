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

struct gq_Stss : gq_Atom {
    u32 version;
    u32 flags;
    int (*addSamples)(gq_Stss *self, u32 beginningSampleNumber, u32 sampleCount, char **syncSamplesH);
    int (*isSyncSample)(gq_Atom *self, u32 sampleNumber, u32 *outSync);
    unsigned long entryCount;
    gq_au32 *sampleNumbers;
    u32 nonSyncFlag;
};

extern const char s_082bc13c[] __asm__("s_082bc13c");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void *mp4_realloc(void *p, u32 n) __asm__("FUN_0816ff00");
void mp4_free(void *p) __asm__("FUN_0816ff20");
int mp4_create_full_atom(gq_Atom *a) __asm__("FUN_081365c0");
int mp4_serialize_full_fields(gq_Atom *self, char *buffer) __asm__("FUN_081373a0");
int mp4_calc_full_size(gq_Atom *self) __asm__("FUN_08137520");
int mp4_handle_size(char **h, u32 *out) __asm__("FUN_081348a0");

void gq_stss_destroy(gq_Atom *s) __asm__("FUN_0821b2c0");
int gq_stss_is_sync(gq_Atom *s, u32 sampleNumber, u32 *outSync) __asm__("FUN_0821b340");
int gq_stss_add_samples(gq_Stss *self, u32 beginningSampleNumber, u32 sampleCount, char **syncSamplesH) __asm__("FUN_0821b3c0");
int gq_stss_serialize(gq_Atom *s, char *buffer) __asm__("FUN_0821b4e0");
int gq_stss_calc_size(gq_Atom *s) __asm__("FUN_0821b5c0");
int gq_stss_read(gq_Atom *s, gq_Atom *proto, gq_Stream *is) __asm__("FUN_0821b600");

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

int gq_stss_read(gq_Atom *s, gq_Atom *proto, gq_Stream *is)
{
    int err;
    u32 entries;
    gq_au32 *p;
    gq_Stss *self = (gq_Stss *)s;
    err = -2;
    if (self == 0)
        goto bail;
    err = self->super->create_from(s, proto, is);
    if (err)
        goto bail;
    GET32(entryCount)
    self->sampleNumbers = (gq_au32 *)mp4_calloc((self->entryCount + 1) * sizeof(u32));
    if (self->sampleNumbers == 0)
        BAILWITHERROR(-3)
    for (entries = 0, p = self->sampleNumbers; entries < self->entryCount; entries++, p++) {
        u32 sampleNumber;
        GET32_V(sampleNumber)
        *p = sampleNumber;
    }
bail:
    return err;
}
