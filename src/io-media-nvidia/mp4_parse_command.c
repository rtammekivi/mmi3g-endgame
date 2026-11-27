/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
typedef unsigned u32;

typedef struct gs_Stream {
    char pad[24];
    int (*read8)(struct gs_Stream *is, u32 *out, const char *msg);
} gs_Stream;

typedef struct gs_Desc {
    u32 tag;
    u32 size;
    const char *name;
    u32 bytes_read;
    u32 bytes_written;
    int (*create_from)(struct gs_Desc *s, gs_Stream *is);
} gs_Desc;

extern const char s_082bc318[] __asm__("s_082bc318");
extern const char s_082bc324[] __asm__("s_082bc324");

int mp4_create_od_update(u32 tag, u32 size, u32 bytes_read, gs_Desc **out) __asm__("FUN_08270820");
int mp4_create_esd_update(u32 tag, u32 size, u32 bytes_read, gs_Desc **out) __asm__("FUN_08225640");
int mp4_create_default_command(u32 tag, u32 size, u32 bytes_read, gs_Desc **out) __asm__("FUN_08270ce0");

#define GET_DESCRIPTOR_BYTE(v, what) \
    err = is->read8(is, &v, what); \
    if (err) \
        goto bail; \
    bytes_read++

int mp4_parse_command(gs_Stream *is, gs_Desc **out) __asm__("FUN_08224e80");
int mp4_parse_command(gs_Stream *is, gs_Desc **out)
{
    int err;
    u32 tag;
    u32 size;
    u32 val;
    u32 size_bytes;
    gs_Desc *desc;
    u32 bytes_read;
    if (is == 0 || out == 0) {
        err = -2;
        goto bail;
    }
    bytes_read = 0;
    GET_DESCRIPTOR_BYTE(tag, s_082bc318);
    size = 0;
    size_bytes = 1;
    do {
        GET_DESCRIPTOR_BYTE(val, s_082bc324);
        size_bytes++;
        size <<= 7;
        size |= val & 0x7f;
    } while (val & 0x80);
    size += size_bytes;
    switch (tag) {
    case 1:
        err = mp4_create_od_update(tag, size, bytes_read, &desc);
        if (err)
            goto bail;
        break;
    case 3:
        err = mp4_create_esd_update(tag, size, bytes_read, &desc);
        if (err)
            goto bail;
        break;
    default:
        err = mp4_create_default_command(tag, size, bytes_read, &desc);
        if (err)
            goto bail;
        break;
    }
    err = desc->create_from(desc, is);
    if (err)
        goto bail;
    *out = desc;
bail:
    return err;
}
