/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN15CGPriorityTableC1EiijjjjPK15SGPriorityEntryi=0x092a08f4 _Znaj=0x0807e760 _ZdaPv=0x0807e79c */
struct SGPriorityEntry {
    int m_priority;
    int m_firstType;
    unsigned m_first;
    int m_secondType;
    unsigned m_second;
};

class CGPriorityTable {
public:
    enum { Any = -1 };

    CGPriorityTable(int firstType, int secondType, unsigned firstFrom, unsigned firstTo, unsigned secondFrom, unsigned secondTo,
                    const SGPriorityEntry *entries, int count);

private:
    int firstIndex(unsigned first) const
    {
        int index = 0;
        if (first >= m_firstFrom && first <= m_firstTo)
            index = first - m_firstFrom;
        return index;
    }
    int secondIndex(unsigned second) const
    {
        int index = 0;
        if (second >= m_secondFrom && second <= m_secondTo)
            index = second - m_secondFrom;
        return index;
    }

    signed char **m_rows;
    unsigned m_firstFrom;
    unsigned m_firstTo;
    unsigned m_secondFrom;
    unsigned m_secondTo;
    int m_firstCount;
    int m_secondCount;
};

CGPriorityTable::CGPriorityTable(int firstType, int secondType, unsigned firstFrom, unsigned firstTo, unsigned secondFrom, unsigned secondTo,
                                 const SGPriorityEntry *entries, int count)
    : m_rows(0), m_firstFrom(firstFrom), m_firstTo(firstTo), m_secondFrom(secondFrom), m_secondTo(secondTo), m_firstCount(0), m_secondCount(0)
{
    if (!entries)
        return;
    m_firstCount = m_firstTo - m_firstFrom + 1;
    m_secondCount = m_secondTo - m_secondFrom + 1;
    if (m_firstTo < m_firstFrom)
        m_firstCount = 1;
    else
        m_firstCount++;
    if (m_secondTo < m_secondFrom)
        m_secondCount = 1;
    else
        m_secondCount++;
    m_rows = new signed char *[m_firstCount];
    if (!m_rows)
        return;
    for (int i = m_firstCount - 1; i >= 0; i--) {
        m_rows[i] = new signed char[m_secondCount];
        if (!m_rows[i]) {
            for (i++; i < m_firstCount; i++)
                delete[] m_rows[i];
            delete[] m_rows;
            m_rows = 0;
            break;
        }
    }
    if (m_rows) {
    for (int i = 0; i < count; i++) {
        if (firstType == entries[i].m_firstType && secondType == entries[i].m_secondType) {
            if (entries[i].m_first == Any) {
                if (entries[i].m_second == Any) {
                    for (int first = m_firstCount - 1; first >= 0; first--)
                        for (int second = m_secondCount - 1; second >= 0; second--)
                            m_rows[first][second] = entries[i].m_priority;
                } else {
                    int firstCount = m_firstCount;
                    int second = 0;
                    if (entries[i].m_second >= m_secondFrom && entries[i].m_second <= m_secondTo)
                        second = entries[i].m_second - m_secondFrom;
                    while (--firstCount >= 0)
                        m_rows[firstCount][second] = entries[i].m_priority;
                }
            } else if (entries[i].m_second == Any) {
                int secondCount = m_secondCount;
                int first = 0;
                if (entries[i].m_first >= m_firstFrom && entries[i].m_first <= m_firstTo)
                    first = entries[i].m_first - m_firstFrom;
                while (--secondCount >= 0)
                    m_rows[first][secondCount] = entries[i].m_priority;
            } else {
                int second = 0;
                int first = 0;
                if (entries[i].m_first >= m_firstFrom && entries[i].m_first <= m_firstTo)
                    first = entries[i].m_first - m_firstFrom;
                if (entries[i].m_second >= m_secondFrom && entries[i].m_second <= m_secondTo)
                    second = entries[i].m_second - m_secondFrom;
                m_rows[first][second] = entries[i].m_priority;
            }
        }
    }
    }
}
