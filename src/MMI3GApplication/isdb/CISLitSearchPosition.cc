/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
#include "CISLitSearch.h"

extern "C" int sprintf(char *text, const char *format, ...);
extern const char s_value[] __asm__("s_09827b04");

static inline int isEqual(const CISLitLocation &first, const CISLitLocation &second)
{
    return second.m_block == first.m_block && (unsigned short)second.m_index == (unsigned short)first.m_index;
}

static inline int isAtLeast(int first, int second) { return first >= second; }

static inline int isDifferent(int first, int second) { return first != second; }

static inline int isSame(int first, int second) { return first == second; }

static inline int isValueKind(int kind) { return kind >= 4 && kind <= 6; }

int CISLitSearch::positionCurrent(const CISLitLocation *location)
{
    CISLitLocation current = m_iterator.getLocation();
    int index = m_textIndex;
    if (!m_iterator.position(location, getList(), 0)) {
        m_block = -1;
        getCurrent().m_isFinished = 1;
        return 0;
    }
    m_textIndex = 0;
    if (m_iterator.hasIndex() && !isAtLeast(m_iterator.m_recordNumber, location->getIndex())) {
        m_textIndex = (unsigned short)location->m_index - m_iterator.m_recordNumber - 1;
        m_iterator.rewind();
        while (m_iterator.m_index.m_element != m_textIndex) {
            if (!m_iterator.parseNext(getList(), m_iterator.m_index.m_element + 1 != m_textIndex)) {
                getCurrent().m_isFinished = 1;
                return 0;
            }
        }
    }
    if (!isSame(current.m_block, location->m_block) || current.getIndex() != m_iterator.m_recordNumber ||
        !isEqual(m_location, current) || index != m_textIndex)
        m_block = -1;
    return 1;
}

int CISLitSearch::positionTarget(const CISLitLocation *const location)
{
    if (!m_targetIterator.position(location, getList(), (int)&m_rangeIterator))
        return 0;
    if (m_targetIterator.hasIndex() && !isAtLeast(m_targetIterator.m_recordNumber, location->getIndex())) {
        m_textIndex = location->getIndex() - m_targetIterator.m_recordNumber - 1;
        m_targetIterator.rewind();
        while (m_targetIterator.m_index.m_element != m_textIndex) {
            if (!m_targetIterator.parseNext(getList(), 0)) {
                getCurrent().m_isFinished = 1;
                return 0;
            }
        }
    }
    return 1;
}

