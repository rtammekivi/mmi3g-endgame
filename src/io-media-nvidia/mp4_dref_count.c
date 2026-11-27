/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -fno-optimize-sibling-calls -fno-strict-aliasing */
typedef unsigned u32;
typedef unsigned char u8;

typedef struct Mp4Dref {
    u32 type;
    u8 uuid[16];
    u32 size;
    unsigned long long size64;
    u32 bytes_read;
    u32 bytes_written;
    const char *name;
    void *super;
    void *create_from;
    void *get_name;
    void *serialize;
    void *calc_size;
    void *destroy;
    u32 version;
    u32 flags;
    void *add_data_entry;
    void *get_offset;
    void *add_sample_ref;
    void *add_samples;
    void *get_entry_count;
    void *get_entry;
    void *atom_list;
} Mp4Dref;

int mp4_list_count(void *list, u32 *out) __asm__("FUN_08133960");

u32 dref_get_entry_count(Mp4Dref *self) __asm__("FUN_0813c700");

u32 dref_get_entry_count(Mp4Dref *self)
{
    u32 count = 0;
    if (mp4_list_count(self->atom_list, &count))
        return 0;
    return count;
}
