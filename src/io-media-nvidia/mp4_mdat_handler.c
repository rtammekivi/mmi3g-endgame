/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
/* asmtree-syms: memcpy=0x0804524c */
typedef unsigned u32;
typedef unsigned char u8;
typedef unsigned long long u64;

typedef struct gs_Mdat {
    char base[76];
    char *data;
    u64 data_size;
} gs_Mdat;

typedef struct gs_MdatHandler {
    int (*open)(struct gs_MdatHandler *s, void *is, void *entry);
    int (*close)(struct gs_MdatHandler *s);
    int (*copy_data)(struct gs_MdatHandler *s, u64 offset, char *dst, u32 bytes);
    gs_Mdat *mdat;
} gs_MdatHandler;

void *memcpy(void *d, const void *s, unsigned n);
void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");

int gs_mdat_open(gs_MdatHandler *s, void *is, void *entry) __asm__("FUN_08222c00");
int gs_mdat_close(gs_MdatHandler *s) __asm__("FUN_08222c20");
int gs_mdat_copy_data(gs_MdatHandler *s, u64 offset, char *dst, u32 bytes) __asm__("FUN_08222c40");

int mp4_create_mdat_handler(gs_Mdat *mdat, gs_MdatHandler **out) __asm__("FUN_08222ba0");
int mp4_create_mdat_handler(gs_Mdat *mdat, gs_MdatHandler **out)
{
    int err;
    gs_MdatHandler *self;
    err = 0;
    self = (gs_MdatHandler *)mp4_calloc(sizeof(gs_MdatHandler));
    if (self == 0) {
        err = -3;
        goto bail;
    }
    self->copy_data = gs_mdat_copy_data;
    self->mdat = mdat;
    self->open = gs_mdat_open;
    self->close = gs_mdat_close;
    *out = self;
bail:
    return err;
}

int gs_mdat_open(gs_MdatHandler *s, void *is, void *entry)
{
    return 0;
}

int gs_mdat_close(gs_MdatHandler *s)
{
    mp4_free(s);
    return 0;
}

int gs_mdat_copy_data(gs_MdatHandler *s, u64 offset, char *dst, u32 bytes)
{
    int err;
    gs_MdatHandler *self = s;
    err = 0;
    if (self == 0 || self->mdat == 0 || self->mdat->data == 0 || self->mdat->data_size < offset + bytes) {
        err = -2;
        goto bail;
    } else {
        char *src = self->mdat->data;
        src += offset;
        memcpy(dst, src, bytes);
    }
bail:
    return err;
}
