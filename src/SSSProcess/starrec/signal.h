struct NodeScores {
    int f0[11];
    double scores[1];
};

struct PNetNode {
    int child;
    int next;
    int f8;
    int f12;
    unsigned short f16;
    short f18;
    int f20;
    unsigned short f24;
    short f26;
    struct NodeScores *scores;
    int first;
    int parent;
    unsigned short masks[10];
    short counts[10];
    short run;
    unsigned short langs;
};

struct PNet {
    struct UdpList *langs;
    int nlangs;
    int f8;
    char *text;
    int textUsed;
    int textSize;
    int *alts;
    int altSize;
    int altCount;
    struct PNetNode *nodes;
    int size;
    int count;
    int f48[11];
    char *word;
    int wordUsed;
    int wordSize;
    int f104[27];
    int current;
    int f216[7];
    unsigned short masks[10];
};

struct PNetPath {
    int f0;
    int f4;
    int f8;
    int f12[5];
    int f32;
    int f36[23];
    int f128;
    int f132;
    int f136;
};

struct ScorePair {
    double score;
    int f8[8];
};

struct Scores {
    int f0[3];
    int count;
};

struct UdpItem {
    char category[20];
    char language[20];
};

struct UdpList {
    int count;
    struct UdpItem *items;
};

struct PartModel {
    int f0;
    int f4;
    int f8;
    int f12;
    int *ids;
};

struct FeatInfo {
    int f0;
    int f4;
    int f8;
    int f12;
};

struct NoiseModel {
    int size;
    int count;
    int *input;
    int *mean;
    int *sum;
};

struct MemBlock {
    int f0;
    void *f4;
    void *f8;
    void *f12;
    void *f16;
    int f20;
    void *f24;
    void *f28;
};

struct MelBank {
    int bands;
    void *data;
    int owned;
};

struct DataBuf {
    int size;
    int pos;
    int end;
    short *data;
};

struct PreFilter {
    int hop;
    int size;
    int first;
    int count;
    int fft;
    const float *window;
    float *state;
    float *work;
};

struct Features {
    float *data;
    int shift;
};

struct FftWork {
    int f0[4];
    int fft[2];
    void *f24;
    void *f28;
};

struct Frames {
    int f0;
    int now[25];
    int last[25];
};

struct Decoder {
    int f0[47];
    int f188[8];
    void *f220;
    int f224[2];
    void *f232;
    int f236[4];
    int *states;
    void *f256;
    int f260[2];
    int *arcs;
    int f272;
    int *words;
    int f280[2];
    void *f288;
    void *f292;
    void *f296;
    int f300;
    int f304[3];
};

struct DecoderState {
    int first;
    int f4;
};

struct DecoderInfo {
    int id;
    int f4[25];
    int f104[3];
    int count;
    struct DecoderState *states;
    int f124[8];
    int f156[3];
};

struct Feat {
    int f0[27];
    void *f108;
    void *f112;
    int f116;
    void *f120;
    void *f124;
    int f128;
    void *f132;
    int f136;
    void *f140;
    void *f144;
    int f148;
    void *f152;
    int f156[2];
    void *f164;
};

void *internStarRec_PAL_malloc(int size);
void *internStarRec_PAL_calloc(int count, int size);
void internStarRec_PAL_free(void *p);
void *StarRec_PAL_memcpy(void *dst, const void *src, int size);
void *StarRec_PAL_memset(void *dst, int value, int size);
char *StarRec_PAL_strcpy(char *dst, const char *src);
void StarRec_PAL_FFTDeInit_Float(void *fft);
int read_ni1(int fd, void *data, int count);
int read_ni2p(int fd, void *file, void *data, int count);
int read_ni4p(int fd, void *file, void *data, int count);
int read_nr4p(int fd, void *file, void *data, int count);
int UTF8_Code(unsigned short code, char **out, int *left);
void *memcpy(void *dst, const void *src, unsigned int size);

int DynBuf_AddItem(void *data, int *size, int *count, int itemSize, int step, const char *caller)
    __asm__("FUN_0810793c");
void PartModel_Free(struct PartModel **handle, int **map) __asm__("FUN_0810b150");
void DataBuf_Free(struct DataBuf **buf) __asm__("FUN_0810cfac");
void RpsTable_Free(void *table) __asm__("FUN_0810e6a4");
void Lex_Trace(const char *format, ...) __asm__("FUN_081078ac");
int PNet_AddNode(struct PNet *net) __asm__("FUN_081080e4");
struct PNetNode *PNet_GetLastChild(struct PNet *net, int index) __asm__("FUN_08108144");
unsigned short PNet_GetBit(int bit) __asm__("FUN_0810835c");
int PNet_SameText(const char *a, const char *b, int max) __asm__("FUN_08108488");
int PNet_NextSibling(struct PNet *net) __asm__("FUN_08108644");
void PNetPath_Init(struct PNetPath *path) __asm__("FUN_08108a1c");
int NetFile_ReadItems(int fd, void *file, int size, void *data, int count) __asm__("FUN_08108a44");
int NetFile_LoadItems(int fd, void *file, int size, void **data) __asm__("FUN_08108ac4");
int PNet_ToUtf8(const unsigned short *text, int begin, int end) __asm__("FUN_0810947c");
int Scores_Mask(struct Scores *scores, struct ScorePair *pairs, unsigned short mask) __asm__("FUN_08109f5c");
char *UdpList_GetNames(struct UdpList *list, int width) __asm__("FUN_0810a148");
int Udp_TraceActivated(struct UdpOwner *owner, int count) __asm__("FUN_0810a1e4");
void Udp_FreeNames(void *names) __asm__("FUN_0810a218");
int PartModel_Create(struct PartModel **handle, int **map, struct FeatInfo *info) __asm__("FUN_0810b19c");
int PartModel_Reset(struct PartModel *model) __asm__("FUN_0810b438");
int MemBlock_FreeAll(struct MemBlock **handle) __asm__("FUN_0810b4dc");
int MemBlock_Free(void **handle) __asm__("FUN_0810c528");
void NoiseModel_Free(struct NoiseModel **handle, void **extra) __asm__("FUN_0810c694");
int NoiseModel_Subtract(struct NoiseModel *model, const int *in, int *out) __asm__("FUN_0810c858");
int NoiseModel_Reset(struct NoiseModel *model) __asm__("FUN_0810c8a4");
int NoiseModel_SetMean(struct NoiseModel *model, const int *values) __asm__("FUN_0810c8e4");
void MelBank_Free(struct MelBank **handle) __asm__("FUN_0810c910");
struct MelBank *MelBank_Create(void *data, int size, int owned) __asm__("FUN_0810c950");
int DataBuf_Read(struct DataBuf *buf, short *out, int count) __asm__("FUN_0810ced0");
int DataBuf_Skip(struct DataBuf *buf, int count) __asm__("FUN_0810cf58");
int DataBuf_Alloc(int size, struct DataBuf **out) __asm__("FUN_0810cfdc");
void PreFilter_Reset(struct PreFilter *filter) __asm__("FUN_0810d060");
void FftWork_Free(struct FftWork **handle, void ***buffer) __asm__("FUN_0810d094");
void MemBlock_FreePair(struct MemBlock **handle, void **extra) __asm__("FUN_0810d688");
void Frames_Shift(struct Frames *frames, int count) __asm__("FUN_0810d94c");
void Decoder_Free(struct Decoder **handle) __asm__("FUN_0810d9a4");
void Feat_Free(struct Feat **handle) __asm__("FUN_0810db54");
int DecoderNet_HasArc(struct DecoderNet *net, int from, int to) __asm__("FUN_0810dbc8");
void Decoder_ResetHyps(struct DecoderHyps *decoder) __asm__("FUN_0810df00");
int LogAdd(int a, int b) __asm__("FUN_0810e2d8");
int IntSqrt(int value) __asm__("FUN_0810e350");
int IntLog2(int value) __asm__("FUN_0810e410");
struct RpsInfo {
    int f0[2];
    int count;
};

struct RpsTable {
    int *values;
    int f4;
};

int RpsTable_Create(struct RpsTable **handle, struct RpsInfo *info) __asm__("FUN_0810e6e0");

#define SIG_FREE(p) (internStarRec_PAL_free(p), (p) = 0)
