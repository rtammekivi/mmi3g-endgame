/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
/* asmtree-syms: memcpy=0x0804524c s_082bc248=0x082bc248 s_0837a48c=0x0837a48c */
typedef unsigned u32;
typedef unsigned char u8;
typedef unsigned long long u64;

struct Mp4Stream {
    u32 available;
    u32 indent;
    u32 debugging;
    void *msg;
    void *get_mapping;
    void (*destroy)(Mp4Stream *s);
};

struct Mp4Atom {
    u32 type;
    u8 uuid[16];
    u32 size;
    u64 size64;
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

struct Mp4UrlAtom : Mp4Atom {
    u32 version;
    u32 flags;
    char pad76[12];
    Mp4Atom *mdat;
    u32 x92;
    u32 location_length;
    char *location;
};

struct Mp4DrefAtom : Mp4Atom {
    u32 version;
    u32 flags;
    int (*add_data_entry)(Mp4DrefAtom *self, Mp4Atom *entry);
    char pad80[12];
    u32 (*get_entry_count)(Mp4DrefAtom *self);
    int (*get_entry)(Mp4DrefAtom *self, u32 index, Mp4UrlAtom **out);
};

struct Mp4DinfAtom : Mp4Atom {
    int (*get_offset)(Mp4DinfAtom *self, u32 index, u32 *out);
    int (*add_sample_reference)(Mp4DinfAtom *self, u32 count, u32 index, u64 offset, u32 sizes);
    int (*add_samples)(Mp4DinfAtom *self, u32 count, u32 index, char **sample_h);
    int (*add_atom)(Mp4DinfAtom *self, Mp4Atom *atom);
    Mp4DrefAtom *dref;
};

struct Mp4StblAtom;

struct Mp4ChunkAtom : Mp4Atom {
    char pad68[20];
    int (*mdat_moved)(Mp4ChunkAtom *self, u32 offset, Mp4Atom *a, Mp4DrefAtom *dref, Mp4Atom *b);
};

struct Mp4StblAtom : Mp4Atom {
    int (*setup_new)(Mp4StblAtom *self);
    int (*calculate_duration)(Mp4StblAtom *self, u32 *out);
    int (*set_sample_entry)(Mp4StblAtom *self, Mp4Atom *entry);
    int (*get_current_sample_entry_index)(Mp4StblAtom *self, u32 *out);
    int (*add_samples)(Mp4StblAtom *self, u32 count, u32 offset, u32 durations, u32 sizes, u32 dec_offsets, u32 syncs);
    char pad88[12];
    Mp4Atom *s100;
    u32 x104;
    Mp4ChunkAtom *s108;
    Mp4Atom *s112;
};

struct Mp4MinfAtom : Mp4Atom {
    int (*close_data_handler)(Mp4MinfAtom *self);
    int (*open_data_handler)(Mp4MinfAtom *self, u32 index);
    int (*setup_new_media)(Mp4MinfAtom *self, u32 handler_type, char **data_h, Mp4Atom *mdat);
    int (*get_media_duration)(Mp4MinfAtom *self, u32 *out);
    int (*add_sample_reference)(Mp4MinfAtom *self, u64 offset, u32 count, u32 durations, u32 sizes, char **entry_h, u32 dec_offsets, u32 syncs);
    int (*add_samples)(Mp4MinfAtom *self, char **sample_h, u32 count, u32 durations, u32 sizes, char **entry_h, u32 dec_offsets, u32 syncs);
    int (*mdat_moved)(Mp4MinfAtom *self, u32 offset);
    int (*test_data_entry)(Mp4MinfAtom *self, u32 index);
    Mp4DinfAtom *dinf;
    Mp4StblAtom *stbl;
    Mp4Atom *media_header;
    Mp4Stream *input_stream;
    void *data_handler;
    u32 data_entry_index;
    void *atom_list;
};

extern "C" void *memcpy(void *d, const void *s, unsigned n);

extern const char s_082bc248[] __asm__("s_082bc248");
extern u32 s_0837a48c[] __asm__("s_0837a48c");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");
int mp4_create_base_atom(Mp4Atom *a) __asm__("FUN_08136540");
int mp4_serialize_base_fields(Mp4Atom *self, char *buffer) __asm__("FUN_08137300");
int mp4_calc_base_size(Mp4Atom *self) __asm__("FUN_08137500");
int mp4_parse_atom(Mp4Stream *is, Mp4Atom **outAtom) __asm__("FUN_081374e0");
int mp4_parse_atom_proto(Mp4Stream *is, u32 *protoList, u32 defaultAtom, Mp4Atom **outAtom) __asm__("FUN_08137060");
int mp4_list_add(void *item, void *list) __asm__("FUN_08133780");
int mp4_list_destroy(void *list) __asm__("FUN_08133840");
int mp4_list_entry(void *list, u32 index, void **out) __asm__("FUN_081338a0");
int mp4_list_create(void **out) __asm__("FUN_08133900");
int mp4_list_count(void *list, u32 *out) __asm__("FUN_08133960");
int mp4_handle_size(char **h, u32 *out) __asm__("FUN_081348a0");
int mp4_mem_stream(char *base, u32 size, Mp4Stream **out) __asm__("FUN_08131020");
int mp4_create_data_handler(Mp4Stream *is, Mp4UrlAtom *entry, void **out) __asm__("FUN_08224e00");
int mp4_dispose_data_handler(void *dh, Mp4UrlAtom *entry) __asm__("FUN_08224e20");
int mp4_test_data_handler(Mp4Stream *is, Mp4UrlAtom *entry) __asm__("FUN_08224e40");
int mp4_create_dinf(Mp4DinfAtom **out) __asm__("FUN_0813cce0");
int mp4_create_stbl(Mp4StblAtom **out) __asm__("FUN_0821c5c0");
int mp4_create_vmhd(Mp4Atom **out) __asm__("FUN_082182a0");
int mp4_create_smhd(Mp4Atom **out) __asm__("FUN_0821b700");
int mp4_create_hmhd(Mp4Atom **out) __asm__("FUN_08138ca0");
int mp4_create_nmhd(Mp4Atom **out) __asm__("FUN_08222fa0");
int mp4_create_dref(Mp4DrefAtom **out) __asm__("FUN_0813c540");
int mp4_create_url(Mp4UrlAtom **out) __asm__("FUN_0813d660");

void gr_minf_destroy(Mp4Atom *s) __asm__("FUN_082205c0");
int gr_minf_test_data_entry(Mp4MinfAtom *self, u32 index) __asm__("FUN_082206a0");
int gr_minf_close_data_handler(Mp4MinfAtom *self) __asm__("FUN_08220740");
int gr_minf_open_data_handler(Mp4MinfAtom *self, u32 index) __asm__("FUN_08220820");
int gr_minf_serialize(Mp4Atom *s, char *buffer) __asm__("FUN_082208e0");
int gr_minf_setup_new_media(Mp4MinfAtom *self, u32 handler_type, char **data_h, Mp4Atom *mdat) __asm__("FUN_082209a0");
int gr_minf_add_sample_reference(Mp4MinfAtom *self, u64 offset, u32 count, u32 durations, u32 sizes, char **entry_h, u32 dec_offsets, u32 syncs) __asm__("FUN_08220ba0");
int gr_minf_add_samples(Mp4MinfAtom *self, char **sample_h, u32 count, u32 durations, u32 sizes, char **entry_h, u32 dec_offsets, u32 syncs) __asm__("FUN_08220ce0");
int gr_minf_mdat_moved(Mp4MinfAtom *self, u32 offset) __asm__("FUN_08220e40");
int gr_minf_get_media_duration(Mp4MinfAtom *self, u32 *out) __asm__("FUN_08220ec0");
int gr_minf_calc_size(Mp4Atom *s) __asm__("FUN_08220ee0");
int gr_minf_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_08220fa0");
int gr_minf_add_atom(Mp4MinfAtom *self, Mp4Atom *atom) __asm__("FUN_08221040");

int gr_minf_setup_new_media(Mp4MinfAtom *self, u32 handler_type, char **data_h, Mp4Atom *mdat)
{
    int err;
    Mp4DinfAtom *dinf;
    Mp4StblAtom *stbl;
    Mp4Atom *mhdr;
    Mp4DrefAtom *dref;
    Mp4UrlAtom *url;
    u32 size;
    err = mp4_create_dinf(&dinf);
    if (err)
        goto bail;
    err = gr_minf_add_atom(self, dinf);
    if (err)
        goto bail;
    err = mp4_create_stbl(&stbl);
    if (err)
        goto bail;
    err = gr_minf_add_atom(self, stbl);
    if (err)
        goto bail;
    err = stbl->setup_new(stbl);
    if (err)
        goto bail;
    mhdr = 0;
    switch (handler_type) {
    case 0x76696465:
        err = mp4_create_vmhd(&mhdr);
        break;
    case 0x736f756e:
        err = mp4_create_smhd(&mhdr);
        break;
    case 0x68696e74:
        err = mp4_create_hmhd(&mhdr);
        break;
    default:
        err = mp4_create_nmhd(&mhdr);
        break;
    }
    if (err)
        goto bail;
    if (mhdr == 0) {
        err = -8;
        goto bail;
    }
    err = gr_minf_add_atom(self, mhdr);
    if (err)
        goto bail;
    err = mp4_create_dref(&dref);
    if (err)
        goto bail;
    err = mp4_create_url(&url);
    if (err)
        goto bail;
    if (data_h == 0) {
        url->flags |= 1;
        url->mdat = mdat;
    } else {
        err = mp4_handle_size(data_h, &size);
        if (err)
            goto bail;
        url->location_length = size;
        url->location = (char *)mp4_calloc(size);
        if (url->location == 0) {
            err = -3;
            goto bail;
        }
        memcpy(url->location, *data_h, size);
    }
    err = dref->add_data_entry(dref, url);
    if (err)
        goto bail;
    err = dinf->add_atom(dinf, dref);
bail:
    return err;
}

int gr_minf_add_sample_reference(Mp4MinfAtom *self, u64 offset, u32 count, u32 durations, u32 sizes, char **entry_h, u32 dec_offsets, u32 syncs)
{
    int err;
    Mp4StblAtom *stbl;
    Mp4DinfAtom *dinf;
    u32 index;
    err = -8;
    stbl = self->stbl;
    if (stbl == 0)
        goto bail;
    dinf = self->dinf;
    if (dinf == 0)
        goto bail;
    if (entry_h) {
        u32 size;
        Mp4Stream *is;
        Mp4Atom *entry;
        err = mp4_handle_size(entry_h, &size);
        if (err)
            goto bail;
        err = mp4_mem_stream(*entry_h, size, &is);
        if (err)
            goto bail;
        if (is)
            is->indent = 0;
        err = mp4_parse_atom(is, &entry);
        if (err)
            goto bail;
        err = stbl->set_sample_entry(stbl, entry);
        if (err)
            goto bail;
        if (is) {
            is->destroy(is);
            is = 0;
        }
    }
    err = stbl->get_current_sample_entry_index(stbl, &index);
    if (err)
        goto bail;
    err = stbl->add_samples(stbl, count, offset, durations, sizes, dec_offsets, syncs);
    if (err)
        goto bail;
    err = dinf->add_sample_reference(dinf, count, index, offset, sizes);
bail:
    return err;
}

int gr_minf_add_samples(Mp4MinfAtom *self, char **sample_h, u32 count, u32 durations, u32 sizes, char **entry_h, u32 dec_offsets, u32 syncs)
{
    int err;
    Mp4StblAtom *stbl;
    Mp4DinfAtom *dinf;
    u32 index;
    u32 offset;
    err = -8;
    stbl = self->stbl;
    if (stbl == 0)
        goto bail;
    dinf = self->dinf;
    if (dinf == 0)
        goto bail;
    if (entry_h) {
        u32 size;
        Mp4Stream *is;
        Mp4Atom *entry;
        err = mp4_handle_size(entry_h, &size);
        if (err)
            goto bail;
        err = mp4_mem_stream(*entry_h, size, &is);
        if (err)
            goto bail;
        if (is)
            is->indent = 0;
        err = mp4_parse_atom_proto(is, s_0837a48c, 0x21676e72, &entry);
        if (err)
            goto bail;
        err = stbl->set_sample_entry(stbl, entry);
        if (err)
            goto bail;
        if (is) {
            is->destroy(is);
            is = 0;
        }
    }
    err = stbl->get_current_sample_entry_index(stbl, &index);
    if (err)
        goto bail;
    err = dinf->get_offset(dinf, index, &offset);
    if (err)
        goto bail;
    err = stbl->add_samples(stbl, count, offset, durations, sizes, dec_offsets, syncs);
    if (err)
        goto bail;
    err = dinf->add_samples(dinf, count, index, sample_h);
bail:
    return err;
}

int gr_minf_mdat_moved(Mp4MinfAtom *self, u32 offset)
{
    int err;
    Mp4DinfAtom *dinf;
    Mp4StblAtom *stbl;
    Mp4DrefAtom *dref;
    Mp4Atom *s100;
    Mp4ChunkAtom *s108;
    Mp4Atom *s112;
    dinf = self->dinf;
    stbl = self->stbl;
    if (dinf == 0 || stbl == 0) {
        err = -8;
        goto bail;
    }
    dref = dinf->dref;
    if (dref == 0) {
        err = -8;
        goto bail;
    }
    s108 = stbl->s108;
    s112 = stbl->s112;
    s100 = stbl->s100;
    if (s108 == 0 || s112 == 0 || s100 == 0) {
        err = -8;
        goto bail;
    }
    err = s108->mdat_moved(s108, offset, s100, dref, s112);
bail:
    return err;
}

int gr_minf_get_media_duration(Mp4MinfAtom *self, u32 *out)
{
    int err;
    Mp4StblAtom *stbl;
    stbl = self->stbl;
    if (stbl == 0) {
        err = -8;
        goto bail;
    }
    err = stbl->calculate_duration(stbl, out);
bail:
    return err;
}

int gr_minf_calc_size(Mp4Atom *s)
{
    int err;
    Mp4MinfAtom *self = (Mp4MinfAtom *)s;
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

int gr_minf_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is)
{
    int err;
    Mp4Atom *self = s;
    err = -2;
    if (self == 0)
        goto bail;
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
        err = gr_minf_add_atom((Mp4MinfAtom *)self, atom);
        if (err)
            goto bail;
        goto next;
    }
    if (self->bytes_read != self->size)
        err = -6;
    else
        ((Mp4MinfAtom *)self)->input_stream = is;
bail:
    return err;
}

int gr_minf_add_atom(Mp4MinfAtom *self, Mp4Atom *atom)
{
    int err;
    err = mp4_list_add(atom, self->atom_list);
    if (err)
        goto bail;
    switch (atom->type) {
    case 0x766d6864:
    case 0x736d6864:
    case 0x686d6864:
    case 0x6d646864:
        if (self->media_header) {
            err = -6;
            goto bail;
        }
        self->media_header = atom;
        break;
    case 0x64696e66:
        if (self->dinf) {
            err = -6;
            goto bail;
        }
        self->dinf = (Mp4DinfAtom *)atom;
        break;
    case 0x7374626c:
        if (self->stbl) {
            err = -6;
            goto bail;
        }
        self->stbl = (Mp4StblAtom *)atom;
        break;
    }
bail:
    return err;
}
