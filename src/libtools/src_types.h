typedef struct SRCQ {
    int f0, f4, f8;
    void *q12;
    void *p16, *p20, *p24;
} SRCQ;

typedef struct SRC {
    int w0[6];
    int f24, f28;
    int w32[7];
    int f60;
    SRCQ q;
} SRC;

typedef struct SRCParams {
    int w0[4];
    int f16, f20;
} SRCParams;
