/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls */
/* asmtree-syms: s_082b32d8=0x082b32d8 */
typedef unsigned u32;
typedef unsigned char u8;

struct Mp4Stream;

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

struct Mp4Dref : Mp4Atom {
    u32 version;
    u32 flags;
    void *add_data_entry;
    int (*get_offset)(Mp4Dref *self, u32 index, u32 *out);
    int (*add_sample_ref)(Mp4Dref *self, void *x, u32 index, unsigned long long offset, char **h);
    int (*add_samples)(Mp4Dref *self, void *x, u32 index, char **h);
};

struct Mp4Dinf : Mp4Atom {
    int (*get_offset)(Mp4Dinf *self, u32 index, u32 *out);
    int (*add_sample_ref)(Mp4Dinf *self, void *x, u32 index, unsigned long long offset, char **h);
    int (*add_samples)(Mp4Dinf *self, void *x, u32 index, char **h);
    int (*add_atom)(Mp4Dinf *self, Mp4Atom *atom);
    Mp4Dref *dref;
    void *atom_list;
};

extern const char s_082b32d8[] __asm__("s_082b32d8");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");
int mp4_create_base_atom(Mp4Atom *a) __asm__("FUN_08136540");
int mp4_serialize_base_fields(Mp4Atom *self, char *buffer) __asm__("FUN_08137300");
int mp4_calc_base_size(Mp4Atom *self) __asm__("FUN_08137500");
int mp4_list_add(void *item, void *list) __asm__("FUN_08133780");
int mp4_list_destroy(void *list) __asm__("FUN_08133840");
int mp4_list_entry(void *list, u32 index, void **out) __asm__("FUN_081338a0");
int mp4_list_create(void **out) __asm__("FUN_08133900");
int mp4_list_count(void *list, u32 *out) __asm__("FUN_08133960");

void dinf_destroy(Mp4Atom *s) __asm__("FUN_0813cdc0");
int dinf_get_offset(Mp4Dinf *self, u32 index, u32 *out) __asm__("FUN_0813cea0");
int dinf_add_sample_ref(Mp4Dinf *self, void *x, u32 index, unsigned long long offset, char **h) __asm__("FUN_0813cee0");
int dinf_add_samples(Mp4Dinf *self, void *x, u32 index, char **h) __asm__("FUN_0813cf20");
int dinf_add_atom(Mp4Dinf *self, Mp4Atom *atom) __asm__("FUN_0813cf60");
int dinf_serialize(Mp4Atom *s, char *buffer) __asm__("FUN_0813cfe0");
int dinf_calc_size(Mp4Atom *s) __asm__("FUN_0813d0a0");
int dinf_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_0813d160");

int mp4_create_dinf_atom(Mp4Dinf **outAtom) __asm__("FUN_0813cce0");
int mp4_create_dinf_atom(Mp4Dinf **outAtom)
{
    int err;
    Mp4Dinf *self;
    self = (Mp4Dinf *)mp4_calloc(sizeof(Mp4Dinf));
    if (self == 0) {
        err = -3;
        goto bail;
    }
    err = mp4_create_base_atom(self);
    if (err) {
        mp4_free(self);
        goto bail;
    }
    self->type = 0x64696e66;
    self->name = s_082b32d8;
    self->create_from = dinf_read;
    self->destroy = dinf_destroy;
    err = mp4_list_create(&self->atom_list);
    if (err) {
        mp4_free(self);
        goto bail;
    }
    self->calc_size = dinf_calc_size;
    self->serialize = dinf_serialize;
    self->get_offset = dinf_get_offset;
    self->add_samples = dinf_add_samples;
    self->add_atom = dinf_add_atom;
    self->add_sample_ref = dinf_add_sample_ref;
    *outAtom = self;
bail:
    return err;
}

void dinf_destroy(Mp4Atom *s)
{
    int err;
    Mp4Dinf *self;
    u32 i;
    err = 0;
    self = (Mp4Dinf *)s;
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

int dinf_get_offset(Mp4Dinf *self, u32 index, u32 *out)
{
    int err;
    Mp4Dref *dref;
    dref = self->dref;
    if (dref == 0) {
        err = -8;
        goto bail;
    }
    if (index == 0) {
        err = -2;
        goto bail;
    }
    err = dref->get_offset(dref, index, out);
bail:
    return err;
}

int dinf_add_sample_ref(Mp4Dinf *self, void *x, u32 index, unsigned long long offset, char **h)
{
    int err;
    Mp4Dref *dref;
    dref = self->dref;
    if (dref == 0) {
        err = -8;
        goto bail;
    }
    if (index == 0) {
        err = -2;
        goto bail;
    }
    err = dref->add_sample_ref(dref, x, index, offset, h);
bail:
    return err;
}

int dinf_add_samples(Mp4Dinf *self, void *x, u32 index, char **h)
{
    int err;
    Mp4Dref *dref;
    dref = self->dref;
    if (dref == 0) {
        err = -8;
        goto bail;
    }
    if (index == 0) {
        err = -2;
        goto bail;
    }
    err = dref->add_samples(dref, x, index, h);
bail:
    return err;
}

int dinf_add_atom(Mp4Dinf *self, Mp4Atom *atom)
{
    int err;
    err = mp4_list_add(atom, self->atom_list);
    if (err)
        goto bail;
    if (atom->type == 0x64726566) {
        if (self->dref) {
            err = -6;
            goto bail;
        }
        self->dref = (Mp4Dref *)atom;
    }
bail:
    return err;
}

int dinf_serialize(Mp4Atom *s, char *buffer)
{
    int err;
    Mp4Dinf *self = (Mp4Dinf *)s;
    err = mp4_serialize_base_fields(s, buffer);
    if (err)
        goto bail;
    buffer += self->bytes_written;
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

int dinf_calc_size(Mp4Atom *s)
{
    int err;
    Mp4Dinf *self = (Mp4Dinf *)s;
    err = mp4_calc_base_size(s);
    if (err)
        goto bail;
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
