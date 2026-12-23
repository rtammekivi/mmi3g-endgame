/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _Znaj=0x0807e760 memcpy=0x08049910 */
#include "CGraIZExpander.h"
#include "rgTrace.h"

extern "C" void *memcpy(void *d, const void *s, unsigned int n);

extern STraceChannel traceGraError __asm__("d_09d66a08");
extern const char s_noVectInfo[] __asm__("s_09924434");

int readVectInfo(unsigned int way, unsigned int direction, SGraIZVectInfo *info) __asm__("FUN_082731a4");
int lengthOf(const SGraIZVectInfo *info, const SGraIZPosition *end) __asm__("FUN_0827c6ac");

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

int CGraIZRouteExpander::isInside(const CGraIZArea *area, unsigned int way, int isStart)
{
    if (readVectInfo(way & 0xffff7ffe, way & 1, &m_info)) {
        rgTrace(&traceGraError, s_noVectInfo, way);
        m_isFailed = 1;
        return 0;
    }
    return area->contains(isStart ? m_info.m_x : m_info.m_end.m_x, isStart ? m_info.m_y : m_info.m_end.m_y);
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
