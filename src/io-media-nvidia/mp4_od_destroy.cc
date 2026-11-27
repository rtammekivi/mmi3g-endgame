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
    void (*destroy)(Mp4Desc *s);
};

struct Mp4OdDesc {
    char head[56];
    char *url;
    char pad[20];
    void *l80;
    void *l84;
    void *l88;
    void *l92;
    void *l96;
};

void mp4_free(void *p) __asm__("FUN_0816ff20");
int mp4_make_list(void **list) __asm__("FUN_08133900");
int mp4_delete_list(void *list) __asm__("FUN_08133840");
int mp4_get_list_entry(void *list, u32 i, char **out) __asm__("FUN_081338a0");
int mp4_get_list_count(void *list, u32 *out) __asm__("FUN_08133960");

#define DESTROY_LIST(l) \
    if (self->l) { \
        u32 i; \
        u32 n; \
        err = mp4_get_list_count(self->l, &n); \
        if (err) \
            goto bail; \
        for (i = 0; i < n; i++) { \
            Mp4Desc *d; \
            err = mp4_get_list_entry(self->l, i, (char **)&d); \
            if (err) \
                goto bail; \
            if (d) \
                d->destroy(d); \
        } \
        err = mp4_delete_list(self->l); \
        if (err) \
            goto bail; \
    }

void mp4_od_destroy(Mp4OdDesc *self) __asm__("FUN_081343c0");
void mp4_od_destroy(Mp4OdDesc *self)
{
    int err;
    if (self->url) {
        mp4_free(self->url);
        self->url = 0;
    }
    DESTROY_LIST(l84)
    DESTROY_LIST(l80)
    DESTROY_LIST(l88)
    DESTROY_LIST(l92)
    DESTROY_LIST(l96)
    mp4_free(self);
bail:
    return;
}

int mp4_od_make_list(Mp4OdDesc *self) __asm__("FUN_081346a0");
int mp4_od_make_list(Mp4OdDesc *self)
{
    int err;
    err = mp4_make_list(&self->l84);
    if (err)
        goto bail;
bail:
    return err;
}
