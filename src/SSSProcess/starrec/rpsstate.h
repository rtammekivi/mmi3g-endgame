struct RpsWork {
    float *window;
    float *f4;
    float *f8;
    int half;
    int nbuffers;
    int f20;
    float f24;
    int step;
    int length;
    float *f36;
    float *f40;
    float *f44;
};

struct RpsState {
    int rate;
    int size;
    int order;
    float *f12;
    float *f16;
    float *buffer;
    struct RpsWork *work;
};

struct RpsExtra {
    float *values;
    int f4;
};

int Feat_Init(struct RpsState *state, float warp) __asm__("FUN_0810e820");
