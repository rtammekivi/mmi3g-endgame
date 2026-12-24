struct MelBank;

struct StarRecFrontConfig {
    int f0;
    int nfeatures;
    int nframes;
    int nmatrices;
    int nitems;
    int f20;
    int f24;
    int nclasses;
};

struct StarRecFront {
    struct StarRecFrontConfig config;
    void *means;
    void *gamma;
    int f40;
    int gammaScale;
    void *kmb;
    int kmbScale;
    int *lda;
    int *ldaSorted;
    void *covar16;
    void *covar8;
    int covarScale;
    int *itemClass;
    int *classItems;
    struct MelBank *banks[3];
    void *dct;
    int dctScale;
    char language[256];
};

extern struct StarRecRef *StarRecFront_refs[64] __asm__("d_081807c8");

void StarRecFront_Free(struct StarRecFront **handle) __asm__("FUN_080fe730");
