/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
/* asmtree-syms: __udivdi3=0x08045bac s_082b326c=0x082b326c */
typedef unsigned u32;
typedef int s32;
typedef unsigned char u8;
typedef unsigned long long u64;
typedef long long s64;

typedef struct Mp4Stream {
    u32 available;
    u32 available_hi;
    u32 indent;
    char pad[24];
    int (*read_data)(struct Mp4Stream *is, u32 n, char *buf, const char *msg);
    char *base;
    u8 *ptr;
} Mp4Stream;

typedef struct ElstEntry {
    u64 segment_duration;
    s64 media_time;
    u32 media_rate;
    u32 empty_edit;
} ElstEntry;

typedef struct Mp4Elst {
    u32 type;
    u8 uuid[16];
    u32 size;
    u64 size64;
    u32 bytes_read;
    u32 bytes_written;
    const char *name;
    struct Mp4Elst *super;
    int (*create_from)(struct Mp4Elst *self, struct Mp4Elst *proto, Mp4Stream *is);
    const char *(*get_name)(struct Mp4Elst *self);
    int (*serialize)(struct Mp4Elst *self, char *buf);
    int (*calc_size)(struct Mp4Elst *self);
    void (*destroy)(struct Mp4Elst *self);
    u32 version;
    u32 flags;
    int (*set_track_offset)(struct Mp4Elst *self, u32 start, u64 duration);
    int (*get_track_offset)(struct Mp4Elst *self, u32 *out);
    int (*is_empty_edit)(struct Mp4Elst *self, u32 n, u32 *out);
    int (*insert_segment)(struct Mp4Elst *self, s32 track_start, u32 media_start, u64 duration, u32 rate);
    int (*get_effective_duration)(struct Mp4Elst *self, u32 *out);
    int (*get_ind_segment_time)(struct Mp4Elst *self, u32 index, u64 *movie_time, s64 *media_time, u64 *duration);
    int (*get_time_and_rate)(struct Mp4Elst *self, u64 movie_time, u32 movie_scale, u32 media_scale, s64 *media_time, u32 *rate, u64 *prior_end, u64 *next_begin);
    u32 (*get_entry_count)(struct Mp4Elst *self);
    void *entry_list;
} Mp4Elst;

extern const char s_082b326c[] __asm__("s_082b326c");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");
int mp4_create_full_atom(Mp4Elst *a) __asm__("FUN_081365c0");
int mp4_serialize_full_fields(Mp4Elst *self, char *buffer) __asm__("FUN_081373a0");
int mp4_calc_full_size(Mp4Elst *self) __asm__("FUN_08137520");
int mp4_list_prepend(void *list, void *item) __asm__("FUN_08133700");
int mp4_list_add(void *item, void *list) __asm__("FUN_08133780");
int mp4_list_delete(void *list) __asm__("FUN_08133840");
int mp4_list_entry(void *list, u32 index, void **out) __asm__("FUN_081338a0");
int mp4_list_create(void **out) __asm__("FUN_08133900");
int mp4_list_count(void *list, u32 *out) __asm__("FUN_08133960");

#define ENTRY_COUNT(self) ({ u32 c_ = 0; u32 r_; if (mp4_list_count((self)->entry_list, &c_)) r_ = 0; else r_ = c_; r_; })

int elst_insert_segment(Mp4Elst *self, s32 track_start, u32 media_start, u64 duration, u32 rate) __asm__("FUN_0813a620");
u32 elst_get_entry_count(Mp4Elst *self) __asm__("FUN_0813a7a0");
void elst_destroy(Mp4Elst *s) __asm__("FUN_0813a7e0");
int elst_get_track_offset(Mp4Elst *self, u32 *out) __asm__("FUN_0813a8a0");
int elst_set_track_offset(Mp4Elst *self, u32 start, u64 duration) __asm__("FUN_0813a920");
int elst_get_effective_duration(Mp4Elst *self, u32 *out) __asm__("FUN_0813aa80");
int elst_is_empty_edit(Mp4Elst *self, u32 n, u32 *out) __asm__("FUN_0813ab00");
int elst_get_ind_segment_time(Mp4Elst *s, u32 index, u64 *movie_time, s64 *media_time, u64 *duration) __asm__("FUN_0813aba0");
int elst_get_time_and_rate(Mp4Elst *s, u64 movie_time, u32 movie_scale, u32 media_scale, s64 *media_time, u32 *rate, u64 *prior_end, u64 *next_begin) __asm__("FUN_0813acc0");
int elst_serialize(Mp4Elst *s, char *buffer) __asm__("FUN_0813aec0");
int elst_calc_size(Mp4Elst *s) __asm__("FUN_0813b160");
int elst_read(Mp4Elst *s, Mp4Elst *proto, Mp4Stream *is) __asm__("FUN_0813b1e0");


#define GET32(x) \
    { u8 *d_ = (u8 *)&(x); \
    d_[0] = is->ptr[3]; \
    d_[1] = is->ptr[2]; \
    d_[2] = is->ptr[1]; \
    d_[3] = is->ptr[0]; } \
    is->ptr += 4; \
    is->available -= 4; \
    self->bytes_read += 4

#define GET64(x) \
    { u8 *d_ = (u8 *)&(x); \
    d_[0] = is->ptr[7]; \
    d_[1] = is->ptr[6]; \
    d_[2] = is->ptr[5]; \
    d_[3] = is->ptr[4]; \
    d_[4] = is->ptr[3]; \
    d_[5] = is->ptr[2]; \
    d_[6] = is->ptr[1]; \
    d_[7] = is->ptr[0]; } \
    is->ptr += 8; \
    is->available -= 8; \
    self->bytes_read += 8

int elst_read(Mp4Elst *s, Mp4Elst *proto, Mp4Stream *is)
{
    int err;
    u32 entries;
    u32 entryCount;
    Mp4Elst *self = (Mp4Elst *)s;

    err = 0;
    if (self == 0) { err = -2; goto bail; }
    err = self->super->create_from(s, proto, is);
    if (err) goto bail;

    GET32(entryCount);
    for (entries = 0; entries < entryCount; entries++) {
        u64 segmentDuration;
        s64 mediaTime;
        u32 mediaRate;
        ElstEntry *p;
        p = (ElstEntry *)mp4_calloc(sizeof(ElstEntry));
        if (p == 0) { err = -3; goto bail; }
        if (self->version == 1) {
            GET64(segmentDuration);
            GET64(mediaTime);
            if (mediaTime < 0) p->empty_edit = 1;
        } else {
            u32 val;
            s32 sval;
            GET32(val);
            segmentDuration = val;
            GET32(sval);
            mediaTime = sval;
            if (sval < 0) p->empty_edit = 1;
        }
        GET32(mediaRate);
        if (mediaRate != 1)
        {
            mediaRate >>= 16;
        }
        p->segment_duration = segmentDuration;
        p->media_time = mediaTime;
        p->media_rate = mediaRate;
        err = mp4_list_add(p, self->entry_list);
        if (err) goto bail;
    }
bail:
    return err;
}
