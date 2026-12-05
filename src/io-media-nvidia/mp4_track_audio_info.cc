/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing -fno-force-mem */
/* asmtree-syms: __movstr_i4_even=0x0804506c s_082b2ed4=0x082b2ed4 */
typedef unsigned u32;
typedef unsigned char u8;

struct Mp4RateTable {
    int rate[16];
};

struct Mp4Dsi {
    char pad0[40];
    char *data;
};

struct Mp4DecoderConfig {
    char pad0[52];
    u32 max_bitrate;
    char pad56[4];
    Mp4Dsi *dsi;
};

struct Mp4EsDesc {
    char pad0[64];
    Mp4DecoderConfig *decoder_config;
};

struct Mp4EsdAtom {
    char pad0[80];
    Mp4EsDesc *descriptor;
};

struct Mp4Damr {
    char pad0[76];
    u32 mode_set;
    u32 mode_change_period;
    u32 frames_per_sample;
};

struct Mp4SampleEntry {
    u32 type;
    char pad4[68];
    Mp4EsdAtom *esd;
    char pad76[72];
    Mp4Damr *damr;
};

struct Mp4ListNode {
    char pad0[4];
    Mp4SampleEntry *entry;
};

struct Mp4Stsd {
    Mp4ListNode *entries;
};

struct Mp4Stbl {
    char pad0[88];
    Mp4Stsd *stsd;
};

struct Mp4Minf {
    char pad0[100];
    Mp4Stbl *stbl;
};

struct Mp4Mdia {
    char pad0[104];
    Mp4Minf *minf;
};

struct Mp4TrakAtom {
    char pad0[100];
    Mp4Mdia *mdia;
};

struct Mp4Track {
    char pad0[40];
    Mp4TrakAtom *trak;
};

extern const Mp4RateTable s_082b2ed4 __asm__("s_082b2ed4");

int mp4_track_audio_info(Mp4Track *track, u32 *bitrate, u32 *frameSize, u32 *codec, u32 *sampleRate,
                         u32 *channels) __asm__("FUN_0812e1a0");
int mp4_track_audio_info(Mp4Track *track, u32 *bitrate, u32 *frameSize, u32 *codec, u32 *sampleRate,
                         u32 *channels)
{
    u32 mode = 0;
    Mp4RateTable rates = s_082b2ed4;
    int err = 0;
    Mp4Mdia *mdia;
    Mp4Minf *minf;
    Mp4Stbl *stbl;
    Mp4SampleEntry *entry;
    Mp4Damr *damr;

    if (track == 0) {
        err = -2;
        goto bail;
    }
    mdia = track->trak->mdia;
    if (mdia == 0 || (minf = mdia->minf) == 0 || (stbl = minf->stbl) == 0) {
        err = -8;
        goto bail;
    }
    entry = stbl->stsd->entries->entry;

    if (entry->type == 0x73617762) {
        u32 i;
        *codec = 1;
        damr = entry->damr;
        if (damr->frames_per_sample <= 4) {
            if (damr->frames_per_sample == 1)
                *frameSize = 300;
            else if (damr->frames_per_sample == 2)
                *frameSize = 360;
            else if (damr->frames_per_sample == 3)
                *frameSize = 360;
            else if (damr->frames_per_sample == 4)
                *frameSize = 480;
        } else
            *frameSize = damr->frames_per_sample * 60;
        for (i = 0; i <= 8; i++) {
            u32 s = damr->mode_set;
            if (s & (1 << i)) {
                mode = i;
                break;
            }
        }
        switch (mode) {
        case 0: *bitrate = 7000; break;
        case 1: *bitrate = 9000; break;
        case 2: *bitrate = 12000; break;
        case 3: *bitrate = 14000; break;
        case 4: *bitrate = 16000; break;
        case 5: *bitrate = 18000; break;
        case 6: *bitrate = 20000; break;
        case 7: *bitrate = 23000; break;
        case 8: *bitrate = 24000; break;
        }
    }
    if (entry->type == 0x73616d72) {
        u32 i;
        *codec = 0;
        damr = entry->damr;
        if (damr->frames_per_sample <= 4) {
            if (damr->frames_per_sample == 1)
                *frameSize = 160;
            else if (damr->frames_per_sample == 2)
                *frameSize = 192;
            else if (damr->frames_per_sample == 3)
                *frameSize = 192;
            else if (damr->frames_per_sample == 4)
                *frameSize = 256;
        } else
            *frameSize = damr->frames_per_sample * 32;
        for (i = 0; i <= 7; i++) {
            u32 s = damr->mode_set;
            if (s & (1 << i)) {
                mode = i;
                break;
            }
        }
        switch (mode) {
        case 0: *bitrate = 4750; break;
        case 1: *bitrate = 5150; break;
        case 2: *bitrate = 5900; break;
        case 3: *bitrate = 6700; break;
        case 4: *bitrate = 7400; break;
        case 5: *bitrate = 7950; break;
        case 6: *bitrate = 10200; break;
        case 7: *bitrate = 12200; break;
        }
    }
    if (entry->type == 0x6d703461) {
        Mp4DecoderConfig *config = entry->esd->descriptor->decoder_config;
        Mp4Dsi *dsi = config->dsi;
        char *d;
        u8 index;

        *bitrate = config->max_bitrate;
        *frameSize = config->max_bitrate;
        if (config->max_bitrate == 0)
            *frameSize = 3000;
        switch ((dsi->data[0] & 0xf8) >> 3) {
        case 2:
        case 4:
            *codec = 3;
            break;
        case 5:
            *codec = 5;
            break;
        default:
            __asm__ volatile ("");
            break;
        }
        d = dsi->data;
        index = ((d[0] & 7) << 1) | ((d[1] & 0x80) >> 7);
        if (index == 15) {
            *sampleRate = ((u8)(d[1] << 1) << 16) | (d[2] << 9) | (d[3] << 1) | ((d[4] & 0x80) >> 7);
            *channels = (dsi->data[4] & 0x78) >> 3;
        } else {
            *sampleRate = rates.rate[index];
            *channels = (dsi->data[1] & 0x78) >> 3;
        }
    }
bail:
    return err;
}
