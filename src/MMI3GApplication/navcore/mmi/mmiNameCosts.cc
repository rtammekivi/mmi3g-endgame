/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: strcmp=0x0804bcd4 */
#include "mmiLibrary.h"

enum { NAME_SIZE = 224, PARENT_CITY = 8, PARENT_DISTRICT = 9, ANY_COUNTRY = -1, ANY_LANGUAGE = -1 };
enum { COSTS_OK, COSTS_LANGUAGE, COSTS_TOWN, COSTS_NAME, COSTS_KIND, COSTS_ERROR };

struct SMmiNameFilter {
    const char *m_name;
    int m_nameLength;
    const char *m_town;
    int m_townLength;
    int m_kinds;
    int m_language;
    int m_isDifferent;
};

extern const char s_nameCostsFile[] __asm__("s_098a3dd0");

extern "C" int strcmp(const char *first, const char *second);

int readNameKind(unsigned name, int *kind) __asm__("FUN_0827a0f0");
int readNameLanguage(unsigned name, int *language) __asm__("FUN_08279f2c");
int readLongName(unsigned name, char *text) __asm__("FUN_08279de8");
unsigned parentName(unsigned name, int kind, int country, int flags) __asm__("FUN_08eda128");
int nameCosts(const SMmiNameFilter *filter, const unsigned *name) __asm__("FUN_08ede2e0");

static inline int areBoth(int first, int second)
{
    return first & second;
}

int nameCosts(const SMmiNameFilter *filter, const unsigned *name)
{
    char text[NAME_SIZE];
    int kind;
    int language;
    if (areBoth(filter->m_kinds != 0, filter->m_kinds != -1)) {
        if (readNameKind(*name, &kind)) {
            mmiTrace(&traceMmiError, s_nameCostsFile, 37, -1);
            return COSTS_KIND;
        }
        int bit = 1 << kind;
        if (!(filter->m_kinds & bit))
            return COSTS_KIND;
    }
    if (filter->m_name && filter->m_nameLength > 0) {
        if (readNameText(*name, text, filter->m_nameLength + 1)) {
            mmiTrace(&traceMmiError, s_nameCostsFile, 47, -1);
            return COSTS_ERROR;
        }
        if ((strcmp(text, filter->m_name) != 0) != filter->m_isDifferent)
            return COSTS_NAME;
    }
    if (filter->m_town && filter->m_townLength > 0) {
        unsigned parent = parentName(*name, PARENT_CITY, ANY_COUNTRY, 0);
        if (!isNameId(parent) || readLongName(parent, text) || strcmp(text, filter->m_town)) {
            parent = parentName(*name, PARENT_DISTRICT, ANY_COUNTRY, 0);
            if (!isNameId(parent) || readLongName(parent, text) || strcmp(text, filter->m_town))
                return COSTS_TOWN;
        }
    }
    if (filter->m_language != ANY_LANGUAGE) {
        if (readNameLanguage(*name, &language)) {
            mmiTrace(&traceMmiError, s_nameCostsFile, 71, -1);
            return COSTS_ERROR;
        }
        if (language != filter->m_language)
            return COSTS_LANGUAGE;
    }
    return COSTS_OK;
}
