#include <stdarg.h>

struct LexTab {
    int f0[9];
    void *f36;
    void *f40;
    int f44;
    int f48;
    int f52;
    void *f56;
    int f60;
    int f64;
    void *f68;
};

struct LexFile {
    int refs;
    void *data;
    struct LexTab tab;
    struct LexFile *next;
};

struct LexLayer {
    struct LexFile *file;
    unsigned short *right;
    unsigned short *left;
    int f12;
};

struct LexSpan {
    unsigned char *end;
    unsigned char *firstEnd;
    int firstLayer;
    int layer;
};

struct LexFind {
    struct LexLayer *layers;
    int f4;
    int slots[32];
    void *f136;
    int len;
    int hash;
    void *f148;
    void *f152;
    void *f156;
    int f160;
    int f164;
    int f168;
    int left;
    int count;
    unsigned char *pos;
    unsigned char *first;
    struct LexSpan span;
    unsigned short leftMask;
    unsigned short rightMask;
    unsigned short leftBits;
    unsigned short rightBits;
    unsigned short defaultRight;
    short f214;
    int f216;
    int f220;
    void *f224;
    void *f228;
    void *f232;
    int f236;
    int f240;
    int f244;
    unsigned short defaultLeft;
    short f250;
    unsigned short extraLeft;
    char prefix[102];
    int prefixLen;
    int f360;
};

struct PhoneRule {
    unsigned char len;
    unsigned char context;
    unsigned char code;
    unsigned char mask;
};

struct PhoneGroup {
    unsigned char code;
    unsigned char mask;
    unsigned char nrules;
    unsigned char ncodes;
};

struct LexCols {
    int nrules;
    int firstRule;
    struct PhoneGroup *altGroups;
    int firstCode;
    struct PhoneRule *rules;
    int f20;
    short *codes;
    short *models;
    int f32;
    struct PhoneGroup *groups;
    short boundary;
    int size;
    short *right;
    short *mid;
    short *left;
    unsigned char *marks;
    int nlanguages;
};

struct Rps {
    void *items;
    int count;
    int f8;
    char *buf;
};

void *internStarRec_PAL_malloc(int size);
void *internStarRec_PAL_realloc(void *p, int size);
void internStarRec_PAL_free(void *p);
int StarRec_PAL_MutexInitMemPtr(void **m, void *mem, int size);
void *StarRec_PAL_memcpy(void *dst, const void *src, int size);
void *StarRec_PAL_memset(void *p, int c, int size);
int StarRec_PAL_strlen(const void *s);
char *StarRec_PAL_strcpy(char *dst, const char *src);
char *StarRec_PAL_strcat(char *dst, const char *src);
int StarRec_PAL_vfprintf(void *file, const char *format, va_list ap);
int StarRec_PAL_fflush(void *file);
void *memset(void *p, int c, unsigned int size);

void *Rps_GetValue(struct Rps *rps, const char *name) __asm__("FUN_081045e4");
int Rps_CopyText(void *value, const char *text, int len) __asm__("FUN_08104598");
int StarRecPhone_IsClass(short code, short cls) __asm__("FUN_08100bbc");
int LexFind_Open(struct LexFind *find, const char *dir, char *message, int messageSize, int old, int len, const char *names,
    int nameSize, int *nlangs) __asm__("FUN_081067b8");
void LexFind_LoadNext(struct LexFind *find) __asm__("FUN_08107110");
int LexFind_Read(struct LexFind *find, void **a, void **out, unsigned short *b, unsigned short *c) __asm__("FUN_08107324");
int LexFind_Get(struct LexFind *find, const unsigned short *word, int len, int *found, void *a, void *b, void *c, void *d, int compound)
    __asm__("FUN_081075f8");
int LexFind_GetText(struct LexFind *find, const char *text, int *found, unsigned short *left, unsigned short *right, int *partial, unsigned short *extra) __asm__("FUN_08106dc0");
extern int crypto_ready __asm__("d_0817fe1c");
void CRYPTO_InitData(void);
void CRYPTO_EnCodeString(const void *src, void *dst);
void CRYPTO_DeCodeString(const void *src, void *dst);
int UTF8_Code(unsigned short code, char **out, int *left);
int Rps_SetText(struct Rps *rps, const char *name, const char *text) __asm__("FUN_08104608");
void Rps_Concat(struct Rps *rps, const char *text, ...) __asm__("FUN_081047b4");
void *StarRecMutex_CreateIn(void *mem, int size) __asm__("FUN_081052bc");
int LexCols_Grow(struct LexCols *cols, int index) __asm__("FUN_08105334");
int StarRecPhone_ToModels(struct LexCols *cols, const short *from, short *to, int count, int *max, int mode)
    __asm__("FUN_081056d4");
void StarRecCodes_Delete(short *a, short *b, short *c, int len, int count, int pos) __asm__("FUN_081053f8");
void StarRecCodes_MarkContexts(unsigned char *marks, int count, const short *right, const short *mid, const short *left)
    __asm__("FUN_08105444");
void LexCols_Free(struct LexCols **handle) __asm__("FUN_08105518");
void StarRecCodeBook_Free(struct StarRecCodeBook **handle) __asm__("FUN_08105690");
int LexTab_ReadOffset(const unsigned char *table, int index) __asm__("FUN_08105e44");
void LexTab_Free(struct LexTab *tab) __asm__("FUN_08105e68");
void Lex_ReadBits(const unsigned char **pos, unsigned short *bits, const unsigned short *table)
    __asm__("FUN_08106108");
void LexFind_ReadBits(struct LexFind *find, const unsigned char **pos, int layer, int extra) __asm__("FUN_08106140");
int LexFile_Release(struct LexFile *file) __asm__("FUN_081061f8");
void LexFind_Init(struct LexFind *find) __asm__("FUN_08106c68");
int LexFind_Close(struct LexFind *find) __asm__("FUN_08106cbc");
int LexFind_Free(struct LexFind *find) __asm__("FUN_08106d40");
int LexFind_HasNext(struct LexFind *find, int *more) __asm__("FUN_081070d8");
void LexFind_SkipToMatch(struct LexFind *find) __asm__("FUN_08107208");
int LexFind_Start(struct LexFind *find, unsigned short left, unsigned short right) __asm__("FUN_081072a8");
int LexFind_Peek(struct LexFind *find, void *a, void **out, void *b, void *c) __asm__("FUN_08107554");
int Lex_Get(struct LexFind *find, const unsigned short *word, int len, void *a, void *b, void *c, int compound) __asm__("FUN_081077fc");
int LexFind_Next(struct LexFind *find, void *a, void **out, void *b, void *c) __asm__("FUN_0810782c");
void Lex_Trace(const char *format, ...) __asm__("FUN_081078ac");
int DynBuf_AddItem(void **data, int *size, int *count, int itemSize, int step, const char *caller)
    __asm__("FUN_0810793c");
int DynBuf_SetCount(void **data, int *size, int *count, int itemSize, int n, int spare, const char *caller)
    __asm__("FUN_081079c8");
int DynBuf_Extend(void **data, int *size, int *used, int n, int step, const char *caller) __asm__("FUN_08107ab0");
int DynBuf_InitString(char **data, int *size, int *used, int step, const char *caller) __asm__("FUN_08107b44");
int DynBuf_AddString(char **data, int *size, int *used, const char *text, int step) __asm__("FUN_08107b98");
int DynBuf_AddStringInclNull(char **data, int *size, int *used, const char *text, int step) __asm__("FUN_08107c08");
int Lex_SameLanguage(const unsigned char *a, const unsigned char *b) __asm__("FUN_08105eac");
int StarRecCodes_Match(const short *codes, const short *pattern, int count, int pos) __asm__("FUN_08105394");
int LexFind_StartAll(struct LexFind *find) __asm__("FUN_081072f4");

#define LEX_FREE(p) (internStarRec_PAL_free(p), (p) = 0)

