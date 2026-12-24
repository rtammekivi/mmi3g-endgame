/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: strncpy=0x0804b1ac strcpy=0x08048cd0 strlen=0x0804cc08 stricmp=0x0804a764 strnicmp=0x0804c2bc memcpy=0x08049910 */
#include "mmiMostOrder.h"

typedef struct SMostViaSearch {
    int m_0[12];
    STmcPosition m_position;
    char m_60[18];
    char m_name[50];
} SMostViaSearch;

typedef struct SMostViaResult {
    int m_0;
    char m_flags;
    char m_5[7];
    char m_text[1];
} SMostViaResult;

enum { VIA_RESULT = 47, VIA_NAME = 260 };

extern SMostViaSearch viaSearch __asm__("d_09da0c64");
extern STmcPosition viaFirstCorner __asm__("d_09da0c4c");
extern STmcPosition viaSecondCorner __asm__("d_09da0c58");
extern const char s_noVia[] __asm__("s_09a20dbc");
extern const char s_viaText[] __asm__("s_09a20dcc");
extern const char s_full[] __asm__("s_09a20e30");
extern const char s_viaLine[] __asm__("s_09a20e58");

char *strncpy(char *target, const char *source, unsigned size);
char *strcpy(char *target, const char *source);
unsigned strlen(const char *text);
int stricmp(const char *first, const char *second);
int strnicmp(const char *first, const char *second, unsigned size);
void *memcpy(void *target, const void *source, unsigned size);
int findFirstVia(SMostViaSearch *search, const STmcPosition *first, const STmcPosition *second) __asm__("FUN_08f47b5c");
int findPreviousVia(SMostViaSearch *search) __asm__("FUN_08f47d08");
int findNextVia(SMostViaSearch *search) __asm__("FUN_08f47dc8");

int mostFindViaName(SMostViaResult *result, const char *text) __asm__("FUN_09397a9c");
int mostStepViaName(SMostViaResult *result, int unused, int direction) __asm__("FUN_09397b78");
int mostFindVia(const STmcPosition *first, const STmcPosition *second, const char *name, SMostViaSearch *search)
    __asm__("FUN_09397d98");
int mostSendViaPosition(SMostOwner *owner) __asm__("FUN_09397e54");

int mostFindViaName(SMostViaResult *result, const char *text)
{
    char name[32];
    int length = strlen(text);
    strncpy(name, text, sizeof(name));
    int error;
    if (findFirstVia(&viaSearch, &viaFirstCorner, &viaSecondCorner)) {
        navTrace(&mostNotice, s_noVia);
        return -1;
    }
    strcpy(result->m_text, viaSearch.m_name);
    result->m_flags = 64;
    if (length > 0) {
        for (error = 0; !error && strnicmp(viaSearch.m_name, name, length) < 0;)
            error = findNextVia(&viaSearch);
        strcpy(result->m_text, viaSearch.m_name);
        result->m_flags = 64;
    }
    return strlen(result->m_text) + 1;
}

int mostStepViaName(SMostViaResult *result, int unused, int direction)
{
    SMostViaSearch previous;
    int error;
    memcpy(&previous, &viaSearch, sizeof(previous));
    if (direction > 0)
        error = findNextVia(&viaSearch);
    else
        error = findPreviousVia(&viaSearch);
    if (error == -1) {
        memcpy(&viaSearch, &previous, sizeof(viaSearch));
        return -1;
    }
    strcpy(result->m_text, viaSearch.m_name);
    result->m_flags = 64;
    return strlen(result->m_text) + 1;
}

int mostFindVia(const STmcPosition *first, const STmcPosition *second, const char *name, SMostViaSearch *search)
{
    if (!first) {
        navTrace(&mostError, s_viaLine, 227, -101);
        return -101;
    }
    if (!second) {
        navTrace(&mostError, s_viaLine, 228, -102);
        return -102;
    }
    if (!name) {
        navTrace(&mostError, s_viaLine, 229, -103);
        return -103;
    }
    if (!search) {
        navTrace(&mostError, s_viaLine, 230, -104);
        return -104;
    }
    int error = findFirstVia(search, first, second);
    while (!error) {
        if (!stricmp(search->m_name, name))
            return 0;
        error = findNextVia(search);
    }
    return -1;
}

int mostSendViaPosition(SMostOwner *owner)
{
    STmcPosition first;
    STmcPosition second;
    SMostViaSearch search;
    int kind;
    SMostContext *context = owner->m_context;
    SMostOrder *order = context->m_order;
    SMostOrder *result = mostOpenResult(owner);
    if (!result) {
        navTrace(&mostError, s_viaText, 192, s_full);
        return -4;
    }
    result->m_type = VIA_RESULT;
    result->m_id = context->m_order->m_id;
    mostClearTexts(&result->m_texts);
    if (mostReadCorners(&order->m_location, &kind, &first, &second) == 2 && kind == 3) {
        const char *name = mostFindEntry(&order->m_location, VIA_NAME, 0, 0);
        if (name && !mostFindVia(&first, &second, name, &search)
            && (search.m_position.m_x || search.m_position.m_y))
            mostAddPosition(&result->m_texts, &search.m_position, 0);
    }
    mostSendResult(owner);
    return 0;
}
