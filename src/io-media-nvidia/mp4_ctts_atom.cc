/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
typedef unsigned u32;
typedef unsigned char u8;

struct Mp4Stream {
    u32 available;
    u32 available_hi;
    u32 indent;
    char pad[32];
    u8 *ptr;
};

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
    void *add_samples;
    void *add_sample;
    void *entry_list;
    Mp4CttsEntry *current_entry;
    u32 final_sample_number;
};

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
int mp4_calc_full_size(Mp4Atom *self) __asm__("FUN_08137520");
int mp4_list_add(void *item, void *list) __asm__("FUN_08133780");
int mp4_list_count(void *list, u32 *out) __asm__("FUN_08133960");

#define GET32(dst) \
    { \
        u8 *d_ = (u8 *)&dst; \
        d_[0] = is->ptr[3]; \
        d_[1] = is->ptr[2]; \
        d_[2] = is->ptr[1]; \
        d_[3] = is->ptr[0]; \
    } \
    is->ptr += 4; \
    is->available -= 4; \
    self->bytes_read += 4;

int ctts_calc_size(Mp4Atom *s) __asm__("FUN_0813c320");
int ctts_calc_size(Mp4Atom *s)
{
    int err;
    u32 entryCount;
    Mp4CttsAtom *self = (Mp4CttsAtom *)s;
    err = mp4_calc_full_size(s);
    if (err)
        goto bail;
    err = mp4_list_count(self->entry_list, &entryCount);
    if (err)
        goto bail;
    self->size += 4 + 8 * entryCount;
bail:
    return err;
}

int ctts_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_0813c380");
int ctts_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is)
{
    int err;
    u32 entryCount;
    u32 entryIndex;
    Mp4CttsAtom *self = (Mp4CttsAtom *)s;
    err = -2;
    if (self == 0)
        goto bail;
    err = self->super->create_from(s, proto, is);
    if (err)
        goto bail;
    GET32(entryCount)
    for (entryIndex = 0; entryIndex < entryCount; entryIndex++) {
        u32 count;
        u32 offset;
        Mp4CttsEntry *p;
        p = (Mp4CttsEntry *)mp4_calloc(8);
        if (p == 0) {
            err = -3;
            goto bail;
        }
        GET32(count)
        GET32(offset)
        p->sample_count = count;
        p->decoding_offset = offset;
        err = mp4_list_add(p, self->entry_list);
        if (err)
            goto bail;
    }
bail:
    return err;
}

int ctts_add_sample(Mp4CttsAtom *self, u32 offset) __asm__("FUN_0813c4c0");
int ctts_add_sample(Mp4CttsAtom *self, u32 offset)
{
    int err;
    Mp4CttsEntry *current;
    err = 0;
    current = self->current_entry;
    if (current == 0 || current->decoding_offset != offset) {
        current = (Mp4CttsEntry *)mp4_calloc(8);
        if (current == 0) {
            err = -3;
            goto bail;
        }
        current->sample_count = 1;
        current->decoding_offset = offset;
        err = mp4_list_add(current, self->entry_list);
        if (err)
            goto bail;
        self->current_entry = current;
    } else {
        current->sample_count++;
    }
    self->final_sample_number++;
bail:
    return err;
}
