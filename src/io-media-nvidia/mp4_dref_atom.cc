/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls */
/* asmtree-syms: s_082b32c8=0x082b32c8 */
typedef unsigned u32;
typedef unsigned char u8;

struct Mp4Stream {
    u32 available;
    u32 available_hi;
    u32 indent;
    char pad[32];
    u8 *ptr;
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

struct Mp4DataEntry : Mp4Atom {
    u32 version;
    u32 flags;
    int (*get_offset)(Mp4DataEntry *self, u32 *out);
    int (*add_sample_ref)(Mp4DataEntry *self, unsigned long long offset, char **h);
    int (*add_samples)(Mp4DataEntry *self, char **h);
};

struct Mp4Dref : Mp4Atom {
    u32 version;
    u32 flags;
    int (*add_data_entry)(Mp4Dref *self, Mp4Atom *entry);
    int (*get_offset)(Mp4Dref *self, u32 index, u32 *out);
    int (*add_sample_ref)(Mp4Dref *self, void *x, u32 index, unsigned long long offset, char **h);
    int (*add_samples)(Mp4Dref *self, void *x, u32 index, char **h);
    u32 (*get_entry_count)(Mp4Dref *self);
    int (*get_entry)(Mp4Dref *self, u32 index, Mp4DataEntry **out);
    void *atom_list;
};

extern const char s_082b32c8[] __asm__("s_082b32c8");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");
int mp4_create_full_atom(Mp4Atom *a) __asm__("FUN_081365c0");
int mp4_serialize_full_fields(Mp4Atom *self, char *buffer) __asm__("FUN_081373a0");
int mp4_calc_full_size(Mp4Atom *self) __asm__("FUN_08137520");
int mp4_parse_atom(Mp4Stream *is, Mp4Atom **outAtom) __asm__("FUN_081374e0");
int mp4_list_add(void *item, void *list) __asm__("FUN_08133780");
int mp4_list_destroy(void *list) __asm__("FUN_08133840");
int mp4_list_entry(void *list, u32 index, void **out) __asm__("FUN_081338a0");
int mp4_list_create(void **out) __asm__("FUN_08133900");
int mp4_list_count(void *list, u32 *out) __asm__("FUN_08133960");
int mp4_create_url(Mp4DataEntry **out) __asm__("FUN_0813d660");

void dref_destroy(Mp4Atom *s) __asm__("FUN_0813c620");
u32 dref_get_entry_count(Mp4Dref *self) __asm__("FUN_0813c700");
int dref_get_entry(Mp4Dref *self, u32 index, Mp4DataEntry **out) __asm__("FUN_0813c740");
int dref_get_offset(Mp4Dref *self, u32 index, u32 *out) __asm__("FUN_0813c7e0");
int dref_add_sample_ref(Mp4Dref *self, void *x, u32 index, unsigned long long offset, char **h) __asm__("FUN_0813c880");
int dref_add_samples(Mp4Dref *self, void *x, u32 index, char **h) __asm__("FUN_0813c920");
int dref_serialize(Mp4Atom *s, char *buffer) __asm__("FUN_0813c9c0");
int dref_calc_size(Mp4Atom *s) __asm__("FUN_0813cb00");
int dref_add_data_entry(Mp4Dref *self, Mp4Atom *entry) __asm__("FUN_0813cbc0");
int dref_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_0813cbe0");

int mp4_create_dref_atom(Mp4Dref **outAtom) __asm__("FUN_0813c540");
int mp4_create_dref_atom(Mp4Dref **outAtom)
{
    int err;
    Mp4Dref *self;
    self = (Mp4Dref *)mp4_calloc(sizeof(Mp4Dref));
    if (self == 0) {
        err = -3;
        goto bail;
    }
    err = mp4_create_full_atom(self);
    if (err) {
        mp4_free(self);
        goto bail;
    }
    err = mp4_list_create(&self->atom_list);
    if (err) {
        mp4_free(self);
        goto bail;
    }
    self->type = 0x64726566;
    self->name = s_082b32c8;
    self->create_from = dref_read;
    self->add_data_entry = dref_add_data_entry;
    self->destroy = dref_destroy;
    self->calc_size = dref_calc_size;
    self->serialize = dref_serialize;
    self->get_offset = dref_get_offset;
    self->add_samples = dref_add_samples;
    self->get_entry_count = dref_get_entry_count;
    self->get_entry = dref_get_entry;
    self->add_sample_ref = dref_add_sample_ref;
    *outAtom = self;
bail:
    return err;
}

void dref_destroy(Mp4Atom *s)
{
    int err;
    Mp4Dref *self;
    u32 i;
    err = 0;
    self = (Mp4Dref *)s;
    if (self == 0) {
        err = -2;
        goto bail;
    }
    if (self->atom_list) {
        u32 count;
        err = mp4_list_count(self->atom_list, &count);
        if (err)
            goto bail;
        for (i = 0; i < count; i++) {
            Mp4Atom *a;
            err = mp4_list_entry(self->atom_list, i, (void **)&a);
            if (err)
                goto bail;
            if (a)
                a->destroy(a);
        }
        err = mp4_list_destroy(self->atom_list);
        if (err)
            goto bail;
    }
    if (self->super)
        self->super->destroy(s);
bail:
    return;
}
