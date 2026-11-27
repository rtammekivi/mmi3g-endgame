/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
typedef unsigned u32;
typedef unsigned char u8;

struct Mp4Desc {
    u32 tag;
    u32 size;
    const char *name;
    u32 bytes_read;
    u32 bytes_written;
};

#define PUT8_V(v) \
    if (self->bytes_written + 1 > self->size) { \
        err = -4; \
        goto bail; \
    } \
    *buffer++ = (v); \
    self->bytes_written += 1

int mp4_encode_base_desc(Mp4Desc *self, char *buffer) __asm__("FUN_0813e660");
int mp4_encode_base_desc(Mp4Desc *self, char *buffer)
{
    int err;
    u32 length;
    u8 vals[4];
    err = 0;
    self->bytes_written = 0;
    length = self->size - 5;
    vals[3] = (u8)(length & 0x7f);
    length >>= 7;
    vals[2] = (u8)((length & 0x7f) | 0x80);
    length >>= 7;
    vals[1] = (u8)((length & 0x7f) | 0x80);
    length >>= 7;
    vals[0] = (u8)((length & 0x7f) | 0x80);
    PUT8_V(self->tag);
    PUT8_V(vals[0]);
    PUT8_V(vals[1]);
    PUT8_V(vals[2]);
    PUT8_V(vals[3]);
bail:
    return err;
}
