/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "tmcLocations.h"

enum { TMC_CLASS_LINE = 2, TMC_CLASS_POINT = 3 };

enum { TMC_NAMES_ROAD, TMC_NAMES_LINE, TMC_NAMES_ANY_CLASS, TMC_NAMES_FIRST_ONLY };

int tmcReadLocationName(unsigned country, unsigned table, unsigned location, TmcLocationName *name, int unused)
    __asm__("FUN_0824dab8");
int tmcIsNamed(int flags) __asm__("FUN_0824db20");
int tmcTableKind(int country, int table) __asm__("FUN_08255fd8");
int tmcReadKindText(unsigned short text, char *buffer, unsigned size, int unused) __asm__("FUN_082640e8");

int tmcEventText(unsigned index, char *buffer, unsigned size) __asm__("FUN_0824da68");
int tmcLocationRank(const TmcLocationName *name) __asm__("FUN_0824db38");
void tmcMarkSecondName(TmcLocationName *names, unsigned count) __asm__("FUN_0824dc28");
void tmcMergeLines(TmcLocationName *left, unsigned leftCount, TmcLocationName *right, unsigned rightCount, int second)
    __asm__("FUN_0824dc70");
void tmcRemoveRepeatedNames(TmcLocationName *names, unsigned count, unsigned options) __asm__("FUN_0824dd34");
void tmcFollowLine(TmcLocationName *name) __asm__("FUN_0824de2c");
unsigned tmcReadLines(unsigned country, unsigned table, TmcLocationName *names, unsigned capacity, unsigned *count)
    __asm__("FUN_0824df3c");
int tmcPointDirection(const TmcLocationName *name) __asm__("FUN_0824e02c");
void tmcHideJunctions(TmcLocationName *names, unsigned count) __asm__("FUN_0824e0dc");

int tmcEventText(unsigned index, char *buffer, unsigned size)
{
    int result = -1;
    if (index <= 128)
        result = tmcReadKindText(index + 2148, buffer, size, 0);
    if (result < 0 && buffer && size) {
        *buffer = 0;
        result = 0;
    }
    return result;
}

int tmcLocationRank(const TmcLocationName *name)
{
    if (!name || !name->m_reserved40)
        return 0;
    if ((short)name->m_class == TMC_CLASS_POINT) {
        switch ((short)name->m_type) {
        case 1:
        case 2:
        case 3:
            return 4;
        case 4:
            return 1;
        case 5:
            return 3;
        case 7:
            return 3;
        case 8:
        case 9:
        case 10:
            return 3;
        case 11:
        case 12:
            return tmcTableKind(name->m_country, name->m_table) == 1 ? 1 : 3;
        case 6:
            return 3;
        }
    }
    if ((short)name->m_class == TMC_CLASS_LINE) {
        switch ((short)name->m_type) {
        case 1:
            switch ((short)name->m_subtype) {
            case 0:
            case 1:
                return 4;
            case 2:
                return 3;
            default:
                return name->m_roadNumber ? 3 : 2;
            }
        case 2:
            if ((short)name->m_subtype > 1)
                return name->m_roadNumber ? 3 : 2;
            return 3;
        case 3:
        case 4:
            return 3;
        case 5:
            return 2;
        case 6:
            return 3;
        default:
            return 2;
        }
    }
    return 0;
}

void tmcMarkSecondName(TmcLocationName *names, unsigned count)
{
    unsigned i;
    for (i = 0; i < count; i++) {
        if (names[i].m_reserved40) {
            if (names[i].m_name)
                break;
            if (names[i].m_secondName) {
                names[i].m_flags |= 8;
                break;
            }
        }
    }
}

void tmcMergeLines(TmcLocationName *left, unsigned leftCount, TmcLocationName *right, unsigned rightCount, int second)
{
    int leftLine = -1;
    int rightLine = -1;
    unsigned i;
    for (i = 0; i < leftCount; i++) {
        if (left[i].m_reserved40 && (short)left[i].m_class == TMC_CLASS_LINE) {
            leftLine = i;
            break;
        }
    }
    for (i = 0; i < rightCount; i++) {
        if (right[i].m_reserved40 && (short)right[i].m_class == TMC_CLASS_LINE) {
            rightLine = i;
            break;
        }
    }
    if (leftLine >= 0 && rightLine >= 0) {
        left += leftLine;
        right += rightLine;
        if (left->m_roadNumber == right->m_roadNumber) {
            if (second)
                right->m_secondName = left->m_secondName;
            else
                right->m_name = left->m_name;
            if (left->m_reserved20 != right->m_reserved20)
                right->m_reserved20 = 0;
            right->m_flags &= ~3;
            left->m_reserved40 = 0;
        }
    }
}

static __inline__ int hasOption(unsigned options, int option)
{
    return options >> option & 1;
}

static __inline__ int lacksOption(unsigned options, int option)
{
    return !(options >> option & 1);
}

void tmcRemoveRepeatedNames(TmcLocationName *names, unsigned count, unsigned options)
{
    unsigned i;
    for (i = 0; i < count; i++) {
        unsigned j;
        if (i && hasOption(options, TMC_NAMES_FIRST_ONLY))
            break;
        if (!names[i].m_reserved40)
            continue;
        if (hasOption(options, TMC_NAMES_LINE)) {
            const int flags = names[i].m_flags;
            if (tmcIsNamed(flags) || (flags & 3) == 1)
                names[i].m_reserved20 = 0;
        }
        if (hasOption(options, TMC_NAMES_ROAD) && names[i].m_roadNumber)
            names[i].m_reserved20 = 0;
        for (j = i + 1; j < count; j++) {
            if (names[j].m_reserved40) {
                if (names[i].m_roadNumber == names[j].m_roadNumber)
                    names[i].m_roadNumber = 0;
                if (names[i].m_reserved20 == names[j].m_roadNumber)
                    names[i].m_reserved20 = 0;
                if (!lacksOption(options, TMC_NAMES_ANY_CLASS) || (short)names[i].m_class == (short)names[j].m_class) {
                    if (names[i].m_reserved20 == names[j].m_reserved20)
                        names[i].m_reserved20 = 0;
                }
            }
        }
    }
}

void tmcFollowLine(TmcLocationName *name)
{
    TmcLocationName line;
    unsigned location = name->m_previous;
    const unsigned country = name->m_country;
    const unsigned table = name->m_table;
    int i;
    for (i = 0; location && i < 64; i++) {
        if (tmcReadLocationName(country, table, location, &line, 0))
            break;
        if ((short)line.m_class != TMC_CLASS_LINE)
            break;
        if (line.m_roadNumber)
            name->m_roadNumber = line.m_roadNumber;
        name->m_line = line.m_line;
        name->m_class = line.m_class;
        name->m_type = line.m_type;
        name->m_subtype = line.m_subtype;
        if (location == line.m_previous)
            break;
        location = line.m_previous;
    }
}

unsigned tmcReadLines(unsigned country, unsigned table, TmcLocationName *names, unsigned capacity, unsigned *count)
{
    unsigned i = *count;
    const TmcLocationName *name = names;
    unsigned location;
    while (tmcLocationRank(name) <= 2 && (location = name->m_previous) != 0) {
        if (i >= capacity)
            return 0;
        if (tmcReadLocationName(country, table, location, &names[i], 0))
            return 0;
        name = &names[i];
        i++;
    }
    if (tmcLocationRank(name) <= 2) {
        location = name->m_next;
        if (location) {
            if (i >= capacity)
                return 0;
            do {
                TmcLocationName *const next = &names[i];
                if (tmcReadLocationName(country, table, location, next, 0))
                    return 0;
                if (tmcLocationRank(next) > 2) {
                    i++;
                    break;
                }
                location = next->m_next;
            } while (location);
        }
    }
    *count = i;
    return i;
}

int tmcPointDirection(const TmcLocationName *name)
{
    if (!name)
        return 0;
    if ((short)name->m_class != TMC_CLASS_POINT)
        return 0;
    if (name->m_country == 13 && name->m_table == 1 && *(const int *)&name->m_type == 7) {
        switch (name->m_code) {
        case 257:
        case 266:
            return 1;
        }
    }
    switch ((short)name->m_type) {
    case 9:
        if ((short)name->m_subtype == 2)
            return 1;
        break;
    case 10:
    case 11:
        return 1;
    case 12:
        return -1;
    }
    return 0;
}

void tmcHideJunctions(TmcLocationName *names, unsigned count)
{
    unsigned i;
    for (i = 0; i < count; i++, names++) {
        if (names->m_reserved40 && (short)names->m_class == TMC_CLASS_POINT) {
            switch ((short)names->m_type) {
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
                names->m_reserved40 = 0;
                break;
            }
        }
    }
}
