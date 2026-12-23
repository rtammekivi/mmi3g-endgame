/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
#include "roadShields.h"

enum { MAX_NAMES = 16, MAX_READ = 8, IS_WAY = 0x7ffe, NO_NAME = 0x3ffff };

struct STraceChannel;

struct SStreetName {
    int m_id;
    char m_unknown4[40];
    char m_text[224];
};

extern STraceChannel traceShields __asm__("d_09a5b6a4");
extern const char s_noNames[] __asm__("s_098a2f28");

int findNameIds(unsigned way, int language, int size, short *count, int *ids, int *kinds) __asm__("FUN_08274558");
int readStreetName(int id, SStreetName *name) __asm__("FUN_082799ec");
void nameTrace(STraceChannel *channel, const char *format, ...) __asm__("FUN_08e832b0");

static inline int areEither(int first, int second)
{
    return first | second;
}

int readShieldNames(SShieldList *list, const SShieldSource *source, const SShieldPattern *patterns, int count)
{
    short idCount;
    int kinds[MAX_NAMES];
    int ids[MAX_NAMES];
    SStreetName names[MAX_READ];
    if (areEither(source == 0, list == 0))
        return -1;
    if (source->m_way & IS_WAY) {
        if (findNameIds(source->m_way, 2, MAX_NAMES, &idCount, ids, kinds)) {
            nameTrace(&traceShields, s_noNames, source->m_way);
            return -1;
        }
        unsigned nameCount = 0;
        for (int i = 0; i < idCount; i++) {
            if (!kinds[i] && !readStreetName(ids[i], &names[nameCount])) {
                nameCount++;
                if (nameCount >= MAX_READ)
                    break;
            }
        }
        if (nameCount) {
            for (; count; count--, patterns++) {
                const SStreetName *name = names;
                for (unsigned i = 0; i < nameCount; i++, name++)
                    addShield(list, source, patterns, name->m_text, name->m_id);
                if (list->m_count >= list->m_capacity)
                    break;
            }
        }
    } else {
        if (!source->m_text)
            return -1;
        for (; count; count--, patterns++) {
            addShield(list, source, patterns, source->m_text, NO_NAME);
            if (list->m_count)
                break;
        }
        if (!list->m_count && list->m_capacity && isSet(source->m_flags, SHIELD_HAS_HEADING)) {
            int heading = headingOf(source->m_text);
            if (heading) {
                SWayNames *name = *list->m_names;
                name->m_unknown4 = 0;
                name->m_first = 0;
                name->m_isMain = 0;
                name->m_hasLetter = 0;
                name->m_isGeneric = 1;
                name->m_heading = heading;
                copyText(name->m_text, source->m_text, 224);
                trimHeading(name->m_text);
                list->m_count = 1;
            }
        }
    }
    return list->m_count;
}
