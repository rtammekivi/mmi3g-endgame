/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: strlen=0x0804cc08 memmove=0x0804929c */
#include "wayNames.h"

enum { MAX_NAMES = 32, NAME_KINDS = 7, KIND_WAY = 6, NOT_FOUND = -1 };
enum { ID_TYPE = 0xc0000000, ID_WAY = 0x40000000 };

struct SNameSelection {
    SNameLanguages m_name;
    SNameLanguages m_other;
    SNameLanguages m_exit;
    unsigned m_way;
    int m_unknown28;
    SNameLanguages m_street;
};

typedef int (*SNameKindCheck)(int kind);

extern "C" unsigned strlen(const char *text);
extern "C" void *memmove(void *to, const void *from, unsigned size);

int tableSize(int kind, int size) __asm__("FUN_08edb474");
void clearSelection(SNameSelection *selection) __asm__("FUN_08edcecc");
void readNameText(const SWayNames *names, char *text, int size, SNameLanguages *languages) __asm__("FUN_08edcf2c");
int findNameIds(unsigned way, int kinds, int size, short *count, unsigned *ids, int *types) __asm__("FUN_08274558");
int joinNames(const SNameLanguages *languages, char *text, int size, SNameKindCheck check, const unsigned *ids,
    const int *kinds, int count, SNameLanguages *found) __asm__("FUN_08edcff0");
int isEuropeanStreet(int kind) __asm__("FUN_08edd280");
int isOverseasStreet(int kind) __asm__("FUN_08edd2b8");
int isOverseasExit(int kind) __asm__("FUN_08edd300");
int isEuropeanName(int kind) __asm__("FUN_08edd338");
int isOverseasExitName(int kind) __asm__("FUN_08edd360");
int formatWayName(const SNameLanguages *languages, char *text, int size, unsigned twid, const SWayNames *names,
    const SWayNames *otherNames, const char *separator, SNameSelection *selection) __asm__("FUN_08edd398");

static inline int areBoth(int first, int second)
{
    return first & second;
}

int formatWayName(const SNameLanguages *languages, char *text, int size, unsigned twid, const SWayNames *names,
    const SWayNames *otherNames, const char *separator, SNameSelection *selection)
{
    unsigned ids[MAX_NAMES];
    int kinds[MAX_NAMES];
    short count;
    int result = NOT_FOUND;
    char *part = text;
    int room = tableSize(languages->m_language, size);
    SNameLanguages *exit = 0;
    SNameLanguages *name = 0;
    SNameLanguages *other = 0;
    unsigned *way = 0;
    SNameLanguages *street = 0;
    if (selection) {
        exit = &selection->m_exit;
        name = &selection->m_name;
        other = &selection->m_other;
        way = &selection->m_way;
        street = &selection->m_street;
    }
    clearSelection(selection);
    if (names && (names->m_heading || names->m_isMain)) {
        readNameText(names, text, size, name);
        int length = strlen(text);
        if (length > 0) {
            result = 0;
            if (!separator)
                return 0;
            length += strlen(separator);
            part = text + length;
            size -= length;
            room -= length;
            if (room <= 1)
                return 0;
        }
    }
    separator = text == part ? 0 : separator;
    if (findNameIds(twid, NAME_KINDS, MAX_NAMES, &count, ids, kinds))
        return result;
    if (way) {
        for (short i = 0; i < count; i++) {
            unsigned id = ids[i];
            int kind = kinds[i];
            if (areBoth((id & ID_TYPE) == ID_WAY, kind == KIND_WAY)) {
                *way = id;
                break;
            }
        }
    }
    if (!joinNames(languages, part, size, isEuropeanStreet, ids, kinds, count, street)
        && !joinNames(languages, part, size, isOverseasExit, ids, kinds, count, exit)
        && (text == part || !joinNames(languages, part, size, isOverseasStreet, ids, kinds, count, exit))) {
        if (otherNames && areBoth(otherNames->m_isMain, text != part) && !*part
            && (names->m_heading != otherNames->m_heading || names->m_first == otherNames->m_first)) {
            readNameText(otherNames, part, size, other);
        } else if (text != part
            || (!joinNames(languages, text, size, isOverseasExitName, ids, kinds, count, exit)
                && !joinNames(languages, text, size, isEuropeanName, ids, kinds, count, name)
                && !joinNames(languages, text, size, isOverseasStreet, ids, kinds, count, exit))) {
            return result;
        }
    }
    if (separator) {
        const char *first = text;
        const char *second = part;
        for (;;) {
            char left = *first++;
            char right = *second++;
            if (!left) {
                if (!right)
                    goto done;
                if (right == ' ') {
                    memmove(text, part, strlen(part) + 1);
                    return 0;
                }
                break;
            }
            if (!right) {
                if (left == ' ')
                    return 0;
                break;
            }
            if (right != left)
                break;
        }
        if (separator) {
            char *end = text + strlen(text);
            char character;
            while ((character = *separator)) {
                separator++;
                *end++ = character;
            }
        }
    }
done:
    return 0;
}
