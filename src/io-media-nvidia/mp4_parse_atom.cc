/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
/* asmtree-syms: s_082b3064=0x082b3064 s_082b3068=0x082b3068 _Ctype=0x083805a0 */
typedef unsigned u32;
typedef unsigned char u8;

struct Mp4Stream {
    u32 available;
    u32 available_hi;
    u32 indent;
    void (*msg)(Mp4Stream *s, const char *m);
    void *get_mapping;
    void *destroy;
    int (*read8)(Mp4Stream *s, u32 *out, const char *m);
    int (*read16)(Mp4Stream *s, u32 *out, const char *m);
    int (*read32)(Mp4Stream *s, u32 *out, const char *m);
    int (*read_data)(Mp4Stream *s, u32 n, char *out, const char *m);
    char *base;
    u8 *ptr;
};

struct Mp4Atom {
    u32 type;
    u8 uuid[16];
    u32 size;
    unsigned long long size64;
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

struct Mp4FullAtom : Mp4Atom {
    u32 version;
    u32 flags;
};

extern const char s_082b3064[] __asm__("s_082b3064");
extern const char s_082b3068[] __asm__("s_082b3068");
extern Mp4Atom *base_class __asm__("d_08381fcc");
extern Mp4FullAtom *full_class __asm__("d_08381fd0");
extern "C" const short *_Ctype;
extern "C" void *memcpy(void *d, const void *s, unsigned n);
void mp4_free(void *p) __asm__("FUN_0816ff20");

int mp4_create_base_atom(Mp4Atom *a) __asm__("FUN_08136540");
int mp4_create_atom(u32 type, Mp4Atom **out) __asm__("FUN_08136660");

#define GET32(dst)                                                                                                     \
    {                                                                                                                  \
        u8 *d_ = (u8 *)&(dst);                                                                                         \
        d_[0] = is->ptr[3];                                                                                            \
        d_[1] = is->ptr[2];                                                                                            \
        d_[2] = is->ptr[1];                                                                                            \
        d_[3] = is->ptr[0];                                                                                            \
        is->ptr += 4;                                                                                                  \
        is->available -= 4;                                                                                            \
    }

int mp4_parse_atom_proto(Mp4Stream *is, u32 *protoList, u32 defaultAtom, Mp4Atom **outAtom) __asm__("FUN_08137060");
int mp4_parse_atom_proto(Mp4Stream *is, u32 *protoList, u32 defaultAtom, Mp4Atom **outAtom)
{
    Mp4Atom *atomProto;
    int err;
    Mp4Atom protoAtom;
    u32 tmp;
    Mp4Atom *newAtom;
    u32 dummy;
    u32 beginAvail;
    u32 consumedBytes;
    u32 bytesRead;

    atomProto = &protoAtom;
    err = 0;
    if (is == 0 || outAtom == 0) {
        err = -2;
        goto bail;
    }
    *outAtom = 0;
    beginAvail = is->available;
    is->msg(is, s_082b3064);
    is->indent++;
    err = mp4_create_base_atom(atomProto);
    if (err)
        goto bail;
    GET32(atomProto->size);
    if (atomProto->size == 0) {
        err = -500;
        goto bail;
    }
    if ((int)atomProto->size < 0 || atomProto->size - 4 > is->available) {
        err = -6;
        goto bail;
    }
    GET32(atomProto->type);
    bytesRead = 8;
    if (atomProto->type == 0x75756964) {
        err = is->read_data(is, 16, (char *)atomProto->uuid, 0);
        if (err)
            goto bail;
        bytesRead += 16;
    }
    if (atomProto->size == 1) {
        GET32(tmp);
        if (tmp) {
            err = -5;
            goto bail;
        }
        atomProto->size64 = 0;
        GET32(tmp);
        bytesRead += 8;
        atomProto->size64 = tmp;
        atomProto->size = tmp;
    }
    atomProto->bytes_read = bytesRead;
    if ((int)(atomProto->size - atomProto->bytes_read) < 0) {
        err = -6;
        goto bail;
    }
    if (protoList) {
        while (*protoList) {
            if (*protoList == atomProto->type)
                break;
            protoList++;
        }
    }
    err = mp4_create_atom((protoList && *protoList == 0) ? defaultAtom : atomProto->type, &newAtom);
    if (err)
        goto bail;
    err = newAtom->create_from(newAtom, atomProto, is);
    if (err) {
        newAtom->destroy(newAtom);
        goto bail;
    }
    consumedBytes = beginAvail - is->available;
    if (consumedBytes != atomProto->size) {
        while (consumedBytes < atomProto->size) {
            is->read8(is, &dummy, 0);
            consumedBytes++;
        }
    }
    *outAtom = newAtom;
    is->indent--;
    is->msg(is, s_082b3068);
bail:
    return err;
}

int mp4_serialize_base_fields(Mp4Atom *self, char *buffer) __asm__("FUN_08137300");
int mp4_serialize_base_fields(Mp4Atom *self, char *buffer)
{
    int err;
    err = 0;
    self->bytes_written = 0;
    if (self->bytes_written + 4 > self->size) {
        err = -4;
        goto bail;
    }
    buffer[0] = self->size >> 24;
    buffer[1] = self->size >> 16;
    buffer[2] = self->size >> 8;
    buffer[3] = self->size;
    buffer += 4;
    self->bytes_written += 4;
    if (self->bytes_written + 4 > self->size) {
        err = -4;
        goto bail;
    }
    buffer[0] = self->type >> 24;
    buffer[1] = self->type >> 16;
    buffer[2] = self->type >> 8;
    buffer[3] = self->type;
    buffer += 4;
    self->bytes_written += 4;
bail:
    return err;
}

int mp4_serialize_full_fields(Mp4FullAtom *self, char *buffer) __asm__("FUN_081373a0");
int mp4_serialize_full_fields(Mp4FullAtom *self, char *buffer)
{
    int err;
    err = mp4_serialize_base_fields(self, buffer);
    if (err)
        goto bail;
    buffer += self->bytes_written;
    if (self->bytes_written + 1 > self->size) {
        err = -4;
        goto bail;
    }
    *buffer = self->version & 0xff;
    buffer += 1;
    self->bytes_written += 1;
    if (self->bytes_written + 3 > self->size) {
        err = -4;
        goto bail;
    }
    *buffer++ = (self->flags >> 16) & 0xff;
    *buffer++ = (self->flags >> 8) & 0xff;
    *buffer++ = self->flags & 0xff;
    self->bytes_written += 3;
bail:
    return err;
}

int mp4_free_base_class() __asm__("FUN_08137440");
int mp4_free_base_class()
{
    if (base_class)
        base_class = 0;
    return 0;
}

int mp4_free_full_class() __asm__("FUN_08137460");
int mp4_free_full_class()
{
    if (full_class)
        full_class = 0;
    return 0;
}

void mp4_type_to_string(u32 inType, char *ioStr) __asm__("FUN_08137480");
void mp4_type_to_string(u32 inType, char *ioStr)
{
    u32 i;
    int ch;
    for (i = 0; i < 4; i++, ioStr++) {
        ch = (u8)(inType >> (8 * (3 - i)));
        if (_Ctype[ch] & 0x23e)
            *ioStr = ch;
        else
            *ioStr = '.';
    }
    *ioStr = 0;
}

int mp4_parse_atom(Mp4Stream *is, Mp4Atom **outAtom) __asm__("FUN_081374e0");
int mp4_parse_atom(Mp4Stream *is, Mp4Atom **outAtom)
{
    return mp4_parse_atom_proto(is, 0, 0, outAtom);
}

int mp4_calc_base_size(Mp4Atom *self) __asm__("FUN_08137500");
int mp4_calc_base_size(Mp4Atom *self)
{
    self->size = 8;
    return 0;
}

int mp4_calc_full_size(Mp4Atom *self) __asm__("FUN_08137520");
int mp4_calc_full_size(Mp4Atom *self)
{
    self->size = 12;
    return 0;
}

const char *mp4_base_get_name(Mp4Atom *self) __asm__("FUN_08137540");
const char *mp4_base_get_name(Mp4Atom *self)
{
    return self->name;
}

void mp4_base_destroy(Mp4Atom *self) __asm__("FUN_08137560");
void mp4_base_destroy(Mp4Atom *self)
{
    mp4_free(self);
}

int mp4_base_read(Mp4Atom *self, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_08137580");
int mp4_base_read(Mp4Atom *self, Mp4Atom *proto, Mp4Stream *is)
{
    self->type = proto->type;
    memcpy(self->uuid, proto->uuid, 16);
    self->size = proto->size;
    self->size64 = proto->size64;
    self->bytes_read = proto->bytes_read;
    return 0;
}

void mp4_full_destroy(Mp4Atom *self) __asm__("FUN_081375c0");
void mp4_full_destroy(Mp4Atom *self)
{
    mp4_free(self);
}
