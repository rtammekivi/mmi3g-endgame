/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 __fpscr_values=0x09a61230 */
#include "mmiLibrary.h"

enum { MAX_PARTS = 100, MIN_LENGTH = 20, END_DISTANCE = 10 };

struct SHouseIterator {
    int m_unknown0[14];
    unsigned char m_leftKind;
    unsigned char m_rightKind;
    int m_leftFrom;
    int m_leftTo;
    int m_rightFrom;
    int m_rightTo;
    int m_unknown76[7];
};

struct SWayPart {
    unsigned m_way;
    int m_length;
    SKdvPoint m_first;
    SKdvPoint m_last;
    int m_isUsed;
};

int firstHouseWay(SHouseIterator *iterator, unsigned name) __asm__("FUN_08f49f9c");
int nextHouseWay(SHouseIterator *iterator) __asm__("FUN_08f49ec0");
int leftSideLetter(SHouseIterator *iterator) __asm__("FUN_08f4a330");
int firstWayOf(SHouseIterator *iterator, unsigned *way) __asm__("FUN_08f4a6c8");
int nextWayOf(SHouseIterator *iterator, unsigned *way) __asm__("FUN_08f4a564");
int readWayShape(unsigned way, int direction, SMmiSegment *segment) __asm__("FUN_082731d4");
int setScale(SKdvPoint *point) __asm__("FUN_0827c314");
int positionOfHouse(unsigned name, int number, int letter, unsigned *way, SKdvPoint *point, char *side)
    __asm__("FUN_08ed78ec");

static inline int isEither(int first, int second)
{
    return first | second;
}

static inline int areSame(int first, int second)
{
    return first == second;
}

int positionOfHouse(unsigned name, int number, int letter, unsigned *way, SKdvPoint *point, char *side)
{
    SWayPart parts[MAX_PARTS];
    SHouseIterator house;
    SMmiSegment segment;
    int partOrder[2 * MAX_PARTS];
    unsigned partWay;
    if (!way)
        return -1;
    if (!point)
        return -1;
    if (!side)
        return -1;
    if (!isNameId(name))
        return -1;
    if (number < 0)
        return -1;
    switch (letter) {
    case 0:
    case ' ':
    case 'E':
    case 'N':
    case 'S':
    case 'W':
    case 'e':
    case 'n':
    case 's':
    case 'w':
        break;
    default:
        return -1;
    }
    int count = 0;
    int error;
    for (error = firstHouseWay(&house, name); !error; error = nextHouseWay(&house)) {
        float position = -1.0f;
        *side = 'L';
        int sideLetter = 0;
        switch (house.m_leftKind) {
        case 4:
            sideLetter = leftSideLetter(&house);
            break;
        case 1:
        case 5:
            if (house.m_leftFrom == number && areSame(letter, 0))
                position = 0.5f;
            break;
        case 2:
        case 6:
        case 8:
        case 10:
        case 12:
        case 14:
            if (house.m_leftFrom <= number && number <= house.m_leftTo && areSame(letter, 0)
                && house.m_leftTo - house.m_leftFrom > 0)
                position = (float)(number - house.m_leftFrom) / (float)(house.m_leftTo - house.m_leftFrom);
            else if (house.m_leftFrom >= number && number >= house.m_leftTo && areSame(letter, 0)
                && house.m_leftFrom - house.m_leftTo > 0)
                position = 1.0f - (float)(number - house.m_leftTo) / (float)(house.m_leftFrom - house.m_leftTo);
            break;
        case 3:
        case 7:
        case 9:
        case 11:
        case 13:
        case 15:
            if (house.m_leftFrom <= number && number <= house.m_leftTo && (number & 1) == (house.m_leftFrom & 1)
                && areSame(letter, 0) && house.m_leftTo - house.m_leftFrom > 0)
                position = (float)(number - house.m_leftFrom) / (float)(house.m_leftTo - house.m_leftFrom);
            else if (house.m_leftFrom >= number && number >= house.m_leftTo
                && (number & 1) == (house.m_leftFrom & 1) && areSame(letter, 0) && house.m_leftFrom - house.m_leftTo > 0)
                position = 1.0f - (float)(number - house.m_leftTo) / (float)(house.m_leftFrom - house.m_leftTo);
            break;
        }
        if (position < 0.0f) {
            *side = 'R';
            switch (house.m_rightKind) {
            case 1:
            case 5:
                if (house.m_rightFrom == number && isEither(letter == 0, sideLetter == letter))
                    position = 0.5f;
                break;
            case 2:
            case 6:
            case 8:
            case 10:
            case 12:
            case 14:
                if (house.m_rightFrom <= number && number <= house.m_rightTo
                    && isEither(letter == 0, sideLetter == letter) && house.m_rightTo - house.m_rightFrom > 0)
                    position = (float)(number - house.m_rightFrom) / (float)(house.m_rightTo - house.m_rightFrom);
                else if (house.m_rightFrom >= number && number >= house.m_rightTo
                    && isEither(letter == 0, sideLetter == letter) && house.m_rightFrom - house.m_rightTo > 0)
                    position = 1.0f - (float)(number - house.m_rightTo) / (float)(house.m_rightFrom - house.m_rightTo);
                break;
            case 3:
            case 7:
            case 9:
            case 11:
            case 13:
            case 15:
                if (house.m_rightFrom <= number && number <= house.m_rightTo
                    && (number & 1) == (house.m_rightFrom & 1) && isEither(letter == 0, sideLetter == letter)
                    && house.m_rightTo - house.m_rightFrom > 0)
                    position = (float)(number - house.m_rightFrom) / (float)(house.m_rightTo - house.m_rightFrom);
                else if (house.m_rightFrom >= number && number >= house.m_rightTo
                    && (number & 1) == (house.m_rightFrom & 1) && isEither(letter == 0, sideLetter == letter)
                    && house.m_rightFrom - house.m_rightTo > 0)
                    position = 1.0f - (float)(number - house.m_rightTo) / (float)(house.m_rightFrom - house.m_rightTo);
                break;
            }
        }
        if (position >= 0.0f) {
            for (int error = firstWayOf(&house, &partWay); !error; error = nextWayOf(&house, &partWay)) {
                error = readWayShape(partWay, 1, &segment);
                if (error)
                    return -1;
                if (segment.m_unknown28[7] <= 0)
                    return -1;
                if (count == MAX_PARTS)
                    return -1;
                parts[count].m_way = partWay;
                parts[count].m_length = segment.m_unknown28[7];
                parts[count].m_first = segment.m_first;
                parts[count].m_last = segment.m_last;
                parts[count].m_isUsed = 0;
                count++;
            }
            int *order = &partOrder[MAX_PARTS];
            int first = 0;
            int last = 0;
            int i;
            int isChanged = 1;
            order[0] = 0;
            parts[0].m_isUsed = 1;
            while (isChanged) {
                isChanged = 0;
                for (i = 1; i < count; i++) {
                    if (parts[i].m_first.m_x == parts[order[last]].m_last.m_x
                        && parts[i].m_first.m_y == parts[order[last]].m_last.m_y && !parts[i].m_isUsed) {
                        order[++last] = i;
                        parts[i].m_isUsed = 1;
                        isChanged = 1;
                    }
                }
                for (i = 1; i < count; i++) {
                    if (parts[i].m_last.m_x == parts[order[first]].m_first.m_x
                        && parts[i].m_last.m_y == parts[order[first]].m_first.m_y && !parts[i].m_isUsed) {
                        order[--first] = i;
                        parts[i].m_isUsed = 1;
                        isChanged = 1;
                    }
                }
            }
            int length = 0;
            for (i = first; i <= last; i++)
                length += parts[order[i]].m_length;
            int distance = (int)((float)length * position);
            if (isEither(length <= 0, distance < 0))
                return -1;
            if (length > MIN_LENGTH) {
                if (distance < END_DISTANCE)
                    distance = END_DISTANCE;
                else if (length - distance < END_DISTANCE)
                    distance = length - END_DISTANCE;
            }
            int end = 0;
            int start = 0;
            for (i = first; i < last; i++) {
                end += parts[order[i]].m_length;
                if (end >= distance)
                    break;
                start = end;
            }
            position = (float)(distance - start) / (float)parts[order[i]].m_length;
            *way = parts[order[i]].m_way;
            point->m_x = parts[order[i]].m_first.m_x;
            point->m_y = parts[order[i]].m_first.m_y;
            point->m_x += (int)((float)(parts[order[i]].m_last.m_x - parts[order[i]].m_first.m_x) * position);
            point->m_y += (int)(position * (float)(parts[order[i]].m_last.m_y - parts[order[i]].m_first.m_y));
            setScale(point);
            return 0;
        }
    }
    return -1;
}
