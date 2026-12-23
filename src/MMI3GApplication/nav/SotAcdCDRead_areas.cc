/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memset=0x0804b7cc __movstrSI12_i4=0x0804d180 */
#include "SotAcdCDRead.h"

extern const SotAcdPosition invalidPosition __asm__("d_0943586c");
extern const char s_nullPointer[] __asm__("s_09928b48");

int distanceX(const SotAcdPosition *from, const SotAcdPosition *to) __asm__("FUN_0827c670");
int distanceY(const int *from, const int *to) __asm__("FUN_0827c450");

int SotAcdCDRead::distance(const SotAcdPosition *position, const SotAcdPosition *low, const SotAcdPosition *high) const
{
    SotAcdPosition nearest;
    int result = 0;
    if (position->m_x < high->m_x && position->m_x > low->m_x && position->m_y < high->m_y
        && position->m_y > low->m_y) {
        nearest.m_x = position->m_x;
        nearest.m_y = position->m_y;
    } else {
        nearest = invalidPosition;
        if (position->m_x < high->m_x && position->m_x > low->m_x) {
            if (position->m_y > high->m_y) {
                nearest.m_x = position->m_x;
                nearest.m_y = high->m_y;
            } else {
                nearest.m_x = position->m_x;
                nearest.m_y = low->m_y;
            }
        } else if (position->m_y < high->m_y && position->m_y > low->m_y) {
            if (position->m_x > high->m_x) {
                nearest.m_x = high->m_x;
                nearest.m_y = position->m_y;
            } else {
                nearest.m_x = low->m_x;
                nearest.m_y = position->m_y;
            }
        } else if (position->m_x > high->m_x) {
            if (position->m_y > high->m_y) {
                nearest.m_x = high->m_x;
                nearest.m_y = high->m_y;
            } else {
                nearest.m_x = high->m_x;
                nearest.m_y = low->m_y;
            }
        } else {
            if (position->m_y > high->m_y) {
                nearest.m_x = low->m_x;
                nearest.m_y = high->m_y;
            } else {
                nearest.m_x = low->m_x;
                nearest.m_y = low->m_y;
            }
        }
        normalisePosition(&nearest);
        result = planeDistance(position, &nearest);
    }
    return result;
}

int SotAcdCDRead::selectChunks()
{
    SotAcdPosition low;
    SotAcdPosition high;
    unsigned int distances[SotAcdSotChunkInfo::MaxChunks];
    short numbers[SotAcdSotChunkInfo::MaxChunks];
    int result = 0;
    signed char last = m_cache.chunkCount() - 1;
    int j;
    if (!m_chunks) {
        sotTrace(&sotError, s_nullPointer, 1192);
        return 0;
    }
    memset(distances, 0xff, sizeof distances);
    memset(numbers, -1, sizeof numbers);
    for (int i = 0; i < m_index.count(); i++) {
        m_index.chunkArea(i, &low, &high);
        unsigned int length = distance(m_chunks->point(), &low, &high);
        for (j = 0; j < m_cache.chunkCount(); j++) {
            if (distances[j] > length) {
                for (int k = m_cache.chunkCount() - 1; k > j; k--) {
                    distances[k] = distances[k - 1];
                    numbers[k] = numbers[k - 1];
                }
                distances[j] = length;
                numbers[j] = i;
                break;
            }
        }
    }
    for (int k = 0; k < m_cache.chunkCount(); k++) {
        for (j = 0; j < m_cache.chunkCount(); j++)
            if (numbers[j] == m_chunks->chunk(k)->m_number)
                break;
        if (j >= m_cache.chunkCount())
            m_chunks->setNumber(k, -1);
    }
    for (j = m_cache.chunkCount() - 1; j >= 0; j--) {
        if (m_chunks->chunk(j)->m_number == -1) {
            m_chunks->moveChunk(j, last);
            last--;
        }
    }
    for (int i = 0; i < m_cache.chunkCount(); i++) {
        for (j = 0; j < m_cache.chunkCount(); j++) {
            if (numbers[i] == m_chunks->chunk(j)->m_number) {
                m_chunks->moveChunk(j, i);
                m_chunks->setDistance(i, distances[i]);
                break;
            }
        }
        if (j >= m_cache.chunkCount()) {
            last++;
            m_chunks->moveChunk(last, i);
            m_chunks->setNumber(i, numbers[i]);
            m_chunks->setPending(i, 1);
            m_chunks->setDistance(i, distances[i]);
        }
    }
    for (j = 0; j < m_cache.chunkCount(); j++)
        if (m_chunks->chunk(j)->m_isPending)
            break;
    if (j < m_cache.chunkCount())
        result = 1;
    return result;
}

void SotAcdCDRead::updateDistances()
{
    if (!m_chunks) {
        sotTrace(&sotError, s_nullPointer, 1151);
        return;
    }
    int count = m_chunks->count();
    for (int i = 0; i < count; i++) {
        SotAcdPosition low;
        SotAcdPosition high;
        m_index.chunkArea(m_chunks->number(i), &low, &high);
        int length = distance(m_chunks->point(), &low, &high);
        m_chunks->setDistance(i, length);
    }
    m_chunks->sort();
}

static inline int areaMargin(const SotAcdPosition *position, SotAcdPosition *low, SotAcdPosition *high)
{
    low->m_flags = 0;
    high->m_flags = 0;
    normalisePosition(low);
    normalisePosition(high);
    if (!position)
        return 0;
    int x;
    int y;
    if (position->m_x - low->m_x < high->m_x - position->m_x)
        x = distanceX(position, low);
    else
        x = distanceX(high, position);
    if (position->m_y - low->m_y < high->m_y - position->m_y)
        y = distanceY(&position->m_x, &low->m_x);
    else
        y = distanceY(&high->m_x, &position->m_x);
    return x > y ? y : x;
}

int SotAcdCDRead::needsReload(const SotAcdPosition *position, int limit) const
{
    int best = 0x7fffffff;
    int isFound = 0;
    SotAcdPosition low;
    SotAcdPosition high;
    int i;
    if (!m_config || !m_chunks)
        return 0;
    if (!m_config->hasFiles())
        return 0;
    int count = m_chunks->count();
    for (i = 0; i < count; i++) {
        if (m_chunks->isUsed(i)) {
            m_index.chunkArea(m_chunks->number(i), &low, &high);
            if (xacIsInside(position, &low, &high)) {
                isFound = 1;
                break;
            }
        }
    }
    if (!isFound || areaMargin(position, &low, &high) <= limit) {
        if (m_chunks && m_index.isValid()) {
            for (i = 0; i < m_index.count(); i++) {
                if (!m_chunks->contains(i)) {
                    m_index.chunkArea(i, &low, &high);
                    if (xacIsInside(position, &low, &high))
                        return 2;
                    int length = distance(position, &low, &high);
                    if (length < best)
                        best = length;
                }
            }
        }
        return limit >= best;
    }
    return 0;
}

int SotAcdCDRead::isInside(const SotAcdPosition *position) const
{
    int result = 0;
    if (m_chunks) {
        for (int i = m_chunks->count() - 1; i >= 0; i--) {
            SotAcdPosition low;
            SotAcdPosition high;
            if (m_index.chunkArea(m_chunks->chunk(i)->m_number, &low, &high) && xacIsInside(position, &low, &high)) {
                result = 1;
                break;
            }
        }
    }
    return result;
}
