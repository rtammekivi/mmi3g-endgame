/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
/* asmtree-syms: memcpy=0x0804524c */
typedef unsigned u32;
typedef unsigned char u8;
typedef unsigned long long u64;

void *memcpy(void *d, const void *s, unsigned n);
int mp4_new_handle(u32 size, char ***h) __asm__("FUN_081346c0");
int mp4_set_handle_size(char **h, u32 size) __asm__("FUN_08134760");
int mp4_get_handle_size(char **h, u32 *size) __asm__("FUN_081348a0");
int mp4_dispose_handle(char **h) __asm__("FUN_081348e0");
int mp4_get_media_track(void *media, void **track) __asm__("FUN_08133640");
int mp4_get_media_sample(void *media, char **sampleH, u32 *size, u64 desired, u64 *actual, u64 *cts, u64 *duration,
                         char **entryH, u32 *entry_index, u32 *flags) __asm__("FUN_081329c0");
int mp4_get_media_handler(void *media, u32 *type, char **name) __asm__("FUN_08132760");
int mp4_get_track_reference_type(void *track, u32 type, void **out) __asm__("FUN_0812d560");
int mp4_rewrite_od_frame(void *track, char **sampleH, u64 cts, void *mpod, void *slconfig) __asm__("FUN_082230c0");

static inline void put32(u32 val, char *buf)
{
    buf[3] = val & 0xff;
    buf[2] = (val >> 8) & 0xff;
    buf[1] = (val >> 16) & 0xff;
    buf[0] = (val >> 24) & 0xff;
}

int mp4_get_es_packet(void *media, char **outPacket, u32 *outSize, u32 sequenceNumber, u64 desiredDecodingTime,
                      u64 *outActualTime, u64 *outDuration) __asm__("FUN_082233c0");
int mp4_get_es_packet(void *media, char **outPacket, u32 *outSize, u32 sequenceNumber, u64 desiredDecodingTime,
                      u64 *outActualTime, u64 *outDuration)
{
    int err;
    char **sampleH;
    u32 sampleSize;
    u32 sampleFlags;
    u32 packetSize;
    u32 handlerType;
    void *track;
    char header[40];
    u32 headerBytes;
    u8 val;
    u32 cts;
    u32 dts;
    u64 sampleCTS;
    err = 0;
    err = mp4_new_handle(4096, &sampleH);
    if (err)
        goto bail;
    err = mp4_get_media_track(media, &track);
    if (err)
        goto bail;
    err = mp4_get_media_sample(media, sampleH, &sampleSize, desiredDecodingTime, outActualTime, &sampleCTS,
                               outDuration, 0, 0, &sampleFlags);
    if (err)
        goto bail;
    err = mp4_get_media_handler(media, &handlerType, 0);
    if (err)
        goto bail;
    if (handlerType == 0x6372736d) {
        err = -1000;
        goto bail;
    }
    if (handlerType == 0x6f64736d) {
        void *mpod;
        err = mp4_get_track_reference_type(track, 0x6d706f64, &mpod);
        if (err)
            goto bail;
        if (mpod) {
            u32 sz;
            err = mp4_rewrite_od_frame(track, sampleH, *outActualTime, mpod, 0);
            if (err)
                goto bail;
            err = mp4_get_handle_size(sampleH, &sz);
            if (err)
                goto bail;
            sampleSize = sz;
        }
    }
    dts = (u32)(*outActualTime & 0xffffffff);
    cts = (u32)(sampleCTS & 0xffffffff);
    val = (sequenceNumber & 0x1f) << 3;
    if ((sampleFlags & 1) == 0)
        val |= (1 << 2);
    if (sampleFlags & 2)
        val |= (1 << 1);
    val |= 1;
    headerBytes = 0;
    header[headerBytes++] = val;
    if (sampleFlags & 2) {
        put32(dts, header + headerBytes);
        headerBytes += 4;
    }
    put32(cts, header + headerBytes);
    headerBytes += 4;
    put32(sampleSize, header + headerBytes);
    headerBytes += 4;
    packetSize = sampleSize + headerBytes;
    err = mp4_set_handle_size(outPacket, packetSize);
    if (err)
        goto bail;
    memcpy(*outPacket, header, headerBytes);
    memcpy(*outPacket + headerBytes, *sampleH, sampleSize);
    *outSize = packetSize;
    mp4_dispose_handle(sampleH);
bail:
    if (err) {
        if (sampleH)
            mp4_dispose_handle(sampleH);
    }
    return err;
}
