#include "spm.h"

struct SCLData {
    char *data;
    int size;
};

struct SCL {
    void *mutex;
    char *name;
    int f8;
    struct SCLData *data;
    struct SCLData *pattern;
    int f20;
    int entries;
    int f28;
    int f32;
    char *title;
    char *language;
    char *collation;
    unsigned char separator;
    char *f52;
    char *f56;
    struct SCL *next;
};

struct SCLList {
    void *mutex;
    struct SCL *first;
    struct SCL *last;
    int max;
    int count;
};

struct SCLFile {
    void *bstr;
    struct SCL *scl;
    int version;
    int mode;
    void *io;
    int sectionCount;
    int *sectionTags;
    int *sectionVersions;
    char **sectionNames;
};

int StarRec_PAL_MutexInit(void **mutex);
int StarRec_PAL_MutexDeInit(void **mutex);
int StarRec_PAL_MutexTryWait(void *mutex);
int StarRec_PAL_strlen(const char *s);
void *StarRec_PAL_memcpy(void *dst, const void *src, unsigned size);
void *internStarRec_PAL_malloc(unsigned size);
void *internStarRec_PAL_calloc(unsigned count, unsigned size);
int StarRec_BStrFindBlock(void *bstr, int tag, int *size);
int StarRec_BStrStrLen(void *bstr, int *len);
int StarRec_BStrReadInt32(void *bstr, int *value);
int StarRec_BStrReadChar(void *bstr, char *value);
int StarRec_BStrReadString8(void *bstr, char *str);
int StarRec_BStrGetIntArrayInfo(void *bstr, int *count, int *size, int *type);
int StarRec_BStrReadInt8Array(void *bstr, void *data);
int StarRec_BStrReadInt32Array(void *bstr, int *data);
int StarRec_BStrClose(void **bstr);
int StarRec_IoFileClose(void **file);
int StarRec_Crc32Calc(const void *data, int size);
int SCLFile_FindTag(void *bstr, int tag, int section) __asm__("FUN_08082c38");
int SCLFile_ReadInt32(struct SCLFile *file, int *value) __asm__("FUN_08082adc");
int SCLFile_ReadString(struct SCLFile *file, char **str) __asm__("FUN_08082b74");
int SCL_Free(struct SCL **scl) __asm__("FUN_08083e00");
int SCL_GetInfo(struct SCL *scl, char **data, int *size) __asm__("FUN_08084854");
int SCL_GetEntries(struct SCL *scl, int *entries) __asm__("FUN_08084902");
int SCL_GetF20(struct SCL *scl, int *value) __asm__("FUN_08084926");
int SCL_GetF28(struct SCL *scl, int *value) __asm__("FUN_08084888");
int SCL_GetTitle(struct SCL *scl, char **title) __asm__("FUN_0808494a");
int SCL_GetLanguage(struct SCL *scl, char **language) __asm__("FUN_0808496e");
int SCL_GetCollation(struct SCL *scl, char **collation) __asm__("FUN_080848de");
int SCL_GetF52(struct SCL *scl, char **value) __asm__("FUN_08084992");
int SCL_GetF56(struct SCL *scl, char **value) __asm__("FUN_080849b6");
int SCL_GetSeparator(struct SCL *scl, char *separator) __asm__("FUN_08084710");
int SCL_GetIndex(struct SCL *scl, int **index, int *count) __asm__("FUN_08084a00");
