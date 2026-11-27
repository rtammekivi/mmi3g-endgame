/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
typedef unsigned u32;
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

typedef struct gs_Esdu {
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
    void *es_ref;
    void *es;
    void *ext;
} gs_Esdu;

extern const char s_082bc354[] __asm__("s_082bc354");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");
int mp4_list_add(void *item, void *list) __asm__("FUN_08133780");
int mp4_list_destroy(void *list) __asm__("FUN_08133840");
int mp4_list_entry(void *list, u32 index, void **out) __asm__("FUN_081338a0");
int mp4_list_create(void **out) __asm__("FUN_08133900");
int mp4_list_count(void *list, u32 *out) __asm__("FUN_08133960");
int mp4_parse_desc(gs_Stream *s, gs_Desc **d) __asm__("FUN_08135d20");
int mp4_encode_base_desc(gs_Desc *s, char *buffer) __asm__("FUN_0813e660");

int gs_esdu_add(gs_Desc *s, gs_Desc *desc) __asm__("FUN_08225740");
int gs_esdu_calc_size(gs_Desc *s) __asm__("FUN_082257a0");
int gs_esdu_serialize(gs_Desc *s, char *buffer) __asm__("FUN_08225900");
int gs_esdu_read(gs_Desc *s, gs_Stream *is) __asm__("FUN_08225b00");
void gs_esdu_destroy(gs_Desc *s) __asm__("FUN_08225be0");

int mp4_create_esd_update(u32 tag, u32 size, u32 bytes_read, gs_Desc **out) __asm__("FUN_08225640");
int mp4_create_esd_update(u32 tag, u32 size, u32 bytes_read, gs_Desc **out)
{
    int err;
    gs_Esdu *self;
    err = 0;
    self = (gs_Esdu *)mp4_calloc(sizeof(gs_Esdu));
    if (self == 0) {
        err = -3;
        goto bail;
    }
    self->tag = tag;
    self->size = size;
    self->name = s_082bc354;
    self->bytes_read = bytes_read;
    self->create_from = gs_esdu_read;
    self->calc_size = gs_esdu_calc_size;
    self->serialize = gs_esdu_serialize;
    self->destroy = gs_esdu_destroy;
    self->add_descriptor = gs_esdu_add;
    self->es = 0;
    self->es_ref = 0;
    self->ext = 0;
    err = mp4_list_create(&self->es);
    if (err)
        goto fail;
    err = mp4_list_create(&self->es_ref);
    if (err)
        goto fail;
    err = mp4_list_create(&self->ext);
    if (err)
        goto fail;
    *out = (gs_Desc *)self;
bail:
    return err;
fail:
    gs_esdu_destroy((gs_Desc *)self);
    goto bail;
}

int gs_esdu_add(gs_Desc *s, gs_Desc *desc)
{
    int err;
    gs_Esdu *self = (gs_Esdu *)s;
    err = 0;
    switch (desc->tag) {
    case 3:
        err = mp4_list_add(desc, self->es);
        if (err)
            goto bail;
        break;
    case 15:
        err = mp4_list_add(desc, self->es_ref);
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

int gs_esdu_calc_size(gs_Desc *s)
{
    int err;
    u32 count;
    u32 i;
    gs_Desc *desc;
    gs_Esdu *self = (gs_Esdu *)s;
    err = 0;
    self->size = 5;
    self->size += 2;
    ADD_LIST_SIZE(es)
    ADD_LIST_SIZE(es_ref)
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

int gs_esdu_serialize(gs_Desc *s, char *buffer)
{
    int err;
    u32 val;
    gs_Esdu *self = (gs_Esdu *)s;
    err = 0;
    err = mp4_encode_base_desc(s, buffer);
    if (err)
        goto bail;
    buffer += 5;
    val = self->od_id << 6;
    PUT_CHECK(2)
    *(u8 *)buffer = (u8)((val >> 8) & 0xff);
    buffer += 1;
    *(u8 *)buffer = (u8)(val & 0xff);
    buffer += 1;
    self->bytes_written += 2;
    SERIALIZE_LIST(es)
    SERIALIZE_LIST(es_ref)
    SERIALIZE_LIST(ext)
bail:
    return err;
}

int gs_esdu_read(gs_Desc *s, gs_Stream *is)
{
    int err;
    u32 val;
    gs_Esdu *self = (gs_Esdu *)s;
    err = 0;
    {
        u8 *p = (u8 *)&val;
        p[0] = is->ptr[1];
        p[1] = is->ptr[0];
    }
    is->ptr += 2;
    is->available -= 2;
    self->bytes_read += 2;
    self->od_id = val >> 6;
    while (self->bytes_read < self->size) {
        gs_Desc *desc;
        err = mp4_parse_desc(is, &desc);
        if (err)
            goto bail;
        switch (desc->tag) {
        case 3:
            err = mp4_list_add(desc, self->es);
            if (err)
                goto bail;
            break;
        case 15:
            err = mp4_list_add(desc, self->es_ref);
            if (err)
                goto bail;
            break;
        default:
            err = mp4_list_add(desc, self->ext);
            if (err)
                goto bail;
            break;
        }
        self->bytes_read += desc->size;
    }
bail:
    return err;
}

#define DESTROY_LIST(l) \
    if (self->l) { \
        int err; \
        u32 list_size; \
        u32 i; \
        err = mp4_list_count(self->l, &list_size); \
        if (err) \
            goto bail; \
        for (i = 0; i < list_size; i++) { \
            gs_Desc *a; \
            err = mp4_list_entry(self->l, i, (void **)&a); \
            if (err) \
                goto bail; \
            if (a) \
                a->destroy(a); \
        } \
        err = mp4_list_destroy(self->l); \
        if (err) \
            goto bail; \
    }

void gs_esdu_destroy(gs_Desc *s)
{
    gs_Esdu *self = (gs_Esdu *)s;
    DESTROY_LIST(es)
    DESTROY_LIST(es_ref)
    DESTROY_LIST(ext)
    mp4_free(s);
bail:
    return;
}
