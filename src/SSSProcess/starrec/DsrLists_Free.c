/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
void internStarRec_PAL_free(void *p);

struct DsrTree;

struct DsrWord {
    int f0;
    void *text;
    struct DsrWord *next;
};

struct DsrLists {
    int count;
    int f4;
    struct DsrWord *words;
    int f12;
    void *f16;
    void **f20;
    void **f24;
    void **f28;
    void **f32;
    void **f36;
    void **f40;
    void *f44;
    void *f48;
    void **f52;
    void *f56;
    int f60[2];
    void *f68;
    void *f72;
};

struct DsrConfig {
    int f0[240];
    struct DsrLists *lists;
    int f964[25];
    struct DsrTree **trees;
};

#define DSR_FREE(p) (internStarRec_PAL_free(p), (p) = 0)

void DsrTree_Free(struct DsrTree **tree) __asm__("FUN_080abad8");
int DsrLists_Free(struct DsrConfig *config, int all) __asm__("FUN_080abb38");

int DsrLists_Free(struct DsrConfig *config, int all)
{
    struct DsrLists *lists;
    struct DsrWord *word;
    struct DsrWord *next;
    int count;
    int i;

    if (config == 0 || (lists = config->lists) == 0)
        return all != 0 ? 0 : 5;
    count = lists->count;
    DSR_FREE(lists->f72);
    if (config->trees != 0) {
        for (i = 0; i < count; i++)
            DsrTree_Free(&config->trees[i]);
        DSR_FREE(config->trees);
    }
    for (i = 0; i < count; i++) {
        if (lists->f20 != 0)
            DSR_FREE(lists->f20[i]);
        if (lists->f24 != 0)
            DSR_FREE(lists->f24[i]);
        if (lists->f28 != 0)
            DSR_FREE(lists->f28[i]);
        if (lists->f32 != 0)
            DSR_FREE(lists->f32[i]);
        if (lists->f36 != 0)
            DSR_FREE(lists->f36[i]);
        if (lists->f40 != 0)
            DSR_FREE(lists->f40[i]);
        if (lists->f52 != 0)
            DSR_FREE(lists->f52[i]);
    }
    next = lists->words;
    while (next != 0) {
        word = next;
        next = word->next;
        DSR_FREE(word->text);
        internStarRec_PAL_free(word);
    }
    DSR_FREE(lists->f16);
    DSR_FREE(lists->f20);
    DSR_FREE(lists->f24);
    DSR_FREE(lists->f28);
    DSR_FREE(lists->f32);
    DSR_FREE(lists->f36);
    DSR_FREE(lists->f40);
    DSR_FREE(lists->f48);
    DSR_FREE(lists->f44);
    DSR_FREE(lists->f52);
    DSR_FREE(lists->f56);
    DSR_FREE(lists->f68);
    if (all) {
        DSR_FREE(lists);
        config->lists = lists;
    }
    return 0;
}
