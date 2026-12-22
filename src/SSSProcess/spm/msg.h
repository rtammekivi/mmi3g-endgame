#include "spm.h"

struct SPMMsgString {
    char *str;
    struct SPMMsgString *next;
};

struct SPMMsgParam {
    char *name;
    int value;
    char *str;
    struct GCFStruct *gcf;
    struct SPMMsgString *strings;
    struct SPMMsgString *current;
    struct SPMMsgParam *next;
};

struct SPMMsg {
    int type;
    struct SPMMsgParam *first;
    int count;
};

void *internStarRec_PAL_malloc(unsigned size);
void *internStarRec_PAL_calloc(unsigned count, unsigned size);
int StarRec_PAL_strlen(const char *s);
char *StarRec_PAL_strcpy(char *dst, const char *src);
void *StarRec_PAL_memcpy(void *dst, const void *src, unsigned size);
struct SPMMsgParam *SPMMsg_NewParam(void) __asm__("FUN_08081130");
struct SPMMsgString *SPMMsg_NewString(void) __asm__("FUN_080817bc");
int SPMMsg_FreeStrings(struct SPMMsgString **strings) __asm__("FUN_0808118c");
