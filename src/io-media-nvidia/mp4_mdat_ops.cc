/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
/* asmtree-syms: memcpy=0x0804524c s_082bc27c=0x082bc27c */
typedef unsigned u32;
typedef unsigned char u8;
typedef unsigned long long u64;

struct Mp4Stream;

struct Mp4Atom {
    u32 type;
    u8 uuid[16];
    u32 size;
    u64 size64;
    u32 bytes_read;
    u32 bytes_written;
    const char *name;
    Mp4Atom *super;
    int (*create_from)(Mp4Atom *self, Mp4Atom *proto, Mp4Stream *is);
    const char *(*get_name)(Mp4Atom *self);
    int (*serialize)(Mp4Atom *self, char *buf);
    int (*calc_size)(Mp4Atom *self);
    void (*destroy)(Mp4Atom *self);
};

struct Mp4MdatAtom : Mp4Atom {
    int (*add_data)(Mp4MdatAtom *self, char **h);
    int (*write_to_file)(Mp4MdatAtom *self, void *fp);
    char *data;
    u64 data_size;
    void *fp;
    char filename[0x4100];
    u32 x415c;
};

extern "C" void *memcpy(void *d, const void *s, unsigned n);

extern const char s_082bc27c[] __asm__("s_082bc27c");

void *mp4_realloc(void *p, u32 n) __asm__("FUN_0816ff00");
int mp4_serialize_base_fields(Mp4Atom *self, char *buffer) __asm__("FUN_08137300");
int mp4_handle_size(char **h, u32 *out) __asm__("FUN_081348a0");
void *mp4_fopen(const char *name, const char *mode) __asm__("FUN_08224480");
u64 mp4_fread(void *p, u64 size, void *fp, u64 n) __asm__("FUN_082244a0");
u64 mp4_fwrite(const void *p, u64 size, void *fp, u64 n) __asm__("FUN_082244c0");
int mp4_fclose(void *fp) __asm__("FUN_082244e0");
int mp4_fseek(void *fp, long off, int whence) __asm__("FUN_08224500");
int gr_mdat_calc_size(Mp4Atom *s) __asm__("FUN_082218c0");

int gr_mdat_serialize(Mp4Atom *s, char *buffer) __asm__("FUN_08221be0");
int gr_mdat_serialize(Mp4Atom *s, char *buffer)
{
    int err;
    Mp4MdatAtom *self = (Mp4MdatAtom *)s;
    err = mp4_serialize_base_fields(s, buffer);
    if (err)
        goto bail;
    buffer += self->bytes_written;
    if (self->filename[0] == 0) {
        if (self->bytes_written + (u32)self->data_size > self->size) {
            err = -4;
            goto bail;
        }
        memcpy(buffer, self->data, (u32)self->data_size);
        self->bytes_written += (u32)self->data_size;
    } else {
        self->fp = 0;
        self->fp = mp4_fopen(self->filename, s_082bc27c);
        mp4_fseek(self->fp, 8, 0);
        mp4_fread(buffer, 1, self->fp, (u32)self->data_size);
        mp4_fclose(self->fp);
    }
bail:
    return err;
}

int gr_mdat_write_to_file(Mp4MdatAtom *self, void *fp) __asm__("FUN_08221cc0");
int gr_mdat_write_to_file(Mp4MdatAtom *self, void *fp)
{
    int err;
    u64 written;
    char buffer[16];
    err = -2;
    if (fp == 0)
        goto bail;
    err = gr_mdat_calc_size(self);
    if (err)
        goto bail;
    err = mp4_serialize_base_fields(self, buffer);
    if (err)
        goto bail;
    written = mp4_fwrite(buffer, 1, fp, self->bytes_written);
    if (written != self->bytes_written) {
        err = -4;
        goto bail;
    }
    written = mp4_fwrite(self->data, 1, fp, (u32)self->data_size);
    if (written != self->data_size) {
        err = -4;
        goto bail;
    }
    self->bytes_written += written;
bail:
    return err;
}

int gr_mdat_add_data(Mp4MdatAtom *self, char **h) __asm__("FUN_08221da0");
int gr_mdat_add_data(Mp4MdatAtom *self, char **h)
{
    int err;
    u32 size;
    err = mp4_handle_size(h, &size);
    if (err)
        goto bail;
    if (size) {
        if (self->fp) {
            mp4_fwrite(*h, 1, self->fp, size);
        } else {
            self->data = (char *)mp4_realloc(self->data, (u32)self->data_size + size);
            if (self->data == 0) {
                err = -3;
                goto bail;
            }
            memcpy(self->data + (u32)self->data_size, *h, size);
        }
        self->data_size += size;
    }
bail:
    return err;
}


