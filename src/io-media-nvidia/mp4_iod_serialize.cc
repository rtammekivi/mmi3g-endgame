/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
typedef unsigned u32;
typedef unsigned short u16;
typedef unsigned char u8;

struct Mp4Desc {
    u32 tag;
    u32 size;
    const char *name;
    u32 bytes_read;
    u32 bytesWritten;
    int (*create)(Mp4Desc *d, void *is);
    int (*serialize)(Mp4Desc *d, char *buf);
    int (*calc_size)(Mp4Desc *d);
    void (*destroy)(Mp4Desc *d);
    int (*add)(Mp4Desc *d, Mp4Desc *e);
    int (*remove)(Mp4Desc *d, u32 tag);
};

struct Mp4Iod : Mp4Desc {
    u32 objectDescriptorID;
    u32 inlineProfileFlag;
    u32 URLStringLength;
    char *URLString;
    u32 OD_profileAndLevel;
    u32 scene_profileAndLevel;
    u32 audio_profileAndLevel;
    u32 visual_profileAndLevel;
    u32 graphics_profileAndLevel;
    void *ES_ID_IncDescriptors;
    void *ESDescriptors;
    void *OCIDescriptors;
    void *IPMPDescriptorPointers;
    void *extensionDescriptors;
};

extern "C" void *memcpy(void *d, const void *s, u32 n);
int MP4EncodeBaseDescriptor(Mp4Desc *d, char *buf) __asm__("FUN_0813e660");
int MP4GetListEntry(void *list, u32 index, char **out) __asm__("FUN_081338a0");
int MP4GetListEntryCount(void *list, u32 *out) __asm__("FUN_08133960");

#define PUT8(member)                          \
    if ((self->bytesWritten + 1) > self->size) { \
        err = -4;                             \
        goto bail;                            \
    }                                         \
    *(u8 *)buffer = (u8)self->member;         \
    buffer += 1;                              \
    self->bytesWritten += 1

#define SERIALIZE_DESCRIPTOR_LIST(listName)                          \
    if (self->listName) {                                            \
        u32 count;                                                   \
        u32 i;                                                       \
        Mp4Desc *desc;                                               \
        err = MP4GetListEntryCount(self->listName, &count);          \
        if (err)                                                     \
            goto bail;                                               \
        for (i = 0; i < count; i++) {                                \
            err = MP4GetListEntry(self->listName, i, (char **)&desc); \
            if (err)                                                 \
                goto bail;                                           \
            if (desc) {                                              \
                if ((self->bytesWritten + desc->size) > self->size) { \
                    err = -4;                                        \
                    goto bail;                                       \
                }                                                    \
                err = desc->serialize(desc, buffer);                 \
                if (err)                                             \
                    goto bail;                                       \
                self->bytesWritten += desc->bytesWritten;            \
                buffer += desc->bytesWritten;                        \
            }                                                        \
        }                                                            \
    }

int mp4_iod_serialize(Mp4Desc *s, char *buffer) __asm__("FUN_08133d60");
int mp4_iod_serialize(Mp4Desc *s, char *buffer)
{
    int err;
    u16 val;
    Mp4Iod *self = (Mp4Iod *)s;
    err = 0;
    err = MP4EncodeBaseDescriptor(s, buffer);
    if (err)
        goto bail;
    buffer += 5;

    val = (u16)(self->objectDescriptorID << 6);
    if (self->URLStringLength)
        val |= (1 << 5);
    if (self->inlineProfileFlag)
        val |= (1 << 4);
    val |= 0xf;
    if ((self->bytesWritten + 2) > self->size) {
        err = -4;
        goto bail;
    }
    *(u8 *)buffer = (u8)((val >> 8) & 0xff);
    buffer += 1;
    *(u8 *)buffer = (u8)(val & 0xff);
    buffer += 1;
    self->bytesWritten += 2;

    if (self->URLStringLength) {
        PUT8(URLStringLength);
        if ((self->bytesWritten + self->URLStringLength) > self->size) {
            err = -4;
            goto bail;
        }
        memcpy(buffer, self->URLString, self->URLStringLength);
        buffer += self->URLStringLength;
        self->bytesWritten += self->URLStringLength;
    } else {
        PUT8(OD_profileAndLevel);
        PUT8(scene_profileAndLevel);
        PUT8(audio_profileAndLevel);
        PUT8(visual_profileAndLevel);
        PUT8(graphics_profileAndLevel);
        SERIALIZE_DESCRIPTOR_LIST(ESDescriptors);
        SERIALIZE_DESCRIPTOR_LIST(ES_ID_IncDescriptors);
        SERIALIZE_DESCRIPTOR_LIST(OCIDescriptors);
        SERIALIZE_DESCRIPTOR_LIST(IPMPDescriptorPointers);
    }
    SERIALIZE_DESCRIPTOR_LIST(extensionDescriptors);
bail:
    return err;
}
