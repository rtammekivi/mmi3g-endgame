/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls */
/* asmtree-syms: s_082b32b8=0x082b32b8 */
typedef unsigned u32;
typedef unsigned char u8;

struct Mp4Stream;

struct Mp4Atom {
    u32 type;
    u8 uuid[16];
    u32 size;
    unsigned long long size64;
    u32 bytes_read;
    u32 bytes_written;
    const char *name;
    Mp4Atom *super;
    int (*create_from)(Mp4Atom *self, Mp4Atom *proto, Mp4Stream *is);
    const char *(*get_name)(Mp4Atom *self);
    int (*serialize)(Mp4Atom *self, char *buf);
    int (*calc_size)(Mp4Atom *self);
    void (*destroy)(Mp4Atom *self);
};

struct Mp4CttsEntry {
    u32 sample_count;
    u32 decoding_offset;
};

struct Mp4CttsAtom : Mp4Atom {
    u32 version;
    u32 flags;
    int (*add_samples)(Mp4CttsAtom *self, u32 sample_number, u32 sample_count, char **offsets);
    int (*get_offset)(Mp4Atom *s, u32 sample_number, u32 *out);
    void *entry_list;
    Mp4CttsEntry *current_entry;
    u32 final_sample_number;
};

extern const char s_082b32b8[] __asm__("s_082b32b8");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");
int mp4_create_full_atom(Mp4Atom *a) __asm__("FUN_081365c0");
int mp4_serialize_full_fields(Mp4Atom *self, char *buffer) __asm__("FUN_081373a0");
int mp4_make_list(void **list) __asm__("FUN_08133900");
int mp4_list_destroy(void *list) __asm__("FUN_08133840");
int mp4_list_entry(void *list, u32 index, void **out) __asm__("FUN_081338a0");
int mp4_list_count(void *list, u32 *out) __asm__("FUN_08133960");
int mp4_handle_size(char **h, u32 *size) __asm__("FUN_081348a0");

void ctts_destroy(Mp4Atom *s) __asm__("FUN_0813bf40");
int ctts_get_offset(Mp4Atom *s, u32 sample_number, u32 *out) __asm__("FUN_0813c000");
int ctts_add_samples(Mp4CttsAtom *self, u32 sample_number, u32 sample_count, char **offsets) __asm__("FUN_0813c0a0");
int ctts_serialize(Mp4Atom *s, char *buffer) __asm__("FUN_0813c200");
int ctts_calc_size(Mp4Atom *s) __asm__("FUN_0813c320");
int ctts_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_0813c380");
int ctts_add_sample(Mp4CttsAtom *self, u32 offset) __asm__("FUN_0813c4c0");

int ctts_add_samples(Mp4CttsAtom *self, u32 sample_number, u32 sample_count, char **offsets)
{
    int err;
    u32 entryCount;
    u32 offsetCount;
    u32 offset;
    u32 i;
    err = mp4_list_count(self->entry_list, &entryCount);
    if (err)
        goto bail;
    if (self->final_sample_number) {
        if (self->final_sample_number >= sample_number) {
            err = -2;
            goto bail;
        } else {
            int missing = sample_number - self->final_sample_number - 1;
            if (missing > 0) {
                for (i = 0; i < (u32)missing; i++) {
                    err = ctts_add_sample(self, 0);
                    if (err)
                        goto bail;
                }
            }
        }
    }
    offsetCount = 0;
    offset = 0;
    if (offsets) {
        err = mp4_handle_size(offsets, &offsetCount);
        if (err)
            goto bail;
        offsetCount >>= 2;
        if (offsetCount == 1)
            offset = *(u32 *)*offsets;
        else if (offsetCount != sample_count) {
            err = -2;
            goto bail;
        }
    }
    if (sample_count != offsetCount) {
        for (i = 0; i < sample_count; i++) {
            err = ctts_add_sample(self, offset);
            if (err)
                goto bail;
        }
    } else {
        if (offsets) {
            u32 *p = (u32 *)*offsets;
            for (i = 0; i < sample_count; i++) {
                err = ctts_add_sample(self, *p++);
                if (err)
                    goto bail;
            }
        }
    }
bail:
    return err;
}

#define PUT32(v) \
    if (self->bytes_written + 4 > self->size) { \
        err = -4; \
        goto bail; \
    } \
    *buffer++ = (v) >> 24; \
    *buffer++ = (v) >> 16; \
    *buffer++ = (v) >> 8; \
    *buffer++ = (v); \
    self->bytes_written += 4

int ctts_serialize(Mp4Atom *s, char *buffer)
{
    int err;
    u32 i;
    u32 entryCount;
    Mp4CttsAtom *self = (Mp4CttsAtom *)s;
    err = mp4_serialize_full_fields(s, buffer);
    if (err)
        goto bail;
    buffer += self->bytes_written;
    err = mp4_list_count(self->entry_list, &entryCount);
    if (err)
        goto bail;
    PUT32(entryCount);
    for (i = 0; i < entryCount; i++) {
        Mp4CttsEntry *p;
        err = mp4_list_entry(self->entry_list, i, (void **)&p);
        if (err)
            goto bail;
        PUT32(p->sample_count);
        PUT32(p->decoding_offset);
    }
bail:
    return err;
}
