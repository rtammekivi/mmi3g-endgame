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

int gs_od_read(gs_Desc *s, gs_Stream *is)
{
    int err;
    u32 val;
    u32 urlflag;
    gs_Od *self = (gs_Od *)s;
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
    urlflag = val & (1 << 5) ? 1 : 0;
    if (__builtin_expect(urlflag, 0)) {
        *(u8 *)&self->url_len = *is->ptr;
        is->ptr++;
        is->available--;
        self->bytes_read++;
        self->url = (char *)mp4_calloc(self->url_len);
        if (self->url == 0) {
            err = -3;
            goto bail;
        }
        err = is->read_data(is, self->url_len, self->url, s_082bc2d8);
        if (err)
            goto bail;
        self->bytes_read += self->url_len;
        if (self->bytes_read >= self->size)
            goto bail;
    } else
        goto test;
    for (;;) {
        gs_Desc *desc;
        err = mp4_parse_desc(is, &desc);
        if (err)
            goto bail;
        if (desc->tag >= 0x40 && desc->tag <= 0x5f) {
            err = mp4_list_add(desc, self->oci);
            if (err)
                goto bail;
        } else {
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
        }
        self->bytes_read += desc->size;
test:
        if (self->bytes_read >= self->size)
            goto bail;
    }
bail:
    return err;
}
