/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
struct LangName {
    char name[20];
    char variant[20];
};

struct CartModel {
    int f0[7];
    int f28[2];
    void *starts;
    void *nodes;
    void *graphemes;
    void *phonemeStarts;
    void *phonemes;
};

struct Trigram {
    short count;
    unsigned char *chars;
    int *scores;
};

struct LangModel {
    unsigned short count;
    unsigned short *chars;
    int *scores;
    unsigned short numTrigrams;
    unsigned char *trigramChars;
    int *trigramScores;
    struct Trigram *trigrams;
};

struct LangSet {
    int num;
    struct LangName *names;
    int namesSize;
    int numNames;
    struct CartModel *carts;
    int cartsSize;
    int numCarts;
    struct LangModel *models;
    int modelsSize;
    int numModels;
    int disabled;
};

extern int Lex_debug __asm__("d_08180bd0");
extern int LangSet_last __asm__("d_0817fe24");

void *internStarRec_PAL_malloc(int size);
char *StarRec_PAL_strcat(char *dst, const char *src);
int StarRec_PAL_strcmp(const char *a, const char *b);
int DynBuf_SetCount(void *data, int *size, int *count, int itemSize, int n, int spare, const char *caller)
    __asm__("FUN_081079c8");
void Lex_Trace(const char *format, ...) __asm__("FUN_081078ac");
int PNet_SameText(const char *a, const char *b, int max) __asm__("FUN_08108488");
int NetFile_ReadItems(int fd, int swap, int size, void *data, int count) __asm__("FUN_08108a44");
int NetFile_LoadItems(int fd, int swap, int size, void *data, const char *caller) __asm__("FUN_08108ac4");
int NetFile_ReadText(int fd, int swap, char *text, int size) __asm__("FUN_08108b34");
int NetFile_SameTag(const char *a, const char *b) __asm__("FUN_08108b58");
void CartModel_Init(struct CartModel *cart) __asm__("FUN_08112d04");
int LangSet_Free(struct LangSet **set) __asm__("FUN_08107c88");
int LangSet_Read(int fd, int size, struct LangSet **out) __asm__("FUN_08108b70");

static inline unsigned short LangSet_Create(struct LangSet **out)
{
    struct LangSet *set = internStarRec_PAL_malloc(sizeof(struct LangSet));

    if (set == 0)
        return 0xd310;
    set->names = 0;
    *out = set;
    set->carts = 0;
    set->models = 0;
    LangSet_last = 0;
    return 0;
}

static inline unsigned short CartModel_Read(int fd, struct CartModel *cart)
{
    char tag[12];
    int order;
    int swap;
    int err;

    cart->nodes = 0;
    cart->starts = 0;
    cart->graphemes = 0;
    cart->phonemeStarts = 0;
    cart->phonemes = 0;
    err = NetFile_ReadItems(fd, 0, 1, tag, 8);
    if (err != 0)
        goto done;
    NetFile_SameTag(tag, "CART____");
    err = NetFile_ReadItems(fd, 0, 4, &order, 1);
    if (err != 0)
        goto done;
    swap = order != 1;
    err = NetFile_ReadItems(fd, swap, 4, &cart->f0[0], 1);
    if (err != 0)
        goto done;
    err = NetFile_ReadItems(fd, swap, 4, &cart->f0[1], 1);
    if (err != 0)
        goto done;
    err = NetFile_ReadItems(fd, swap, 4, &cart->f0[2], 1);
    if (err != 0)
        goto done;
    err = NetFile_ReadItems(fd, swap, 4, &cart->f0[3], 1);
    if (err != 0)
        goto done;
    err = NetFile_ReadItems(fd, swap, 4, &cart->f0[4], 1);
    if (err != 0)
        goto done;
    err = NetFile_ReadItems(fd, swap, 4, &cart->f0[5], 1);
    if (err != 0)
        goto done;
    err = NetFile_ReadItems(fd, swap, 4, &cart->f0[6], 1);
    if (err != 0)
        goto done;
    err = NetFile_ReadItems(fd, swap, 2, &cart->f28, 1);
    if (err != 0)
        goto done;
    err = NetFile_LoadItems(fd, swap, 2, &cart->nodes, "ReadArdBlock_CART: pCrtModel->pNodes");
    if (err != 0)
        goto done;
    err = NetFile_LoadItems(fd, swap, 4, &cart->starts, "ReadArdBlock_CART: pCrtModel->pTreeStart");
    if (err != 0)
        goto done;
    err = NetFile_LoadItems(fd, swap, 2, &cart->graphemes, "ReadArdBlock_CART: pCrtModel->pGraphemeRanges");
    if (err != 0)
        goto done;
    err = NetFile_LoadItems(fd, swap, 2, &cart->phonemeStarts, "ReadArdBlock_CART: pCrtModel->pPhonemeStart");
    if (err != 0)
        goto done;
    err = NetFile_LoadItems(fd, swap, 1, &cart->phonemes, "ReadArdBlock_CART: pCrtModel->pPhoneme");
done:
    return err;
}

static inline unsigned short LangModel_Read(int fd, struct LangModel *model)
{
    char tag[12];
    int order;
    float weight;
    int version;
    int first;
    int last;
    int total;
    int scale;
    int size;
    short n;
    int swap;
    int err;
    int i;
    int offset;
    void *p;
    struct Trigram *trigrams;

    model->chars = 0;
    model->scores = 0;
    model->trigrams = 0;
    model->trigramChars = 0;
    model->trigramScores = 0;
    err = NetFile_ReadItems(fd, 0, 1, tag, 8);
    if (err != 0)
        goto done;
    if (!NetFile_SameTag(tag, "LSP_____")) {
        err = 0xd38d;
        goto done;
    }
    err = NetFile_ReadItems(fd, 0, 4, &order, 1);
    if (err != 0)
        goto done;
    swap = order != 1;
    err = NetFile_ReadItems(fd, 0, 40, &weight, 1);
    if (err != 0)
        goto done;
    err = NetFile_ReadItems(fd, swap, 4, &version, 1);
    if (err != 0)
        goto done;
    err = NetFile_ReadItems(fd, swap, 4, &first, 1);
    if (err != 0)
        goto done;
    err = NetFile_ReadItems(fd, swap, 4, &last, 1);
    if (err != 0)
        goto done;
    err = NetFile_ReadItems(fd, swap, 4, &total, 1);
    if (err != 0)
        goto done;
    err = NetFile_ReadItems(fd, swap, 1, tag, 4);
    if (err != 0)
        goto done;
    err = NetFile_ReadItems(fd, swap, 4, &model->count, 1);
    if (err != 0)
        goto done;
    p = internStarRec_PAL_malloc(model->count * 2);
    if (p == 0) {
        err = 0xd310;
        goto done;
    }
    model->chars = p;
    err = NetFile_ReadItems(fd, swap, 2, p, model->count);
    if (err != 0)
        goto done;
    err = NetFile_ReadItems(fd, swap, 1, tag, 4);
    if (err != 0)
        goto done;
    err = NetFile_ReadItems(fd, swap, 4, &scale, 1);
    if (err != 0)
        goto done;
    p = internStarRec_PAL_malloc(model->count * 4);
    if (p == 0) {
        err = 0xd310;
        goto done;
    }
    model->scores = p;
    err = NetFile_ReadItems(fd, swap, 4, p, model->count);
    if (err != 0)
        goto done;
    err = NetFile_ReadItems(fd, swap, 1, tag, 4);
    if (err != 0)
        goto done;
    if (!PNet_SameText(tag, "TRIS", 4)) {
        err = 0xd38d;
        goto done;
    }
    model->numTrigrams = model->count * model->count;
    err = NetFile_ReadItems(fd, swap, 4, &size, 1);
    if (err != 0)
        goto done;
    p = internStarRec_PAL_malloc(model->numTrigrams * 12);
    if (p == 0) {
        err = 0xd310;
        goto done;
    }
    model->trigrams = trigrams = p;
    p = internStarRec_PAL_malloc(size);
    if (p == 0) {
        err = 0xd310;
        goto done;
    }
    model->trigramChars = p;
    p = internStarRec_PAL_malloc(size * 4);
    if (p == 0) {
        err = 0xd310;
        goto done;
    }
    model->trigramScores = p;
    offset = 0;
    for (i = 0; i < model->numTrigrams; i++) {
        err = NetFile_ReadItems(fd, swap, 2, &n, 1);
        if (err != 0)
            break;
        trigrams[i].count = n;
        if (n > 0) {
            trigrams[i].chars = model->trigramChars + offset;
            err = NetFile_ReadItems(fd, swap, 1, trigrams[i].chars, n);
            if (err != 0)
                break;
            trigrams[i].scores = model->trigramScores + offset;
            err = NetFile_ReadItems(fd, swap, 4, trigrams[i].scores, n);
            if (err != 0)
                break;
            offset += n;
        } else {
            trigrams[i].chars = 0;
            trigrams[i].scores = 0;
        }
    }
done:
    return err;
}

int LangSet_Read(int fd, int size, struct LangSet **out)
{
    char tag[12];
    char variant[20];
    char id[20];
    short hasCart;
    short hasModel;
    int order;
    int version;
    struct LangSet *set;
    int swap;
    int i;
    int err = 0;

    err = LangSet_Create(out);
    if (err != 0)
        goto done;
    set = *out;
    if (Lex_debug)
        Lex_Trace("Reading G2P block from ARD file with %d bytes...\n", size);
    err = NetFile_ReadItems(fd, 0, 1, tag, 8);
    if (err != 0)
        goto done;
    if (!NetFile_SameTag(tag, "G2P_____")) {
        err = 0xd38d;
        goto done;
    }
    err = NetFile_ReadItems(fd, 0, 4, &order, 1);
    if (err != 0)
        goto done;
    swap = order != 1;
    err = NetFile_ReadItems(fd, swap, 4, &version, 1);
    if (err != 0)
        goto done;
    err = NetFile_ReadItems(fd, swap, 4, &set->num, 1);
    if (err != 0)
        goto done;
    if (set->num > 10) {
        err = 0xd3de;
        goto done;
    }
    err = DynBuf_SetCount(&set->names, &set->namesSize, &set->numNames, sizeof(struct LangName), set->num, 5,
                          "ReadArdBlock: ArrayLanguage");
    if (err != 0)
        goto done;
    err = DynBuf_SetCount(&set->carts, &set->cartsSize, &set->numCarts, sizeof(struct CartModel), set->num, 5,
                          "ReadArdBlock: ArrayCrtModel");
    if (err != 0)
        goto done;
    err = DynBuf_SetCount(&set->models, &set->modelsSize, &set->numModels, sizeof(struct LangModel), set->num, 5,
                          "ReadArdBlock: ArrayG2LModel");
    if (err != 0)
        goto done;
    for (i = 0; i < set->numCarts; i++)
        CartModel_Init(&set->carts[i]);
    for (i = 0; i < set->numModels; i++) {
        set->models[i].chars = 0;
        set->models[i].scores = 0;
        set->models[i].trigrams = 0;
        set->models[i].trigramChars = 0;
        set->models[i].trigramScores = 0;
    }
    for (i = 0; i < set->num; i++) {
        struct LangName *name = &set->names[i];

        err = NetFile_ReadText(fd, swap, name->name, sizeof(name->name));
        if (err != 0)
            break;
        err = NetFile_ReadText(fd, swap, variant, 18);
        if (err != 0)
            break;
        name->variant[0] = 0;
        StarRec_PAL_strcat(name->variant, "(");
        StarRec_PAL_strcat(name->variant, variant);
        StarRec_PAL_strcat(name->variant, ")");
    }
    if (err != 0)
        goto done;
    set->disabled = 0;
    for (i = 0; i < set->num; i++) {
        struct LangName *name = &set->names[i];
        struct CartModel *cart = &set->carts[i];
        struct LangModel *model = &set->models[i];

        err = NetFile_ReadItems(fd, 0, 1, tag, 8);
        if (err != 0)
            goto done;
        if (!NetFile_SameTag(tag, "LANG____")) {
            err = 0xd38d;
            goto done;
        }
        err = NetFile_ReadText(fd, swap, id, 20);
        if (err != 0)
            goto done;
        if (StarRec_PAL_strcmp(id, name->name) != 0) {
            err = 0xd38d;
            goto done;
        }
        err = NetFile_ReadItems(fd, swap, 2, &hasCart, 1);
        if (err != 0)
            goto done;
        if (hasCart != 0) {
            err = CartModel_Read(fd, cart);
            if (err != 0)
                goto done;
        } else {
            err = 0xd3dd;
            goto done;
        }
        err = NetFile_ReadItems(fd, swap, 2, &hasModel, 1);
        if (err != 0)
            goto done;
        if (hasModel != 0) {
            err = LangModel_Read(fd, model);
            if (err != 0)
                goto done;
        } else {
            if (set->num != 1) {
                err = 0xd3dd;
                goto done;
            }
            set->disabled = 1;
        }
    }
    err = NetFile_ReadItems(fd, 0, 1, tag, 8);
    if (err != 0)
        goto done;
    if (!NetFile_SameTag(tag, "G2P.____"))
        err = 0xd38d;
done:
    if (err != 0)
        LangSet_Free(out);
    return err;
}
