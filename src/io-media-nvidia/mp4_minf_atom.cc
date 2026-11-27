/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls */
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
    int (*add_sample_reference)(Mp4DinfAtom *self, u32 count, u32 index, u32 sizes, u32 off_lo, u32 off_hi);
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
    int (*add_sample_reference)(Mp4MinfAtom *self, u32 offset, u32 off_hi, u32 count, u32 x0, u32 durations, u32 sizes, char **entry_h, u32 dec_offsets, u32 syncs);
    int (*add_samples)(Mp4MinfAtom *self, char **sample_h, u32 count, u32 durations, u32 sizes, u32 x1, char **entry_h, u32 dec_offsets, u32 syncs);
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
int gr_minf_add_sample_reference(Mp4MinfAtom *self, u32 offset, u32 off_hi, u32 count, u32 x0, u32 durations, u32 sizes, char **entry_h, u32 dec_offsets, u32 syncs) __asm__("FUN_08220ba0");
int gr_minf_add_samples(Mp4MinfAtom *self, char **sample_h, u32 count, u32 durations, u32 sizes, u32 x1, char **entry_h, u32 dec_offsets, u32 syncs) __asm__("FUN_08220ce0");
int gr_minf_mdat_moved(Mp4MinfAtom *self, u32 offset) __asm__("FUN_08220e40");
int gr_minf_get_media_duration(Mp4MinfAtom *self, u32 *out) __asm__("FUN_08220ec0");
int gr_minf_calc_size(Mp4Atom *s) __asm__("FUN_08220ee0");
int gr_minf_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_08220fa0");
int gr_minf_add_atom(Mp4MinfAtom *self, Mp4Atom *atom) __asm__("FUN_08221040");

int gr_create_minf_atom(Mp4MinfAtom **outAtom) __asm__("FUN_082204c0");
int gr_create_minf_atom(Mp4MinfAtom **outAtom)
{
    int err;
    Mp4MinfAtom *self;
    self = (Mp4MinfAtom *)mp4_calloc(sizeof(Mp4MinfAtom));
    if (self == 0) {
        err = -3;
        goto bail;
    }
    err = mp4_create_base_atom(self);
    if (err) {
        mp4_free(self);
        goto bail;
    }
    self->type = 0x6d696e66;
    self->name = s_082bc248;
    self->create_from = gr_minf_read;
    self->destroy = gr_minf_destroy;
    self->close_data_handler = gr_minf_close_data_handler;
    self->open_data_handler = gr_minf_open_data_handler;
    self->setup_new_media = gr_minf_setup_new_media;
    self->get_media_duration = gr_minf_get_media_duration;
    err = mp4_list_create(&self->atom_list);
    if (err)
        goto bail;
    self->calc_size = gr_minf_calc_size;
    self->serialize = gr_minf_serialize;
    self->add_samples = gr_minf_add_samples;
    self->mdat_moved = gr_minf_mdat_moved;
    self->add_sample_reference = gr_minf_add_sample_reference;
    self->test_data_entry = gr_minf_test_data_entry;
    *outAtom = self;
bail:
    return err;
}

void gr_minf_destroy(Mp4Atom *s)
{
    int err;
    Mp4MinfAtom *self = (Mp4MinfAtom *)s;
    if (self == 0) {
        err = -2;
        goto bail;
    }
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
            if (a)
                a->destroy(a);
        }
        err = mp4_list_destroy(self->atom_list);
        if (err)
            goto bail;
        self->atom_list = 0;
    }
    if (self->super)
        self->super->destroy(s);
bail:
    return;
}

int gr_minf_test_data_entry(Mp4MinfAtom *self, u32 index)
{
    int err;
    Mp4DinfAtom *dinf;
    Mp4DrefAtom *dref;
    Mp4UrlAtom *entry;
    err = 0;
    if (self == 0 || index == 0) {
        err = -2;
        goto bail;
    }
    if (self->data_handler && self->data_entry_index == index)
        goto bail;
    dinf = self->dinf;
    if (dinf == 0) {
        err = -8;
        goto bail;
    }
    dref = dinf->dref;
    if (dref == 0) {
        err = -8;
        goto bail;
    }
    if (index > dref->get_entry_count(dref)) {
        err = -2;
        goto bail;
    }
    err = dref->get_entry(dref, index, &entry);
    if (err)
        goto bail;
    if (entry == 0) {
        err = -8;
        goto bail;
    }
    err = mp4_test_data_handler(self->input_stream, entry);
bail:
    return err;
}

int gr_minf_close_data_handler(Mp4MinfAtom *self)
{
    int err;
    Mp4DinfAtom *dinf;
    Mp4DrefAtom *dref;
    Mp4UrlAtom *entry = 0;
    err = 0;
    if (self == 0) {
        err = -2;
        goto bail;
    }
    dinf = self->dinf;
    if (dinf == 0) {
        err = -8;
        goto bail;
    }
    dref = dinf->dref;
    if (dref == 0) {
        err = -8;
        goto bail;
    }
    if (self->data_entry_index) {
        err = dref->get_entry(dref, self->data_entry_index, &entry);
        if (err)
            goto bail;
    }
    if (self->data_handler && entry) {
        err = mp4_dispose_data_handler(self->data_handler, entry);
        if (err)
            goto bail;
        self->data_handler = 0;
    }
    self->data_entry_index = 0;
bail:
    return err;
}

int gr_minf_open_data_handler(Mp4MinfAtom *self, u32 index)
{
    int err;
    Mp4DinfAtom *dinf;
    Mp4DrefAtom *dref;
    Mp4UrlAtom *entry;
    err = 0;
    if (self == 0 || index == 0) {
        err = -2;
        goto bail;
    }
    if (self->data_handler) {
        if (self->data_entry_index == index)
            goto bail;
        err = gr_minf_close_data_handler(self);
        if (err)
            goto bail;
    }
    dinf = self->dinf;
    if (dinf == 0) {
        err = -8;
        goto bail;
    }
    dref = dinf->dref;
    if (dref == 0) {
        err = -8;
        goto bail;
    }
    if (index > dref->get_entry_count(dref)) {
        err = -2;
        goto bail;
    }
    err = dref->get_entry(dref, index, &entry);
    if (err)
        goto bail;
    if (entry == 0) {
        err = -8;
        goto bail;
    }
    err = mp4_create_data_handler(self->input_stream, entry, &self->data_handler);
    if (err)
        goto bail;
    self->data_entry_index = index;
bail:
    return err;
}

int gr_minf_serialize(Mp4Atom *s, char *buffer)
{
    int err;
    Mp4MinfAtom *self = (Mp4MinfAtom *)s;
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
