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

struct Mp4SlConfig {
    char head[136];
    void *list;
};

void mp4_free(void *p) __asm__("FUN_0816ff20");
int mp4_delete_list(void *list) __asm__("FUN_08133840");
int mp4_get_list_entry(void *list, u32 i, char **out) __asm__("FUN_081338a0");
int mp4_get_list_count(void *list, u32 *out) __asm__("FUN_08133960");

void gr_sl_destroy(Mp4SlConfig *self) __asm__("FUN_0821e2c0");
void gr_sl_destroy(Mp4SlConfig *self)
{
    int err;
    if (self->list) {
        u32 i;
        u32 n;
        err = mp4_get_list_count(self->list, &n);
        if (err)
            goto bail;
        for (i = 0; i < n; i++) {
            Mp4Desc *d;
            err = mp4_get_list_entry(self->list, i, (char **)&d);
            if (err)
                goto bail;
            if (d)
                d->destroy(d);
        }
        err = mp4_delete_list(self->list);
        if (err)
            goto bail;
    }
    mp4_free(self);
bail:
    return;
}
