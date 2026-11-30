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

typedef struct gs_Odu {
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
    void *od;
    void *ext;
} gs_Odu;

extern const char s_082c11d0[] __asm__("s_082c11d0");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");
int mp4_list_add(void *item, void *list) __asm__("FUN_08133780");
int mp4_list_destroy(void *list) __asm__("FUN_08133840");
int mp4_list_entry(void *list, u32 index, void **out) __asm__("FUN_081338a0");
int mp4_list_create(void **out) __asm__("FUN_08133900");
int mp4_list_count(void *list, u32 *out) __asm__("FUN_08133960");
int mp4_parse_desc(gs_Stream *s, gs_Desc **d) __asm__("FUN_08135d20");
int mp4_encode_base_desc(gs_Desc *s, char *buffer) __asm__("FUN_0813e660");

int gs_odu_add(gs_Desc *s, gs_Desc *desc) __asm__("FUN_082708c0");
int gs_odu_calc_size(gs_Desc *s) __asm__("FUN_08270900");
int gs_odu_serialize(gs_Desc *s, char *buffer) __asm__("FUN_08270a00");
int gs_odu_read(gs_Desc *s, gs_Stream *is) __asm__("FUN_08270b40");
void gs_odu_destroy(gs_Desc *s) __asm__("FUN_08270bc0");

int mp4_create_od_update(u32 tag, u32 size, u32 bytes_read, gs_Desc **out) __asm__("FUN_08270820");
int mp4_create_od_update(u32 tag, u32 size, u32 bytes_read, gs_Desc **out)
{
    int err;
    gs_Odu *self;
    err = 0;
    self = (gs_Odu *)mp4_calloc(sizeof(gs_Odu));
    if (self == 0) {
        err = -3;
        goto bail;
    }
    self->tag = tag;
    self->size = size;
    self->name = s_082c11d0;
    self->bytes_read = bytes_read;
    self->create_from = gs_odu_read;
    self->calc_size = gs_odu_calc_size;
    self->serialize = gs_odu_serialize;
    self->destroy = gs_odu_destroy;
    self->add_descriptor = gs_odu_add;
    err = mp4_list_create(&self->od);
    if (err)
        goto bail;
    err = mp4_list_create(&self->ext);
    if (err)
        goto bail;
    *out = (gs_Desc *)self;
bail:
    return err;
}

int gs_odu_add(gs_Desc *s, gs_Desc *desc)
{
    int err;
    gs_Odu *self = (gs_Odu *)s;
    err = 0;
    switch (desc->tag) {
    case 1:
        err = mp4_list_add(desc, self->od);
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

int gs_odu_calc_size(gs_Desc *s)
{
    int err;
    u32 count;
    u32 i;
    gs_Desc *desc;
    gs_Odu *self = (gs_Odu *)s;
    err = 0;
    self->size = 5;
    ADD_LIST_SIZE(od)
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

int gs_odu_serialize(gs_Desc *s, char *buffer)
{
    int err;
    gs_Odu *self = (gs_Odu *)s;
    err = 0;
    err = mp4_encode_base_desc(s, buffer);
    if (err)
        goto bail;
    buffer += 5;
    SERIALIZE_LIST(od)
    SERIALIZE_LIST(ext)
bail:
    return err;
}

int gs_odu_read(gs_Desc *s, gs_Stream *is)
{
    int err;
    gs_Odu *self = (gs_Odu *)s;
    err = 0;
    while (self->bytes_read < self->size) {
        gs_Desc *desc;
        err = mp4_parse_desc(is, &desc);
        if (err)
            goto bail;
        switch (desc->tag) {
        case 1:
            err = mp4_list_add(desc, self->od);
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

void gs_odu_destroy(gs_Desc *s)
{
    gs_Odu *self = (gs_Odu *)s;
    DESTROY_LIST(od)
    DESTROY_LIST(ext)
    mp4_free(s);
bail:
    return;
}
