#ifndef STARREC_SEGMENT_H
#define STARREC_SEGMENT_H

struct SegFrame {
    int *values;
    int energy;
    int f8;
    char speech;
    char active;
    char voice;
    short state;
    char f18;
    char f19;
    short level;
    short minLevel;
    int f24;
    int voiced;
    int f32[2];
};

struct Segmenter {
    int nframes;
    int f4[2];
    struct SegFrame *frames;
    struct SegFrame *read;
    struct SegFrame *current;
    int f24;
    int state;
    int f32;
    int speechFrames;
    int pauseFrames;
    int f44;
    int minSpeech;
    int maxSpeech;
    int f56[2];
    int f64;
    int start;
    int end;
    int wordPause;
    int f80;
    int f84;
    int f88;
    int f92;
    int f96;
    int f100;
    int f104;
    int f108[3];
    int tooLong;
    int f124;
    int snr;
    int speechEnergy;
    int noiseEnergy;
    int threshold;
    int speechCount;
    int noiseCount;
    int f152;
    int f156;
    int f160;
    int f164;
    int f168;
    int f172[3];
    short f184;
    short f186;
    short ringSize;
    short step;
    short f192;
    short f194;
    short levelLimit;
    short minLevelLimit;
    short pauseLimit;
    short f202;
    short f204;
    short f206;
    short f208;
    short f210;
    short f212;
    short f214;
    short speechLimit;
    short f218;
    int f220;
    int f224;
};

struct SegFrame *seg_RingNext(struct SegFrame *frame, struct Segmenter *seg, int n) __asm__("FUN_080b2478");
struct SegFrame *seg_RingPrev(struct SegFrame *frame, struct Segmenter *seg, int n) __asm__("FUN_080b24b0");
int seg_SetWordPause(struct Segmenter *seg, int pause) __asm__("FUN_080b2684");
void seg_SetF224(struct Segmenter *seg, int value) __asm__("FUN_080b2712");
int seg_ResetUtterance(struct Segmenter *seg) __asm__("FUN_080b2742");
short seg_PrevIndex(struct Segmenter *seg, short index) __asm__("FUN_080b27e8");
int seg_IsQuiet(struct Segmenter *seg, short index) __asm__("FUN_080b280a");
int seg_EnergyToDb(int energy) __asm__("FUN_080b2848");
void seg_UpdateThreshold(struct Segmenter *seg) __asm__("FUN_080b2898");
void seg_CheckSpeechStart(struct Segmenter *seg) __asm__("FUN_080b2920");
void seg_AddSpeechFrame(struct Segmenter *seg, struct SegFrame *frame) __asm__("FUN_080b29a0");
short seg_NextIndex(struct Segmenter *seg, short index) __asm__("FUN_080b2d94");
int seg_CountLevels(struct Segmenter *seg, struct SegFrame *frame, short *speech, short *pause, short maxSpeech,
                    short *hits, short maxHits) __asm__("FUN_080b2db4");

#endif
