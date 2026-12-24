typedef unsigned char u8;
typedef unsigned short u16;

struct Row {
    int count;
    int cap;
    int grow;
    int width;
    int *data;
    struct Row *next;
};

struct Block {
    int count;
    int cap;
    int id;
    int width;
    u8 *sizes;
    short *keys;
    int *values;
    struct Block *next;
};

struct Triples {
    int count;
    int cap;
    int id;
    int f12;
    int *a;
    int *b;
    int *c;
    struct Triples *next;
};

struct Window {
    int left;
    int width;
    int right;
    int tail;
    int f16[5];
    int start;
    int end;
    int last;
    int pos;
    int limit;
};

struct RecordTable {
    int f0[16];
    int *records;
};

struct HashItem {
    struct HashItem *next;
    int f4[2];
    void *data;
};

struct Search {
    int f0[17];
    u16 count;
    u16 f70;
    struct HashItem **table;
    int f76[5];
    struct RecordTable *records;
    void *bits;
    void *used;
    int f108[4];
    void *pool;
    void *pool2;
};

struct Voice {
    void *f0;
    void *f4;
    void *f8;
    int id;
    struct Voice *next;
};

struct PhoneEntry {
    int key;
    int first;
    int second;
};

struct TtsData {
    int f0[20];
    int mask;
    int *index;
    int *entries;
    int f92[8];
    struct Voice *voices;
};

struct TtsBuffers {
    int f0[196];
    void *f784;
    void *f788;
    void *f792;
    void *f796;
    void *f800;
    int f804[4];
    int f820;
    int f824;
    int f828;
    int f832;
    void *f836;
    void *f840;
    void *f844;
    void *f848;
    void *f852;
    int f856;
    int f860;
};

void internStarRec_PAL_free(void *p);
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size);
void *internStarRec_PAL_realloc(void *p, unsigned int size);
void *StarRec_PAL_memcpy(void *dst, const void *src, unsigned int n);
double StarRec_PAL_exp(double x);
void bitarray_set(void *bits, int index);
void mempool_clear(void *pool);
void mempool_freepool(void *pool);
void Search_FreeTables(struct Search *search) __asm__("FUN_0810f534");
void Search_ResetScores(struct Search *search) __asm__("FUN_0810f76c");
void Search_FreeScores(struct Search *search) __asm__("FUN_08110f44");
void Search_FreeNodes(struct Search *search) __asm__("FUN_081131b8");
void HashItem_FreeData(void *data) __asm__("FUN_08113e90");
void TtsBuffers_Reset(struct TtsBuffers *buffers) __asm__("FUN_080d32d4");
int Utf8_Read(u8 **text, int *code) __asm__("FUN_080d2340");
extern const long long d_081617cc;
float ExpFloat(float x) __asm__("FUN_0810e800");
struct Row *Row_Free(struct Row **row) __asm__("FUN_0810ee08");
struct Row *Row_Create(int cap, int grow, int width, struct Row *next) __asm__("FUN_0810ee48");
void Row_FreeAll(struct Row **list) __asm__("FUN_0810eeb4");
void Block_FreeAll(struct Block **list) __asm__("FUN_0810f050");
void Triples_FreeAll(struct Triples **list) __asm__("FUN_0810f264");
int Row_Append(struct Row *row, const int *item) __asm__("FUN_0810eef0");
struct Block *Block_Free(struct Block **block) __asm__("FUN_0810ef78");
struct Block *Block_Create(int cap, int id, int width, struct Block *next) __asm__("FUN_0810efc0");
int Block_GetRow(struct Block *block, int *count, short *keys, int *values, int row, int max) __asm__("FUN_0810f128");
void Triples_Free(struct Triples **triples) __asm__("FUN_0810f1a8");
struct Triples *Triples_Create(int cap, int id, struct Triples *next) __asm__("FUN_0810f1e4");
int Triples_Append(struct Triples *triples, int a, int b, int c) __asm__("FUN_0810f2a0");
void Window_Init(struct Window *window) __asm__("FUN_0810f43c");
void Search_MarkRecord(struct Search *search, int index) __asm__("FUN_0810f594");
void Search_Clear(struct Search *search) __asm__("FUN_0810f7a8");
void Search_Free(struct Search *search) __asm__("FUN_0810f81c");
int Voice_Free(struct Voice **voice) __asm__("FUN_080cbb78");
int Voice_FreeData(struct Voice **voice) __asm__("FUN_080cbbc4");
struct Voice *TtsData_FindVoice(struct TtsData *data, int id) __asm__("FUN_080cc0cc");
int TtsData_AddVoice(struct TtsData *data, struct Voice *voice) __asm__("FUN_080cc0ee");
int TtsData_RemoveVoice(struct TtsData *data, int id) __asm__("FUN_080cc120");
long long Tts_GetMemSize(void) __asm__("FUN_080cd2bc");
long long Tts_GetHeapSize(void) __asm__("FUN_080cd2d4");
int Tts_GetHandle(void *data, void **handle) __asm__("FUN_080cd2ec");
int Tts_GetStatus(void *data, int *status) __asm__("FUN_080cd30e");
void TtsBuffers_FreeUnits(struct TtsBuffers *buffers) __asm__("FUN_080cd39c");
void *Tts_Fill(void *dst, int value, int size) __asm__("FUN_080cd5e4");
int Tts_ReadInt(const u8 *p) __asm__("FUN_080cd604");
void TtsData_FindPhone(struct TtsData *data, int key, short *first, short *second) __asm__("FUN_080cd632");
int Tts_Compare(const u8 *a, const u8 *b, int size) __asm__("FUN_080d1a54");
int TtsData_ReadPhone(struct TtsData *data, u8 **text, short *first, short *second, int *code)
    __asm__("FUN_080d2624");
int WideText_Compare(const unsigned int *a, const unsigned int *b) __asm__("FUN_080d3110");
int WideText_CompareLength(const unsigned int *a, const unsigned int *b) __asm__("FUN_080d3140");
void TtsBuffers_Free(struct TtsBuffers *buffers) __asm__("FUN_080d3404");
void Tts_MinPairs(const int *pairs, int count, short *values, short *old) __asm__("FUN_080d995c");
const u8 *Tts_ReadBigEndian(unsigned int *value, int size, const u8 *p) __asm__("FUN_080dad0c");

#define LIST_FREE(p) (internStarRec_PAL_free(p), (p) = 0)
