/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
#define MAPNAME_FILE "s_09a012d0"
#include "CGMapNameArray.h"

class CGMapNameMatched : public CGMapName {
public:
    virtual int isSame(const SGMapNameLineSource &source);
};

void CGMapNameArray::setSorted(int isSorted)
{
    if (m_isSorted != isSorted) {
        m_isSorted = isSorted;
        if (((m_count != 0) & (isSorted != 0)) != 0)
            hbAssertFailed(45, mapNameFile);
    }
}

int CGMapNameArray::append(CGMapName *name)
{
    int isAdded = 0;
    if (name) {
    m_count++;
    name->m_next = 0;
    if (m_isSorted) {
        unsigned id = name->id();
        if (!m_first) {
            m_first = name;
            m_last = name;
        } else if (id <= m_first->id()) {
            name->m_next = m_first;
            m_first = name;
        } else {
            CGMapName *current = m_first;
            while (current && current->m_next && id > current->m_next->id())
                current = current->m_next;
            if (!current) {
                if (m_last)
                    m_last->m_next = name;
                m_last = name;
            } else {
                name->m_next = current->m_next;
                current->m_next = name;
            }
        }
    } else {
        if (!m_first)
            m_first = name;
        if (m_last)
            m_last->m_next = name;
        m_last = name;
    }
    isAdded = 1;
    }
    return isAdded;
}

int CGMapNameArray::contains(const CGMapName *name) const
{
    const CGMapName *current = m_first;
    while (((current != 0) & (current != name)) != 0)
        current = current->m_next;
    return current != 0;
}

int CGMapNameArray::remove(CGMapName *name)
{
    CGMapName *previous = 0;
    CGMapName *current = m_first;
    while (((current != 0) & (current != name)) != 0) {
        previous = current;
        current = current->m_next;
    }
    if (!current)
        return 0;
    m_count--;
    if (!current->m_next)
        m_last = previous;
    if (previous)
        previous->m_next = current->m_next;
    else
        m_first = current->m_next;
    return 1;
}

CGMapName *CGMapNameArray::find(const SGMapNameLineSource &source)
{
    CGMapName *current = m_first;
    while (current && !static_cast<CGMapNameMatched *>(current)->isSame(source))
        current = current->m_next;
    return current;
}

CGMapName *CGMapNameArray::find(unsigned id)
{
    CGMapName *current = m_first;
    while (current && current->id() != id)
        current = current->m_next;
    return current;
}

void CGMapNameArray::addCollisions(CGMapCollision *collision)
{
    for (CGMapName *name = m_first; name; name = name->m_next)
        name->addCollisions(collision);
}

void CGMapNameArray::releaseImages(CGMapNameContext *const view, CGMapNameDrawContext *context, const SGMapNamePoint &offset, void *const target, CGMapCollision *const collision, int mode)
{
    CGMapName *name = m_first;
    CGMapName *previous = 0;
    if (m_type == 13)
        hbAssertFailed(318, mapNameFile);
    while (name) {
        SGMapNamePoint position(&offset);
        if (!name->releaseImages(view, position, context, target, mode)) {
            if (name == m_first)
                m_first = name->m_next;
            CGMapName *next = name->m_next;
            if (previous)
                previous->m_next = next;
            name->release(context);
            m_shownCount -= name->m_flag1;
            name->removeFrom(collision, 0);
            delete name;
            m_count--;
            name = next;
        } else {
            name->move(position);
            previous = name;
            m_last = name;
            name = name->m_next;
        }
    }
    if (!m_count) {
        m_first = 0;
        m_last = 0;
    }
}

void CGMapNameArray::releaseHidden(CGMapNameDrawContext *context, CGMapCollision *collision)
{
    CGMapName *previous = 0;
    CGMapName *name = m_first;
    while (name) {
        if (!name->isShown()) {
            if (collision)
                collision->remove(name);
            if (name == m_first)
                m_first = name->m_next;
            CGMapName *next = name->m_next;
            if (previous)
                previous->m_next = next;
            name->release(context);
            m_shownCount -= name->m_flag1;
            delete name;
            m_count--;
            name = next;
        } else {
            previous = name;
            m_last = name;
            name = name->m_next;
        }
    }
    if (!m_count) {
        m_first = 0;
        m_last = 0;
    }
}
