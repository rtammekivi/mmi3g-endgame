/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CGraIZVectorC1Ev=0x08f303e2 _ZN15CGraIZCollectorC1EP15CGraIZPointListP16CGraIZVectorListP19CGraIZRouteExpander=0x08f30448 memset=0x0804b7cc memcpy=0x08049910 __movstrSI12_i4=0x0804d180 */
#include "rgTrace.h"
#include "CGraIZCollector.h"

extern STraceChannel graError __asm__("d_09d66a08");
extern const char s_linked[] __asm__("s_099241c4");
extern const char s_noVectTree[] __asm__("s_09923e04");
extern const char s_wrongCount[] __asm__("s_09924090");
extern const char s_sameDirection[] __asm__("s_099240d0");
extern const char s_notAdded[] __asm__("s_09924130");
extern const char s_noSecond[] __asm__("s_09924174");

extern "C" void *memset(void *s, int c, unsigned int n);
int xacGetVectTree(int way, int direction, SGraIZVectTree *tree) __asm__("FUN_082700f0");
int xacGetVectInfo(int way, int direction, SGraIZVectNode *node) __asm__("FUN_082731a4");

CGraIZCollector::CGraIZCollector(CGraIZPointList *points, CGraIZVectorList *vectors, CGraIZRouteExpander *expander)
{
    m_points = points;
    m_vectors = vectors;
    m_expander = expander;
    m_area = 0;
    m_maneuverCount = 0;
    m_routeCount = 0;
    m_adjacentCount = 0;
    m_error = NoError;
    m_isInserting = 0;
    m_isComplete = 1;
    m_isIgnoring = 0;
    memset(m_maneuvers, 0, sizeof(m_maneuvers));
    memset(m_adjacent, 0, sizeof(m_adjacent));
}

int CGraIZCollector::getVectTree(int way, int direction, SGraIZVectTree *const tree, int isReplaced)
{
    int error = xacGetVectTree(way, direction, tree);
    if (error) {
        if (isReplaced) {
            SGraIZVectNode node;
            if (!xacGetVectInfo(way, direction, &node)) {
                tree->m_count = 1;
                tree->m_node.m_link = node.m_link;
                tree->m_node.m_point = node.m_point;
                tree->m_links[0] = node.m_link;
                tree->m_links[0].m_end = node.m_point;
                tree->m_links[0].m_isReverse = direction != 1;
                error = 0;
                rgTrace(&graError, s_noVectTree, way, direction);
            }
        }
    }
    return error;
}

int CGraIZCollector::insertRoute()
{
    int isInserted = 1;
    unsigned short maneuver = 0;
    int hasKnown = 0;
    unsigned int i;
    m_expander->rewind();
    while (isInserted) {
        CGraIZVector vector;
        if (!m_expander->next(&vector))
            break;
        CGraIZVector *known = m_vectors->find(vector.m_id);
        if (known) {
            known->m_flags |= 0x80;
            hasKnown = 1;
        }
        vector.m_flags |= 2;
        int isEnd = vector.direction() == 1;
        int twid = vector.m_id | isEnd;
        const unsigned short &count = m_maneuverCount;
        if (count > maneuver && twid == m_maneuvers[maneuver].m_to) {
            vector.setFlag(0x200);
            maneuver++;
        }
        if (count > maneuver && twid == m_maneuvers[maneuver].m_from)
            vector.setFlag(0x100);
        isInserted = m_vectors->add(&vector) != -1;
    }
    if (isInserted) {
        CGraIZVector *vector = m_vectors->items();
        m_routeCount = m_vectors->count();
        isInserted = insertVector(vector, 0, 0, 1);
        for (i = 0; isInserted && i < m_routeCount; i++, vector++)
            isInserted = insertVector(vector, (unsigned short)i, 1, 1);
        if (m_maneuverCount != maneuver)
            rgTrace(&graError, s_wrongCount, maneuver, m_maneuverCount);
        if (hasKnown) {
            vector = m_vectors->items();
            for (i = 0; i < m_routeCount; i++) {
                if (vector->hasFlag(0x80)) {
                    CGraIZVector *second = findOnRoute(vector);
                    if (second) {
                        if (addSecondVector(vector, vector->m_from, m_vectors->indexOf(second))
                            && addSecondVector(vector, vector->m_to, m_vectors->indexOf(second))) {
                            if (vector->direction() != second->direction()) {
                                second->m_from = vector->m_to;
                                second->m_to = vector->m_from;
                            } else {
                                second->m_from = vector->m_from;
                                second->m_to = vector->m_to;
                                rgTrace(&graError, s_sameDirection, vector->m_id, vector->direction(), vector, second);
                            }
                        } else {
                            rgTrace(&graError, s_notAdded, vector->m_id, vector->direction());
                            m_error = InvalidData;
                        }
                    } else {
                        rgTrace(&graError, s_noSecond, vector->m_id, vector->direction());
                        m_error = InvalidData;
                    }
                }
                vector++;
            }
        }
    }
    return isInserted;
}

int CGraIZCollector::collect(const CGraIZArea *area)
{
    m_error = NoError;
    m_isIgnoring = 0;
    m_isComplete = 1;
    m_area = area;
    m_points->clear();
    m_vectors->clear();
    m_routeCount = 0;
    m_isInserting = 1;
    if (insertRoute()) {
        unsigned int count = m_vectors->count();
        unsigned int first = m_routeCount;
        unsigned int i;
        int isInserted;
        do {
            CGraIZVector *vector = m_vectors->items() + first;
            isInserted = 1;
            for (i = 0; isInserted && i < count - first; i++, vector++) {
                isInserted = insertVector(vector, (unsigned short)(first + i), 1, 0);
            }
            first = count;
            count = m_vectors->count();
            if (!isInserted)
                break;
        } while (count != first);
        if (isInserted) {
            count = m_vectors->count();
            CGraIZVector *vector = m_vectors->items();
            for (i = 0; i < count; i++) {
                if (!vector->direction()) {
                    unsigned short from = vector->m_from;
                    vector->m_from = vector->m_to;
                    vector->m_to = from;
                }
                vector++;
            }
            linkAllPoints();
            if (checkLinking())
                rgTrace(&graError, s_linked);
        }
    }
    return m_error;
}
