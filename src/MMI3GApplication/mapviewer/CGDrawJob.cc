/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 */
#include "CGDrawJob.h"

void CGDrawPen::setAlpha(int alpha)
{
    m_width = (255 - alpha) / 12.0f;
    setLineAlpha(alpha);
}

void CGDrawContext::project(int x, int y, CGDrawVector &point) const
{
    point.m_x = x;
    point.m_y = y;
    m_camera->project(point);
    point.m_x = roundToInt(point.m_x);
    point.m_y = roundToInt(point.m_y);
}

void CGDrawContext::project(int x, int y, CGDrawPoint &point) const
{
    CGDrawVector position(x, y);
    m_camera->project(position);
    point.m_x = roundToInt(position.m_x);
    point.m_y = roundToInt(position.m_y);
}

void CGDrawObjectQueue::releaseAll()
{
    int count = m_count;
    if (count) {
        count--;
        CGDrawObject **objects = &m_objects.at(m_used.m_count);
        for (unsigned short i = count; i != 0xffff; i--) {
            CGDrawObject *object = objects[i];
            if (!object)
                break;
            m_pool->release(object);
        }
    }
}

void CGDrawJob::releaseObjects()
{
    int count = m_owner->m_objects.count();
    for (int i = 0; i < count; i++) {
        CGDrawObject *const &object = m_owner->m_objects.at(i);
        m_owner->m_pool->release(object);
    }
    m_owner->m_objects.resize(0, 0);
}

CGDrawObject *CGDrawObjectMap::take(int key)
{
    CGDrawObject *object = 0;
    int index = m_keys.find(key);
    if (index >= 0) {
        object = m_objects.at(index);
        m_keys.remove(index, index);
        m_objects.remove(index, index);
    }
    return object;
}

CGDrawObject *CGDrawObjectMap::put(int key, CGDrawObject *object)
{
    int index = m_keys.find(key);
    if (index >= 0) {
        CGDrawObject *old = m_objects.at(index);
        m_objects.at(index) = object;
        return old;
    }
    m_objects.insert(m_keys.m_count, 1, &object);
    m_keys.insert(m_keys.m_count, 1, &key);
    return 0;
}
