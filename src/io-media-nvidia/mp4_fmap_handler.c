/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
/* asmtree-syms: strlen=0x08045d20 strncmp=0x0804572c strcat=0x080455a0 strcpy=0x08044fb8 */
typedef unsigned u32;
typedef unsigned long long u64;

typedef struct gs_Fmo {
    char pad[12];
    char *parent;
    char pad16[20];
    int (*close)(struct gs_Fmo *self);
    char pad40[8];
    int (*seek)(struct gs_Fmo *self, u64 offset);
    u64 (*read)(struct gs_Fmo *self, char *dst, u64 size, u64 count);
} gs_Fmo;

typedef struct gs_Stream {
    char pad[16];
    gs_Fmo *(*get_fmo)(struct gs_Stream *is);
} gs_Stream;

typedef struct gs_DataEntry {
    char base[72];
    u32 flags;
    char pad76[24];
    char *location;
} gs_DataEntry;

typedef struct gs_Fdh {
    int (*open)(struct gs_Fdh *s, gs_Stream *is, gs_DataEntry *entry);
    int (*close)(struct gs_Fdh *s);
    int (*copy_data)(struct gs_Fdh *s, u64 offset, char *dst, u32 bytes);
    gs_Stream *input_stream;
    gs_DataEntry *entry_atom;
    gs_Fmo *mapping_object;
} gs_Fdh;

extern const char s_082bc344[] __asm__("s_082bc344");
extern const char s_082bc34c[] __asm__("s_082bc34c");

unsigned strlen(const char *s);
int strncmp(const char *a, const char *b, unsigned n);
char *strcat(char *d, const char *s);
char *strcpy(char *d, const char *s);
void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");
int mp4_new_handle(u32 size, char ***h) __asm__("FUN_081346c0");
int mp4_set_handle_size(char **h, u32 size) __asm__("FUN_08134760");
int mp4_dispose_handle(char **h) __asm__("FUN_081348e0");
int mp4_assert_file_exists(char *name) __asm__("FUN_082175e0");
int mp4_create_fmo(char *name, gs_Fmo **out) __asm__("FUN_08217580");

int gs_fdh_canonical_path(gs_Stream *is, gs_DataEntry *entry, char **out) __asm__("FUN_08225360");
int gs_fdh_open(gs_Fdh *s, gs_Stream *is, gs_DataEntry *entry) __asm__("FUN_082254a0");
int gs_fdh_close(gs_Fdh *s) __asm__("FUN_08225580");
int gs_fdh_copy_data(gs_Fdh *s, u64 offset, char *dst, u32 bytes) __asm__("FUN_082255a0");

int mp4_preflight_fmap_handler(gs_Stream *is, gs_DataEntry *entry) __asm__("FUN_08225220");
int mp4_preflight_fmap_handler(gs_Stream *is, gs_DataEntry *entry)
{
    int err;
    char **path_h;
    err = 0;
    path_h = 0;
    if (entry->flags == 1)
        goto bail;
    err = mp4_new_handle(1024, &path_h);
    if (err)
        goto bail;
    err = gs_fdh_canonical_path(is, entry, path_h);
    if (err)
        goto bail;
    err = mp4_assert_file_exists(*path_h);
    if (err)
        goto bail;
bail:
    if (path_h)
        mp4_dispose_handle(path_h);
    return err;
}

int mp4_create_fmap_handler(gs_Stream *is, gs_DataEntry *entry, gs_Fdh **out) __asm__("FUN_082252a0");
int mp4_create_fmap_handler(gs_Stream *is, gs_DataEntry *entry, gs_Fdh **out)
{
    int err;
    gs_Fdh *self;
    err = 0;
    self = (gs_Fdh *)mp4_calloc(sizeof(gs_Fdh));
    if (self == 0) {
        err = -3;
        goto bail;
    }
    self->input_stream = is;
    self->copy_data = gs_fdh_copy_data;
    self->entry_atom = entry;
    self->open = gs_fdh_open;
    self->close = gs_fdh_close;
    err = gs_fdh_open(self, is, entry);
    *out = self;
bail:
    return err;
}

int mp4_dispose_fmap_handler(gs_Fdh *dh, gs_DataEntry *entry) __asm__("FUN_08225300");
int mp4_dispose_fmap_handler(gs_Fdh *dh, gs_DataEntry *entry)
{
    int err;
    err = 0;
    if (entry->flags == 1) {
        mp4_free(dh);
        return err;
    }
    err = dh->mapping_object->close(dh->mapping_object);
    mp4_free(dh);
    return err;
}

int gs_fdh_canonical_path(gs_Stream *is, gs_DataEntry *entry, char **out)
{
    int err;
    char *fname;
    if (entry == 0 || entry->flags == 1 || out == 0) {
        err = -2;
        goto bail;
    }
    err = 0;
    fname = entry->location;
    if (strncmp(fname, s_082bc344, 7) == 0 || strncmp(fname, s_082bc34c, 7) == 0) {
        err = mp4_set_handle_size(out, strlen(fname + 6));
        if (err)
            goto bail;
        strcpy(*out, fname + 7);
    } else {
        char *parent = 0;
        if (is)
            parent = is->get_fmo(is)->parent;
        if (parent) {
            err = mp4_set_handle_size(out, strlen(parent) + strlen(fname) + 1);
            if (err)
                goto bail;
            strcpy(*out, parent);
            strcat(*out, fname);
        } else {
            err = mp4_set_handle_size(out, strlen(fname) + 1);
            if (err)
                goto bail;
            strcat(*out, fname);
        }
    }
bail:
    return err;
}

int gs_fdh_open(gs_Fdh *s, gs_Stream *is, gs_DataEntry *entry)
{
    int err;
    gs_Fdh *self = s;
    char **path_h = 0;
    err = 0;
    if (entry->flags == 1) {
        if (is == 0) {
            err = -2;
            goto bail;
        }
        self->mapping_object = is->get_fmo(is);
        if (self->mapping_object == 0) {
            err = -4;
            goto bail;
        }
    } else {
        err = mp4_new_handle(1024, &path_h);
        if (err)
            goto bail;
        err = gs_fdh_canonical_path(is, entry, path_h);
        if (err)
            goto bail;
        err = mp4_create_fmo(*path_h, &self->mapping_object);
        if (err)
            goto bail;
        err = mp4_dispose_handle(path_h);
        if (err)
            goto bail;
    }
bail:
    if (path_h)
        mp4_dispose_handle(path_h);
    return err;
}

int gs_fdh_close(gs_Fdh *s)
{
    int err;
    gs_Fdh *self = s;
    err = self->mapping_object->close(self->mapping_object);
    return err;
}

int gs_fdh_copy_data(gs_Fdh *s, u64 offset, char *dst, u32 bytes)
{
    int err;
    gs_Fdh *self = s;
    err = 0;
    if (self == 0) {
        err = -2;
        goto bail;
    }
    if (self->mapping_object) {
        err = self->mapping_object->seek(self->mapping_object, offset);
        if (err)
            goto bail;
        if (self->mapping_object->read(self->mapping_object, dst, 1, bytes) == 0) {
            err = -4;
            goto bail;
        }
    }
bail:
    return err;
}
