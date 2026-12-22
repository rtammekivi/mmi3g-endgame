/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-if-conversion */
#include "navDataQueue.h"

enum { SPACE_NONE, SPACE_BEHIND, SPACE_FRONT };

int navQueue_findSpace(SNavDataQueue *queue, unsigned size)
{
    int space;
    if (!queue || !queue->m_isInitialized)
        return SPACE_NONE;
    if (!queue->m_count || queue->m_writeOffset > queue->m_readOffset) {
        if (queue->m_size - queue->m_writeOffset >= size)
            space = SPACE_BEHIND;
        else if (queue->m_readOffset >= size)
            space = SPACE_FRONT;
        else
            space = SPACE_NONE;
    } else {
        if (queue->m_readOffset - queue->m_writeOffset >= size)
            space = SPACE_BEHIND;
        else
            space = SPACE_NONE;
    }
    return space;
}
