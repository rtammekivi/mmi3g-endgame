/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
/* asmtree-syms: s_082b30a4=0x082b306c */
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

struct Mp4J2kHdr : Mp4Atom {
    int (*add_atom)(Mp4J2kHdr *self, Mp4Atom *atom);
    Mp4Atom *ihdr;
    Mp4Atom *bpcc;
    Mp4Atom *colr;
    u32 pad[3];
    void *atom_list;
};

int mp4_serialize_base_fields(Mp4Atom *self, char *buffer) __asm__("FUN_08137300");
int mp4_parse_atom(Mp4Stream *is, Mp4Atom **outAtom) __asm__("FUN_081374e0");
int mp4_calc_base_size(Mp4Atom *self) __asm__("FUN_08137500");
int mp4_list_add(void *item, void *list) __asm__("FUN_08133780");
int mp4_list_destroy(void *list) __asm__("FUN_08133840");
int mp4_list_entry(void *list, u32 index, void **out) __asm__("FUN_081338a0");
int mp4_list_count(void *list, u32 *out) __asm__("FUN_08133960");

void j2k_hdr_destroy(Mp4Atom *s) __asm__("FUN_08137cc0");
int j2k_hdr_serialize(Mp4Atom *s, char *buffer) __asm__("FUN_08137da0");
int j2k_hdr_calc_size(Mp4Atom *s) __asm__("FUN_08137e60");
int j2k_hdr_add_atom(Mp4J2kHdr *self, Mp4Atom *atom) __asm__("FUN_08137f20");
int j2k_hdr_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_08137fe0");

void j2k_hdr_destroy(Mp4Atom *s)
{
    int err;
    Mp4J2kHdr *self;
    u32 i;
    err = 0;
    self = (Mp4J2kHdr *)s;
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

int j2k_hdr_serialize(Mp4Atom *s, char *buffer)
{
    int err;
    Mp4J2kHdr *self = (Mp4J2kHdr *)s;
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

int j2k_hdr_calc_size(Mp4Atom *s)
{
    int err;
    Mp4J2kHdr *self = (Mp4J2kHdr *)s;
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

int j2k_hdr_add_atom(Mp4J2kHdr *self, Mp4Atom *atom)
{
    int err;
    err = mp4_list_add(atom, self->atom_list);
    if (err)
        goto bail;
    switch (atom->type) {
    case 0x69686472:
        if (self->ihdr) {
            err = -6;
            goto bail;
        }
        self->ihdr = atom;
        break;
    case 0x62706363:
        if (self->bpcc) {
            err = -6;
            goto bail;
        }
        self->bpcc = atom;
        break;
    case 0x636f6c72:
        if (self->colr) {
            err = -6;
            goto bail;
        }
        self->colr = atom;
        break;
    }
bail:
    return err;
}

int j2k_hdr_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is)
{
    int err;
    Mp4J2kHdr *self = (Mp4J2kHdr *)s;
    err = 0;
    if (self == 0) {
        err = -2;
        goto bail;
    }
    err = self->super->create_from(s, proto, is);
    if (err)
        goto bail;
next:
    if (self->bytes_read < self->size) {
        Mp4Atom *atom;
        err = mp4_parse_atom(is, &atom);
        if (err)
            goto bail;
        self->bytes_read += atom->size;
        err = j2k_hdr_add_atom(self, atom);
        if (err)
            goto bail;
        goto next;
    }
    if (self->bytes_read != self->size) {
        err = -6;
        goto bail;
    }
bail:
    return err;
}
