/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: strcpy=0x08048cd0 memset=0x0804b7cc */
#include "mmiMostOrder.h"

typedef struct SMostCategories {
    int m_0[14];
    int m_text;
    int m_kinds[7];
    int m_count;
} SMostCategories;

typedef struct SMostCriterion {
    int m_kind;
    int m_value;
} SMostCriterion;

typedef struct SMostCriteria {
    int m_amount;
    SMostCriterion m_criteria[96];
} SMostCriteria;

typedef struct SMostCriteriaResult {
    int m_id;
    int m_type;
    SMostCriteria m_list;
} SMostCriteriaResult;

typedef struct SMostCriteriaOrder {
    int m_id;
    int m_type;
    int m_list;
    SMostLocation m_location;
} SMostCriteriaOrder;

enum { CRITERIA_RESULT = 50, CATEGORY_RESULT = 52, MAX_CRITERIA = 96, POI_CRITERIA = 5, ROAD_CRITERIA = 29 };
enum ECriteriaList { LIST_MAIN, LIST_COUNTRY, LIST_ROAD, LIST_POI, LIST_4, LIST_5, LIST_6, LIST_16 = 16, LIST_256 = 256, LIST_1280 = 1280 };

extern const SMostCriterion poiCriteria[] __asm__("d_09a21950");
extern const SMostCriterion roadCriteria[] __asm__("d_09a21978");

extern const char s_text[] __asm__("s_09a21a60");
extern const char s_full[] __asm__("s_09a21ac8");

char *strcpy(char *target, const char *source);
void *memset(void *target, int value, unsigned size);
int hasSpecialCriterion(void) __asm__("FUN_08ef6fe4");
int getCountryCode(void) __asm__("FUN_09390b04");
int selectCountryCode(int country) __asm__("FUN_09390c04");
int selectCountry(const char *name, int language) __asm__("FUN_09390d78");
int isLeftHandCountry(int country) __asm__("FUN_0939a298");
int readCategories(SMostCategories *categories, int kind) __asm__("FUN_0938c80c");
int mostGetLanguageId(int kind) __asm__("FUN_08ef7b1c");
int readText(int text, int language, char *target, int size) __asm__("FUN_093a4808");

void mostAddCriteria(SMostCriteria *list, int kind, int isNew) __asm__("FUN_0939a1e0");
int mostSendCriteria(SMostOwner *owner) __asm__("FUN_0939a2fc");
int mostSendCategoryName(SMostOwner *owner) __asm__("FUN_0939a4e8");

void mostAddCriteria(SMostCriteria *list, int kind, int flags)
{
    if (flags & 1)
        list->m_amount = 0;
    int amount = list->m_amount;
    switch (kind) {
    default:
        list->m_amount = amount;
        break;
    case 0:
    case 2:
        for (int i = 0; i < ROAD_CRITERIA && amount < MAX_CRITERIA; i++)
            list->m_criteria[amount++] = roadCriteria[i];
        list->m_amount = amount;
        break;
    case 1:
        for (int i = 0; i < POI_CRITERIA && amount < MAX_CRITERIA; i++)
            list->m_criteria[amount++] = poiCriteria[i];
        list->m_amount = amount;
        break;
    }
}

int mostSendCriteria(SMostOwner *owner)
{
    int amount = 0;
    SMostCriteriaResult *result = (SMostCriteriaResult *)mostOpenResult(owner);
    if (!result) {
        navTrace(&mostError, s_text, 184, s_full);
        return -4;
    }
    result->m_type = CRITERIA_RESULT;
    result->m_id = owner->m_context->m_order->m_id;
    SMostCriteria *list = &result->m_list;
    memset(list, 0, sizeof(*list));
    const SMostCriteriaOrder *order = (const SMostCriteriaOrder *)owner->m_context->m_order;
    switch (order->m_list) {
    case LIST_MAIN:
        list->m_criteria[amount++].m_kind = 1;
        list->m_criteria[amount++].m_kind = 124;
        list->m_criteria[amount++].m_kind = 384;
        if (hasSpecialCriterion()) {
            list->m_criteria[amount++].m_kind = 272;
        }
        list->m_amount = amount;
        break;
    case LIST_COUNTRY: {
        const char *name = mostFindEntry(&order->m_location, 1, 0, 0);
        int country = getCountryCode();
        if (name && *name && selectCountry(name, 0) < 0) {
            list->m_amount = amount;
        } else {
            list->m_criteria[amount++].m_kind = 2;
            if (isLeftHandCountry(getCountryCode())) {
                list->m_criteria[amount++].m_kind = 6;
            }
            if (hasSpecialCriterion()) {
                list->m_criteria[amount++].m_kind = 272;
            }
            list->m_amount = amount;
            mostAddCriteria(list, 1, 0);
        }
        selectCountryCode(country);
        break;
    }
    case LIST_ROAD:
        list->m_criteria[amount++].m_kind = 16;
        list->m_criteria[amount++].m_kind = 3;
        list->m_amount = amount;
        mostAddCriteria(list, 2, 0);
        break;
    case LIST_POI:
        list->m_criteria[amount++].m_kind = 5;
        list->m_criteria[amount++].m_kind = 4;
        list->m_amount = amount;
        break;
    case LIST_5:
        list->m_amount = amount;
        break;
    case LIST_4:
        list->m_amount = amount;
        break;
    case LIST_16:
        list->m_amount = amount;
        break;
    case LIST_1280:
        list->m_amount = amount;
        break;
    case LIST_6:
        list->m_amount = amount;
        break;
    case LIST_256:
        list->m_amount = amount;
        break;
    default:
        list->m_amount = amount;
        break;
    }
    mostSendResult(owner);
    return 0;
}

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
