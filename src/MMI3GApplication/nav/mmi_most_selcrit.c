/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: strcpy=0x08048cd0 */
#include "mmiMostOrder.h"

typedef struct SMostCategories {
    int m_0[14];
    int m_text;
    int m_kinds[7];
    int m_count;
} SMostCategories;

enum { CATEGORY_RESULT = 52 };

extern const char s_text[] __asm__("s_09a21a60");
extern const char s_full[] __asm__("s_09a21ac8");

char *strcpy(char *target, const char *source);
int readCategories(SMostCategories *categories, int kind) __asm__("FUN_0938c80c");
int mostGetLanguageId(int kind) __asm__("FUN_08ef7b1c");
int readText(int text, int language, char *target, int size) __asm__("FUN_093a4808");

int mostSendCategoryName(SMostOwner *owner) __asm__("FUN_0939a4e8");

int mostSendCategoryName(SMostOwner *owner)
{
    char name[128];
    SMostCategories categories;
    int kind = owner->m_context->m_order->m_values[0];
    SMostOrder *result = mostOpenResult(owner);
    if (!result) {
        navTrace(&mostError, s_text, 297, s_full);
        return -4;
    }
    result->m_type = CATEGORY_RESULT;
    result->m_id = owner->m_context->m_order->m_id;
    readCategories(&categories, kind);
    readText(categories.m_text, mostGetLanguageId(0), name, sizeof(name));
    strcpy(result->m_data, name);
    mostSendResult(owner);
    return 0;
}
