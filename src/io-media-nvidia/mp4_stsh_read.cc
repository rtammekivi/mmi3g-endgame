/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls */
typedef unsigned u32;
typedef unsigned char u8;
typedef unsigned long long u64;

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

typedef int s32;

struct gq_StshEntry {
    unsigned long shadowedSampleNumber;
    long syncSampleNumber;
};

struct gq_Stsh : gq_Atom {
    u32 version;
    u32 flags;
    unsigned long entryCount;
    void *entries;
};

extern const char s_082bc15c[] __asm__("s_082bc15c");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");
int mp4_create_full_atom(gq_Atom *a) __asm__("FUN_081365c0");
int mp4_serialize_full_fields(gq_Atom *self, char *buffer) __asm__("FUN_081373a0");
int mp4_calc_full_size(gq_Atom *self) __asm__("FUN_08137520");

void gq_stsh_destroy(gq_Atom *s) __asm__("FUN_0821b9a0");
int gq_stsh_serialize(gq_Atom *s, char *buffer) __asm__("FUN_0821ba20");
int gq_stsh_calc_size(gq_Atom *s) __asm__("FUN_0821bb20");
int gq_stsh_read(gq_Atom *s, gq_Atom *proto, gq_Stream *is) __asm__("FUN_0821bb60");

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

int gq_stsh_read(gq_Atom *s, gq_Atom *proto, gq_Stream *is)
{
    int err;
    u32 entries;
    gq_StshEntry *p;
    gq_Stsh *self = (gq_Stsh *)s;
    err = -2;
    if (self == 0)
        goto bail;
    err = self->super->create_from(s, proto, is);
    if (err)
        goto bail;
    GET32(entryCount)
    self->entries = mp4_calloc(self->entryCount * sizeof(gq_StshEntry));
    if (self->entries == 0)
        BAILWITHERROR(-3)
    p = (gq_StshEntry *)self->entries;
    for (entries = 0; entries < self->entryCount; entries++, p++) {
        u32 shadowedSampleNumber;
        s32 syncSampleNumber;
        GET32_V(shadowedSampleNumber)
        GET32_V(syncSampleNumber)
        p->shadowedSampleNumber = shadowedSampleNumber;
        p->syncSampleNumber = syncSampleNumber;
    }
bail:
    return err;
}
