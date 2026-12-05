/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
typedef unsigned u32;
typedef char **MP4Handle;

struct Mp4Desc;

struct Mp4EsdAtom {
    char pad0[64];
    void (*destroy)(Mp4EsdAtom *a);
    char pad68[12];
    Mp4Desc *descriptor;
};

struct Mp4SampleEntry {
    u32 type;
    char pad4[16];
    u32 size;
    char pad24[32];
    int (*serialize)(Mp4SampleEntry *a, char *buf);
    int (*calc_size)(Mp4SampleEntry *a);
    void (*destroy)(Mp4SampleEntry *a);
    u32 data_ref_index;
    Mp4EsdAtom *esd;
    char pad76[28];
    u32 time_scale;
    char pad108[40];
    void *damr;
};

struct Mp4Damr {
    char pad0[68];
    u32 vendor;
    u32 decoder_version;
    u32 mode_set;
    u32 mode_change_period;
    u32 frames_per_sample;
};

struct Mp4EsDesc {
    char pad0[52];
    u32 ocr_es_id;
    char pad56[8];
    Mp4Desc *decoder_config;
    Mp4Desc *sl_config;
};

struct Mp4DecoderConfig {
    char pad0[36];
    u32 object_type;
    u32 stream_type;
    u32 upstream;
    u32 buffer_size;
    u32 max_bitrate;
    u32 avg_bitrate;
    Mp4Desc *dsi;
};

struct Mp4SlConfig {
    char pad0[36];
    u32 predefined;
    char pad40[20];
    u32 use_timestamps;
};

struct Mp4InputStream {
    char pad0[4];
    u32 debugging;
    char pad8[12];
    void (*destroy)(Mp4InputStream *s);
};

struct Mp4Trak {
    char pad0[140];
    u32 new_track_flags;
};

int MP4CreateMPEGSampleEntryAtom(Mp4SampleEntry **out) __asm__("FUN_08222cc0");
int MP4CreateVisualSampleEntryAtom(Mp4SampleEntry **out) __asm__("FUN_08217c80");
int MP4CreateH263SampleEntryAtom(Mp4SampleEntry **out) __asm__("FUN_08139b80");
int MP4CreateAudioSampleEntryAtom(Mp4SampleEntry **out) __asm__("FUN_0813e740");
int MP4CreateAMRSampleEntryAtom(Mp4SampleEntry **out) __asm__("FUN_0813f640");
int MP4CreateDAMRAtom(Mp4Damr **out) __asm__("FUN_0813f340");
int MP4CreateESDAtom(Mp4EsdAtom **out) __asm__("FUN_0813b960");
int MP4CreateES_Descriptor(u32 tag, u32 size, u32 bytes_read, Mp4EsDesc **out) __asm__("FUN_08134da0");
int MP4CreateDecoderConfigDescriptor(u32 tag, u32 size, u32 bytes_read, Mp4DecoderConfig **out) __asm__("FUN_08136160");
int MP4CreateSLConfigDescriptor(u32 tag, u32 size, u32 bytes_read, Mp4SlConfig **out) __asm__("FUN_0821dc40");
int MP4GetHandleSize(MP4Handle h, u32 *size) __asm__("FUN_081348a0");
int MP4SetHandleSize(MP4Handle h, u32 size) __asm__("FUN_08134760");
int MP4CreateMemoryInputStream(char *base, u32 size, Mp4InputStream **out) __asm__("FUN_08131020");
int MP4ParseDescriptor(Mp4InputStream *s, Mp4Desc **out) __asm__("FUN_08135d20");
int MP4GetTrackMedia(Mp4Trak *t, void **media) __asm__("FUN_0812d240");
int MP4GetMediaTimeScale(void *media, u32 *scale) __asm__("FUN_08131600");
int MP4AddTrackReferenceWithID(Mp4Trak *t, u32 id, u32 type, u32 *index) __asm__("FUN_0812cd60");

int MP4NewSampleDescriptionWithOCRAssociation(Mp4Trak *theTrack, MP4Handle sampleDescriptionH,
                                              u32 dataReferenceIndex, u32 objectTypeIndication,
                                              u32 streamType, u32 decoderBufferSize, u32 maxBitrate,
                                              u32 avgBitrate, MP4Handle decoderSpecificInfoH,
                                              u32 theOCRESID) __asm__("FUN_08131760");
int MP4NewSampleDescriptionWithOCRAssociation(Mp4Trak *theTrack, MP4Handle sampleDescriptionH,
                                              u32 dataReferenceIndex, u32 objectTypeIndication,
                                              u32 streamType, u32 decoderBufferSize, u32 maxBitrate,
                                              u32 avgBitrate, MP4Handle decoderSpecificInfoH,
                                              u32 theOCRESID)
{
    int err;
    Mp4SampleEntry *entry;
    Mp4EsdAtom *esdAtom;
    Mp4EsDesc *esd;
    Mp4DecoderConfig *config;
    Mp4SlConfig *slconfig;
    Mp4Trak *trak;
    u32 outReferenceIndex;

    entry = 0;
    esdAtom = 0;

    if (theTrack == 0 || sampleDescriptionH == 0) {
        err = -2;
        goto bail;
    }

    trak = theTrack;
    if (trak->new_track_flags & 2) {
        if (decoderSpecificInfoH == 0)
            err = MP4CreateH263SampleEntryAtom(&entry);
        else
            err = MP4CreateVisualSampleEntryAtom(&entry);
        if (err)
            goto bail;
    } else if (trak->new_track_flags & 4) {
        if (objectTypeIndication == 0x40) {
            Mp4SampleEntry *audioSampleEntry;
            void *media;
            u32 timeScale;

            err = MP4CreateAudioSampleEntryAtom(&entry);
            if (err)
                goto bail;
            audioSampleEntry = entry;
            err = MP4GetTrackMedia(theTrack, &media);
            if (err)
                goto bail;
            err = MP4GetMediaTimeScale(media, &timeScale);
            if (err)
                goto bail;
            audioSampleEntry->time_scale = timeScale;
        } else {
            Mp4SampleEntry *amrSampleEntry;
            void *media;
            u32 timeScale;
            Mp4Damr *damr;

            err = MP4CreateAMRSampleEntryAtom(&entry);
            if (err)
                goto bail;
            amrSampleEntry = entry;
            err = MP4GetTrackMedia(theTrack, &media);
            if (err)
                goto bail;
            err = MP4GetMediaTimeScale(media, &timeScale);
            if (err)
                goto bail;
            amrSampleEntry->time_scale = timeScale;
            err = MP4CreateDAMRAtom(&damr);
            if (err)
                goto bail;
            damr->vendor = 0x6e766461;
            damr->decoder_version = 1;
            damr->mode_set = 0x80;
            damr->mode_change_period = 0;
            damr->frames_per_sample = 5;
            amrSampleEntry->damr = damr;
        }
    } else {
        err = MP4CreateMPEGSampleEntryAtom(&entry);
        if (err)
            goto bail;
    }
    entry->data_ref_index = dataReferenceIndex;
    err = MP4CreateESDAtom(&esdAtom);
    if (err)
        goto bail;
    err = MP4CreateES_Descriptor(3, 0, 0, &esd);
    if (err)
        goto bail;
    err = MP4CreateDecoderConfigDescriptor(4, 0, 0, &config);
    if (err)
        goto bail;
    config->object_type = objectTypeIndication;
    config->stream_type = streamType;
    config->upstream = 0;
    config->buffer_size = decoderBufferSize;
    config->max_bitrate = maxBitrate;
    config->avg_bitrate = avgBitrate;
    if (decoderSpecificInfoH) {
        Mp4Desc *specificInfoDesc;
        Mp4InputStream *is;
        u32 infoSize;

        err = MP4GetHandleSize(decoderSpecificInfoH, &infoSize);
        if (err)
            goto bail;
        err = MP4CreateMemoryInputStream(*decoderSpecificInfoH, infoSize, &is);
        if (err)
            goto bail;
        is->debugging = 0;
        err = MP4ParseDescriptor(is, &specificInfoDesc);
        if (err)
            goto bail;
        config->dsi = specificInfoDesc;
        if (is) {
            is->destroy(is);
            is = 0;
        }
    }
    esd->decoder_config = (Mp4Desc *)config;
    err = MP4CreateSLConfigDescriptor(6, 0, 0, &slconfig);
    if (err)
        goto bail;
    slconfig->predefined = 2;
    slconfig->use_timestamps = 1;

    esd->ocr_es_id = 0;
    if (theOCRESID) {
        err = MP4AddTrackReferenceWithID(trak, theOCRESID, 0x73796e63, &outReferenceIndex);
        if (err)
            goto bail;
    }
    esd->sl_config = (Mp4Desc *)slconfig;
    esdAtom->descriptor = (Mp4Desc *)esd;
    entry->esd = esdAtom;
    err = entry->calc_size(entry);
    if (err)
        goto bail;
    err = MP4SetHandleSize(sampleDescriptionH, entry->size);
    if (err)
        goto bail;
    err = entry->serialize(entry, *sampleDescriptionH);
    if (err)
        goto bail;

bail:
    if (esdAtom) {
        esdAtom->destroy(esdAtom);
        if (entry)
            entry->esd = 0;
    }

    if (entry)
        entry->destroy(entry);

    return err;
}
