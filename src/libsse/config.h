#ifndef CONFIG_H
#define CONFIG_H

typedef struct {
    int f0;
    float len;
} Filter;

typedef struct {
    short f0;
    short f2;
    int f4;
    int f8;
    unsigned short f12;
    unsigned short mics;
    int recvMask;
    unsigned short rate;
    unsigned short shift;
    unsigned short highBand;
    char pad26[2];
    short f28;
    char pad30[2];
    int mode;
    int recvLimiter;
    int recvFilter;
    int recvAgc;
    int recvBwe;
    int recvEq;
    int recvEqMode;
    int nr;
    int aec;
    int aecPos;
    int res;
    int lec;
    int bf0;
    int bf0Mode;
    int cal0;
    int cal0Mode;
    int bf0Mask;
    int bf1;
    int bf1Mode;
    int cal1;
    int cal1Mode;
    int bf1Mask;
    int mixer;
    int mixerMode;
    int mixFilter;
    int pitch;
    int wind;
    int windMode;
    int agc;
    int inFilter;
    int outFilter;
    int f156;
    int limiterMode;
    int micNorm;
    int hfe;
    int hfeMode;
    int f176;
    int diag;
    Filter *synthFilter;
    Filter *micFilter;
    Filter *refFilter;
    void *inFilterData;
    void *outFilterData;
    char pad204[16];
    unsigned short reduced;
    unsigned short fft;
    char pad224[8];
    unsigned short recvCount;
    char pad234[10];
    unsigned short f244;
    unsigned short f246;
    char pad248[12];
    unsigned short refRate;
    unsigned short recvRate;
    char pad264[4];
} Config;

#endif
