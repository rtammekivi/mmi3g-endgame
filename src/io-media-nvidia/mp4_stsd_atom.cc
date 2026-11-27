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

int mp4_create_stsd_atom(gq_Stsd **outAtom) __asm__("FUN_0821d520");
int mp4_create_stsd_atom(gq_Stsd **outAtom)
{
    int err;
    gq_Stsd *self;
    self = (gq_Stsd *)mp4_calloc(sizeof(gq_Stsd));
    if (self == 0)
        BAILWITHERROR(-3)
    err = mp4_create_full_atom(self);
    if (err)
        goto bail;
    err = mp4_list_create(&self->atomList);
    if (err)
        goto bail;
    self->type = 0x73747364;
    self->name = s_082bc1b4;
    self->create_from = gq_stsd_read;
    self->destroy = gq_stsd_destroy;
    self->calc_size = gq_stsd_calc_size;
    self->serialize = gq_stsd_serialize;
    self->addEntry = gq_stsd_add_entry;
    self->getEntryCount = gq_stsd_get_entry_count;
    self->getEntry = gq_stsd_get_entry;
    *outAtom = self;
bail:
    return err;
}

void gq_stsd_destroy(gq_Atom *s)
{
    int err;
    gq_Stsd *self;
    u32 i;
    err = 0;
    self = (gq_Stsd *)s;
    if (self == 0)
        BAILWITHERROR(-2)
    if (self->atomList) {
        u32 count;
        err = mp4_list_count(self->atomList, &count);
        if (err)
            goto bail;
        for (i = 0; i < count; i++) {
            gq_Atom *a;
            err = mp4_list_entry(self->atomList, i, (void **)&a);
            if (err)
                goto bail;
            if (a)
                a->destroy(a);
        }
        err = mp4_list_destroy(self->atomList);
        if (err)
            goto bail;
    }
    if (self->super)
        self->super->destroy(s);
bail:
    return;
}

static inline int gq_stsd_add_atom(gq_Stsd *self, gq_Atom *atom)
{
    int err;
    err = mp4_list_add(atom, self->atomList);
    return err;
}

int gq_stsd_add_entry(gq_Stsd *self, gq_Atom *entry)
{
    int err;
    err = gq_stsd_add_atom(self, entry);
    if (err)
        goto bail;
bail:
    return err;
}

#define PUT32_V(v) \
    if (self->bytes_written + 4 > self->size) \
        BAILWITHERROR(-4) \
    *buffer++ = (v) >> 24; \
    *buffer++ = (v) >> 16; \
    *buffer++ = (v) >> 8; \
    *buffer++ = (v); \
    self->bytes_written += 4

int gq_stsd_serialize(gq_Atom *s, char *buffer)
{
    int err;
    u32 entryCount;
    gq_Stsd *self = (gq_Stsd *)s;
    err = 0;
    err = mp4_serialize_full_fields(s, buffer);
    if (err)
        goto bail;
    buffer += self->bytes_written;
    err = mp4_list_count(self->atomList, &entryCount);
    if (err)
        goto bail;
    PUT32_V(entryCount);
    if (self->atomList) {
        u32 n;
        u32 i;
        err = mp4_list_count(self->atomList, &n);
        if (err)
            goto bail;
        for (i = 0; i < n; i++) {
            gq_Atom *a;
            err = mp4_list_entry(self->atomList, i, (void **)&a);
            if (err)
                goto bail;
            if (a) {
                if (self->bytes_written + a->size > self->size) {
                    err = -4;
                    goto bail;
                }
                err = a->serialize(a, buffer);
                if (err)
                    goto bail;
                self->bytes_written += a->bytes_written;
                buffer += a->bytes_written;
            }
        }
    }
bail:
    return err;
}

int gq_stsd_calc_size(gq_Atom *s)
{
    int err;
    gq_Stsd *self = (gq_Stsd *)s;
    err = 0;
    err = mp4_calc_full_size(s);
    if (err)
        goto bail;
    self->size += 4;
    if (self->atomList) {
        u32 n;
        u32 i;
        err = mp4_list_count(self->atomList, &n);
        if (err)
            goto bail;
        for (i = 0; i < n; i++) {
            gq_Atom *a;
            err = mp4_list_entry(self->atomList, i, (void **)&a);
            if (err)
                goto bail;
            if (a) {
                err = a->calc_size(a);
                if (err)
                    goto bail;
                self->size += a->size;
            }
        }
    }
bail:
    return err;
}
