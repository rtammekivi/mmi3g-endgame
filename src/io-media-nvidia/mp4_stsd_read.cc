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

struct gq_Stsd : gq_Atom {
    u32 version;
    u32 flags;
    int (*addEntry)(gq_Stsd *self, gq_Atom *entry);
    u32 (*getEntryCount)(gq_Stsd *self);
    int (*getEntry)(gq_Stsd *self, u32 entryNumber, gq_Atom **outEntry);
    void *atomList;
};

extern const char s_082bc1b4[] __asm__("s_082bc1b4");
extern u32 s_0837a48c[] __asm__("s_0837a48c");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
int mp4_create_full_atom(gq_Atom *a) __asm__("FUN_081365c0");
int mp4_serialize_full_fields(gq_Atom *self, char *buffer) __asm__("FUN_081373a0");
int mp4_calc_full_size(gq_Atom *self) __asm__("FUN_08137520");
int mp4_parse_atom_proto(gq_Stream *is, u32 *protoList, u32 defaultAtom, gq_Atom **outAtom) __asm__("FUN_08137060");
int mp4_list_add(void *item, void *list) __asm__("FUN_08133780");
int mp4_list_destroy(void *list) __asm__("FUN_08133840");
int mp4_list_entry(void *list, u32 index, void **out) __asm__("FUN_081338a0");
int mp4_list_create(void **out) __asm__("FUN_08133900");
int mp4_list_count(void *list, u32 *out) __asm__("FUN_08133960");

void gq_stsd_destroy(gq_Atom *s) __asm__("FUN_0821d5c0");
int gq_stsd_add_entry(gq_Stsd *self, gq_Atom *entry) __asm__("FUN_0821d6a0");
int gq_stsd_serialize(gq_Atom *s, char *buffer) __asm__("FUN_0821d6c0");
int gq_stsd_calc_size(gq_Atom *s) __asm__("FUN_0821d7c0");
u32 gq_stsd_get_entry_count(gq_Stsd *self) __asm__("FUN_0821d880");
int gq_stsd_get_entry(gq_Stsd *self, u32 entryNumber, gq_Atom **outEntry) __asm__("FUN_0821d8c0");
int gq_stsd_read(gq_Atom *s, gq_Atom *proto, gq_Stream *is) __asm__("FUN_0821d920");

static inline int gq_stsd_add_atom(gq_Stsd *self, gq_Atom *atom)
{
    int err;
    err = mp4_list_add(atom, self->atomList);
    return err;
}

static inline u32 gq_count(gq_Stsd *self)
{
    u32 entryCount = 0;
    if (mp4_list_count(self->atomList, &entryCount))
        return 0;
    return entryCount;
}

int gq_stsd_get_entry(gq_Stsd *self, u32 entryNumber, gq_Atom **outEntry)
{
    int err;
    u32 entryCount;
    err = 0;
    entryCount = gq_count(self);
    if ((entryNumber == 0) || (entryNumber > entryCount))
        BAILWITHERROR(-2)
    err = mp4_list_entry(self->atomList, entryNumber - 1, (void **)outEntry);
    if (err)
        goto bail;
bail:
    return err;
}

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

int gq_stsd_read(gq_Atom *s, gq_Atom *proto, gq_Stream *is)
{
    int err;
    u32 entryCount;
    u32 i;
    gq_Stsd *self = (gq_Stsd *)s;
    err = -2;
    if (self == 0)
        goto bail;
    err = self->super->create_from(s, proto, is);
    if (err)
        goto bail;
    GET32_V(entryCount)
    for (i = 0; i < entryCount; i++) {
        gq_Atom *atom;
        err = mp4_parse_atom_proto(is, s_0837a48c, 0x21676e72, &atom);
        if (err)
            goto bail;
        self->bytes_read += atom->size;
        err = gq_stsd_add_atom(self, atom);
        if (err)
            goto bail;
    }
    if (self->bytes_read != self->size)
        BAILWITHERROR(-6)
bail:
    return err;
}
