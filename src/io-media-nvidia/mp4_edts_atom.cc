/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls */
/* asmtree-syms: s_082b3278=0x082b3278 */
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

struct Mp4EditListAtom : Mp4Atom {
    u32 version;
    u32 flags;
    void *pad[4];
    int (*get_effective_duration)(Mp4EditListAtom *self, u32 *out);
};

struct Mp4EditAtom : Mp4Atom {
    int (*add_atom)(Mp4EditAtom *self, Mp4Atom *atom);
    int (*get_effective_duration)(Mp4EditAtom *self, u32 *out);
    void *atom_list;
    Mp4Atom *edit_list;
};

extern const char s_082b3278[] __asm__("s_082b3278");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");
int mp4_create_base_atom(Mp4Atom *self) __asm__("FUN_08136540");
int mp4_make_list(void **list) __asm__("FUN_08133900");
int mp4_serialize_base_fields(Mp4Atom *self, char *buffer) __asm__("FUN_08137300");
int mp4_calc_base_size(Mp4Atom *self) __asm__("FUN_08137500");
int mp4_list_add(void *item, void *list) __asm__("FUN_08133780");
int mp4_list_destroy(void *list) __asm__("FUN_08133840");
int mp4_list_entry(void *list, u32 index, void **out) __asm__("FUN_081338a0");
int mp4_list_count(void *list, u32 *out) __asm__("FUN_08133960");

void edts_destroy(Mp4Atom *s) __asm__("FUN_0813b580");
int edts_get_effective_duration(Mp4EditAtom *self, u32 *out) __asm__("FUN_0813b660");
int edts_add_atom(Mp4EditAtom *self, Mp4Atom *atom) __asm__("FUN_0813b680");
int edts_serialize(Mp4Atom *s, char *buffer) __asm__("FUN_0813b700");
int edts_calc_size(Mp4Atom *s) __asm__("FUN_0813b7c0");
int edts_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_0813b880");

int mp4_create_edts_atom(Mp4EditAtom **outAtom) __asm__("FUN_0813b4c0");
int mp4_create_edts_atom(Mp4EditAtom **outAtom)
{
    int err;
    Mp4EditAtom *self;
    self = (Mp4EditAtom *)mp4_calloc(sizeof(Mp4EditAtom));
    if (self == 0) {
        err = -3;
        goto bail;
    }
    err = mp4_create_base_atom(self);
    if (err) {
        mp4_free(self);
        goto bail;
    }
    self->type = 0x65647473;
    self->name = s_082b3278;
    self->create_from = edts_read;
    self->destroy = edts_destroy;
    self->add_atom = edts_add_atom;
    err = mp4_make_list(&self->atom_list);
    if (err) {
        mp4_free(self);
        goto bail;
    }
    self->calc_size = edts_calc_size;
    self->serialize = edts_serialize;
    self->get_effective_duration = edts_get_effective_duration;
    *outAtom = self;
bail:
    return err;
}

void edts_destroy(Mp4Atom *s)
{
    int err;
    Mp4EditAtom *self;
    u32 i;
    err = 0;
    self = (Mp4EditAtom *)s;
    if (self == 0) {
        err = -2;
        goto bail;
    }
    if (self->atom_list) {
        u32 atomListSize;
        err = mp4_list_count(self->atom_list, &atomListSize);
        if (err)
            goto bail;
        for (i = 0; i < atomListSize; i++) {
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

int edts_get_effective_duration(Mp4EditAtom *self, u32 *out)
{
    int err;
    Mp4EditListAtom *elst;
    if (out == 0) {
        err = -2;
        goto bail;
    }
    elst = (Mp4EditListAtom *)self->edit_list;
    err = elst->get_effective_duration(elst, out);
bail:
    return err;
}

int edts_add_atom(Mp4EditAtom *self, Mp4Atom *atom)
{
    int err;
    err = mp4_list_add(atom, self->atom_list);
    if (atom->type == 0x656c7374) {
        if (self->edit_list) {
            err = -8;
            goto bail;
        }
        self->edit_list = atom;
    }
bail:
    return err;
}

int edts_serialize(Mp4Atom *s, char *buffer)
{
    int err;
    Mp4EditAtom *self = (Mp4EditAtom *)s;
    err = 0;
    err = mp4_serialize_base_fields(s, buffer);
    if (err)
        goto bail;
    buffer += self->bytes_written;
    if (self->atom_list) {
        u32 count;
        u32 i;
        err = mp4_list_count(self->atom_list, &count);
        if (err)
            goto bail;
        for (i = 0; i < count; i++) {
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

int edts_calc_size(Mp4Atom *s)
{
    int err;
    Mp4EditAtom *self = (Mp4EditAtom *)s;
    err = mp4_calc_base_size(s);
    if (err)
        goto bail;
    if (self->atom_list) {
        u32 count;
        u32 i;
        err = mp4_list_count(self->atom_list, &count);
        if (err)
            goto bail;
        for (i = 0; i < count; i++) {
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
