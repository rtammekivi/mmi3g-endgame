/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
#include "wayNames.h"

extern const char s_east[] __asm__("s_098a3c5c");
extern const char s_north[] __asm__("s_098a3c60");
extern const char s_west[] __asm__("s_098a3c64");
extern const char s_south[] __asm__("s_098a3c68");

typedef int (*SNameKindCheck)(int kind);

int findNameIds(unsigned way, int language, int size, short *count, int *ids, int *kinds) __asm__("FUN_08274558");
void selectLanguages(SNameLanguages *languages, int count, int language) __asm__("FUN_08edcf18");
int joinNames(const SNameLanguages *languages, char *text, int size, SNameKindCheck check, const int *ids,
    const int *kinds, int count, const char *separator) __asm__("FUN_08edcff0");
int isWesternKind(int kind) __asm__("FUN_08edd23c");
void readNameText(const SWayNames *names, char *text, int size, SNameLanguages *languages) __asm__("FUN_08edcf2c");
int readStreetName(int language, char *text, int size, unsigned way, const char *separator) __asm__("FUN_08edd174");

void readNameText(const SWayNames *names, char *text, int size, SNameLanguages *languages)
{
    if (languages) {
        languages->m_language = names->m_id;
        languages->m_count = 1;
    }
    copyText(text, names->m_text, size);
    switch (names->m_heading) {
    case 1:
        appendText(text, s_east, size);
        break;
    case 2:
        appendText(text, s_north, size);
        break;
    case 3:
        appendText(text, s_west, size);
        break;
    case 4:
        appendText(text, s_south, size);
        break;
    }
}

int readStreetName(int language, char *text, int size, unsigned way, const char *separator)
{
    int ids[32];
    int kinds[32];
    short count;
    if (findNameIds(way, 2, 32, &count, ids, kinds) && findNameIds(way, 2, 32, &count, ids, kinds))
        return -1;
    SNameLanguages languages;
    selectLanguages(&languages, 1, language);
    if (joinNames(&languages, text, size, isWesternKind, ids, kinds, count, separator))
        return 0;
    return -1;
}
