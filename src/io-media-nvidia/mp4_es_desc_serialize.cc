/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
typedef unsigned u32;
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
};

struct Mp4EsDesc : Mp4Desc {
    int (*add_descriptor)(Mp4EsDesc *s, Mp4Desc *desc);
    u32 ESID;
    u32 dependsOnES;
    unsigned long streamPriority;
    u32 OCRESID;
    u32 URLStringLength;
    char *URLString;
    Mp4Desc *decoderConfig;
    Mp4Desc *slConfig;
    Mp4Desc *ipiPtr;
    Mp4Desc *qos;
    void *IPIDataSet;
    void *langDesc;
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

#define PUT16(member)                                     \
    if ((self->bytesWritten + 2) > self->size) {          \
        err = -4;                                         \
        goto bail;                                        \
    }                                                     \
    *(u8 *)buffer = (u8)((self->member >> 8) & 0xff);     \
    buffer += 1;                                          \
    *(u8 *)buffer = (u8)(self->member & 0xff);            \
    buffer += 1;                                          \
    self->bytesWritten += 2

#define SERIALIZE_DESCRIPTOR(desc)                                   \
    if (self->desc) {                                                \
        if (self->bytesWritten + self->desc->size > self->size) {    \
            err = -4;                                                \
            goto bail;                                               \
        }                                                            \
        err = self->desc->serialize(self->desc, buffer);             \
        if (err)                                                     \
            goto bail;                                               \
        buffer += self->desc->bytesWritten;                          \
        self->bytesWritten += self->desc->bytesWritten;              \
    }

int mp4_es_desc_serialize(Mp4Desc *s, char *buffer) __asm__("FUN_08135320");
int mp4_es_desc_serialize(Mp4Desc *s, char *buffer)
{
    int err;
    u8 val;
    Mp4EsDesc *self = (Mp4EsDesc *)s;
    err = 0;
    err = MP4EncodeBaseDescriptor(s, buffer);
    if (err)
        goto bail;
    buffer += 5;

    PUT16(ESID);
    val = (u8)self->streamPriority;
    if (self->OCRESID)
        val |= (1 << 5);
    if (self->URLStringLength)
        val |= (1 << 6);
    if (self->dependsOnES)
        val |= (1 << 7);
    if ((self->bytesWritten + 1) > self->size) {
        err = -4;
        goto bail;
    }
    *(u8 *)buffer = (u8)(val);
    buffer += 1;
    self->bytesWritten += 1;

    if (self->dependsOnES) {
        PUT16(dependsOnES);
    }
    if (self->URLStringLength) {
        PUT8(URLStringLength);
        if ((self->bytesWritten + self->URLStringLength) > self->size) {
            err = -4;
            goto bail;
        }
        memcpy(buffer, self->URLString, self->URLStringLength);
        buffer += self->URLStringLength;
        self->bytesWritten += self->URLStringLength;
    }
    if (self->OCRESID) {
        PUT16(OCRESID);
    }
    SERIALIZE_DESCRIPTOR(decoderConfig);
    SERIALIZE_DESCRIPTOR(slConfig);
    SERIALIZE_DESCRIPTOR(ipiPtr);
    SERIALIZE_DESCRIPTOR_LIST(IPIDataSet);
    SERIALIZE_DESCRIPTOR_LIST(IPMPDescriptorPointers);
    SERIALIZE_DESCRIPTOR_LIST(langDesc);
    SERIALIZE_DESCRIPTOR(qos);
    SERIALIZE_DESCRIPTOR_LIST(extensionDescriptors);
bail:
    return err;
}
