/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
typedef unsigned u32;

struct Mp4Stream {
    u32 available;
    u32 indent;
    char pad[12];
    void (*destroy)(Mp4Stream *s);
};

struct Mp4Desc {
    char pad[36];
    int (*add)(Mp4Desc *d, Mp4Desc *e);
    char pad2[8];
    u32 x48;
};

struct Mp4Esds {
    char pad[80];
    Mp4Desc *desc;
};

struct Mp4Entry {
    char pad[20];
    u32 size;
    char pad2[32];
    int (*serialize)(Mp4Entry *a, char *buf);
    int (*calc_size)(Mp4Entry *a);
    void (*destroy)(Mp4Entry *a);
    char pad3[4];
    Mp4Esds *esds;
};

int mp4_handle_size(char **h, u32 *n) __asm__("FUN_081348a0");
int mp4_set_handle_size(char **h, u32 size) __asm__("FUN_08134760");
int mp4_mem_stream(char *p, u32 n, Mp4Stream **s) __asm__("FUN_08131020");
int mp4_parse_atom(Mp4Stream *s, Mp4Entry **out) __asm__("FUN_081374e0");
int mp4_parse_desc(Mp4Stream *s, Mp4Desc **d) __asm__("FUN_08135d20");

int mp4_entry_set_x48(char **h, u32 v) __asm__("FUN_081332e0");
int mp4_entry_set_x48(char **h, u32 v)
{
    int err;
    u32 size;
    Mp4Stream *is;
    Mp4Entry *entry;
    Mp4Esds *esds;
    Mp4Desc *d;
    entry = 0;
    is = 0;
    if (h == 0)
        return -2;
    err = mp4_handle_size(h, &size);
    if (err)
        goto bail;
    err = mp4_mem_stream(*h, size, &is);
    if (err)
        goto bail;
    is->indent = 0;
    err = mp4_parse_atom(is, &entry);
    if (err)
        goto bail;
    err = -2;
    esds = entry->esds;
    if (esds == 0)
        goto bail;
    err = -8;
    d = esds->desc;
    if (d == 0)
        goto bail;
    d->x48 = v;
    err = entry->calc_size(entry);
    if (err)
        goto bail;
    err = mp4_set_handle_size(h, entry->size);
    if (err)
        goto bail;
    err = entry->serialize(entry, *h);
bail:
    if (entry)
        entry->destroy(entry);
    if (is)
        is->destroy(is);
    return err;
}

int mp4_entry_add_desc(char **h, char **dh) __asm__("FUN_081333e0");
int mp4_entry_add_desc(char **h, char **dh)
{
    int err;
    u32 size;
    Mp4Stream *is;
    Mp4Entry *entry;
    Mp4Desc *desc;
    Mp4Esds *esds;
    Mp4Desc *d;
    entry = 0;
    is = 0;
    if (h == 0)
        return -2;
    err = mp4_handle_size(h, &size);
    if (err)
        goto bail;
    err = mp4_mem_stream(*h, size, &is);
    if (err)
        goto bail;
    is->indent = 0;
    err = mp4_parse_atom(is, &entry);
    if (err)
        goto bail;
    is->destroy(is);
    err = -2;
    esds = entry->esds;
    if (esds == 0)
        goto bail;
    err = -8;
    d = esds->desc;
    if (d == 0)
        goto bail;
    err = mp4_handle_size(dh, &size);
    if (err)
        goto bail;
    err = mp4_mem_stream(*dh, size, &is);
    if (err)
        goto bail;
    is->indent = 0;
    err = mp4_parse_desc(is, &desc);
    if (err)
        goto bail;
    is->destroy(is);
    err = -2;
    if (desc == 0)
        goto bail;
    err = d->add(d, desc);
    if (err)
        goto bail;
    err = entry->calc_size(entry);
    if (err)
        goto bail;
    err = mp4_set_handle_size(h, entry->size);
    if (err)
        goto bail;
    err = entry->serialize(entry, *h);
bail:
    if (entry)
        entry->destroy(entry);
    return err;
}
