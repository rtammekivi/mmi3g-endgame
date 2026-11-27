/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
typedef unsigned u32;
typedef unsigned char u8;

struct Mp4Stream {
    u32 available;
    u32 indent;
    u32 debugging;
    void (*msg)(Mp4Stream *s, const char *m);
    char pad[28];
    u8 *ptr;
};

struct Mp4Desc {
    u32 tag;
    u32 size;
    char *name;
    u32 bytes_read;
    u32 bytes_written;
    int (*create)(Mp4Desc *d, Mp4Stream *s);
    int (*serialize)(Mp4Desc *d, char *buf);
    int (*calc_size)(Mp4Desc *d);
    void (*destroy)(Mp4Desc *d);
};

struct Mp4DecoderConfigDesc {
    u32 tag;
    u32 size;
    char *name;
    u32 bytes_read;
    u32 bytes_written;
    int (*create)(Mp4DecoderConfigDesc *d, Mp4Stream *s);
    int (*serialize)(Mp4DecoderConfigDesc *d, char *buf);
    int (*calc_size)(Mp4DecoderConfigDesc *d);
    void (*destroy)(Mp4DecoderConfigDesc *d);
    u32 object_type;
    u32 stream_type;
    u32 up_stream;
    u32 buffer_size;
    u32 max_bitrate;
    u32 avg_bitrate;
    Mp4Desc *specific_info;
};

extern const char s_name[] __asm__("s_082b2ff4");
extern const char s_bogus[] __asm__("s_082b3010");
extern const char s_no_info[] __asm__("s_082b3038");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");
int mp4_encode_base_desc(Mp4DecoderConfigDesc *d, char *buf) __asm__("FUN_0813e660");
int mp4_parse_desc(Mp4Stream *s, Mp4Desc **out) __asm__("FUN_08135d20");

int mp4_dcd_calc_size(Mp4DecoderConfigDesc *d) __asm__("FUN_081361e0");
int mp4_dcd_serialize(Mp4DecoderConfigDesc *d, char *buf) __asm__("FUN_08136220");
int mp4_dcd_read(Mp4DecoderConfigDesc *d, Mp4Stream *s) __asm__("FUN_08136360");
void mp4_dcd_destroy(Mp4DecoderConfigDesc *d) __asm__("FUN_08136500");

int mp4_decoder_config_desc_create(u32 tag, u32 size, u32 bytes_read, Mp4DecoderConfigDesc **out) __asm__("FUN_08136160");
int mp4_decoder_config_desc_create(u32 tag, u32 size, u32 bytes_read, Mp4DecoderConfigDesc **out)
{
    int err;
    Mp4DecoderConfigDesc *self;
    err = 0;
    self = (Mp4DecoderConfigDesc *)mp4_calloc(sizeof(Mp4DecoderConfigDesc));
    if (self == 0) {
        err = -3;
        goto bail;
    }
    self->tag = tag;
    self->size = size;
    self->name = (char *)s_name;
    self->bytes_read = bytes_read;
    self->create = mp4_dcd_read;
    self->calc_size = mp4_dcd_calc_size;
    self->serialize = mp4_dcd_serialize;
    self->destroy = mp4_dcd_destroy;
    *out = self;
bail:
    return err;
}

int mp4_dcd_calc_size(Mp4DecoderConfigDesc *self)
{
    int err;
    err = 0;
    self->size = 5;
    self->size += 13;
    if (self->specific_info) {
        err = self->specific_info->calc_size(self->specific_info);
        if (err)
            goto bail;
        self->size += self->specific_info->size;
    }
bail:
    return err;
}

#define PUT_CHECK(n) \
    if (self->bytes_written + (n) > self->size) { \
        err = -4; \
        goto bail; \
    }

int mp4_dcd_serialize(Mp4DecoderConfigDesc *self, char *buffer)
{
    int err;
    u8 val;
    err = mp4_encode_base_desc(self, buffer);
    if (err)
        goto bail;
    buffer += 5;
    PUT_CHECK(1)
    *buffer++ = (u8)self->object_type;
    self->bytes_written += 1;
    val = self->stream_type << 2;
    if (self->up_stream)
        val |= 2;
    val |= 1;
    PUT_CHECK(1)
    *buffer++ = val;
    self->bytes_written += 1;
    PUT_CHECK(3)
    *buffer++ = (u8)(self->buffer_size >> 16);
    *buffer++ = (u8)(self->buffer_size >> 8);
    *buffer++ = (u8)self->buffer_size;
    self->bytes_written += 3;
    PUT_CHECK(4)
    *buffer++ = (u8)(self->max_bitrate >> 24);
    *buffer++ = (u8)(self->max_bitrate >> 16);
    *buffer++ = (u8)(self->max_bitrate >> 8);
    *buffer++ = (u8)self->max_bitrate;
    self->bytes_written += 4;
    PUT_CHECK(4)
    *buffer++ = (u8)(self->avg_bitrate >> 24);
    *buffer++ = (u8)(self->avg_bitrate >> 16);
    *buffer++ = (u8)(self->avg_bitrate >> 8);
    *buffer++ = (u8)self->avg_bitrate;
    self->bytes_written += 4;
    if (self->specific_info) {
        PUT_CHECK(self->specific_info->size)
        err = self->specific_info->serialize(self->specific_info, buffer);
        if (err)
            goto bail;
        self->bytes_written += self->specific_info->bytes_written;
    }
bail:
    return err;
}

#define GET8(dst) \
    *(u8 *)&(dst) = *in->ptr; \
    in->ptr += 1; \
    in->available -= 1; \
    self->bytes_read += 1;

#define GET16(dst) \
    ((u8 *)&(dst))[0] = in->ptr[1]; \
    ((u8 *)&(dst))[1] = in->ptr[0]; \
    in->ptr += 2; \
    in->available -= 2; \
    self->bytes_read += 2;

#define GET32(dst) \
    ((u8 *)&(dst))[0] = in->ptr[3]; \
    ((u8 *)&(dst))[1] = in->ptr[2]; \
    ((u8 *)&(dst))[2] = in->ptr[1]; \
    ((u8 *)&(dst))[3] = in->ptr[0]; \
    in->ptr += 4; \
    in->available -= 4; \
    self->bytes_read += 4;

int mp4_dcd_read(Mp4DecoderConfigDesc *self, Mp4Stream *in)
{
    int err;
    u32 val;
    u8 *vp;
    Mp4Desc *desc;
    err = 0;
    vp = (u8 *)&val;
    GET8(self->object_type)
    GET8(*vp)
    self->up_stream = val & 2;
    self->stream_type = val >> 2;
    GET16(*vp)
    self->buffer_size = val << 8;
    GET8(*vp)
    self->buffer_size |= val;
    GET32(self->max_bitrate)
    GET32(self->avg_bitrate)
    if (self->bytes_read < self->size) {
        err = mp4_parse_desc(in, &desc);
        if (err)
            goto bail;
        self->bytes_read += desc->size;
        if (desc->tag == 5) {
            self->specific_info = desc;
            self->bytes_read += desc->size;
        } else
            in->msg(in, s_bogus);
    } else
        in->msg(in, s_no_info);
bail:
    return err;
}

void mp4_dcd_destroy(Mp4DecoderConfigDesc *self)
{
    if (self->specific_info) {
        self->specific_info->destroy(self->specific_info);
        self->specific_info = 0;
    }
    mp4_free(self);
}
