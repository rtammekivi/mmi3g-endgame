/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
typedef unsigned u32;
struct gs_InStream {
    u32 available;
    char pad[40];
    char *ptr;
};
struct gs_EsIdRef {
    u32 tag;
    u32 size;
    const char *name;
    u32 bytes_read;
    u32 bytes_written;
    int (*create_from)(gs_EsIdRef *s, gs_InStream *is);
    int (*serialize)(gs_EsIdRef *s, char *buffer);
    int (*calculate_size)(gs_EsIdRef *s);
    void (*destroy)(gs_EsIdRef *s);
    u32 ref_index;
};
extern const char s_082bc300[] __asm__("s_082bc300");
void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");
int mp4_encode_base_descriptor(gs_EsIdRef *s, char *buffer) __asm__("FUN_0813e660");
int gs_ref_serialize(gs_EsIdRef *s, char *buffer) __asm__("FUN_08224d00");
int gs_ref_calculate_size(gs_EsIdRef *s) __asm__("FUN_08224cc0");
int gs_ref_create_from(gs_EsIdRef *s, gs_InStream *is) __asm__("FUN_08224d80");
void gs_ref_destroy(gs_EsIdRef *s) __asm__("FUN_08224de0");
int mp4_create_es_id_ref(u32 tag, u32 size, u32 bytes_read, gs_EsIdRef **out) __asm__("FUN_08224c40");
int mp4_create_es_id_ref(u32 tag, u32 size, u32 bytes_read, gs_EsIdRef **out)
{
    int err;
    gs_EsIdRef *self;
    err = 0;
    self = (gs_EsIdRef *)mp4_calloc(sizeof(gs_EsIdRef));
    if (self == 0) {
        err = -3;
        goto bail;
    }
    self->tag = tag;
    self->size = size;
    self->name = s_082bc300;
    self->bytes_read = bytes_read;
    self->create_from = gs_ref_create_from;
    self->calculate_size = gs_ref_calculate_size;
    self->serialize = gs_ref_serialize;
    self->destroy = gs_ref_destroy;
    *out = self;
bail:
    return err;
}
int gs_ref_calculate_size(gs_EsIdRef *s)
{
    int err;
    err = 0;
    if (s == 0) {
        err = -2;
        goto bail;
    }
    s->size = 5 + 2;
bail:
    return err;
}
int gs_ref_serialize(gs_EsIdRef *s, char *buffer)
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
    if (s->bytes_written + 2 > s->size) {
        err = -4;
        goto bail;
    }
    *buffer++ = (s->ref_index >> 8) & 0xff;
    *buffer++ = s->ref_index & 0xff;
    s->bytes_written += 2;
bail:
    return err;
}
int gs_ref_create_from(gs_EsIdRef *s, gs_InStream *is)
{
    int err;
    err = 0;
    if (s == 0) {
        err = -2;
        goto bail;
    }
    ((char *)&s->ref_index)[0] = is->ptr[1];
    ((char *)&s->ref_index)[1] = is->ptr[0];
    is->ptr += 2;
    is->available -= 2;
    s->bytes_read += 2;
bail:
    return err;
}
void gs_ref_destroy(gs_EsIdRef *s)
{
    mp4_free(s);
}
