/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls */
typedef unsigned u32;

struct Mp4Desc {
    u32 tag;
    u32 size;
    const char *name;
    u32 bytes_read;
    u32 bytes_written;
    void *create_from;
    void *serialize;
    int (*calculate_size)(Mp4Desc *d);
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
    void *add_descriptor;
    u32 es_id;
    u32 stream_dependence;
    u32 url_flag;
    u32 ocr_flag;
    u32 url_length;
    char *url_string;
    Mp4Desc *decoder_config;
    Mp4Desc *sl_config;
    Mp4Desc *ipi_ptr;
    Mp4Desc *qos;
    void *ipi_data_set;
    void *lang_desc;
    void *ipmp_ptrs;
    void *extensions;
};

int mp4_get_list_count(void *list, u32 *count) __asm__("FUN_08133960");
int mp4_get_list_entry(void *list, u32 i, Mp4Desc **out) __asm__("FUN_081338a0");

#define ADD_DESC_SIZE(m) \
    if (self->m) { \
        err = self->m->calculate_size(self->m); \
        if (err) \
            goto bail; \
        self->size += self->m->size; \
    }

#define ADD_LIST_SIZE(m) \
    if (self->m) { \
        err = mp4_get_list_count(self->m, &count); \
        if (err) \
            goto bail; \
        for (i = 0; i < count; i++) { \
            err = mp4_get_list_entry(self->m, i, &d); \
            if (err) \
                goto bail; \
            if (d) { \
                err = d->calculate_size(d); \
                if (err) \
                    goto bail; \
                self->size += d->size; \
            } \
        } \
    }

int mp4_es_desc_calc_size(Mp4EsDesc *self) __asm__("FUN_08135060");
int mp4_es_desc_calc_size(Mp4EsDesc *self)
{
    int err;
    u32 count;
    u32 i;
    Mp4Desc *d;
    err = 0;
    self->size = 5;
    self->size += 3;
    if (self->stream_dependence)
        self->size += 2;
    if (self->ocr_flag)
        self->size += 2;
    if (self->url_length)
        self->size += self->url_length + 1;
    ADD_DESC_SIZE(decoder_config)
    ADD_DESC_SIZE(sl_config)
    ADD_DESC_SIZE(ipi_ptr)
    ADD_DESC_SIZE(qos)
    ADD_LIST_SIZE(ipi_data_set)
    ADD_LIST_SIZE(lang_desc)
    ADD_LIST_SIZE(ipmp_ptrs)
    ADD_LIST_SIZE(extensions)
bail:
    return err;
}
