/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls */
typedef unsigned u32;
typedef unsigned char u8;
typedef unsigned long long u64;

struct Mp4Stream;

typedef struct Mp4Atom {
    u32 type;
    u8 uuid[16];
    u32 size;
    u64 size64;
    u32 bytes_read;
    u32 bytes_written;
    const char *name;
    struct Mp4Atom *super;
    int (*create_from)(struct Mp4Atom *self, struct Mp4Atom *proto, struct Mp4Stream *is);
    const char *(*get_name)(struct Mp4Atom *self);
    int (*serialize)(struct Mp4Atom *self, char *buf);
    int (*calc_size)(struct Mp4Atom *self);
    void (*destroy)(struct Mp4Atom *self);
} Mp4Atom;

typedef struct Mp4Tref {
    u32 type;
    u8 uuid[16];
    u32 size;
    u64 size64;
    u32 bytes_read;
    u32 bytes_written;
    const char *name;
    struct Mp4Atom *super;
    int (*create_from)(struct Mp4Atom *self, struct Mp4Atom *proto, struct Mp4Stream *is);
    const char *(*get_name)(struct Mp4Atom *self);
    int (*serialize)(struct Mp4Atom *self, char *buf);
    int (*calc_size)(struct Mp4Atom *self);
    void (*destroy)(struct Mp4Atom *self);
    int (*add_atom)(struct Mp4Tref *self, Mp4Atom *atom);
    int (*find_atom_of_type)(struct Mp4Tref *self, u32 atom_type, Mp4Atom **out);
    void *atom_list;
} Mp4Tref;

extern const char s_082bc0f4[] __asm__("s_082bc0f4");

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

void tref_destroy(Mp4Atom *s) __asm__("FUN_08218c80");
int tref_serialize(Mp4Atom *s, char *buffer) __asm__("FUN_08218d60");
int tref_calc_size(Mp4Atom *s) __asm__("FUN_08218e20");
int tref_find_atom_of_type(Mp4Tref *self, u32 atom_type, Mp4Atom **out) __asm__("FUN_08218ee0");
int tref_add_atom(Mp4Tref *self, Mp4Atom *atom) __asm__("FUN_08218f80");
int tref_read(Mp4Atom *s, Mp4Atom *proto, struct Mp4Stream *is) __asm__("FUN_08218fa0");

int mp4_create_tref_atom(Mp4Tref **outAtom) __asm__("FUN_08218bc0");
int mp4_create_tref_atom(Mp4Tref **outAtom)
{
    int err;
    Mp4Tref *self;
    self = (Mp4Tref *)mp4_calloc(sizeof(Mp4Tref));
    if (self == 0) {
        err = -3;
        goto bail;
    }
    err = mp4_create_base_atom((Mp4Atom *)self);
    if (err) {
        mp4_free(self);
        goto bail;
    }
    self->type = 0x74726566;
    self->name = s_082bc0f4;
    self->create_from = tref_read;
    self->destroy = tref_destroy;
    err = mp4_list_create(&self->atom_list);
    if (err)
        goto bail;
    self->calc_size = tref_calc_size;
    self->serialize = tref_serialize;
    self->find_atom_of_type = tref_find_atom_of_type;
    self->add_atom = tref_add_atom;
    *outAtom = self;
bail:
    return err;
}

void tref_destroy(Mp4Atom *s)
{
    int err;
    Mp4Tref *self;
    u32 i;
    err = 0;
    self = (Mp4Tref *)s;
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

int tref_serialize(Mp4Atom *s, char *buffer)
{
    int err;
    Mp4Tref *self = (Mp4Tref *)s;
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

int tref_calc_size(Mp4Atom *s)
{
    int err;
    Mp4Tref *self = (Mp4Tref *)s;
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

int tref_find_atom_of_type(Mp4Tref *self, u32 atom_type, Mp4Atom **out)
{
    int err;
    u32 entry_count;
    u32 i;
    Mp4Atom *found;
    err = 0;
    found = 0;
    err = mp4_list_count(self->atom_list, &entry_count);
    if (err)
        goto bail;
    for (i = 0; i < entry_count; i++) {
        Mp4Atom *a;
        err = mp4_list_entry(self->atom_list, i, (void **)&a);
        if (err)
            goto bail;
        if (a->type == atom_type) {
            found = a;
            break;
        }
    }
    *out = found;
bail:
    return err;
}

int tref_add_atom(Mp4Tref *self, Mp4Atom *atom)
{
    int err;
    if (self == 0) {
        err = -2;
        goto bail;
    }
    err = mp4_list_add(atom, self->atom_list);
bail:
    return err;
}
