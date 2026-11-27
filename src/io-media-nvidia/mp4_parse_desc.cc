/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
/* asmtree-syms: s_082b2fb4=0x082b2fb4 s_082b2fd0=0x082b2fd0 */
typedef unsigned u32;

struct Mp4Stream {
    u32 available;
    u32 available_hi;
    u32 indent;
    void (*msg)(Mp4Stream *s, const char *m);
    void *get_mapping;
    void *destroy;
    int (*read8)(Mp4Stream *s, u32 *out, const char *m);
};

struct Mp4Desc {
    u32 tag;
    u32 size;
    char *name;
    u32 bytes_read;
    u32 bytes_written;
    int (*create)(Mp4Desc *d, Mp4Stream *s);
};

extern const char s_open[] __asm__("s_082b2fb4");
extern const char s_tag[] __asm__("s_082b2fb8");
extern const char s_size[] __asm__("s_082b2fc4");
extern const char s_close[] __asm__("s_082b2fd0");

int mp4_create_iod(u32 tag, u32 size, u32 bytes_read, Mp4Desc **out) __asm__("FUN_081339a0");
int mp4_create_bc4(u32 tag, u32 size, u32 bytes_read, Mp4Desc **out) __asm__("FUN_08134bc0");
int mp4_create_es_desc(u32 tag, u32 size, u32 bytes_read, Mp4Desc **out) __asm__("FUN_08134da0");
int mp4_create_default_desc(u32 tag, u32 size, u32 bytes_read, Mp4Desc **out) __asm__("FUN_08135f40");
int mp4_create_decoder_config(u32 tag, u32 size, u32 bytes_read, Mp4Desc **out) __asm__("FUN_08136160");
int mp4_create_sl_config(u32 tag, u32 size, u32 bytes_read, Mp4Desc **out) __asm__("FUN_0821dc40");
int mp4_create_od(u32 tag, u32 size, u32 bytes_read, Mp4Desc **out) __asm__("FUN_08223620");
int mp4_create_es_id_ref(u32 tag, u32 size, u32 bytes_read, Mp4Desc **out) __asm__("FUN_08224c40");

int mp4_parse_desc(Mp4Stream *in, Mp4Desc **out) __asm__("FUN_08135d20");
int mp4_parse_desc(Mp4Stream *in, Mp4Desc **out)
{
    int err;
    u32 tag;
    u32 val;
    Mp4Desc *desc;
    u32 size;
    u32 size_bytes;
    u32 bytes_read;
    u32 more;
    u32 lo;
    if (in == 0 || out == 0) {
        err = -2;
        goto bail;
    }
    in->msg(in, s_open);
    in->indent++;
    err = in->read8(in, &tag, s_tag);
    if (err)
        goto bail;
    bytes_read = 1;
    size = 0;
    size_bytes = 1;
    do {
        err = in->read8(in, &val, s_size);
        if (err)
            goto bail;
        bytes_read++;
        lo = val & 0x7f;
        more = val & 0x80;
        size <<= 7;
        size_bytes++;
        size |= lo;
    } while (more);
    size += size_bytes;
    switch (tag) {
    case 2:
    case 16:
        err = mp4_create_iod(16, size, bytes_read, &desc);
        break;
    case 3:
        err = mp4_create_es_desc(tag, size, bytes_read, &desc);
        break;
    case 4:
        err = mp4_create_decoder_config(tag, size, bytes_read, &desc);
        break;
    case 6:
        err = mp4_create_sl_config(tag, size, bytes_read, &desc);
        break;
    case 5:
        err = mp4_create_default_desc(tag, size, bytes_read, &desc);
        break;
    case 14:
        err = mp4_create_bc4(tag, size, bytes_read, &desc);
        break;
    case 15:
        err = mp4_create_es_id_ref(tag, size, bytes_read, &desc);
        break;
    case 1:
    case 17:
        err = mp4_create_od(1, size, bytes_read, &desc);
        break;
    default:
        err = mp4_create_default_desc(tag, size, bytes_read, &desc);
        break;
    }
    if (err)
        goto bail;
    err = desc->create(desc, in);
    if (err)
        goto bail;
    *out = desc;
    in->indent--;
    in->msg(in, s_close);
bail:
    return err;
}
