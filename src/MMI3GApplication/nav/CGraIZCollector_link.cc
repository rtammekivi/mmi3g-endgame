/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: __sdivsi3_i4=0x08048e3c */
#include "rgTrace.h"
#include "CGraIZCollector.h"

extern STraceChannel graError __asm__("d_09d66a08");
extern STraceChannel graWarning __asm__("d_09d669f8");
extern const char s_invalidIndex[] __asm__("s_09923b84");
extern const char s_tooManyVectors[] __asm__("s_09923bc4");
extern const char s_noVector[] __asm__("s_09923c04");
extern const char s_noPlace[] __asm__("s_09923c40");
extern const char s_noPoint[] __asm__("s_09923c74");
extern const char s_noPointVector[] __asm__("s_09923ca8");
extern const char s_zeroLength[] __asm__("s_09923cfc");
extern const char s_noAdjacentVector[] __asm__("s_09923d54");
extern const char s_tooManyAdjacent[] __asm__("s_09923da8");

int squareRoot(int value) __asm__("FUN_08f2daec");

int CGraIZCollector::checkLinking()
{
    unsigned short count;
    int isLinked = 1;
    int end = 'S';
    count = m_vectors->count();
    for (unsigned short i = 0; i < count; i++) {
        CGraIZVector *vector = m_vectors->vector(i);
        unsigned short index = vector->m_fromNext;
        int mask = 0x10;
        do {
            int isAtEnd = vector->flags() & mask;
            mask = isAtEnd ? 0x20 : 0x10;
            unsigned short steps = 0;
            while (index != i) {
                if (index == CGraIZVector::None) {
                    rgTrace(&graError, s_invalidIndex, end, vector->m_id);
                    isLinked = 0;
                    break;
                }
                if (++steps > MaxLinks) {
                    rgTrace(&graError, s_tooManyVectors, end, vector->m_id);
                    isLinked = 0;
                    break;
                }
                vector = m_vectors->vector(index);
                if (vector) {
                    index = isAtEnd ? vector->m_toNext : vector->m_fromNext;
                    isAtEnd = vector->flags() & mask;
                    mask = isAtEnd ? 0x20 : 0x10;
                } else {
                    rgTrace(&graError, s_noVector, end, index);
                    isLinked = 0;
                    break;
                }
            }
            vector = m_vectors->vector(i);
            index = vector->m_toNext;
            mask = 0x20;
            end = end == 'S' ? 'E' : 'S';
        } while (end == 'E');
    }
    return isLinked;
}

CGraIZPoint *CGraIZCollector::findConnected(const SGraIZPointKey *key, const SGraIZVectTree *tree)
{
    CGraIZPoint *point = m_points->find(key);
    while (point) {
        short index;
        if (point->m_vector == 1)
            index = point->m_vector;
        else
            index = *m_points->vectorsOf(point);
        CGraIZVector *vector = m_vectors->vector((unsigned short)index);
        int id = vector ? vector->m_id : 0;
        int i;
        for (i = 0; id && i < tree->m_count; i++)
            if (tree->m_links[i].m_id == id)
                break;
        if (id && i < tree->m_count)
            return point;
        point = m_points->next(point);
    }
    return point;
}

int CGraIZCollector::addSecondVector(const CGraIZVector *vector, unsigned int index, unsigned int second)
{
    int isAdded = 0;
    CGraIZPoint *point = m_points->point(index);
    if (point) {
        unsigned short *vectors = m_points->vectorsOf(point);
        short left = point->m_count;
        while (left > 0 && *vectors != CGraIZVector::None && *vectors != second) {
            left--;
            vectors++;
        }
        if (left > 0) {
            *vectors = second;
            isAdded = 1;
        } else {
            rgTrace(&graWarning, s_noPlace);
        }
    } else {
        rgTrace(&graWarning, s_noPoint);
    }
    return isAdded;
}

void CGraIZCollector::sortAdjacent()
{
    short last = m_adjacentCount - 1;
    do {
        short angle = -32678;
        unsigned short largest = last;
        for (short i = last; i >= 0; i--) {
            if (m_adjacent[i].m_angle >= angle) {
                largest = i;
                angle = m_adjacent[i].m_angle;
            }
        }
        if (last != largest) {
            SGraIZAdjacent adjacent = m_adjacent[last];
            m_adjacent[last] = m_adjacent[largest];
            m_adjacent[largest] = adjacent;
        }
        last--;
    } while (last > 1);
}

short CGraIZCollector::headingTo(int x, int y, unsigned short index)
{
    short heading = -1;
    const CGraIZPoint *point = m_points->items() + index;
    if (index != CGraIZPoint::None) {
        int dx = point->m_x - x;
        int dy = point->m_y - y;
        int length = squareRoot((dx * dx + dy * dy) * 8100);
        if (length) {
            heading = dy * 8100 / length;
            if (dx >= 0)
                heading += 270;
            else
                heading = 180 - heading;
        }
    }
    return heading;
}

int CGraIZCollector::linkPoint(CGraIZPoint *point, unsigned int index)
{
    int isLinked = 0;
    if (point->m_count == 1) {
        CGraIZVector *vector = m_vectors->vector(point->m_vector);
        if (vector) {
            if (vector->m_from == index) {
                vector->m_fromNext = point->m_vector;
            } else {
                vector->m_toNext = point->m_vector;
                vector->m_flags |= 0x20;
            }
            isLinked = 1;
        } else {
            rgTrace(&graError, s_noPointVector, index, point->m_x, point->m_y, point->m_vector);
            m_error = InvalidData;
        }
    } else if (point->m_count <= MaxAdjacent) {
        const unsigned short *vectors = m_points->vectorsOf(point);
        unsigned short i;
        CGraIZVector *vector;
        m_adjacentCount = 0;
        for (i = 0; i < point->m_count && *vectors != 0xfffe && *vectors != CGraIZVector::None; i++, vectors++) {
            vector = m_vectors->vector(*vectors);
            if (vector) {
                short heading = headingTo(point->m_x, point->m_y, vector->m_from == index ? vector->m_to : vector->m_from);
                if (heading < 0) {
                    rgTrace(&graError, s_zeroLength, index, point->m_x, point->m_y, vector->m_id,
                        vector->m_from == index ? 'E' : 'S');
                    heading = 0;
                }
                m_adjacent[m_adjacentCount].m_angle = heading;
                m_adjacent[m_adjacentCount].m_vector = vector;
                m_adjacentCount++;
            } else {
                rgTrace(&graError, s_noAdjacentVector, index, point->m_x, point->m_y, point->m_count, *vectors);
                m_error = InvalidData;
            }
        }
        if (m_adjacentCount > 1)
            sortAdjacent();
        m_adjacent[m_adjacentCount] = m_adjacent[0];
        for (i = 0; i < m_adjacentCount; i++) {
            vector = m_adjacent[i].m_vector;
            CGraIZVector *next = m_adjacent[i + 1].m_vector;
            if (vector->m_from == index) {
                vector->m_fromNext = m_vectors->indexOf(next);
                vector->setFlag((next->m_to == index) << 4);
            } else {
                vector->m_toNext = m_vectors->indexOf(next);
                vector->setFlag((next->m_to == index) << 5);
            }
            isLinked = 1;
        }
    } else {
        rgTrace(&graError, s_tooManyAdjacent, index, point->m_x, point->m_y, point->m_count);
        m_error = InvalidData;
    }
    return isLinked;
}

int CGraIZCollector::linkAllPoints()
{
    int isLinked = 1;
    CGraIZPoint *point = m_points->items();
    for (unsigned short i = 0; i < m_points->count() && isLinked; i++) {
        isLinked = linkPoint(point, i);
        point++;
    }
    return isLinked;
}
