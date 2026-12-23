/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
void *internStarRec_PAL_calloc(int count, int size);

struct DsrLists {
    unsigned int count;
    unsigned int max;
    int f8;
    int f12;
    int *f16;
    int **f20;
    int **f24;
    int **f28;
    int **f32;
    int **f36;
    int **f40;
    int *f44;
    short *f48;
    short **f52;
    int *f56;
    unsigned short f60;
    const char *f64;
    char *f68;
    void *f72;
};

struct DsrConfig {
    int f0[131];
    void *f524;
    int f528[108];
    struct DsrLists *lists;
    int f964[25];
    void **trees;
};

extern const char s_0815f720[];

int DsrLists_Free(struct DsrConfig *config, int all) __asm__("FUN_080abb38");
int DsrLists_Create(struct DsrConfig *config, unsigned int count, unsigned int max, int all) __asm__("FUN_080abcd4");

int DsrLists_Create(struct DsrConfig *config, unsigned int count, unsigned int max, int all)
{
    int ret = 0;
    struct DsrLists *lists;
    unsigned int i;

    if (config == 0 || config->f524 == 0)
        return 5;
    if (all != 0) {
        lists = config->lists = internStarRec_PAL_calloc(1, sizeof(struct DsrLists));
        if (lists == 0)
            return 9;
    } else {
        if (config->lists == 0)
            return 5;
        lists = config->lists;
        lists->f8 = 0;
    }
    lists->count = count;
    lists->max = max;
    lists->f16 = internStarRec_PAL_calloc(count, 4);
    lists->f20 = internStarRec_PAL_calloc(count, 4);
    lists->f24 = internStarRec_PAL_calloc(count, 4);
    lists->f28 = internStarRec_PAL_calloc(count, 4);
    lists->f32 = internStarRec_PAL_calloc(count, 4);
    lists->f36 = internStarRec_PAL_calloc(count, 4);
    lists->f40 = internStarRec_PAL_calloc(count, 4);
    lists->f48 = internStarRec_PAL_calloc(count, 2);
    lists->f44 = internStarRec_PAL_calloc(count, 4);
    lists->f52 = internStarRec_PAL_calloc(count, 4);
    lists->f56 = internStarRec_PAL_calloc(max, 4);
    lists->f60 = 4;
    lists->f64 = s_0815f720;
    lists->f68 = internStarRec_PAL_calloc(max * 4 + 17, 1);
    config->trees = internStarRec_PAL_calloc(count, 4);
    lists->f72 = internStarRec_PAL_calloc(count, 8);
    if (lists->f16 == 0 || lists->f20 == 0 || lists->f28 == 0 || lists->f32 == 0 || lists->f36 == 0 || lists->f40 == 0
        || lists->f48 == 0 || lists->f52 == 0 || lists->f56 == 0 || lists->f68 == 0 || config->trees == 0 || lists->f72 == 0)
        ret = 9;
    for (i = 0; i < count && ret == 0; i++) {
        lists->f20[i] = internStarRec_PAL_calloc(max, 4);
        lists->f24[i] = internStarRec_PAL_calloc(max, 4);
        lists->f28[i] = internStarRec_PAL_calloc(max, 4);
        lists->f32[i] = internStarRec_PAL_calloc(max, 4);
        lists->f36[i] = internStarRec_PAL_calloc(max, 4);
        lists->f40[i] = internStarRec_PAL_calloc(max, 4);
        lists->f52[i] = internStarRec_PAL_calloc(max, 2);
        if (lists->f20[i] == 0 || lists->f32[i] == 0 || lists->f36[i] == 0 || lists->f40[i] == 0 || lists->f52[i] == 0)
            ret = 9;
    }
    if (ret != 0)
        DsrLists_Free(config, 1);
    return ret;
}
