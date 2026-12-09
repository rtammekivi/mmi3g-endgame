/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
typedef unsigned u32;
typedef unsigned char u8;

struct Mp4Stream {
    u32 available;
    u32 indent;
    u32 debugging;
    void (*msg)(Mp4Stream *s, const char *m);
    char pad[20];
    int (*read_data)(Mp4Stream *s, u32 n, char *out, const char *m);
    char pad2[4];
    u8 *ptr;
};

struct Mp4Desc {
    u32 tag;
    u32 size;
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
    u32 priority;
    u32 ocr_es_id;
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

extern const char s_url[] __asm__("s_082b2fa8");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
int mp4_add_list_entry(void *item, void *list) __asm__("FUN_08133780");
int mp4_parse_desc(Mp4Stream *in, Mp4Desc **out) __asm__("FUN_08135d20");

#define GET8(dst) \
    *(u8 *)&(dst) = *in->ptr; \
    in->ptr += 1; \
    in->available -= 1; \
    err = 0; \
    self->bytes_read += 1;

#define GET16(dst) \
    ((u8 *)&(dst))[0] = in->ptr[1]; \
    ((u8 *)&(dst))[1] = in->ptr[0]; \
    in->ptr += 2; \
    in->available -= 2; \
    err = 0; \
    self->bytes_read += 2;

#define SET_DESC(m) \
    if (self->m) { \
        err = -8; \
        goto bail; \
    } \
    self->m = desc; \
    break;

#define ADD_DESC(m) \
    err = mp4_add_list_entry(desc, self->m); \
    if (err) \
        goto bail; \
    break;

int mp4_es_desc_read(Mp4EsDesc *self, Mp4Stream *in) __asm__("FUN_08135740");
int mp4_es_desc_read(Mp4EsDesc *self, Mp4Stream *in)
{
    int err;
    u32 val;
    u32 url_flag;
    u32 ocr_flag;
    err = 0;
    GET16(self->es_id)
    GET8(val)
    url_flag = (val >> 6) & 1;
    ocr_flag = (val >> 5) & 1;
    self->priority = val & 0x1f;
    if (url_flag) {
        GET8(self->url_length)
        self->url_string = (char *)mp4_calloc(self->url_length);
        if (self->url_string == 0) {
            err = -3;
            goto bail;
        }
        err = in->read_data(in, self->url_length, self->url_string, s_url);
        if (err)
            goto bail;
        self->bytes_read += self->url_length;
    }
    if (ocr_flag) {
        GET16(self->ocr_es_id)
        if (self->bytes_read >= self->size)
            goto bail;
    } else
        goto test;
    for (;;) {
        Mp4Desc *desc;
        err = mp4_parse_desc(in, &desc);
        if (err)
            goto bail;
        switch (desc->tag) {
        case 4:
            SET_DESC(decoder_config)
        case 6:
            SET_DESC(sl_config)
        case 67:
            ADD_DESC(lang_desc)
        case 9:
            SET_DESC(ipi_ptr)
        case 12:
            SET_DESC(qos)
        case 7:
        case 8:
            ADD_DESC(ipi_data_set)
        case 10:
            ADD_DESC(ipmp_ptrs)
        default:
            ADD_DESC(extensions)
        }
        self->bytes_read += desc->size;
test:
        if (self->bytes_read >= self->size)
            goto bail;
    }
bail:
    return err;
}
