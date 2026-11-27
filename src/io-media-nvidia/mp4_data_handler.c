/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
typedef unsigned u32;

typedef struct gs_DataEntry {
    char base[72];
    u32 flags;
} gs_DataEntry;

struct gs_Stream;

int mp4_create_fmap_handler(struct gs_Stream *is, gs_DataEntry *entry, void **out) __asm__("FUN_082252a0");
int mp4_dispose_fmap_handler(void *dh, gs_DataEntry *entry) __asm__("FUN_08225300");
int mp4_preflight_fmap_handler(struct gs_Stream *is, gs_DataEntry *entry) __asm__("FUN_08225220");

int mp4_create_data_handler(struct gs_Stream *is, gs_DataEntry *entry, void **out) __asm__("FUN_08224e00");
int mp4_create_data_handler(struct gs_Stream *is, gs_DataEntry *entry, void **out)
{
    return mp4_create_fmap_handler(is, entry, out);
}

int mp4_dispose_data_handler(void *dh, gs_DataEntry *entry) __asm__("FUN_08224e20");
int mp4_dispose_data_handler(void *dh, gs_DataEntry *entry)
{
    return mp4_dispose_fmap_handler(dh, entry);
}

int mp4_preflight_data_handler(struct gs_Stream *is, gs_DataEntry *entry) __asm__("FUN_08224e40");
int mp4_preflight_data_handler(struct gs_Stream *is, gs_DataEntry *entry)
{
    if (entry->flags == 1)
        return 0;
    return mp4_preflight_fmap_handler(is, entry);
}
