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

void elst_destroy(Mp4Elst *s)
{
    int err;
    u32 count;
    u32 i;
    Mp4Elst *self = (Mp4Elst *)s;
    err = 0;
    if (self == 0) {
        err = -2;
        goto bail;
    }
    count = ENTRY_COUNT(self);
    for (i = 0; i < count; i++) {
        ElstEntry *p;
        err = mp4_list_entry(self->entry_list, i, (void **)&p);
        if (err)
            goto bail;
        if (p)
            mp4_free(p);
    }
    mp4_list_delete(self->entry_list);
    self->entry_list = 0;
    if (self->super)
        self->super->destroy(s);
bail:
    return;
}

int elst_get_track_offset(Mp4Elst *self, u32 *out)
{
    int err;
    u32 count;
    ElstEntry *p;
    err = mp4_list_count(self->entry_list, &count);
    if (count) {
        err = mp4_list_entry(self->entry_list, 0, (void **)&p);
        if (err)
            goto bail;
        if (p->empty_edit)
            *out = (u32)p->segment_duration;
    }
bail:
    return err;
}

int elst_set_track_offset(Mp4Elst *self, u32 start, u64 duration)
{
    int err;
    u32 count;
    ElstEntry *p;
    err = mp4_list_count(self->entry_list, &count);
    if (count == 0) {
        p = (ElstEntry *)mp4_calloc(sizeof(ElstEntry));
        if (p == 0) {
            err = -3;
            goto bail;
        }
        p->segment_duration = start;
        p->media_time = -1;
        p->media_rate = 1;
        p->empty_edit = 1;
        err = mp4_list_add(p, self->entry_list);
        if (err)
            goto bail;
        p = (ElstEntry *)mp4_calloc(sizeof(ElstEntry));
        if (p == 0) {
            err = -3;
            goto bail;
        }
        p->segment_duration = duration;
        p->media_time = 0;
        p->media_rate = 1;
        p->empty_edit = 0;
        err = mp4_list_add(p, self->entry_list);
    } else {
        ElstEntry *q;
        err = mp4_list_entry(self->entry_list, 0, (void **)&q);
        if (err)
            goto bail;
        if (q->empty_edit)
            q->segment_duration = start;
        else {
            p = (ElstEntry *)mp4_calloc(sizeof(ElstEntry));
            if (p == 0) {
                err = -3;
                goto bail;
            }
            p->segment_duration = start;
            p->media_time = -1;
            p->media_rate = 1;
            p->empty_edit = 1;
            err = mp4_list_prepend(self->entry_list, p);
        }
    }
bail:
    return err;
}

int elst_get_effective_duration(Mp4Elst *self, u32 *out)
{
    int err;
    u32 count;
    u32 i;
    u32 total;
    err = 0;
    count = ENTRY_COUNT(self);
    total = 0;
    for (i = 0; i < count; i++) {
        ElstEntry *p;
        err = mp4_list_entry(self->entry_list, i, (void **)&p);
        if (err)
            goto bail;
        total += (u32)p->segment_duration;
    }
    *out = total;
bail:
    return err;
}

int elst_is_empty_edit(Mp4Elst *self, u32 n, u32 *out)
{
    int err;
    u32 count;
    ElstEntry *p;
    err = mp4_list_count(self->entry_list, &count);
    if (err)
        goto bail;
    if (n == 0 || n > count || out == 0) {
        err = -2;
        goto bail;
    }
    err = mp4_list_entry(self->entry_list, n - 1, (void **)&p);
    if (err)
        goto bail;
    *out = p->empty_edit;
bail:
    return err;
}

int elst_get_ind_segment_time(Mp4Elst *s, u32 index, u64 *movie_time, s64 *media_time, u64 *duration)
{
    int err;
    u32 count;
    u32 i;
    u64 current;
    Mp4Elst *self = (Mp4Elst *)s;
    err = 0;
    if (self == 0 || index == 0) {
        err = -2;
        goto bail;
    }
    count = ENTRY_COUNT(self);
    if (index > count) {
        err = -2;
        goto bail;
    }
    current = 0;
    for (i = 0; i < count; i++) {
        ElstEntry *p;
        err = mp4_list_entry(self->entry_list, i, (void **)&p);
        if (err)
            goto bail;
        if (i == index - 1) {
            if (movie_time)
                *movie_time = current;
            if (media_time) {
                if (p->empty_edit)
                    *media_time = -1;
                else
                    *media_time = p->media_time;
            }
            if (duration)
                *duration = p->segment_duration;
        } else
            current += p->segment_duration;
    }
bail:
    return err;
}
