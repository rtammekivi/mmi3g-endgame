/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
/* asmtree-syms: __movstr_i4_even=0x0804506c __movstr_i4_odd=0x0804527c */
typedef unsigned u32;
typedef unsigned long long u64;

struct Mp4SlConfig {
    char pad0[36];
    u32 predefined;
    u32 useAccessUnitStartFlag;
    u32 useAccessUnitEndFlag;
    u32 useRandomAccessPointFlag;
    u32 useRandomAccessUnitsOnlyFlag;
    u32 usePaddingFlag;
    u32 useTimestampsFlag;
    u32 useIdleFlag;
    u32 durationFlag;
    u32 timestampResolution;
    u32 OCRResolution;
    u32 timestampLength;
    u32 OCRLength;
    u32 AULength;
    u32 instantBitrateLength;
    u32 degradationPriorityLength;
    u32 AUSeqNumLength;
    u32 packetSeqNumLength;
    u32 timeScale;
    u32 AUDuration;
    u32 CUDuration;
    u64 startDTS;
    u64 startCTS;
    char pad136[4];
};

struct Mp4EsDesc {
    char pad0[40];
    u32 ESID;
    u32 dependsOnES;
    char pad48[4];
    u32 OCRESID;
    char pad56[12];
    Mp4SlConfig *slConfig;
    char pad72[24];
};

struct Mp4TrefType {
    char pad0[72];
    u32 trackIDCount;
    u32 *trackIDs;
};

int MP4GetMovieTrack(void *theMovie, u32 trackNumber, void **outTrack) __asm__("FUN_0812fea0");
int MP4GetTrackMedia(void *theTrack, void **outMedia) __asm__("FUN_0812d240");
int MP4GetMediaSampleDescIndex(void *theMedia, u64 cts, u32 *outIndex) __asm__("FUN_08132900");
int MP4CreateES_Descriptor(u32 tag, u32 size, u32 bytes_read, Mp4EsDesc **out) __asm__("FUN_08134da0");
int MP4GetMediaESD(void *theMedia, u32 index, Mp4EsDesc **outESD, u32 *outDataReferenceIndex) __asm__("FUN_08131bc0");
int MP4GetTrackReferenceType(void *theTrack, u32 type, Mp4TrefType **out) __asm__("FUN_0812d560");
int MP4GetMovieTimeScale(void *theMovie, u32 *outTimeScale) __asm__("FUN_0812f7e0");
int MP4GetMediaTimeScale(void *theMedia, u32 *outTimeScale) __asm__("FUN_08131600");
int MP4CreateSLConfigDescriptor(u32 tag, u32 size, u32 bytes_read, Mp4SlConfig **out) __asm__("FUN_0821dc40");
void *MP4Malloc(u32 n) __asm__("FUN_0816fec0");

int makeESD(void *theMovie, u32 trackNumber, u64 cts, Mp4SlConfig *inSLConfig, Mp4EsDesc **outDesc) __asm__("FUN_0812f840");
int makeESD(void *theMovie, u32 trackNumber, u64 cts, Mp4SlConfig *inSLConfig, Mp4EsDesc **outDesc)
{
    int err;
    Mp4EsDesc *esd;
    Mp4EsDesc *esdInFile;
    Mp4SlConfig *slconfig;
    Mp4TrefType *dpnd;
    void *theTrack;
    void *theMedia;
    u32 sampleDescIndex;

    err = MP4GetMovieTrack(theMovie, trackNumber, &theTrack);
    if (err)
        goto bail;
    err = MP4GetTrackMedia(theTrack, &theMedia);
    if (err)
        goto bail;
    err = MP4GetMediaSampleDescIndex(theMedia, cts, &sampleDescIndex);
    if (err)
        goto bail;
    err = MP4CreateES_Descriptor(3, 0, 0, &esd);
    if (err)
        goto bail;
    err = MP4GetMediaESD(theMedia, sampleDescIndex, &esdInFile, 0);
    if (err)
        goto bail;
    *esd = *esdInFile;
    esd->ESID = trackNumber;

    err = MP4GetTrackReferenceType(theTrack, 0x64706e64, &dpnd);
    if (err)
        goto bail;
    if (dpnd && dpnd->trackIDCount)
        esd->dependsOnES = dpnd->trackIDs[0];

    err = MP4GetTrackReferenceType(theTrack, 0x73796e63, &dpnd);
    if (err)
        goto bail;
    if (dpnd && dpnd->trackIDCount)
        esd->OCRESID = dpnd->trackIDs[0];

    if (inSLConfig) {
        u32 movieTimeScale;
        u32 mediaTimeScale;

        slconfig = (Mp4SlConfig *)MP4Malloc(sizeof(Mp4SlConfig));
        if (slconfig == 0) {
            err = -3;
            goto bail;
        }
        *slconfig = *inSLConfig;
        err = MP4GetMovieTimeScale(theMovie, &movieTimeScale);
        if (err)
            goto bail;
        err = MP4GetMediaTimeScale(theMedia, &mediaTimeScale);
        if (err)
            goto bail;
        slconfig->timestampResolution = mediaTimeScale;
        slconfig->OCRResolution = movieTimeScale;
        slconfig->timeScale = mediaTimeScale;
        slconfig->AUDuration = mediaTimeScale;
        slconfig->CUDuration = mediaTimeScale;
        esd->slConfig = slconfig;
    } else {
        slconfig = esd->slConfig;
        if (slconfig == 0) {
            err = -8;
            goto bail;
        }
        if (slconfig->predefined == 2) {
            u32 movieTimeScale;
            u32 mediaTimeScale;

            err = MP4GetMovieTimeScale(theMovie, &movieTimeScale);
            if (err)
                goto bail;
            err = MP4GetMediaTimeScale(theMedia, &mediaTimeScale);
            if (err)
                goto bail;
            err = MP4CreateSLConfigDescriptor(6, 0, 0, &slconfig);
            if (err)
                goto bail;
            slconfig->predefined = 0;
            slconfig->useAccessUnitStartFlag = 0;
            slconfig->useAccessUnitEndFlag = 0;
            slconfig->useRandomAccessPointFlag = 1;
            slconfig->useRandomAccessUnitsOnlyFlag = 0;
            slconfig->usePaddingFlag = 0;
            slconfig->useTimestampsFlag = 1;
            slconfig->useIdleFlag = 0;
            slconfig->durationFlag = 0;
            slconfig->timestampResolution = mediaTimeScale;
            slconfig->OCRResolution = movieTimeScale;
            slconfig->timestampLength = 32;
            slconfig->OCRLength = 0;
            slconfig->AULength = 0;
            slconfig->instantBitrateLength = 0;
            slconfig->degradationPriorityLength = 0;
            slconfig->AUSeqNumLength = 0;
            slconfig->packetSeqNumLength = 5;
            slconfig->timeScale = mediaTimeScale;
            slconfig->AUDuration = mediaTimeScale;
            slconfig->CUDuration = mediaTimeScale;
            slconfig->startDTS = 0;
            slconfig->startCTS = 0;
            esd->slConfig = slconfig;
        }
    }

    *outDesc = esd;
bail:
    return err;
}
