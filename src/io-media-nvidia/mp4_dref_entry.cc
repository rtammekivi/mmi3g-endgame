/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls */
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

static inline u32 count_inline(Mp4Dref *self)
{
    u32 count = 0;
    if (mp4_list_count(self->atom_list, &count))
        return 0;
    return count;
}

int dref_get_entry(Mp4Dref *self, u32 index, Mp4DataEntry **out)
{
    int err;
    err = 0;
    if (index == 0 || out == 0 || index > count_inline(self)) {
        err = -2;
        goto bail;
    }
    {
        Mp4DataEntry *entry;
        err = mp4_list_entry(self->atom_list, index - 1, (void **)&entry);
        if (err)
            goto bail;
        *out = entry;
    }
bail:
    return err;
}

int dref_get_offset(Mp4Dref *self, u32 index, u32 *out)
{
    int err;
    err = 0;
    if (index == 0 || out == 0 || index > count_inline(self)) {
        err = -2;
        goto bail;
    }
    {
        Mp4DataEntry *entry;
        err = mp4_list_entry(self->atom_list, index - 1, (void **)&entry);
        if (err)
            goto bail;
        err = entry->get_offset(entry, out);
    }
bail:
    return err;
}

int dref_add_sample_ref(Mp4Dref *self, void *x, u32 index, unsigned long long offset, char **h)
{
    int err;
    err = 0;
    if (index == 0 || x == 0 || index > count_inline(self)) {
        err = -2;
        goto bail;
    }
    {
        Mp4DataEntry *entry;
        err = mp4_list_entry(self->atom_list, index - 1, (void **)&entry);
        if (err)
            goto bail;
        err = entry->add_sample_ref(entry, offset, h);
    }
bail:
    return err;
}

int dref_add_samples(Mp4Dref *self, void *x, u32 index, char **h)
{
    int err;
    err = 0;
    if (index == 0 || x == 0 || index > count_inline(self)) {
        err = -2;
        goto bail;
    }
    {
        Mp4DataEntry *entry;
        err = mp4_list_entry(self->atom_list, index - 1, (void **)&entry);
        if (err)
            goto bail;
        err = entry->add_samples(entry, h);
    }
bail:
    return err;
}

int dref_serialize(Mp4Atom *s, char *buffer)
{
    int err;
    u32 count;
    Mp4Dref *self = (Mp4Dref *)s;
    err = mp4_serialize_full_fields(s, buffer);
    if (err)
        goto bail;
    buffer += self->bytes_written;
    count = count_inline(self);
    if (self->bytes_written + 4 > self->size) {
        err = -4;
        goto bail;
    }
    *buffer++ = count >> 24;
    *buffer++ = count >> 16;
    *buffer++ = count >> 8;
    *buffer++ = count;
    self->bytes_written += 4;
    if (self->atom_list) {
        u32 n;
        u32 i;
        err = mp4_list_count(self->atom_list, &n);
        if (err)
            goto bail;
        for (i = 0; i < n; i++) {
            Mp4Atom *a;
            err = mp4_list_entry(self->atom_list, i, (void **)&a);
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

int dref_calc_size(Mp4Atom *s)
{
    int err;
    Mp4Dref *self = (Mp4Dref *)s;
    err = mp4_calc_full_size(s);
    if (err)
        goto bail;
    self->size += 4;
    if (self->atom_list) {
        u32 n;
        u32 i;
        err = mp4_list_count(self->atom_list, &n);
        if (err)
            goto bail;
        for (i = 0; i < n; i++) {
            Mp4Atom *a;
            err = mp4_list_entry(self->atom_list, i, (void **)&a);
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

int dref_add_data_entry(Mp4Dref *self, Mp4Atom *entry)
{
    return mp4_list_add(entry, self->atom_list);
}
