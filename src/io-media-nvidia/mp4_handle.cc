/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
typedef unsigned u32;

struct Mp4HandleRec {
    char *data;
    u32 signature;
    u32 size;
    u32 allocated;
};

void *mp4_malloc(u32 n) __asm__("FUN_0816fec0");
void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void *mp4_realloc(void *p, u32 n) __asm__("FUN_0816ff00");
void mp4_free(void *p) __asm__("FUN_0816ff20");

int mp4_new_handle(u32 size, Mp4HandleRec **out) __asm__("FUN_081346c0");
int mp4_new_handle(u32 size, Mp4HandleRec **out)
{
    int err;
    Mp4HandleRec *h;
    Mp4HandleRec *r;
    err = 0;
    r = 0;
    if (out == 0) {
        err = -2;
        goto bail;
    }
    h = (Mp4HandleRec *)mp4_calloc(sizeof(Mp4HandleRec));
    if (h) {
        if (size) {
            h->data = (char *)mp4_calloc(size);
            if (h->data == 0) {
                mp4_free(h);
                err = -3;
                goto bail;
            }
        }
        h->signature = 0x1234;
        h->size = size;
        h->allocated = size;
        r = h;
    }
    *out = r;
bail:
    return err;
}

int mp4_set_handle_size(Mp4HandleRec *h, u32 size) __asm__("FUN_08134760");
int mp4_set_handle_size(Mp4HandleRec *h, u32 size)
{
    int err;
    err = 0;
    if (h == 0 || h->signature != 0x1234) {
        err = -2;
        goto bail;
    }
    if (h->allocated >= size) {
        h->size = size;
    } else {
        char *p;
        if (h->data == 0)
            p = (char *)mp4_malloc(size);
        else
            p = (char *)mp4_realloc(h->data, size);
        if (p == 0) {
            err = -3;
            goto bail;
        }
        h->data = p;
        h->size = size;
        h->allocated = size;
    }
bail:
    return err;
}

int mp4_handle_from_data(char *data, Mp4HandleRec *h, u32 size) __asm__("FUN_08134820");
int mp4_handle_from_data(char *data, Mp4HandleRec *h, u32 size)
{
    int err;
    err = 0;
    if (h == 0) {
        err = -2;
        goto bail;
    }
    h->data = data;
    h->signature = 0x1234;
    h->size = size;
    h->allocated = size;
bail:
    return err;
}

int mp4_set_handle_data(Mp4HandleRec *h, u32 size, char *data) __asm__("FUN_08134860");
int mp4_set_handle_data(Mp4HandleRec *h, u32 size, char *data)
{
    int err;
    err = 0;
    if (h == 0) {
        err = -2;
        goto bail;
    }
    h->data = data;
    h->size = size;
    h->allocated = size;
bail:
    return err;
}

int mp4_get_handle_size(Mp4HandleRec *h, u32 *out) __asm__("FUN_081348a0");
int mp4_get_handle_size(Mp4HandleRec *h, u32 *out)
{
    int err;
    err = 0;
    if (h == 0 || h->signature != 0x1234 || out == 0) {
        err = -2;
        goto bail;
    }
    *out = h->size;
bail:
    return err;
}

int mp4_dispose_handle(Mp4HandleRec *h) __asm__("FUN_081348e0");
int mp4_dispose_handle(Mp4HandleRec *h)
{
    int err;
    err = 0;
    if (h == 0 || h->signature != 0x1234) {
        err = -2;
        goto bail;
    }
    if (h->data)
        mp4_free(h->data);
    mp4_free(h);
bail:
    return err;
}
