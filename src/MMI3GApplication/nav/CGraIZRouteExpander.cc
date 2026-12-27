/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _Znaj=0x0807e760 memcpy=0x08049910 */
#include "CGraIZExpander.h"
#include "rgTrace.h"

extern "C" void *memcpy(void *d, const void *s, unsigned int n);

extern STraceChannel traceGraError __asm__("d_09d66a08");
extern const char s_noVectInfo[] __asm__("s_09924434");

int readVectInfo(unsigned int way, unsigned int direction, SGraIZVectInfo *info) __asm__("FUN_082731a4");
int lengthOf(const SGraIZVectInfo *info, const SGraIZPosition *end) __asm__("FUN_0827c6ac");

static inline int isEither(int first, int second)
{
    return first | second;
}

static inline int isNot(int flag)
{
    return !flag;
}

inline void CGraIZRouteExpander::append(int way)
{
    m_vectors[m_count].m_way = way;
    memcpy(&m_vectors[m_count].m_attributes, &m_info.m_flags1, 4);
    memcpy(&m_vectors[m_count].m_length, &m_info.m_flags2, 4);
    m_count++;
    m_length += lengthOf(&m_info, &m_info.m_end);
}

int CGraIZRouteExpander::create()
{
    if (!m_vectors) {
        m_vectors = (SGraIZRouteVector *)new char[(m_capacity + m_capacity) * sizeof(SGraIZRouteVector) + sizeof(SGraIZRoutePoint)];
        if (m_vectors)
            m_points = (SGraIZRoutePoint *)(m_vectors + m_capacity);
    }
    return m_vectors != 0;
}

int CGraIZRouteExpander::findWay(CGraIZRoute *route, int way)
{
    int found = route->first();
    while (((found != 0) & (found != way)) != 0)
        found = route->next();
    return found != 0;
}

int CGraIZRouteExpander::expand(CGraIZRoute *const route, unsigned int from, unsigned int to)
{
    int result = 0;
    int isStarted = 0;
    m_isFailed = 0;
    m_length = 0;
    m_count = 0;
    m_hasTunnel = 0;
    m_hasFerry = 0;
    if (!m_vectors)
        result = 1;
    else if (!findWay(route, from))
        result = 7;
    else {
        while (from && m_count < m_capacity) {
            if (readVectInfo(from & 0xffff7ffe, from & 1, &m_info))
                return 6;
            m_points[m_count].m_x = m_info.m_x;
            m_points[m_count].m_y = m_info.m_y;
            m_points[m_count].m_layer = m_info.m_layer;
            m_count++;
            m_length += lengthOf(&m_info, &m_info.m_end);
            m_hasTunnel = m_hasTunnel | m_info.m_flags2.m_isTunnel ? 1 : 0;
            if (from == to) {
                m_points[m_count].m_x = m_info.m_end.m_x;
                m_points[m_count].m_y = m_info.m_end.m_y;
                m_points[m_count].m_layer = m_info.m_layer;
                return 0;
            }
            m_hasFerry = m_hasFerry | (isStarted && (m_info.m_flags1 & SGraIZVectInfo::Ferry)) ? 1 : 0;
            from = route->next();
            isStarted = 1;
        }
        return m_count == m_capacity ? 1 : 8;
    }
    return result;
}

int CGraIZRouteExpander::isInside(const CGraIZArea *area, unsigned int way, int isStart)
{
    if (readVectInfo(way & 0xffff7ffe, way & 1, &m_info)) {
        rgTrace(&traceGraError, s_noVectInfo, way);
        m_isFailed = 1;
        return 0;
    }
    return area->contains(isStart ? m_info.m_x : m_info.m_end.m_x, isStart ? m_info.m_y : m_info.m_end.m_y);
}

int CGraIZRouteExpander::expand(CGraIZRoute *route, const CGraIZArea *const area, int from, int to)
{
    int isComplete;
    int result = 0;
    int isFound = 0;
    int isFull = 0;
    m_isFailed = 0;
    m_length = 0;
    m_firstWay = 0;
    m_lastWay = 0;
    m_count = 0;
    if (m_vectors) {
        int position = route->position();
        int way = from;
        if (!findWay(route, from)) {
            if (route->seek(position))
                goto failed;
            way = route->previous();
            while (((way != 0) & (from != way)) != 0)
                way = route->previous();
        }
        if (!way)
            goto failed;
        while (way && (m_isStartInside = isInside(area, way, 1)))
            way = route->previous();
        if (!way)
            way = route->next();
        m_firstWay = way;
        while (way && (m_isInside = isInside(area, way, 0))) {
            if (m_count < m_capacity - 1) {
                if (way == to)
                    isFound = 1;
                append(way);
                way = route->next();
            } else {
                isFull = 1;
                break;
            }
        }
        isComplete = isEither(isFound != 0, to != way) ? isFound : 1;
        if (!isNot(isComplete) && !isFull) {
            if (way)
                append(way);
            m_lastWay = way;
        } else {
            if (m_isFailed)
                result = 6;
            else if (!isComplete)
                result = 8;
            else
                result = 1;
        }
        goto done;
failed:
        result = 7;
    } else {
        result = 1;
    }
done:
    return result;
}

int CGraIZRouteExpander::next(CGraIZVector *vector)
{
    int isRead = 0;
    if (m_index < m_count) {
        memcpy(&vector->m_way, &m_vectors[m_index].m_attributes, 4);
        memcpy(&vector->m_length, &m_vectors[m_index].m_length, 4);
        vector->m_id = m_vectors[m_index].m_way & 0xffff7ffe;
        vector->m_flags = m_vectors[m_index].m_isReverse & 1 ? vector->m_flags | 1 : vector->m_flags & ~1;
        isRead = 1;
        m_index++;
    }
    return isRead;
}

const SGraIZRoutePoint *CGraIZRouteExpander::points(int *count) const
{
    *count = m_count ? m_count + 1 : 0;
    return *count ? m_points : 0;
}
