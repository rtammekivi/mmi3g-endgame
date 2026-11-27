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

void gs_od_destroy(gs_Desc *s)
{
    gs_Od *self = (gs_Od *)s;
    if (self->url) {
        mp4_free(self->url);
        self->url = 0;
    }
    DESTROY_LIST(es)
    DESTROY_LIST(es_inc)
    DESTROY_LIST(es_ref)
    DESTROY_LIST(oci)
    DESTROY_LIST(ipmp)
    DESTROY_LIST(ext)
    mp4_free(self);
bail:
    return;
}
