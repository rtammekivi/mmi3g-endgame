/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
typedef unsigned u32;

struct Mp4Desc {
    u32 tag;
    u32 size;
    const char *name;
    u32 bytes_read;
    u32 bytes_written;
    void *create_from;
    void *serialize;
    void *calculate_size;
    void *destroy;
};

struct Mp4EsDesc {
    u32 tag;
    u32 size;
    const char *name;
    u32 bytes_read;
    u32 bytes_written;
    void *create_from;
    void *serialize;
    void *calculate_size;
    void *destroy;
    int (*add_descriptor)(Mp4EsDesc *s, Mp4Desc *desc);
    char pad[24];
    Mp4Desc *decoder_config;
    Mp4Desc *sl_config;
    Mp4Desc *ipi_ptr;
    Mp4Desc *qos;
    void *ipi_data_set;
    void *lang_desc;
    void *ipmp_ptrs;
    void *extensions;
};

extern const char s_esdesc_name[] __asm__("s_082b2f94");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
int mp4_make_list(void **list) __asm__("FUN_08133900");
int mp4_add_list_entry(void *item, void *list) __asm__("FUN_08133780");

int calculate_size(Mp4EsDesc *s) __asm__("FUN_08135060");
int serialize(Mp4EsDesc *s, char *buffer) __asm__("FUN_08135320");
int create_from(Mp4EsDesc *s, void *is) __asm__("FUN_08135740");
void destroy(Mp4EsDesc *s) __asm__("FUN_08135a20");
int add_descriptor(Mp4EsDesc *s, Mp4Desc *desc) __asm__("FUN_08134e60");

int mp4_create_es_desc(u32 tag, u32 size, u32 bytes_read, Mp4EsDesc **out) __asm__("FUN_08134da0");
int mp4_create_es_desc(u32 tag, u32 size, u32 bytes_read, Mp4EsDesc **out)
{
    int err;
    Mp4EsDesc *self;
    err = 0;
    self = (Mp4EsDesc *)mp4_calloc(sizeof(Mp4EsDesc));
    if (self == 0) {
        err = -3;
        goto bail;
    }
    self->tag = tag;
    self->size = size;
    self->name = s_esdesc_name;
    self->bytes_read = bytes_read;
    self->create_from = (void *)create_from;
    self->calculate_size = (void *)calculate_size;
    self->serialize = (void *)serialize;
    self->destroy = (void *)destroy;
    self->add_descriptor = add_descriptor;
    err = mp4_make_list(&self->ipi_data_set);
    if (err)
        goto bail;
    err = mp4_make_list(&self->lang_desc);
    if (err)
        goto bail;
    err = mp4_make_list(&self->ipmp_ptrs);
    if (err)
        goto bail;
    err = mp4_make_list(&self->extensions);
    if (err)
        goto bail;
    *out = self;
bail:
    return err;
}

int add_descriptor(Mp4EsDesc *self, Mp4Desc *desc)
{
    int err;
    err = 0;
    if (desc->tag >= 74 && desc->tag <= 95)
        return mp4_add_list_entry(desc, self->ipi_data_set);
    switch (desc->tag) {
    case 4:
        if (self->decoder_config) {
            err = -8;
            goto bail;
        }
        self->decoder_config = desc;
        break;
    case 6:
        if (self->sl_config) {
            err = -8;
            goto bail;
        }
        self->sl_config = desc;
        break;
    case 7:
    case 8:
        err = mp4_add_list_entry(desc, self->ipi_data_set);
        break;
    case 9:
        if (self->ipi_ptr) {
            err = -8;
            goto bail;
        }
        self->ipi_ptr = desc;
        break;
    case 10:
        err = mp4_add_list_entry(desc, self->ipmp_ptrs);
        break;
    case 12:
        if (self->qos) {
            err = -8;
            goto bail;
        }
        self->qos = desc;
        break;
    default:
        err = mp4_add_list_entry(desc, self->extensions);
        break;
    case 67:
        err = mp4_add_list_entry(desc, self->lang_desc);
        break;
    }
bail:
    return err;
}
