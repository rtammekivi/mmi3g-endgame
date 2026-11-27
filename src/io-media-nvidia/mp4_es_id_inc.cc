/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
typedef unsigned u32;

struct Mp4InStream {
    u32 available;
    char pad[40];
    char *ptr;
};

struct Mp4EsIdInc {
    u32 tag;
    u32 size;
    const char *name;
    u32 bytes_read;
    u32 bytes_written;
    int (*create_from)(Mp4EsIdInc *s, Mp4InStream *is);
    int (*serialize)(Mp4EsIdInc *s, char *buffer);
    int (*calculate_size)(Mp4EsIdInc *s);
    void (*destroy)(Mp4EsIdInc *s);
    u32 track_id;
};

extern const char s_esidinc_name[] __asm__("s_082b2f7c");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");
int mp4_encode_base_descriptor(Mp4EsIdInc *s, char *buffer) __asm__("FUN_0813e660");

int serialize(Mp4EsIdInc *s, char *buffer) __asm__("FUN_08134c80");
int calculate_size(Mp4EsIdInc *s) __asm__("FUN_08134c40");
int create_from(Mp4EsIdInc *s, Mp4InStream *is) __asm__("FUN_08134d00");
void destroy(Mp4EsIdInc *s) __asm__("FUN_08134d80");

int mp4_create_es_id_inc(u32 tag, u32 size, u32 bytes_read, Mp4EsIdInc **out) __asm__("FUN_08134bc0");
int mp4_create_es_id_inc(u32 tag, u32 size, u32 bytes_read, Mp4EsIdInc **out)
{
    int err;
    Mp4EsIdInc *self;
    err = 0;
    self = (Mp4EsIdInc *)mp4_calloc(sizeof(Mp4EsIdInc));
    if (self == 0) {
        err = -3;
        goto bail;
    }
    self->tag = tag;
    self->size = size;
    self->name = s_esidinc_name;
    self->bytes_read = bytes_read;
    self->create_from = create_from;
    self->calculate_size = calculate_size;
    self->serialize = serialize;
    self->destroy = destroy;
    *out = self;
bail:
    return err;
}

int calculate_size(Mp4EsIdInc *s)
{
    int err;
    err = 0;
    if (s == 0) {
        err = -2;
        goto bail;
    }
    s->size = 5 + 4;
bail:
    return err;
}

int serialize(Mp4EsIdInc *s, char *buffer)
{
    int err;
    err = 0;
    if (s == 0) {
        err = -2;
        goto bail;
    }
    err = mp4_encode_base_descriptor(s, buffer);
    if (err)
        goto bail;
    buffer += 5;
    if (s->bytes_written + 4 > s->size) {
        err = -4;
        goto bail;
    }
    *buffer++ = (s->track_id >> 24) & 0xff;
    *buffer++ = (s->track_id >> 16) & 0xff;
    *buffer++ = (s->track_id >> 8) & 0xff;
    *buffer++ = s->track_id & 0xff;
    s->bytes_written += 4;
bail:
    return err;
}

int create_from(Mp4EsIdInc *s, Mp4InStream *is)
{
    int err;
    err = 0;
    if (s == 0) {
        err = -2;
        goto bail;
    }
    ((char *)&s->track_id)[0] = is->ptr[3];
    ((char *)&s->track_id)[1] = is->ptr[2];
    ((char *)&s->track_id)[2] = is->ptr[1];
    ((char *)&s->track_id)[3] = is->ptr[0];
    is->ptr += 4;
    is->available -= 4;
    s->bytes_read += 4;
bail:
    return err;
}

void destroy(Mp4EsIdInc *s)
{
    mp4_free(s);
}
