enum StarRecError {
    STARREC_OK = 0,
    STARREC_ERROR_READ = 1,
    STARREC_ERROR_MEMORY = 6,
    STARREC_ERROR_DATA = 7,
    STARREC_ERROR_TYPE = 8,
    STARREC_ERROR_END = 9,
    STARREC_ERROR_VERSION = 10
};

struct StarRecNode {
    int sym;
    int prev;
    int child;
    int next;
};

struct StarRecLink {
    int word;
    int next;
};

struct StarRecCand {
    int rule;
    int node;
    int end;
};

struct StarRecTree {
    int f0;
    int f4;
    int maxNodes;
    int nnodes;
    struct StarRecNode *nodes;
    int f20;
    int root;
    int f28;
    char *marks;
    int *words;
    int maxSyms;
    int nsyms;
    short *syms;
    int maxLinks;
    int nlinks;
    struct StarRecLink *links;
    int f64;
    int maxCands;
    int ncands;
    struct StarRecCand *cands;
    int f80;
    int used;
};

struct StarRecSlot {
    int f0;
    int used;
};

struct StarRecRule {
    struct StarRecTree *tree;
    int f4;
    int f8;
    void *scores;
    void *order;
    struct StarRecSlot *slots;
    int nslots;
};

struct StarRecRange {
    int count;
    int f4;
    int f8;
    int first;
};

struct StarRecName {
    int text;
    int f4;
    int f8;
    int f12;
};

struct StarRecHist {
    short count;
    void *list;
};

struct StarRecNet {
    struct StarRecTree *tree;
    void *f4;
    int nwords;
    int f12;
    int nplain;
    int ntotal;
    int f24;
    void *f28;
    char *words;
    int *wordOffsets;
    char *states;
    unsigned char *flags;
    void *f48;
    int nlocal;
    int nglobal;
    int nshared;
    struct StarRecName *names;
    char *text;
    struct StarRecRule *rules;
    struct StarRecCand *cands;
    struct StarRecRange *ranges;
    int f84;
    int f88;
    struct StarRecHist **hist;
    int f96;
    char *name;
    int nameSize;
};

struct StarRecHeader {
    int f0;
    char *name;
    int f8;
    int type;
    int f16;
    int f20;
    int count;
    int f28[2];
};

struct StarRecRef {
    void *name;
    void *data;
    int refs;
    void *owner;
};

struct StarRecSpan {
    short f0;
    unsigned short begin;
    unsigned short end;
};

struct StarRecSpans {
    int f0;
    unsigned short *spans;
};

struct StarRecHmm {
    int f0;
    int f4;
    int f8;
    int f12;
    void *f16;
    void *f20;
};

struct StarRecLexicon {
    int f0;
    void *f4;
    int f8;
    int f12;
    int f16;
    int f20;
    void *f24;
    int f28;
    void *f32;
    int f36;
    void *f40;
    void *f44;
    struct StarRecHmm hmm;
};

struct StarRecDict {
    int f0;
    void *f4;
    int f8;
    int f12;
    int f16;
    void *f20;
    int f24;
    void *f28;
    int f32;
    int f36;
    int f40;
    char *words;
    int *wordOffsets;
    void *f52;
    int nlocal;
    int nglobal;
    int nshared;
    struct StarRecName *names;
    int f72;
    char *text;
};

struct StarRecModel {
    int f0;
    int f4;
    int f8;
    int f12;
    int f16;
    void *f20;
    void *f24;
    void *f28;
    void *f32;
    void *f36;
    void *f40;
    void *f44;
    void *f48;
    int f52;
    int f56;
    int f60;
    int f64;
};

struct StarRec {
    struct StarRecLexicon *lexicon;
    void *f4;
    struct StarRecDict *dict;
    void *f12;
    int f16;
    struct StarRecModel *model;
    int f24;
    void *f28;
    int f32;
    int f36;
    void *f40;
    void *f44;
    void *f48;
    int f52;
    char outFont[256];
};

struct RpsItem {
    char *name;
    int id;
    int type;
    void **value;
    int f16;
};

struct Rps {
    struct RpsItem *items;
    int count;
    int f8;
    void *buf;
};

extern const short *_Ctype;

void *internStarRec_PAL_malloc(int size);
void *internStarRec_PAL_calloc(int count, int size);
void internStarRec_PAL_free(void *p);
void *StarRec_PAL_memset(void *p, int c, int size);
int StarRec_PAL_strcmp(const char *a, const char *b);
int StarRec_PAL_strlen(const char *s);
char *StarRec_PAL_strchr(const char *s, int c);
char *StarRec_PAL_strcpy(char *dst, const char *src);
char *StarRec_PAL_strstr(const char *s, const char *sub);
int StarRec_PAL_strcspn(const char *s, const char *set);
void *memcpy(void *dst, const void *src, unsigned int size);

int read_ni4(int slot, void *data, int count);
int read_ni2(int slot, void *data, int count);
int read_ni1(int slot, void *data, int count);
int StarRecFile_Read(int slot, void *data, int type, int type2, int (*read)(int slot, void *data, int count))
    __asm__("FUN_08100150");
int StarRecPhone_Parse(const char *text, int *len) __asm__("FUN_08100a00");
const char *StarRecCode_GetName(const char *names, int code) __asm__("FUN_08103f58");
void DsrPhase_2619(void *slot) __asm__("FUN_081103f4");
void StarRecModel_Free(void *p) __asm__("FUN_08105690");
int StarRecSearch_Free(void *p) __asm__("FUN_08107c88");
void StarRecFeat_Free(void *p) __asm__("FUN_0810db54");
void StarRec_GetParam(const char *text, const char *name, const char *end, char *out) __asm__("FUN_080fe5e8");
int StarRec_IsConv(const char *text) __asm__("FUN_080fe680");
int StarRecRef_Release(struct StarRecRef **refs, void *owner) __asm__("FUN_080fe6bc");
void StarRec_Free(struct StarRec **handle) __asm__("FUN_080fefe8");
int StarRecFile_GetTypeSize(int type) __asm__("FUN_080fff44");
int StarRecFile_ReadInts(int slot, void *data) __asm__("FUN_081002f0");
int StarRecFile_LoadInts(int slot, struct StarRecHeader *header, void **data) __asm__("FUN_08100314");
int StarRecFile_LoadShorts(int slot, struct StarRecHeader *header, void **data) __asm__("FUN_0810036c");
int StarRecFile_LoadBytes(int slot, struct StarRecHeader *header, void **data) __asm__("FUN_081003c4");
int StarRecFile_ReadText(int slot, void *data) __asm__("FUN_0810041c");
int StarRecFile_IsPacked(unsigned int type) __asm__("FUN_08100440");
int StarRecPhone_Print(short code, char *text) __asm__("FUN_08100b60");
int StarRecPhone_IsClass(short code, short cls) __asm__("FUN_08100bbc");
int StarRecPhone_ParseAll(const char *text, short *codes, int max) __asm__("FUN_08100c18");
void StarRecLexicon_Free(struct StarRecLexicon **handle) __asm__("FUN_08100d34");
void StarRecTree_Free(struct StarRecTree **handle) __asm__("FUN_08100da0");
void StarRecRules_ReleaseSlots(struct StarRecRule *rules, int rule) __asm__("FUN_08100e08");
struct StarRecTree *StarRecTree_Create(int size) __asm__("FUN_08100e88");
int StarRecCodes_Length(const short *codes) __asm__("FUN_081017c4");
void StarRecCodes_Swap(short *codes, int a, int b, int count) __asm__("FUN_081017dc");
int StarRecTree_CountLinks(struct StarRecTree *tree, int link) __asm__("FUN_0810218c");
void StarRecNet_SetActive(struct StarRecNet *net, int active) __asm__("FUN_08102262");
void StarRecTree_Reset(struct StarRecTree *tree) __asm__("FUN_081022c8");
int StarRecNet_SetMaxCands(struct StarRecNet *net, int count) __asm__("FUN_0810230c");
int StarRecNodes_GetLength(int node, struct StarRecNode *nodes, char *marks, short *syms, struct StarRecSpans *spans)
    __asm__("FUN_081027fc");
void StarRecNet_ResetFlags(struct StarRecNet *net, int shared) __asm__("FUN_08103440");
void StarRecNet_FreeHistory(struct StarRecNet *net) __asm__("FUN_081036d0");
void StarRecNet_ResetRules(struct StarRecNet *net, int shared) __asm__("FUN_08103ccc");
void StarRecDict_Free(struct StarRecDict **handle) __asm__("FUN_08103db0");
void StarRecNet_ResetRule(struct StarRecNet *net, int rule) __asm__("FUN_08103e18");
void StarRecNet_FindRule(struct StarRecNet *net, const char *name, int *rule, int *kind) __asm__("FUN_08103eb8");
int StarRecNet_GetState(struct StarRecNet *net, int word) __asm__("FUN_081040ec");
int StarRecCode_Find(const char *names, const char *name) __asm__("FUN_08104184");
int StarRecNet_HasFlag(struct StarRecNet *net, int bit) __asm__("FUN_081041ec");
char *StarRecNet_GetRuleName(struct StarRecNet *net, int rule) __asm__("FUN_0810430a");
int Rps_IsName(const char *name) __asm__("FUN_08104328");
int Rps_IsId(int id) __asm__("FUN_08104370");
int Rps_SameName(const char *a, const char *b) __asm__("FUN_08104388");
struct RpsItem *Rps_Find(struct Rps *rps, const char *name, int id) __asm__("FUN_081043d8");
void Rps_Free(struct Rps **handle) __asm__("FUN_08104460");
int Rps_Alloc(struct Rps **handle) __asm__("FUN_081044e8");
int Rps_IsSpace(char c) __asm__("FUN_08104560");

#define STARREC_FREE(p) (internStarRec_PAL_free(p), (p) = 0)
