/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls */
typedef unsigned u32;
typedef unsigned char u8;
typedef unsigned long long u64;

#define BAILWITHERROR(v) { err = (v); goto bail; }

struct gq_Stream {
    u32 available;
    u32 available_hi;
    char pad8[36];
    u8 *ptr;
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
    u32 shadowedSampleNumber;
    s32 syncSampleNumber;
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

int mp4_create_stsh_atom(gq_Stsh **outAtom) __asm__("FUN_0821b920");
int mp4_create_stsh_atom(gq_Stsh **outAtom)
{
    int err;
    gq_Stsh *self;
    self = (gq_Stsh *)mp4_calloc(sizeof(gq_Stsh));
    if (self == 0)
        BAILWITHERROR(-3)
    err = mp4_create_full_atom(self);
    if (err)
        goto bail;
    self->type = 0x73747368;
    self->name = s_082bc15c;
    self->create_from = gq_stsh_read;
    self->destroy = gq_stsh_destroy;
    self->calc_size = gq_stsh_calc_size;
    self->serialize = gq_stsh_serialize;
    *outAtom = self;
bail:
    return err;
}

void gq_stsh_destroy(gq_Atom *s)
{
    int err;
    gq_Stsh *self;
    err = 0;
    self = (gq_Stsh *)s;
    if (self == 0)
        BAILWITHERROR(-2)
    if (self->entries) {
        mp4_free(self->entries);
        self->entries = 0;
    }
    if (self->super)
        self->super->destroy(s);
bail:
    return;
}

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

int gq_stsh_serialize(gq_Atom *s, char *buffer)
{
    int err;
    u32 i;
    gq_StshEntry *p;
    gq_Stsh *self = (gq_Stsh *)s;
    err = 0;
    err = mp4_serialize_full_fields(s, buffer);
    if (err)
        goto bail;
    buffer += self->bytes_written;
    PUT32(entryCount);
    p = (gq_StshEntry *)self->entries;
    for (i = 0; i < self->entryCount; i++, p++) {
        PUT32_V(p->shadowedSampleNumber);
        PUT32_V(p->syncSampleNumber);
    }
bail:
    return err;
}

int gq_stsh_calc_size(gq_Atom *s)
{
    int err;
    gq_Stsh *self = (gq_Stsh *)s;
    err = 0;
    err = mp4_calc_full_size(s);
    if (err)
        goto bail;
    self->size += 4 + (8 * self->entryCount);
bail:
    return err;
}
