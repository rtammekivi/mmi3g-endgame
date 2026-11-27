/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
typedef unsigned u32;

struct Mp4ListEntry {
    Mp4ListEntry *link;
    void *data;
};

struct Mp4List {
    Mp4ListEntry *head;
    Mp4ListEntry *tail;
    u32 count;
    u32 found_index;
    Mp4ListEntry *found;
};

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");

int mp4_list_prepend(Mp4List *list, void *item) __asm__("FUN_08133700");
int mp4_list_prepend(Mp4List *list, void *item)
{
    int err;
    Mp4ListEntry *entry;
    err = 0;
    entry = (Mp4ListEntry *)mp4_calloc(sizeof(Mp4ListEntry));
    if (entry == 0) {
        err = -3;
        goto bail;
    }
    entry->data = item;
    if (list->head == 0) {
        list->tail = entry;
        list->count = 1;
    } else {
        list->count += 1;
        entry->link = list->head;
    }
    list->head = entry;
    list->found_index = 0;
    list->found = entry;
bail:
    return err;
}

int mp4_list_add(void *item, Mp4List *list) __asm__("FUN_08133780");
int mp4_list_add(void *item, Mp4List *list)
{
    int err;
    Mp4ListEntry *entry;
    err = 0;
    if (list == 0) {
        err = -2;
        goto bail;
    }
    entry = (Mp4ListEntry *)mp4_calloc(sizeof(Mp4ListEntry));
    if (entry == 0) {
        err = -3;
        goto bail;
    }
    entry->data = item;
    if (list->head == 0) {
        list->head = entry;
        list->count = 1;
    } else {
        list->count += 1;
        list->tail->link = entry;
    }
    list->tail = entry;
    list->found_index = list->count - 1;
    list->found = entry;
bail:
    return err;
}

int mp4_list_destroy(Mp4List *list) __asm__("FUN_08133840");
int mp4_list_destroy(Mp4List *list)
{
    int err;
    Mp4ListEntry *entry;
    Mp4ListEntry *next;
    err = 0;
    if (list == 0) {
        err = -2;
        goto bail;
    }
    entry = list->head;
    while (entry) {
        next = entry->link;
        mp4_free(entry);
        entry = next;
    }
    mp4_free(list);
bail:
    return err;
}

int mp4_list_entry(Mp4List *list, u32 index, void **out) __asm__("FUN_081338a0");
int mp4_list_entry(Mp4List *list, u32 index, void **out)
{
    int err;
    u32 i;
    Mp4ListEntry *entry;
    err = 0;
    if (list == 0 || out == 0) {
        err = -2;
        goto bail;
    }
    if (__builtin_expect(index >= list->count, 1)) {
        err = -2;
        goto bail;
    }
    if (index < list->found_index) {
        list->found_index = 0;
        list->found = list->head;
    }
    for (i = list->found_index, entry = list->found; i < index; i++, entry = entry->link)
        ;
    list->found_index = index;
    list->found = entry;
    *out = entry->data;
bail:
    return err;
}

int mp4_list_create(Mp4List **out) __asm__("FUN_08133900");
int mp4_list_create(Mp4List **out)
{
    int err;
    Mp4List *list;
    err = 0;
    list = (Mp4List *)mp4_calloc(sizeof(Mp4List));
    if (list == 0) {
        err = -3;
        goto bail;
    }
    list->found_index = (u32)-1;
    *out = list;
bail:
    return err;
}

int mp4_list_count(Mp4List *list, u32 *out) __asm__("FUN_08133960");
int mp4_list_count(Mp4List *list, u32 *out)
{
    int err;
    err = 0;
    if (list == 0 || out == 0) {
        err = -2;
        goto bail;
    }
    *out = list->count;
bail:
    return err;
}
