struct SpellmRule {
    int from;
    int to;
    int f8[4];
};

struct SpellmRules {
    int num;
    int f4;
    struct SpellmRule *list;
};

struct SpellmBuffers {
    void *f0;
    int f4;
    void *f8;
    void *f12;
    int f16;
    void *f20;
};

struct SpellmStream {
    char r0[1368];
    int open;
    char r1372[12];
    char zstream[56];
    struct SpellmBuffers buffers;
};

struct SpellmMatch {
    short score;
    short f2;
    int f4;
    int f8;
    int f12;
    short f16;
};

struct Spellm {
    int f0;
    int f4;
    int f8;
    int startLang;
    int f16;
    int numLangs;
    char *langs;
    int f28[2];
    int f36;
    int f40;
    int f44;
    unsigned short f48;
    int f52;
    int charset;
    int f60;
    short f64;
    short f66;
    int f68;
    char f72;
    char r73[3];
    int f76;
    int f80;
    void *f84;
    void *f88;
    void *f92;
    void *f96;
    int f100[2];
    int f108;
    int *f112;
    void *f116;
    unsigned int *wide;
    void *f124;
    void *f128;
    void *f132;
    void *f136;
    void *f140;
    void *f144;
    struct SpellmRules rules;
    int f160;
    unsigned short f164;
    int f168;
    int f172;
    int f176;
    int (*compare)(const unsigned int *, const unsigned int *);
    int f184;
    void *f188;
    void *f192;
    int f196;
    int f200;
    unsigned char **replace;
    unsigned char **replace2;
    void *f212;
    void *f216;
    int f220;
    char r224[512];
    void **f736;
    volatile unsigned char f740;
    int f744;
    int f748;
    int f752;
    int *f756;
    void *f760;
    int *f764;
    int *f768;
    struct SpellmMatch *f772;
    int bytesPerUnit;
    void *f780;
    short *f784;
    char *f788;
    int *bits;
    char *text;
    char *units;
    int maxUnits;
    int f808;
    int textSize;
    int f816;
    int f820[4];
    char *f836;
    unsigned int *symbols;
    int *starts;
    int *f848;
    char *extraSymbols;
    int numExtraSymbols;
    int biCompressLang;
    struct SpellmStream *stream;
    char r868[4];
    int f872;
    int f876;
    int f880;
};

void *internStarRec_PAL_malloc(int size);
void *internStarRec_PAL_realloc(void *p, int size);
void internStarRec_PAL_free(void *p);
int inflateEnd(void *stream);
void *Tts_Fill(void *dst, int value, int size) __asm__("FUN_080cd5e4");
int Tts_ReadInt(const void *p) __asm__("FUN_080cd604");
void TtsBuffers_FreeUnits(struct Spellm *spellm) __asm__("FUN_080cd39c");
void TtsBuffers_Free(struct Spellm *spellm) __asm__("FUN_080d3404");
void TtsUtil_1812(struct Spellm *spellm) __asm__("FUN_080d19f8");
int WideText_Compare(const unsigned int *a, const unsigned int *b) __asm__("FUN_080d3110");
int Utf8_Write(unsigned int c, char **out) __asm__("FUN_080cd990");
int Utf8_Read(const char **in, unsigned int *out) __asm__("FUN_080d2340");
int Text_ToWide(const void *in, unsigned int *out, int charset, int max) __asm__("FUN_080d23d4");
int Text_FromAscii(const unsigned char *in, void *out, int charset) __asm__("FUN_080d25a0");
int WideText_Replace(const unsigned int *in, unsigned int *out, unsigned char **rules) __asm__("FUN_080d2670");
int Spellm_NormalizeText(struct Spellm *spellm, unsigned int **text, unsigned int **tmp) __asm__("FUN_080d2720");
int Spellm_UnpackLanguage(unsigned int id, int *text, int *version, int *variant) __asm__("FUN_080d2aa8");
int Spellm_HasRule(struct Spellm *spellm, int from, int to) __asm__("FUN_080d2c70");
int Spellm_CheckLanguage(struct Spellm *spellm, int lang, int id, int *found) __asm__("FUN_080d2cf8");
int Spellm_SetExtraSymbols(struct Spellm *spellm, const void **symbols, int num) __asm__("FUN_080d2484");
int Spellm_CloseStream(struct Spellm *spellm) __asm__("FUN_080d309c");
int WideText_CompareMapped(const unsigned int *a, const unsigned int *b, int mapping) __asm__("FUN_080d3198");
int Spellm_GrowUnits(struct Spellm *spellm, int unit, int textSize) __asm__("FUN_080d3300");
int Spellm_UpdateList(struct Spellm *spellm, int all) __asm__("FUN_080d1a84");
int Spellm_IsLess(struct Spellm *spellm, int a, int b, int longer) __asm__("FUN_080d4b3c");
void Spellm_SortMatches(struct Spellm *spellm) __asm__("FUN_080d4b8c");
void Spellm_ResetList(struct Spellm *spellm) __asm__("FUN_080d32d4");
void Spellm_FreeMatches(struct Spellm *spellm) __asm__("FUN_080d3458");
int Spellm_Reset(struct Spellm *spellm, int all) __asm__("FUN_080d3574");
void Spellm_FreeData(struct Spellm *spellm, int all) __asm__("FUN_080d3614");
int Spellm_CheckReady(struct Spellm *spellm) __asm__("FUN_080d370c");
int Spellm_BiCompressLanguages(struct Spellm *spellm, const int *langs, int num) __asm__("FUN_080d451c");
int Spellm_BiCompressScripts(struct Spellm *spellm, const char **scripts, int num) __asm__("FUN_080d2484");
int Spellm_Deinit(struct Spellm *spellm) __asm__("FUN_080d4924");

#define SPELLM_FREE(p)             \
    do {                           \
        internStarRec_PAL_free(p); \
        p = 0;                     \
    } while (0)
