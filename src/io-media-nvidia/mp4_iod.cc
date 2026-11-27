/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: s_082b2f54=0x082b2f54 */
typedef unsigned u32;

struct Mp4Desc {
    u32 tag;
    u32 size;
    const char *name;
    u32 bytes_read;
    void *x16;
    int (*create)(Mp4Desc *d, void *is);
    int (*serialize)(Mp4Desc *d, char *buf);
    int (*calc_size)(Mp4Desc *d);
    void (*destroy)(Mp4Desc *d);
    int (*add)(Mp4Desc *d, Mp4Desc *e);
    int (*remove)(Mp4Desc *d, u32 tag);
};

struct Mp4Iod : Mp4Desc {
    char pad[8];
    u32 url_len;
    char pad2[24];
    void *es_inc;
    void *es;
    void *oci;
    void *ipmp;
    void *ext;
};

extern const char s_082b2f54[] __asm__("s_082b2f54");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
int mp4_list_add(void *item, void *list) __asm__("FUN_08133780");
int mp4_list_entry(void *list, u32 index, void **out) __asm__("FUN_081338a0");
int mp4_list_create(void **out) __asm__("FUN_08133900");
int mp4_list_count(void *list, u32 *out) __asm__("FUN_08133960");

int mp4_iod_create_from(Mp4Desc *d, void *is) __asm__("FUN_08134180");
int mp4_iod_serialize(Mp4Desc *d, char *buf) __asm__("FUN_08133d60");
int mp4_iod_calc_size(Mp4Desc *d) __asm__("FUN_08133b00");
void mp4_iod_destroy(Mp4Desc *d) __asm__("FUN_081343c0");
int mp4_iod_add(Mp4Desc *d, Mp4Desc *e) __asm__("FUN_08133a60");
int mp4_iod_remove(Mp4Desc *d, u32 tag) __asm__("FUN_081346a0");

int mp4_create_iod(u32 tag, u32 size, u32 bytes_read, Mp4Desc **out) __asm__("FUN_081339a0");
int mp4_create_iod(u32 tag, u32 size, u32 bytes_read, Mp4Desc **out)
{
    int err;
    Mp4Iod *self;
    err = 0;
    self = (Mp4Iod *)mp4_calloc(sizeof(Mp4Iod));
    if (self == 0) {
        err = -3;
        goto bail;
    }
    self->tag = tag;
    self->size = size;
    self->name = s_082b2f54;
    self->bytes_read = bytes_read;
    self->create = mp4_iod_create_from;
    self->calc_size = mp4_iod_calc_size;
    self->serialize = mp4_iod_serialize;
    self->destroy = mp4_iod_destroy;
    self->add = mp4_iod_add;
    self->remove = mp4_iod_remove;
    err = mp4_list_create(&self->es);
    if (err)
        goto bail;
    err = mp4_list_create(&self->es_inc);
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
    *out = self;
bail:
    return err;
}

int mp4_iod_add(Mp4Desc *s, Mp4Desc *desc)
{
    int err;
    Mp4Iod *self = (Mp4Iod *)s;
    switch (desc->tag) {
    case 3:
        err = mp4_list_add(desc, self->es);
        break;
    case 14:
        err = mp4_list_add(desc, self->es_inc);
        break;
    case 10:
        err = mp4_list_add(desc, self->ipmp);
        break;
    default:
        err = mp4_list_add(desc, self->ext);
        break;
    }
    return err;
}

#define ADD_LIST_SIZE(field)                                                                                           \
    if (self->field) {                                                                                                 \
        err = mp4_list_count(self->field, &n);                                                                         \
        if (err)                                                                                                       \
            goto bail;                                                                                                 \
        for (i = 0; i < n; i++) {                                                                                      \
            err = mp4_list_entry(self->field, i, (void **)&d);                                                         \
            if (err)                                                                                                   \
                goto bail;                                                                                             \
            if (d) {                                                                                                   \
                err = d->calc_size(d);                                                                                 \
                if (err)                                                                                               \
                    goto bail;                                                                                         \
                self->size += d->size;                                                                                 \
            }                                                                                                          \
        }                                                                                                              \
    }

int mp4_iod_calc_size(Mp4Desc *s)
{
    int err;
    Mp4Iod *self = (Mp4Iod *)s;
    u32 n;
    u32 i;
    Mp4Desc *d;
    err = 0;
    self->size = 5;
    self->size += 2;
    if (self->url_len)
        self->size += self->url_len + 1;
    else {
        self->size += 5;
        ADD_LIST_SIZE(es);
        ADD_LIST_SIZE(es_inc);
        ADD_LIST_SIZE(oci);
        ADD_LIST_SIZE(ipmp);
    }
    ADD_LIST_SIZE(ext);
bail:
    return err;
}
