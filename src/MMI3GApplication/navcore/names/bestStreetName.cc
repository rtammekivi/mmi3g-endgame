/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: strchr=0x0804ce00 */
#include "wayNames.h"

enum { TEXT_SIZE = 224, LENGTH_COSTS = 10, SAME_ALPHABET_COSTS = 1000, OTHER_ALPHABET_COSTS = 2000 };

typedef int (*SNameKindCheck)(int id, int kind);

extern "C" char *strchr(const char *text, int character);

int tableSize(int kind, int count) __asm__("FUN_08edb474");
int readNameText(int id, char *text, int size) __asm__("FUN_08279acc");
int readNameLanguage(int id, int *language) __asm__("FUN_08279f2c");
int textLength(const char *text) __asm__("FUN_08277d28");
int headingIndex(int language) __asm__("FUN_08edce74");
int bestStreetName(const SNameLanguages *languages, char *text, int size, SNameKindCheck check, const int *ids,
    const int *kinds, short count, int *bestId) __asm__("FUN_08edcff0");

int bestStreetName(const SNameLanguages *languages, char *text, int size, SNameKindCheck check, const int *ids,
    const int *kinds, short count, int *bestId)
{
    char name[TEXT_SIZE];
    int language;
    int width = size;
    int bestCosts;
    int i;
    int wantedLanguage = -1;
    if (languages) {
        wantedLanguage = languages->m_count;
        width = tableSize(languages->m_language, size);
    }
    bestCosts = 0x7fffffff;
    name[0] = 0;
    *text = 0;
    for (i = 0; i < count; i++) {
        if (!check(ids[i], kinds[i]))
            continue;
        if (readNameText(ids[i], name, TEXT_SIZE) && readNameText(ids[i], name, TEXT_SIZE))
            continue;
        if (readNameLanguage(ids[i], &language))
            language = 0;
        char *end = strchr(name, ';');
        if (end)
            *end = 0;
        int length = textLength(name);
        int lengthCosts = width;
        if (length > width)
            lengthCosts = (length - width) * LENGTH_COSTS;
        int foundLanguage = language;
        int costs = 0;
        if (wantedLanguage != foundLanguage)
            costs = headingIndex(wantedLanguage) == headingIndex(foundLanguage) ? SAME_ALPHABET_COSTS
                                                                                   : OTHER_ALPHABET_COSTS;
        costs += lengthCosts;
        if (costs < bestCosts) {
            bestCosts = costs;
            copyText(text, name, size);
            if (bestId)
                *bestId = ids[i];
        }
    }
    return *text != 0;
}
