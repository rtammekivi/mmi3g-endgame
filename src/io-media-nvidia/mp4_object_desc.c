/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
/* asmtree-syms: memcpy=0x0804524c */
typedef unsigned u32;
typedef unsigned short u16;
typedef unsigned char u8;

typedef struct gs_Stream {
    u32 available;
    char pad[32];
    int (*read_data)(struct gs_Stream *s, u32 n, char *out, const char *m);
    char *base;
    u8 *ptr;
} gs_Stream;

typedef struct gs_Desc {
    u32 tag;
    u32 size;
    const char *name;
    u32 bytes_read;
    u32 bytes_written;
    int (*create_from)(struct gs_Desc *s, gs_Stream *is);
    int (*serialize)(struct gs_Desc *s, char *buffer);
    int (*calc_size)(struct gs_Desc *s);
    void (*destroy)(struct gs_Desc *s);
} gs_Desc;

typedef struct gs_Od {
    u32 tag;
    u32 size;
    const char *name;
    u32 bytes_read;
    u32 bytes_written;
    int (*create_from)(struct gs_Desc *s, gs_Stream *is);
    int (*serialize)(struct gs_Desc *s, char *buffer);
    int (*calc_size)(struct gs_Desc *s);
    void (*destroy)(struct gs_Desc *s);
    int (*add_descriptor)(struct gs_Desc *s, gs_Desc *desc);
    u32 od_id;
    u32 url_len;
    char *url;
    void *es_inc;
    void *es_ref;
    void *es;
    void *oci;
    void *ipmp;
    void *ext;
} gs_Od;

extern const char s_082bc2c4[] __asm__("s_082bc2c4");
extern const char s_082bc2d8[] __asm__("s_082bc2d8");

void *memcpy(void *d, const void *s, unsigned n);
void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");
int mp4_list_add(void *item, void *list) __asm__("FUN_08133780");
int mp4_list_destroy(void *list) __asm__("FUN_08133840");
int mp4_list_entry(void *list, u32 index, void **out) __asm__("FUN_081338a0");
int mp4_list_create(void **out) __asm__("FUN_08133900");
int mp4_list_count(void *list, u32 *out) __asm__("FUN_08133960");
int mp4_parse_desc(gs_Stream *s, gs_Desc **d) __asm__("FUN_08135d20");
int mp4_encode_base_desc(gs_Desc *s, char *buffer) __asm__("FUN_0813e660");

int gs_od_add(gs_Desc *s, gs_Desc *desc) __asm__("FUN_082236e0");
int gs_od_calc_size(gs_Desc *s) __asm__("FUN_082237c0");
int gs_od_serialize(gs_Desc *s, char *buffer) __asm__("FUN_08223aa0");
int gs_od_read(gs_Desc *s, gs_Stream *is) __asm__("FUN_08223e80");
void gs_od_destroy(gs_Desc *s) __asm__("FUN_08224080");

int mp4_create_object_desc(u32 tag, u32 size, u32 bytes_read, gs_Desc **out) __asm__("FUN_08223620");
int mp4_create_object_desc(u32 tag, u32 size, u32 bytes_read, gs_Desc **out)
{
    int err;
    gs_Od *self;
    err = 0;
    self = (gs_Od *)mp4_calloc(sizeof(gs_Od));
    if (self == 0) {
        err = -3;
        goto bail;
    }
    self->tag = tag;
    self->size = size;
    self->name = s_082bc2c4;
    self->bytes_read = bytes_read;
    self->create_from = gs_od_read;
    self->calc_size = gs_od_calc_size;
    self->serialize = gs_od_serialize;
    self->destroy = gs_od_destroy;
    self->add_descriptor = gs_od_add;
    err = mp4_list_create(&self->es);
    if (err)
        goto bail;
    err = mp4_list_create(&self->es_inc);
    if (err)
        goto bail;
    err = mp4_list_create(&self->es_ref);
    if (err)
        goto bail;
    err = mp4_list_create(&self->oci);
    if (err)
        goto bail;
    err = mp4_list_create(&self->ipmp);
    if (err)
        goto bail;
    err = mp4_list_create(&self->ext);
    if (err)
        goto bail;
    *out = (gs_Desc *)self;
bail:
    return err;
}

int gs_od_add(gs_Desc *s, gs_Desc *desc)
{
    int err;
    gs_Od *self = (gs_Od *)s;
    err = 0;
    switch (desc->tag) {
    case 3:
        err = mp4_list_add(desc, self->es);
        if (err)
            goto bail;
        break;
    case 14:
        err = mp4_list_add(desc, self->es_inc);
        if (err)
            goto bail;
        break;
    case 15:
        err = mp4_list_add(desc, self->es_ref);
        if (err)
            goto bail;
        break;
    case 10:
        err = mp4_list_add(desc, self->ipmp);
        if (err)
            goto bail;
        break;
    default:
        err = mp4_list_add(desc, self->ext);
        if (err)
            goto bail;
        break;
    }
bail:
    return err;
}

#define ADD_LIST_SIZE(l) \
    if (self->l) { \
        err = mp4_list_count(self->l, &count); \
        if (err) \
            goto bail; \
        for (i = 0; i < count; i++) { \
            err = mp4_list_entry(self->l, i, (void **)&desc); \
            if (err) \
                goto bail; \
            if (desc) { \
                err = desc->calc_size(desc); \
                if (err) \
                    goto bail; \
                self->size += desc->size; \
            } \
        } \
    }

int gs_od_calc_size(gs_Desc *s)
{
    int err;
    u32 count;
    u32 i;
    gs_Desc *desc;
    gs_Od *self = (gs_Od *)s;
    err = 0;
    self->size = 5;
    self->size += 2;
    if (self->url_len)
        self->size += self->url_len + 1;
    ADD_LIST_SIZE(es)
    ADD_LIST_SIZE(es_inc)
    ADD_LIST_SIZE(es_ref)
    ADD_LIST_SIZE(oci)
    ADD_LIST_SIZE(ipmp)
    ADD_LIST_SIZE(ext)
bail:
    return err;
}

#define PUT_CHECK(n) \
    if (self->bytes_written + (n) > self->size) { \
        err = -4; \
        goto bail; \
    }

#define SERIALIZE_LIST(l) \
    if (self->l) { \
        u32 count; \
        u32 i; \
        gs_Desc *desc; \
        err = mp4_list_count(self->l, &count); \
        if (err) \
            goto bail; \
        for (i = 0; i < count; i++) { \
            err = mp4_list_entry(self->l, i, (void **)&desc); \
            if (err) \
                goto bail; \
            if (desc) { \
                PUT_CHECK(desc->size) \
                err = desc->serialize(desc, buffer); \
                if (err) \
                    goto bail; \
                self->bytes_written += desc->bytes_written; \
                buffer += desc->bytes_written; \
            } \
        } \
    }

int gs_od_serialize(gs_Desc *s, char *buffer)
{
    int err;
    u16 val;
    gs_Od *self = (gs_Od *)s;
    err = 0;
    err = mp4_encode_base_desc(s, buffer);
    if (err)
        goto bail;
    buffer += 5;
    val = self->od_id << 6;
    if (self->url_len)
        val |= 1 << 5;
    val |= 0xf;
    PUT_CHECK(2)
    *(u8 *)buffer = (u8)((val >> 8) & 0xff);
    buffer += 1;
    *(u8 *)buffer = (u8)(val & 0xff);
    buffer += 1;
    self->bytes_written += 2;
    if (self->url_len) {
        PUT_CHECK(1)
        *(u8 *)buffer = (u8)self->url_len;
        buffer += 1;
        self->bytes_written += 1;
        PUT_CHECK(self->url_len)
        memcpy(buffer, self->url, self->url_len);
        buffer += self->url_len;
        self->bytes_written += self->url_len;
    }
    SERIALIZE_LIST(es)
    SERIALIZE_LIST(es_inc)
    SERIALIZE_LIST(es_ref)
    SERIALIZE_LIST(oci)
    SERIALIZE_LIST(ipmp)
    SERIALIZE_LIST(ext)
bail:
    return err;
}
