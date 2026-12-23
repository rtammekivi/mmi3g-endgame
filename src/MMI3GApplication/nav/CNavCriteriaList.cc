/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: memcpy=0x08049910 memcmp=0x0804b44c _ZN17CNavParameterViewC1Ev=0x08e9f16c _ZN17CNavParameterViewD1Ev=0x08203288 _ZN20CNavCriteriaIteratorD1Ev=0x0820ed16 */
#pragma interface
#include "CNavCriteriaList.h"

extern "C" void *memcpy(void *to, const void *from, unsigned int size);
extern "C" int memcmp(const void *first, const void *second, unsigned int size);
int readCount(const char *buffer, unsigned int size, const char **position, unsigned int *value) __asm__("FUN_08e9dd04");

int CNavCriteriaList::isEqual(const char *data, unsigned int size) const
{
    unsigned int length = size - 4;
    if (length > MAX_SIZE)
        return 0;
    const char *position = data;
    unsigned int count = 0;
    readCount(data, size, &position, &count);
    if (count != getCount())
        return 0;
    return memcmp(m_data, data + 4, length) == 0;
}

void CNavCriteriaList::trace(INavCriteriaTracer *tracer) const
{
    tracer->begin(this);
    for (int i = 0; i < m_views.m_count; i++) {
        const CNavParameterView *view = m_views.at(i);
        if (view && !tracer->trace(view))
            break;
    }
    tracer->end(this);
}

unsigned int CNavCriteriaList::getSize() const
{
    unsigned int size = 0;
    if (!m_views.isEmpty())
        size = m_views.getLast()->getEnd() - m_data;
    return size;
}

unsigned int CNavCriteriaList::getPackedSize() const
{
    unsigned int size = 0;
    if (!m_views.isEmpty())
        size = m_views.getLast()->getEnd() - m_data;
    return size + 4;
}

int CNavCriteriaList::pack(char *buffer, unsigned int size) const
{
    int result = 0;
    if (size >= getPackedSize()) {
        unsigned int position = 0;
        writeInt(buffer, size, &position, m_views.m_count);
        memcpy(buffer + 4, m_data, getSize());
        result = 1;
    }
    return result;
}

CNavParameterView *CNavCriteriaList::add(unsigned int size)
{
    CNavParameterView view;
    if (__builtin_expect(m_views.isEmpty(), 0))
        view.init(m_data, size);
    else
        view.init(m_views.getLast()->getEnd(), size);
    m_views.append(&view);
    return m_views.getLast();
}

int CNavCriteriaList::unpack(const char *data, unsigned int size)
{
    int result = 0;
    unsigned int length = size - 4;
    if (length <= MAX_SIZE) {
        m_views.clear();
        const char *position = data;
        unsigned int count = 0;
        readCount(data, size, &position, &count);
        memcpy(m_data, data + 4, length);
        position = m_data;
        for (unsigned int i = 0; i < count; i++) {
            CNavParameterView *view = add(0);
            if (!view)
                break;
            if (!view->read(m_data, size, &position)) {
                reset();
                break;
            }
        }
        result = position == m_data + length;
    }
    return result;
}

CNavCriteriaList &CNavCriteriaList::operator=(const CNavCriteriaList &other)
{
    if (this != &other) {
        m_views.clear();
        memcpy(m_data, other.m_data, other.getSize());
        for (CNavCriteriaIterator it = other.begin(); it.isDifferent(other.end()); it.next())
            add(it.get()->getSize());
    }
    return *this;
}
