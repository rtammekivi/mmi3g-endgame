/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
typedef unsigned u32;

extern "C" void *memcpy(void *d, const void *s, unsigned n);

struct Mp4HandleRec {
    char *data;
    u32 signature;
    u32 size;
    u32 allocated;
};

struct Mp4HStream {
    u32 available;
    u32 indent;
    u32 debugging;
    void (*msg)(Mp4HStream *s, char *m);
    Mp4HandleRec *(*get_mapping)(Mp4HStream *s);
    void (*destroy)(Mp4HStream *s);
    int (*read8)(Mp4HStream *s, u32 *out, char *m);
    int (*read16)(Mp4HStream *s, u32 *out, char *m);
    int (*read32)(Mp4HStream *s, u32 *out, char *m);
    int (*read_data)(Mp4HStream *s, u32 n, char *out, char *m);
    char *base;
    char *ptr;
    Mp4HandleRec *handle;
};

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");

int mp4_hs_read_data(Mp4HStream *s, u32 n, char *out, char *m) __asm__("FUN_08134960");
void mp4_hs_msg(Mp4HStream *s, char *m) __asm__("FUN_08134a60");
void mp4_hs_destroy(Mp4HStream *s) __asm__("FUN_08134a80");
Mp4HandleRec *mp4_hs_get_mapping(Mp4HStream *s) __asm__("FUN_08134aa0");
int mp4_hs_read8(Mp4HStream *s, u32 *out, char *m) __asm__("FUN_08134ac0");
int mp4_hs_read16(Mp4HStream *s, u32 *out, char *m) __asm__("FUN_08134b00");
int mp4_hs_read32(Mp4HStream *s, u32 *out, char *m) __asm__("FUN_08134b60");

int mp4_hs_read_data(Mp4HStream *s, u32 n, char *out, char *m)
{
    int err;
    err = 0;
    if (s->available < n) {
        err = -4;
        goto bail;
    }
    memcpy(out, s->ptr, n);
    s->ptr += n;
    s->available -= n;
bail:
    return err;
}

int mp4_handle_stream(Mp4HandleRec *h, Mp4HStream **out) __asm__("FUN_081349c0");
int mp4_handle_stream(Mp4HandleRec *h, Mp4HStream **out)
{
    int err;
    Mp4HStream *s;
    err = 0;
    s = (Mp4HStream *)mp4_calloc(sizeof(Mp4HStream));
    if (s == 0) {
        err = -3;
        goto bail;
    }
    s->available = h->signature;
    s->base = h->data;
    s->ptr = h->data;
    s->destroy = mp4_hs_destroy;
    s->read8 = mp4_hs_read8;
    s->read16 = mp4_hs_read16;
    s->read32 = mp4_hs_read32;
    s->read_data = mp4_hs_read_data;
    s->get_mapping = mp4_hs_get_mapping;
    s->handle = h;
    s->msg = mp4_hs_msg;
    *out = s;
bail:
    return err;
}

void mp4_hs_msg(Mp4HStream *s, char *m)
{
}

void mp4_hs_destroy(Mp4HStream *s)
{
    mp4_free(s);
}

Mp4HandleRec *mp4_hs_get_mapping(Mp4HStream *s)
{
    return s->handle;
}

int mp4_hs_read8(Mp4HStream *s, u32 *out, char *m)
{
    int err;
    unsigned char c;
    err = mp4_hs_read_data(s, 1, (char *)&c, 0);
    if (err)
        goto bail;
    *out = c;
bail:
    return err;
}

int mp4_hs_read16(Mp4HStream *s, u32 *out, char *m)
{
    int err;
    unsigned char c;
    u32 v;
    err = 0;
    if (s->available < 2) {
        err = -4;
        goto bail;
    }
    err = mp4_hs_read_data(s, 1, (char *)&c, 0);
    if (err)
        goto bail;
    v = c << 8;
    err = mp4_hs_read_data(s, 1, (char *)&c, 0);
    if (err)
        goto bail;
    *out = v | c;
bail:
    return err;
}

int mp4_hs_read32(Mp4HStream *s, u32 *out, char *m)
{
    int err;
    u32 hi;
    u32 lo;
    err = 0;
    if (s->available < 4) {
        err = -4;
        goto bail;
    }
    err = mp4_hs_read16(s, &hi, 0);
    if (err)
        goto bail;
    err = mp4_hs_read16(s, &lo, 0);
    if (err)
        goto bail;
    *out = (hi << 16) | lo;
bail:
    return err;
}
