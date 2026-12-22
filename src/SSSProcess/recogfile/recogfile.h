struct RecogFile {
    int id;
    void *bs;
    void *io;
    int writing;
    int count;
    int index;
    char **names;
    char *buf;
};

void internStarRec_PAL_free(void *p);
void *internStarRec_PAL_malloc(unsigned int size);
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size);
unsigned int StarRec_PAL_strlen(const char *s);
char *StarRec_PAL_strchr(const char *s, int c);
void *STRINGS_Store(const char *s);
int SS_GetMemoPath(int id, const char *key, const char *name, char **path) __asm__("FUN_0806d624");
int StarRec_IoFileInit(void **io, const char *path, int mode, int flags);
int StarRec_IoFileCRCInit(void **io, const char *path, int mode, int flags);
int StarRec_IoFileClose(void **io);
int StarRec_BStrOpenEx(void **bs, void *io, int mode, int magic, int major, int minor);
int StarRec_BStrGetVersion(void *bs, int *version);
int StarRec_BStrFindBlock(void *bs, int id, int *size);
int StarRec_BStrStartBlock(void *bs, int id);
int StarRec_BStrEndBlock(void *bs);
int StarRec_BStrEndOfBlock(void *bs, int *end);
int StarRec_BStrClose(void **bs);
int StarRec_BStrGetIntArrayInfo(void *bs, int *count, int *width, int *type);
int StarRec_BStrReadInt8Array(void *bs, char *buf);
extern char s_08171f04[];
int RecogFile_Create(struct RecogFile **file) __asm__("FUN_080f2370");
int RecogFile_Close(struct RecogFile **file) __asm__("FUN_080f2484");
int RecogFile_OpenPart(struct RecogFile *file, const char *name) __asm__("FUN_080f23b4");
int RecogFile_OpenWrite(struct RecogFile **file, const char *name, int id) __asm__("FUN_080f266c");
int RecogFile_OpenRead(struct RecogFile **file, const char *names, int id) __asm__("FUN_080f2544");
int RecogFile_Read(struct RecogFile *file, unsigned int *size, char **data) __asm__("FUN_080f2790");

#define RECOGFILE_MAGIC 0x56515653
#define RECOGFILE_BLOCK 0x56515646
