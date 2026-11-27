/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
typedef unsigned u32;

extern "C" void *memcpy(void *d, const void *s, unsigned n);

struct Mp4Mapping {
    char pad[40];
    int (*close)(Mp4Mapping *m);
};

struct Mp4MemStream {
    u32 available;
    u32 indent;
    u32 debugging;
    void (*msg)(Mp4MemStream *s, char *m);
    Mp4Mapping *(*get_mapping)(Mp4MemStream *s);
    void (*destroy)(Mp4MemStream *s);
    int (*read8)(Mp4MemStream *s, u32 *out, char *m);
    int (*read16)(Mp4MemStream *s, u32 *out, char *m);
    int (*read32)(Mp4MemStream *s, u32 *out, char *m);
    int (*read_data)(Mp4MemStream *s, u32 n, char *out, char *m);
    char *base;
    char *ptr;
    Mp4Mapping *mapping;
};

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");
int mp4_mem_mapping(char *base, u32 size, Mp4Mapping **out) __asm__("FUN_08220400");

int mp4_mem_read_data(Mp4MemStream *s, u32 n, char *out, char *m) __asm__("FUN_08130fc0");
void mp4_mem_msg(Mp4MemStream *s, char *m) __asm__("FUN_081310c0");
void mp4_mem_destroy(Mp4MemStream *s) __asm__("FUN_081310e0");
Mp4Mapping *mp4_mem_get_mapping(Mp4MemStream *s) __asm__("FUN_08131120");
int mp4_mem_read8(Mp4MemStream *s, u32 *out, char *m) __asm__("FUN_08131140");
int mp4_mem_read16(Mp4MemStream *s, u32 *out, char *m) __asm__("FUN_08131180");
int mp4_mem_read32(Mp4MemStream *s, u32 *out, char *m) __asm__("FUN_081311e0");

int mp4_mem_read_data(Mp4MemStream *s, u32 n, char *out, char *m)
{
    int err;
    err = 0;
    if (s->available < n) {
        err = -4;
        goto bail;
    }
    memcpy(out, s->ptr, n);
    s->ptr += n;
    s->available -= n;
bail:
    return err;
}

int mp4_mem_stream(char *base, u32 size, Mp4MemStream **out) __asm__("FUN_08131020");
int mp4_mem_stream(char *base, u32 size, Mp4MemStream **out)
{
    int err;
    Mp4MemStream *s;
    s = (Mp4MemStream *)mp4_calloc(sizeof(Mp4MemStream));
    if (s == 0)
        return -3;
    s->available = size;
    s->base = base;
    s->ptr = base;
    s->destroy = mp4_mem_destroy;
    s->read8 = mp4_mem_read8;
    s->read16 = mp4_mem_read16;
    s->read32 = mp4_mem_read32;
    s->read_data = mp4_mem_read_data;
    s->msg = mp4_mem_msg;
    s->get_mapping = mp4_mem_get_mapping;
    err = mp4_mem_mapping(base, size, &s->mapping);
    *out = s;
    return err;
}

void mp4_mem_msg(Mp4MemStream *s, char *m)
{
}

void mp4_mem_destroy(Mp4MemStream *s)
{
    if (s && s->mapping)
        s->mapping->close(s->mapping);
    mp4_free(s);
}

Mp4Mapping *mp4_mem_get_mapping(Mp4MemStream *s)
{
    return s->mapping;
}

int mp4_mem_read8(Mp4MemStream *s, u32 *out, char *m)
{
    int err;
    unsigned char c;
    if (s == 0 || out == 0)
        return -2;
    err = mp4_mem_read_data(s, 1, (char *)&c, 0);
    *out = c;
    return err;
}

int mp4_mem_read16(Mp4MemStream *s, u32 *out, char *m)
{
    int err;
    unsigned char c;
    u32 v;
    err = 0;
    if (s->available < 2) {
        err = -4;
        goto bail;
    }
    err = mp4_mem_read_data(s, 1, (char *)&c, 0);
    if (err)
        goto bail;
    v = c << 8;
    err = mp4_mem_read_data(s, 1, (char *)&c, 0);
    if (err)
        goto bail;
    *out = v | c;
bail:
    return err;
}

int mp4_mem_read32(Mp4MemStream *s, u32 *out, char *m)
{
    int err;
    u32 hi;
    u32 lo;
    err = 0;
    if (s->available < 4) {
        err = -4;
        goto bail;
    }
    err = mp4_mem_read16(s, &hi, 0);
    if (err)
        goto bail;
    err = mp4_mem_read16(s, &lo, 0);
    if (err)
        goto bail;
    *out = (hi << 16) | lo;
bail:
    return err;
}
