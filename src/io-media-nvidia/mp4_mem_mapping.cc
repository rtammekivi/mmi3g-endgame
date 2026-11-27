/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
typedef unsigned u32;

struct Mp4MemMapping {
    char *data;
    u32 size;
    char pad[24];
    int (*open)(Mp4MemMapping *s, const char *name);
    int (*close)(Mp4MemMapping *s);
    int (*destroy)(Mp4MemMapping *s);
    char pad2[12];
};

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");

int gr_map_close(Mp4MemMapping *s) __asm__("FUN_08220460");
int gr_map_open(Mp4MemMapping *s, const char *name) __asm__("FUN_08220480");
int gr_map_destroy(Mp4MemMapping *s) __asm__("FUN_082204a0");

int gr_mem_mapping(char *src, u32 size, Mp4MemMapping **out) __asm__("FUN_08220400");
int gr_mem_mapping(char *src, u32 size, Mp4MemMapping **out)
{
    int err;
    Mp4MemMapping *self;
    err = 0;
    self = (Mp4MemMapping *)mp4_calloc(sizeof(Mp4MemMapping));
    if (self == 0) {
        err = -3;
        goto bail;
    }
    self->destroy = gr_map_destroy;
    self->open = gr_map_open;
    self->close = gr_map_close;
    self->data = src;
    self->size = size;
    *out = self;
bail:
    return err;
}

int gr_map_close(Mp4MemMapping *s)
{
    int err;
    err = 0;
    return err;
}

int gr_map_open(Mp4MemMapping *s, const char *name)
{
    int err;
    err = 0;
    if (name) {
        err = -2;
        goto bail;
    }
bail:
    return err;
}

int gr_map_destroy(Mp4MemMapping *s)
{
    int err;
    err = 0;
    mp4_free(s);
    return err;
}
